// ==WindhawkMod==
// @id              neo-desktop-clock
// @name            Neo Desktop Clock
// @description     Desktop clock + weather widget, drawn on the desktop behind the icons
// @version         1.2
// @author          Jun-Jv
// @github          https://github.com/Jun-Jv/neo-desktop-clock
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lwinhttp -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Neo Desktop Clock

A large desktop clock with a date line and the current weather, drawn directly
on the desktop behind your icons.

## Weather location

The location comes from **City name**: the first match returned by Open-Meteo's
geocoding is used. If City name is empty, **Latitude** and **Longitude** are
used instead, and the widget shows the coordinates in place of a name.

If the city cannot be found, the widget says so instead of falling back to the
coordinates, so the label never names a different place than the data shows.
Network problems and HTTP errors are written to the mod log.

## Data source

Weather data by [Open-Meteo.com](https://open-meteo.com/), licensed under
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Values are rounded
to whole numbers and weather codes are translated into text.

The free Open-Meteo API is for non-commercial use only and is limited to fewer
than 10,000 calls per day. With the default 15-minute refresh this mod makes
about 100 requests per day. See the
[Open-Meteo terms](https://open-meteo.com/en/terms).

## Notes

- The widget text (weekday, date, weather conditions) is currently in Vietnamese.
- Changing any setting rebuilds the widget and refreshes the weather immediately.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- cityName: Ho Chi Minh City
  $name: City name
  $description: Looked up through Open-Meteo geocoding. Leave empty to use Latitude/Longitude instead.
- latitude: "10.8231"
  $name: Latitude
  $description: Used only when City name is empty.
- longitude: "106.6297"
  $name: Longitude
  $description: Used only when City name is empty.
- marginX: 40
  $name: Left margin (px)
- marginY: 24
  $name: Top margin (px)
- widgetWidth: 640
  $name: Widget width (px)
- timeSize: 96
  $name: Time font size
- dateSize: 36
  $name: Date font size
- weatherSize: 40
  $name: Weather font size
- detailSize: 18
  $name: Detail font size
- fontFamily: Segoe UI
  $name: Font name
- textColor: "#FFFFFF"
  $name: Text colour
- use24h: true
  $name: Use 24-hour time
- showSeconds: false
  $name: Show seconds
- showWeather: true
  $name: Show weather
- refreshMinutes: 15
  $name: Weather refresh (minutes)
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <winhttp.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <string>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>

static constexpr wchar_t kClass[] = L"WindhawkNeoClock";
static constexpr UINT WM_SHUTDOWN = WM_APP + 1;
static constexpr UINT WM_SETTINGS = WM_APP + 2;
// Notification only: the payload lives in the shared result slot (g_res), so a
// message that is never processed (window destroyed mid-teardown) leaks nothing.
static constexpr UINT WM_WEATHER = WM_APP + 3;
static constexpr UINT_PTR T_CLOCK = 1, T_KEEP = 2, T_WEATHER = 3;
// Full host sweep (EnumWindows, DPI, z-order) every 10th keep tick (~30 s);
// the cheap checks (IsWindow, monitor rect) run every 3 s.
static constexpr unsigned kKeepSlowEvery = 10;
// Upper bound for joining the weather worker during shutdown. Weather requests
// are idle in the common case, so this only bites when a request is mid-flight.
static constexpr DWORD kWorkerJoinMs = 5000;

struct Cfg {
  std::wstring city, lat, lon, font;
  int marginX, marginY, width, timeSize, dateSize, weatherSize, detailSize;
  COLORREF color;
  bool use24h, showSeconds, showWeather;
  int refreshMin;
};
struct Weather {
  int state = 0;  // 0 loading, 1 ok, 2 failed, 3 city not found
  int temp = 0, feels = 0, hum = 0, code = 0;
  unsigned gen = 0;  // settings generation this result belongs to
};

// ----------------------------------------------------------------- globals
// Ownership and threading rules:
// - UI thread only: g_cfg, g_gen, g_weather, g_lastStamp, fonts, surface,
//   g_clock/g_parent/g_mon/g_w/g_h, all timers.
// - Worker thread only: the WinHttp session handle.
// - Shared, lock-guarded: g_job (UI writes, worker reads), g_res (worker
//   writes, UI reads), the geocode cache.
// - g_ctl is atomic: written by the UI thread, read by the worker to post
//   result notifications.
static Cfg g_cfg;
static Weather g_weather;
static unsigned g_gen = 0;  // bumped on every settings change
static HINSTANCE g_hinst = nullptr;
static std::atomic<HWND> g_ctl{nullptr};
static HWND g_clock = nullptr, g_parent = nullptr;
static HANDLE g_thread = nullptr, g_ready = nullptr;
static DWORD g_threadId = 0;
static bool g_startOk = false;
static int g_dpi = 96, g_w = 0, g_h = 0;
static int g_th[4] = {0, 0, 0, 0};
static HFONT g_fonts[4] = {nullptr, nullptr, nullptr, nullptr};
static RECT g_mon{};
static long long g_lastStamp = -1;
static unsigned g_keepTick = 0;

// Render surface, created once and reused for every frame. Only the size
// (from Layout) can force a recreation; frames no longer allocate a DC and a
// DIB section each.
static HDC g_surfDc = nullptr;
static HBITMAP g_surfBmp = nullptr;
static HGDIOBJ g_surfOld = nullptr;
static uint32_t* g_px = nullptr;
static int g_surfW = 0, g_surfH = 0;

// Single weather worker: event-driven, processes at most one request at a
// time, coalescing any requests that arrive while it is busy (latest wins).
static HANDLE g_worker = nullptr, g_wake = nullptr, g_stopEvt = nullptr;
struct Job {
  bool pending = false;
  unsigned gen = 0;
  std::wstring city, lat, lon;
};
static SRWLOCK g_jobLock = SRWLOCK_INIT;
static Job g_job;  // guarded by g_jobLock
static SRWLOCK g_resLock = SRWLOCK_INIT;
static Weather g_res;           // guarded by g_resLock
static bool g_resFresh = false;  // guarded by g_resLock

// Geocode cache. Only the worker touches it; the lock is kept so the
// invariant stays obvious if that ever changes.
static SRWLOCK g_geoLock = SRWLOCK_INIT;
static std::wstring g_geoCity, g_geoLat, g_geoLon;
struct GeoGuard {
  GeoGuard() { AcquireSRWLockExclusive(&g_geoLock); }
  ~GeoGuard() { ReleaseSRWLockExclusive(&g_geoLock); }
};

// /255 lookup table for the compositing pass. Every product used there
// (channel * coverage, shadow strength * coverage) is <= 255*255, so one
// table replaces all integer divisions with a byte load. Built once on the
// UI thread at startup.
static uint8_t g_div255[255 * 255 + 1];

static int Scale(int v) { return MulDiv(v, g_dpi, 96); }

// ---------------------------------------------------------------- settings
static std::wstring Str(const wchar_t* n, const wchar_t* d) {
  auto v = WindhawkUtils::StringSetting::make(n);
  return *v.get() ? std::wstring(v.get()) : std::wstring(d);
}
// Like Str, but an empty value stays empty (no default substituted).
static std::wstring RawStr(const wchar_t* n) {
  auto v = WindhawkUtils::StringSetting::make(n);
  return std::wstring(v.get());
}
static std::wstring Trim(const std::wstring& s) {
  const wchar_t* ws = L" \t\r\n";
  size_t b = s.find_first_not_of(ws);
  if (b == std::wstring::npos) return L"";
  size_t e = s.find_last_not_of(ws);
  return s.substr(b, e - b + 1);
}
static COLORREF ParseColor(const std::wstring& s) {
  const wchar_t* p = s.c_str();
  if (*p == L'#') ++p;
  unsigned long v = wcstoul(p, nullptr, 16);
  return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}
static void LoadCfg() {
  g_cfg.city = Trim(RawStr(L"cityName"));
  g_cfg.lat = Trim(Str(L"latitude", L"10.8231"));
  g_cfg.lon = Trim(Str(L"longitude", L"106.6297"));
  g_cfg.font = Str(L"fontFamily", L"Segoe UI");
  g_cfg.color = ParseColor(Str(L"textColor", L"#FFFFFF"));
  g_cfg.marginX = std::clamp(Wh_GetIntSetting(L"marginX"), 0, 5000);
  g_cfg.marginY = std::clamp(Wh_GetIntSetting(L"marginY"), 0, 5000);
  g_cfg.width = std::clamp(Wh_GetIntSetting(L"widgetWidth"), 200, 2000);
  g_cfg.timeSize = std::clamp(Wh_GetIntSetting(L"timeSize"), 12, 300);
  g_cfg.dateSize = std::clamp(Wh_GetIntSetting(L"dateSize"), 8, 150);
  g_cfg.weatherSize = std::clamp(Wh_GetIntSetting(L"weatherSize"), 8, 150);
  g_cfg.detailSize = std::clamp(Wh_GetIntSetting(L"detailSize"), 8, 100);
  g_cfg.use24h = Wh_GetIntSetting(L"use24h") != 0;
  g_cfg.showSeconds = Wh_GetIntSetting(L"showSeconds") != 0;
  g_cfg.showWeather = Wh_GetIntSetting(L"showWeather") != 0;
  g_cfg.refreshMin = std::clamp(Wh_GetIntSetting(L"refreshMinutes"), 1, 240);
}
// Text shown as the location: the city name, or the coordinates if no city is set.
static std::wstring PlaceLabel() {
  return g_cfg.city.empty() ? g_cfg.lat + L", " + g_cfg.lon : g_cfg.city;
}

// --------------------------------------------------------------------- dpi
// Effective DPI of the primary monitor, re-queried on rebuild and on the slow
// keep-alive cadence, so a primary DPI change is picked up without restarting
// (the widget windows are children of Explorer's windows and never receive
// WM_DPICHANGED themselves). GetDpiForMonitor is loaded dynamically so the mod
// still loads if shcore.dll is unavailable; GetDeviceCaps is the fallback.
using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
static int QueryPrimaryDpi() {
  static GetDpiForMonitor_t pGetDpiForMonitor = []() -> GetDpiForMonitor_t {
    HMODULE m = GetModuleHandleW(L"shcore.dll");
    if (!m) m = LoadLibraryW(L"shcore.dll");
    return m ? reinterpret_cast<GetDpiForMonitor_t>(
                   GetProcAddress(m, "GetDpiForMonitor"))
             : nullptr;
  }();
  HMONITOR mon = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  if (pGetDpiForMonitor) {
    constexpr int MDT_EFFECTIVE_DPI = 0;
    UINT dx = 0, dy = 0;
    if (SUCCEEDED(pGetDpiForMonitor(mon, MDT_EFFECTIVE_DPI, &dx, &dy)) && dx)
      return (int)dx;
  }
  HDC dc = GetDC(nullptr);
  int dpi = dc ? GetDeviceCaps(dc, LOGPIXELSX) : 96;
  if (dc) ReleaseDC(nullptr, dc);
  return std::max(96, dpi);
}

// ----------------------------------------------------------------- weather
// The WinHttp session is owned by the worker and created lazily on the first
// request; it is reused for every later request. AUTOMATIC_PROXY proxy
// detection then runs once per session instead of once per request, and the
// handle is closed by the worker on exit.
static bool HttpGet(HINTERNET session, const wchar_t* host,
                    const std::wstring& path, std::string& out) {
  if (!session) return false;
  HINTERNET c = WinHttpConnect(session, host, INTERNET_DEFAULT_HTTPS_PORT, 0);
  HINTERNET r =
      c ? WinHttpOpenRequest(c, L"GET", path.c_str(), nullptr,
                             WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                             WINHTTP_FLAG_SECURE)
        : nullptr;
  bool ok = false;
  if (r && WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                              WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
      WinHttpReceiveResponse(r, nullptr)) {
    DWORD status = 0, len = sizeof(status);
    if (WinHttpQueryHeaders(r,
                            WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                            WINHTTP_HEADER_NAME_BY_INDEX, &status, &len,
                            WINHTTP_NO_HEADER_INDEX) &&
        status == 200) {
      ok = true;
      char buf[2048];
      DWORD n = 0;
      while (WinHttpReadData(r, buf, sizeof(buf), &n) && n) out.append(buf, n);
    } else {
      Wh_Log(L"HTTP request to %s returned status %lu", host, status);
    }
  }
  if (r) WinHttpCloseHandle(r);
  if (c) WinHttpCloseHandle(c);
  return ok && !out.empty();
}
static bool JsonNum(const std::string& s, size_t from, const char* key,
                    double& v) {
  std::string k = std::string("\"") + key + "\":";
  size_t p = s.find(k, from);
  if (p == std::string::npos) return false;
  v = atof(s.c_str() + p + k.size());
  return true;
}
static std::string UrlEncode(const std::wstring& ws) {
  int n = WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, nullptr, 0, nullptr,
                              nullptr);
  std::string u(n > 0 ? n - 1 : 0, '\0');
  if (n > 1) WideCharToMultiByte(CP_UTF8, 0, ws.c_str(), -1, &u[0], n, nullptr,
                                 nullptr);
  const char* hex = "0123456789ABCDEF";
  std::string out;
  for (unsigned char c : u) {
    if ((c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') ||
        (c >= 'a' && c <= 'z') || c == '-' || c == '_' || c == '.' ||
        c == '~') {
      out += (char)c;
    } else {
      out += '%';
      out += hex[c >> 4];
      out += hex[c & 15];
    }
  }
  return out;
}

enum class GeoResult { Ok, NotFound, Failed };

static GeoResult Geocode(HINTERNET session, const std::wstring& city,
                         std::wstring& lat, std::wstring& lon) {
  {
    GeoGuard g;
    if (g_geoCity == city) {
      lat = g_geoLat;
      lon = g_geoLon;
      return GeoResult::Ok;
    }
  }
  std::string enc = UrlEncode(city), body;
  std::wstring path =
      L"/v1/search?count=1&name=" + std::wstring(enc.begin(), enc.end());
  if (!HttpGet(session, L"geocoding-api.open-meteo.com", path, body)) {
    Wh_Log(L"Geocode: request failed for \"%s\"", city.c_str());
    return GeoResult::Failed;
  }
  double la = 0, lo = 0;
  if (!JsonNum(body, 0, "latitude", la) ||
      !JsonNum(body, 0, "longitude", lo)) {
    Wh_Log(L"Geocode: no result for \"%s\"", city.c_str());
    return GeoResult::NotFound;
  }
  std::wstring sLat = std::to_wstring(la), sLon = std::to_wstring(lo);
  {
    GeoGuard g;
    g_geoCity = city;
    g_geoLat = sLat;
    g_geoLon = sLon;
  }
  lat = sLat;
  lon = sLon;
  Wh_Log(L"Geocode: \"%s\" -> %s, %s", city.c_str(), sLat.c_str(),
         sLon.c_str());
  return GeoResult::Ok;
}

static const wchar_t* Condition(int c) {
  if (c == 0) return L"Tr\u1EDDi quang";
  if (c <= 3) return L"C\u00F3 m\u00E2y";
  if (c == 45 || c == 48) return L"S\u01B0\u01A1ng m\u00F9";
  if (c >= 51 && c <= 57) return L"M\u01B0a ph\u00F9n";
  if (c >= 61 && c <= 67) return L"M\u01B0a";
  if (c >= 71 && c <= 77) return L"Tuy\u1EBFt";
  if (c >= 80 && c <= 82) return L"M\u01B0a r\u00E0o";
  if (c == 85 || c == 86) return L"Tuy\u1EBFt";  // snow showers
  if (c >= 95) return L"D\u00F4ng";
  return L"";
}

// One full weather lookup for a job: geocode (when a city is set) + forecast.
// Runs entirely on the worker thread; the result is returned by value.
static Weather RunFetch(HINTERNET session, const Job& j) {
  Weather w;
  w.state = 2;  // failed until proven otherwise
  w.gen = j.gen;
  std::wstring lat = j.lat, lon = j.lon;
  // City name has priority; lat/lon are used only when it is empty.
  bool located = true;
  if (!j.city.empty()) {
    GeoResult r = Geocode(session, j.city, lat, lon);
    if (r == GeoResult::NotFound) w.state = 3;
    located = (r == GeoResult::Ok);
  }
  if (located) {
    std::string body;
    std::wstring path = L"/v1/forecast?latitude=" + lat + L"&longitude=" + lon +
                        L"&current=temperature_2m,relative_humidity_2m,"
                        L"apparent_temperature,weather_code";
    if (HttpGet(session, L"api.open-meteo.com", path, body)) {
      size_t c = body.find("\"current\":{");
      double t, f, h, code;
      if (c != std::string::npos &&
          JsonNum(body, c, "temperature_2m", t) &&
          JsonNum(body, c, "apparent_temperature", f) &&
          JsonNum(body, c, "relative_humidity_2m", h) &&
          JsonNum(body, c, "weather_code", code)) {
        w.state = 1;
        w.temp = (int)lround(t);
        w.feels = (int)lround(f);
        w.hum = (int)lround(h);
        w.code = (int)code;
      }
    }
  }
  return w;
}

static DWORD WINAPI WorkerProc(void*) {
  // Network work should never compete with the UI or the desktop.
  SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
  HINTERNET session = nullptr;
  HANDLE wait[2] = {g_stopEvt, g_wake};
  for (;;) {
    DWORD wr = WaitForMultipleObjects(2, wait, FALSE, INFINITE);
    if (wr != WAIT_OBJECT_0 + 1) break;  // stop event (or wait failure)
    Job j;
    bool have = false;
    AcquireSRWLockExclusive(&g_jobLock);
    if (g_job.pending) {
      j = g_job;
      g_job.pending = false;
      have = true;
    }
    ReleaseSRWLockExclusive(&g_jobLock);
    if (!have) continue;
    if (!session) {
      session = WinHttpOpen(L"NeoClock/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                            WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
      if (session) {
        // resolve, connect, send, receive (ms)
        WinHttpSetTimeouts(session, 5000, 5000, 10000, 10000);
      } else {
        Wh_Log(L"WinHttpOpen failed: %lu", GetLastError());
      }
    }
    Weather w = RunFetch(session, j);
    AcquireSRWLockExclusive(&g_resLock);
    g_res = w;
    g_resFresh = true;
    ReleaseSRWLockExclusive(&g_resLock);
    HWND ctl = g_ctl.load();
    if (ctl) PostMessageW(ctl, WM_WEATHER, 0, 0);
  }
  if (session) WinHttpCloseHandle(session);
  return 0;
}

// Creates the worker and its events. Called once from the UI thread.
static bool StartWorker() {
  if (g_worker) return true;
  g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);    // auto-reset
  g_stopEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);  // manual-reset
  if (g_wake && g_stopEvt)
    g_worker = CreateThread(nullptr, 0, WorkerProc, nullptr, 0, nullptr);
  if (!g_worker) {
    Wh_Log(L"weather worker creation failed: %lu", GetLastError());
    if (g_wake) { CloseHandle(g_wake); g_wake = nullptr; }
    if (g_stopEvt) { CloseHandle(g_stopEvt); g_stopEvt = nullptr; }
    return false;
  }
  return true;
}

// UI-thread call. Publishes the latest request into the job slot and wakes the
// worker. Requests that arrive while the worker is busy coalesce: the slot
// keeps only the newest job, so there is never more than one queued request
// and never two requests in flight at once.
static void StartFetch() {
  if (!g_cfg.showWeather || !g_wake) return;
  AcquireSRWLockExclusive(&g_jobLock);
  g_job.gen = g_gen;
  g_job.city = g_cfg.city;
  g_job.lat = g_cfg.lat;
  g_job.lon = g_cfg.lon;
  g_job.pending = true;
  ReleaseSRWLockExclusive(&g_jobLock);
  SetEvent(g_wake);
}

// Signals the worker to stop and joins it with a timeout. If a request is
// mid-flight the worker finishes it, sees the stop event and exits on its
// own; the events are only closed once the thread is known to be done, so
// the worker never waits on a closed handle. Idempotent.
static void StopWorker() {
  if (!g_worker) return;
  SetEvent(g_stopEvt);
  HANDLE h = g_worker;
  g_worker = nullptr;
  if (WaitForSingleObject(h, kWorkerJoinMs) == WAIT_OBJECT_0) {
    CloseHandle(h);
    if (g_wake) { CloseHandle(g_wake); g_wake = nullptr; }
    if (g_stopEvt) { CloseHandle(g_stopEvt); g_stopEvt = nullptr; }
  } else {
    Wh_Log(L"weather worker did not exit within %lu ms; leaving it to "
           L"process teardown",
           (unsigned long)kWorkerJoinMs);
    CloseHandle(h);  // thread keeps running until ExitProcess reaps it
    // events stay valid on purpose so the worker can still wait safely
  }
}

// ------------------------------------------------------------------ layout
static void FreeFonts() {
  for (auto& f : g_fonts) {
    if (f) DeleteObject(f);
    f = nullptr;
  }
}
static HFONT MakeFont(int size, int weight) {
  return CreateFontW(-Scale(size), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                     CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
                     DEFAULT_PITCH | FF_DONTCARE, g_cfg.font.c_str());
}
// Rebuilds fonts and sizes from the current settings. Fonts are cached: they
// are recreated only when the settings (or DPI) change, never per frame. The
// weather fonts are skipped entirely when the weather block is hidden.
static void Layout() {
  FreeFonts();
  g_fonts[0] = MakeFont(g_cfg.timeSize, FW_SEMIBOLD);
  g_fonts[1] = MakeFont(g_cfg.dateSize, FW_NORMAL);
  if (g_cfg.showWeather) {
    g_fonts[2] = MakeFont(g_cfg.weatherSize, FW_NORMAL);
    g_fonts[3] = MakeFont(g_cfg.detailSize, FW_NORMAL);
  } else {
    g_th[2] = g_th[3] = 0;
  }
  HDC dc = GetDC(nullptr);
  int total = 0;
  for (int i = 0; i < 4; ++i) {
    if (!g_fonts[i]) continue;
    HGDIOBJ old = SelectObject(dc, g_fonts[i]);
    TEXTMETRICW tm{};
    GetTextMetricsW(dc, &tm);
    g_th[i] = tm.tmHeight;
    SelectObject(dc, old);
    if (i < 2 || g_cfg.showWeather) total += g_th[i];
  }
  ReleaseDC(nullptr, dc);
  g_w = Scale(g_cfg.width);
  g_h = total + Scale(24);
}

// ------------------------------------------------------------------ render
// Cached top-down 32-bpp DIB section. GDI text is drawn into it in white; the
// green channel then serves as per-pixel coverage. DC state (transparent
// background, white text) is set once at creation.
static void FreeSurface() {
  if (g_surfDc) {
    if (g_surfOld) SelectObject(g_surfDc, g_surfOld);
    if (g_surfBmp) DeleteObject(g_surfBmp);
    DeleteDC(g_surfDc);
  }
  g_surfDc = nullptr;
  g_surfBmp = nullptr;
  g_surfOld = nullptr;
  g_px = nullptr;
  g_surfW = g_surfH = 0;
}
static bool EnsureSurface(int w, int h) {
  if (g_surfDc && g_surfW == w && g_surfH == h) return true;
  FreeSurface();
  HDC dc = CreateCompatibleDC(nullptr);
  if (!dc) return false;
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = w;
  bi.bmiHeader.biHeight = -h;  // top-down
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  uint32_t* px = nullptr;
  HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
  if (!bmp || !px) {
    if (bmp) DeleteObject(bmp);
    DeleteDC(dc);
    return false;
  }
  g_surfOld = SelectObject(dc, bmp);
  g_surfDc = dc;
  g_surfBmp = bmp;
  g_px = px;
  g_surfW = w;
  g_surfH = h;
  SetBkMode(dc, TRANSPARENT);
  SetTextColor(dc, RGB(255, 255, 255));
  return true;
}

// Rebuilds the premultiplied ARGB surface from the white-text coverage mask
// (coverage = green channel) plus a soft drop shadow, confined to the ink
// bounding box reported by the caller. The loop iterates bottom-up so both
// shadow taps always read still-unmodified mask pixels. All /255 divisions
// are table lookups (g_div255); the two taps (near: 140/255 at o1, far:
// 77/255 at 2*o1) give the shadow a soft gradient instead of a hard edge.
static void CompositePixels(uint32_t* px, int w, int h, int inkW, int inkH,
                            COLORREF color) {
  const int o1 = std::max(1, Scale(2));
  const int o2 = o1 * 2;
  const int bw = std::min(w, inkW + o2 + 2);
  const int bh = std::min(h, inkH + o2 + 2);
  if (bw <= 0 || bh <= 0) return;
  const unsigned R = GetRValue(color), G = GetGValue(color), B = GetBValue(color);
  const uint8_t* div255 = g_div255;
  for (int y = bh - 1; y >= 0; --y) {
    uint32_t* row = px + (size_t)y * w;
    for (int x = bw - 1; x >= 0; --x) {
      unsigned a = (row[x] >> 8) & 255;  // coverage of this pixel
      unsigned s = 0;                    // shadow coverage at this pixel
      if (y >= o1 && x >= o1)
        s += div255[(((row - (size_t)o1 * w)[x - o1] >> 8) & 255) * 140];
      if (y >= o2 && x >= o2)
        s += div255[(((row - (size_t)o2 * w)[x - o2] >> 8) & 255) * 77];
      if (!a && !s) continue;  // nothing to composite
      unsigned alpha = a + div255[s * (255 - a)];
      row[x] = (alpha << 24) | (div255[R * a] << 16) | (div255[G * a] << 8) |
               div255[B * a];
    }
  }
}

static const wchar_t* const kDays[] = {
    L"Ch\u1EE7 nh\u1EADt", L"Th\u1EE9 hai", L"Th\u1EE9 ba", L"Th\u1EE9 t\u01B0",
    L"Th\u1EE9 n\u0103m", L"Th\u1EE9 s\u00E1u", L"Th\u1EE9 b\u1EA3y"};

static std::wstring TimeText(const SYSTEMTIME& st) {
  wchar_t b[64]{};
  if (g_cfg.use24h) {
    if (g_cfg.showSeconds)
      swprintf_s(b, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
    else
      swprintf_s(b, L"%02u:%02u", st.wHour, st.wMinute);
  } else {
    unsigned h = st.wHour % 12;
    if (!h) h = 12;
    const wchar_t* sfx = st.wHour >= 12 ? L"PM" : L"AM";
    if (g_cfg.showSeconds)
      swprintf_s(b, L"%u:%02u:%02u %s", h, st.wMinute, st.wSecond, sfx);
    else
      swprintf_s(b, L"%u:%02u %s", h, st.wMinute, sfx);
  }
  return b;
}

// Draws one frame into the cached surface and pushes it to the layered
// window. Text content is rebuilt per frame (cheap), but no GDI objects are
// allocated here. The time and date lines use stack buffers; the weather
// lines keep the original wstring concatenation because they contain the
// user-provided place name of unbounded length.
static void Render() {
  if (!g_clock || g_w <= 0 || g_h <= 0) return;
  if (!EnsureSurface(g_w, g_h)) return;
  HDC dc = g_surfDc;
  uint32_t* px = g_px;
  const int w = g_w, h = g_h;
  memset(px, 0, (size_t)w * h * 4);

  SYSTEMTIME st{};
  GetLocalTime(&st);
  wchar_t l1[96];
  std::wstring l0s = TimeText(st);
  swprintf_s(l1, L"%s Thg %u %u", kDays[st.wDayOfWeek % 7], st.wMonth, st.wDay);
  std::wstring l2, l3;
  const std::wstring place = PlaceLabel();
  if (g_weather.state == 1) {
    l2 = std::to_wstring(g_weather.temp) + L"\u00B0  " + Condition(g_weather.code);
    l3 = place + L"  \u00B7  \u0110\u1ED9 \u1EA9m " + std::to_wstring(g_weather.hum) +
         L"%  \u00B7  C\u1EA3m gi\u00E1c " + std::to_wstring(g_weather.feels) + L"\u00B0";
  } else if (g_weather.state == 3) {
    l2 = L"Kh\u00F4ng t\u00ECm th\u1EA5y th\u00E0nh ph\u1ED1";
    l3 = place;
  } else if (g_weather.state == 2) {
    l2 = L"Kh\u00F4ng c\u00F3 d\u1EEF li\u1EC7u th\u1EDDi ti\u1EBFt";
    l3 = place;
  } else {
    l2 = L"\u0110ang t\u1EA3i th\u1EDDi ti\u1EBFt...";
    l3 = place;
  }
  const wchar_t* lines[4] = {l0s.c_str(), l1, l2.c_str(), l3.c_str()};

  int y = Scale(4);
  const int x = Scale(6);
  int inkW = x;
  for (int i = 0; i < 4; ++i) {
    if (i >= 2 && !g_cfg.showWeather) break;
    if (i == 2) y += Scale(12);  // block gap between date and weather
    const int len = lstrlenW(lines[i]);
    SelectObject(dc, g_fonts[i]);
    SIZE sz{};
    GetTextExtentPoint32W(dc, lines[i], len, &sz);
    if (x + sz.cx > inkW) inkW = x + sz.cx;
    TextOutW(dc, x, y, lines[i], len);
    y += g_th[i];
  }

  CompositePixels(px, w, h, inkW, y, g_cfg.color);

  POINT src{0, 0};
  SIZE sz{w, h};
  BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  UpdateLayeredWindow(g_clock, nullptr, nullptr, &sz, dc, &src, 0, &bf,
                      ULW_ALPHA);
}

// ------------------------------------------------------------------- clock
static void Tick(bool force) {
  SYSTEMTIME st{};
  GetLocalTime(&st);
  long long stamp = ((((long long)st.wYear * 13 + st.wMonth) * 32 + st.wDay) * 24 +
                     st.wHour) * 60 + st.wMinute;
  if (g_cfg.showSeconds) stamp = stamp * 60 + st.wSecond;
  if (!force && stamp == g_lastStamp) return;
  g_lastStamp = stamp;
  Render();
}

// Wall-clock-aligned one-shot re-arm instead of a fixed 1 s poll. With seconds
// shown the timer fires on each second boundary; otherwise only on each minute
// boundary (~60x fewer timer wake-ups). Re-arming from GetLocalTime on every
// fire makes the clock drift-free and self-correcting after sleep/resume or
// manual time changes: if the fire lands early, the unchanged stamp skips the
// redraw and the next arm is recomputed from the current time.
static void ArmClock(HWND hwnd) {
  SYSTEMTIME st{};
  GetLocalTime(&st);
  UINT elapse;
  if (g_cfg.showSeconds)
    elapse = 1050 - st.wMilliseconds;
  else
    elapse = 60030 - (unsigned)st.wSecond * 1000 - st.wMilliseconds;
  if (elapse < 15) elapse = 15;  // stay above timer resolution
  SetTimer(hwnd, T_CLOCK, elapse, nullptr);
}

// ------------------------------------------------------------------ window
static BOOL CALLBACK FindWorkerProc(HWND h, LPARAM lp) {
  if (FindWindowExW(h, nullptr, L"SHELLDLL_DefView", nullptr)) {
    *reinterpret_cast<HWND*>(lp) = FindWindowExW(nullptr, h, L"WorkerW", nullptr);
  }
  return TRUE;
}

static HWND FindHost(HWND* after, bool spawn) {
  *after = HWND_TOP;
  HWND progman = FindWindowW(L"Progman", nullptr);
  if (!progman) return nullptr;
  if (spawn) {
    DWORD_PTR res = 0;
    SendMessageTimeoutW(progman, 0x052C, 0xD, 1, SMTO_NORMAL, 1000, &res);
  }
  HWND dv = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
  if (dv) {  // Windows 11 24H2+
    *after = HWND_BOTTOM;
    return dv;
  }
  HWND w = nullptr;  // older Windows
  EnumWindows(FindWorkerProc, reinterpret_cast<LPARAM>(&w));
  return w;
}

static void DestroyClock() {
  if (g_clock) {
    HWND c = g_clock;
    g_clock = nullptr;
    DestroyWindow(c);
  }
  g_parent = nullptr;
}

// Destroys and recreates the widget window against the current host window
// (WorkerW / SHELLDLL_DefView) and primary monitor. Re-runs Layout so new
// settings or a DPI change are applied, then forces one redraw. The render
// surface survives the rebuild and is reused if the size is unchanged.
static void Rebuild() {
  DestroyClock();
  g_dpi = QueryPrimaryDpi();  // re-scale everything if the primary DPI changed
  Layout();
  MONITORINFO mi{sizeof(mi)};
  HMONITOR m = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  if (!GetMonitorInfoW(m, &mi)) return;
  g_mon = mi.rcMonitor;
  const int sx = mi.rcMonitor.left + Scale(g_cfg.marginX);
  const int sy = mi.rcMonitor.top + Scale(g_cfg.marginY);

  HWND after = HWND_TOP;
  HWND worker = FindHost(&after, true);
  g_clock = CreateWindowExW(
      WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
      kClass, L"NeoDesktopClock", WS_POPUP, sx, sy, g_w, g_h, nullptr, nullptr,
      g_hinst, nullptr);
  if (!g_clock) {
    Wh_Log(L"CreateWindow failed: %lu", GetLastError());
    return;
  }

  if (worker) {
    LONG_PTR style = GetWindowLongPtrW(g_clock, GWL_STYLE);
    SetWindowLongPtrW(g_clock, GWL_STYLE, (style & ~(LONG_PTR)WS_POPUP) | WS_CHILD);
    SetParent(g_clock, worker);
    if (GetParent(g_clock) == worker) {
      g_parent = worker;
      POINT p{sx, sy};
      ScreenToClient(worker, &p);
      SetWindowPos(g_clock, after, p.x, p.y, g_w, g_h,
                   SWP_NOACTIVATE | SWP_SHOWWINDOW | SWP_FRAMECHANGED);
    } else {
      SetWindowLongPtrW(g_clock, GWL_STYLE, style);
      SetParent(g_clock, nullptr);
    }
  }
  if (!g_parent) {
    SetWindowPos(g_clock, HWND_BOTTOM, sx, sy, g_w, g_h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
  }
  g_lastStamp = -1;
  Wh_Log(L"worker=%p clock=%p parent=%p size=%dx%d visible=%d", worker,
         g_clock, g_parent, g_w, g_h, (int)IsWindowVisible(g_clock));
  Tick(true);
}

// Keep-alive, every 3 s. Cheap checks run every tick: is the widget window
// alive, is its parent alive, did the primary monitor rect change. The
// expensive sweep (EnumWindows host lookup, DPI compare, HWND_BOTTOM
// re-assert in fallback mode) runs only every kKeepSlowEvery ticks (~30 s),
// or every tick while unparented, so a fresh WorkerW is adopted quickly
// after an explorer restart. This keeps steady-state background work minimal
// while losing at most ~30 s of recovery latency for rare host changes.
static void Keep() {
  if (!g_clock || !IsWindow(g_clock)) {
    Rebuild();
    return;
  }
  MONITORINFO mi{sizeof(mi)};
  HMONITOR m = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  if (GetMonitorInfoW(m, &mi) && !EqualRect(&mi.rcMonitor, &g_mon)) {
    Rebuild();
    return;
  }
  ++g_keepTick;
  const bool slow = (g_keepTick % kKeepSlowEvery) == 0;
  if (!g_parent || slow) {
    HWND after = HWND_TOP;
    HWND worker = FindHost(&after, false);
    const bool hostChanged =
        g_parent ? (!IsWindow(g_parent) || worker != g_parent)
                 : (worker != nullptr);
    if (hostChanged) {
      Rebuild();
      return;
    }
    if (!g_parent && slow) {
      SetWindowPos(g_clock, HWND_BOTTOM, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }
  } else if (!IsWindow(g_parent)) {
    Rebuild();
    return;
  }
  if (slow && QueryPrimaryDpi() != g_dpi) Rebuild();
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_TIMER:
      if (wp == T_CLOCK) {
        Tick(false);
        ArmClock(hwnd);  // re-arm from wall-clock time on every fire
      } else if (wp == T_KEEP) {
        Keep();
      } else if (wp == T_WEATHER) {
        StartFetch();
      }
      return 0;
    case WM_WEATHER: {
      // The payload was left in the shared result slot by the worker; the
      // message itself carries no pointer, so a dropped notification leaks
      // nothing and a late one simply finds the slot empty.
      Weather w{};
      bool fresh = false;
      AcquireSRWLockExclusive(&g_resLock);
      if (g_resFresh) {
        w = g_res;
        g_resFresh = false;
        fresh = true;
      }
      ReleaseSRWLockExclusive(&g_resLock);
      if (!fresh) return 0;
      if (w.gen != g_gen) return 0;  // superseded by a settings change
      // Transient failure: retry in 1 minute. Otherwise wait for the normal
      // interval.
      SetTimer(hwnd, T_WEATHER,
               w.state == 2 ? 60000 : (UINT)g_cfg.refreshMin * 60000, nullptr);
      bool changed;
      if (w.state == 1) {
        changed = g_weather.state != 1 || g_weather.temp != w.temp ||
                  g_weather.feels != w.feels || g_weather.hum != w.hum ||
                  g_weather.code != w.code;
        g_weather = w;
      } else if (w.state == 3 || g_weather.state != 1) {
        changed = g_weather.state != w.state;
        g_weather.state = w.state;
      } else {
        changed = false;  // transient failure while good data is shown: keep it
      }
      if (changed) Render();  // identical data: skip the redraw
      return 0;
    }
    case WM_SETTINGS:
      ++g_gen;  // results of requests started before this point are now stale
      LoadCfg();
      g_weather.state = 0;
      Rebuild();
      if (g_cfg.showWeather) {
        StartFetch();
        SetTimer(hwnd, T_WEATHER, (UINT)g_cfg.refreshMin * 60000, nullptr);
      } else {
        KillTimer(hwnd, T_WEATHER);
      }
      ArmClock(hwnd);  // the seconds display may have been toggled
      return 0;
    case WM_SHUTDOWN:
      KillTimer(hwnd, T_CLOCK);
      KillTimer(hwnd, T_KEEP);
      KillTimer(hwnd, T_WEATHER);
      StopWorker();  // bounded join; any notification still in the queue has no payload
      DestroyClock();
      DestroyWindow(hwnd);
      return 0;
    case WM_DESTROY:
      if (hwnd == g_ctl.load()) {
        g_ctl.store(nullptr);
        PostQuitMessage(0);
      } else if (hwnd == g_clock) {
        g_clock = nullptr;  // host window died and took the widget with it
      }
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI UiThreadProc(void*) {
  SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  for (int i = 0; i <= 255 * 255; ++i) g_div255[i] = (uint8_t)(i / 255);
  g_dpi = QueryPrimaryDpi();

  LoadCfg();
  WNDCLASSW wc{};
  wc.lpfnWndProc = WndProc;
  wc.hInstance = g_hinst;
  wc.lpszClassName = kClass;
  bool reg = RegisterClassW(&wc) != 0;
  if (reg) {
    g_ctl.store(CreateWindowExW(0, kClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                nullptr, g_hinst, nullptr));
  }
  HWND ctl = g_ctl.load();
  if (ctl) {
    StartWorker();
    Rebuild();
    StartFetch();
    ArmClock(ctl);
    SetTimer(ctl, T_KEEP, 3000, nullptr);
    if (g_cfg.showWeather)
      SetTimer(ctl, T_WEATHER, (UINT)g_cfg.refreshMin * 60000, nullptr);
    g_startOk = true;
  }
  SetEvent(g_ready);

  if (g_startOk) {
    MSG m{};
    while (GetMessageW(&m, nullptr, 0, 0) > 0) {
      TranslateMessage(&m);
      DispatchMessageW(&m);
    }
  }
  DestroyClock();
  FreeFonts();
  FreeSurface();
  StopWorker();  // backstop for the PostThreadMessage(WM_QUIT) exit path
  if (reg) UnregisterClassW(kClass, g_hinst);
  return 0;
}

BOOL WhTool_ModInit() {
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(&g_hinst), &g_hinst)) {
    return FALSE;
  }
  g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_ready) return FALSE;
  g_thread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_threadId);
  if (!g_thread) { CloseHandle(g_ready); g_ready = nullptr; return FALSE; }
  WaitForSingleObject(g_ready, INFINITE);
  CloseHandle(g_ready);
  g_ready = nullptr;
  if (!g_startOk) {
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
    return FALSE;
  }
  return TRUE;
}

void WhTool_ModUninit() {
  if (g_thread) {
    HWND ctl = g_ctl.load();
    if (!ctl || !PostMessageW(ctl, WM_SHUTDOWN, 0, 0))
      PostThreadMessageW(g_threadId, WM_QUIT, 0, 0);
    WaitForSingleObject(g_thread, INFINITE);
    CloseHandle(g_thread);
    g_thread = nullptr;
  }
}

void WhTool_ModSettingsChanged() {
  if (HWND ctl = g_ctl.load()) PostMessageW(ctl, WM_SETTINGS, 0, 0);
}

////////////////////////////////////////////////////////////////////////////////
// Windhawk tool mod boilerplate (run in a dedicated windhawk.exe process)

bool g_isToolModProcessLauncher;
HANDLE g_toolModProcessMutex;

void WINAPI EntryPoint_Hook() {
    Wh_Log(L">");
    ExitThread(0);
}

BOOL Wh_ModInit() {
    DWORD sessionId;
    if (ProcessIdToSessionId(GetCurrentProcessId(), &sessionId) &&
        sessionId == 0) {
        return FALSE;
    }

    bool isExcluded = false;
    bool isToolModProcess = false;
    bool isCurrentToolModProcess = false;
    int argc;
    LPWSTR* argv = CommandLineToArgvW(GetCommandLine(), &argc);
    if (!argv) {
        Wh_Log(L"CommandLineToArgvW failed");
        return FALSE;
    }

    for (int i = 1; i < argc; i++) {
        if (wcscmp(argv[i], L"-service") == 0 ||
            wcscmp(argv[i], L"-service-start") == 0 ||
            wcscmp(argv[i], L"-service-stop") == 0) {
            isExcluded = true;
            break;
        }
    }

    for (int i = 1; i < argc - 1; i++) {
        if (wcscmp(argv[i], L"-tool-mod") == 0) {
            isToolModProcess = true;
            if (wcscmp(argv[i + 1], WH_MOD_ID) == 0) {
                isCurrentToolModProcess = true;
            }
            break;
        }
    }

    LocalFree(argv);

    if (isExcluded) {
        return FALSE;
    }

    if (isCurrentToolModProcess) {
        g_toolModProcessMutex =
            CreateMutex(nullptr, TRUE, L"windhawk-tool-mod_" WH_MOD_ID);
        if (!g_toolModProcessMutex) {
            Wh_Log(L"CreateMutex failed");
            ExitProcess(1);
        }

        if (GetLastError() == ERROR_ALREADY_EXISTS) {
            Wh_Log(L"Tool mod already running (%s)", WH_MOD_ID);
            ExitProcess(1);
        }

        if (!WhTool_ModInit()) {
            ExitProcess(1);
        }

        IMAGE_DOS_HEADER* dosHeader =
            (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
        IMAGE_NT_HEADERS* ntHeaders =
            (IMAGE_NT_HEADERS*)((BYTE*)dosHeader + dosHeader->e_lfanew);

        DWORD entryPointRVA = ntHeaders->OptionalHeader.AddressOfEntryPoint;
        void* entryPoint = (BYTE*)dosHeader + entryPointRVA;

        Wh_SetFunctionHook(entryPoint, (void*)EntryPoint_Hook, nullptr);
        return TRUE;
    }

    if (isToolModProcess) {
        return FALSE;
    }

    g_isToolModProcessLauncher = true;
    return TRUE;
}

void Wh_ModAfterInit() {
    if (!g_isToolModProcessLauncher) {
        return;
    }

    WCHAR currentProcessPath[MAX_PATH];
    switch (GetModuleFileName(nullptr, currentProcessPath,
                              ARRAYSIZE(currentProcessPath))) {
        case 0:
        case ARRAYSIZE(currentProcessPath):
            Wh_Log(L"GetModuleFileName failed");
            return;
    }

    WCHAR
    commandLine[MAX_PATH + 2 +
                (sizeof(L" -tool-mod \"" WH_MOD_ID "\"") / sizeof(WCHAR)) - 1];
    swprintf_s(commandLine, L"\"%s\" -tool-mod \"%s\"", currentProcessPath,
               WH_MOD_ID);

    HMODULE kernelModule = GetModuleHandle(L"kernelbase.dll");
    if (!kernelModule) {
        kernelModule = GetModuleHandle(L"kernel32.dll");
        if (!kernelModule) {
            Wh_Log(L"No kernelbase.dll/kernel32.dll");
            return;
        }
    }

    using CreateProcessInternalW_t = BOOL(WINAPI*)(
        HANDLE hUserToken, LPCWSTR lpApplicationName, LPWSTR lpCommandLine,
        LPSECURITY_ATTRIBUTES lpProcessAttributes,
        LPSECURITY_ATTRIBUTES lpThreadAttributes, WINBOOL bInheritHandles,
        DWORD dwCreationFlags, LPVOID lpEnvironment, LPCWSTR lpCurrentDirectory,
        LPSTARTUPINFOW lpStartupInfo,
        LPPROCESS_INFORMATION lpProcessInformation,
        PHANDLE hRestrictedUserToken);
    CreateProcessInternalW_t pCreateProcessInternalW =
        (CreateProcessInternalW_t)GetProcAddress(kernelModule,
                                                 "CreateProcessInternalW");
    if (!pCreateProcessInternalW) {
        Wh_Log(L"No CreateProcessInternalW");
        return;
    }

    STARTUPINFO si{
        .cb = sizeof(STARTUPINFO),
        .dwFlags = STARTF_FORCEOFFFEEDBACK,
    };
    PROCESS_INFORMATION pi;
    if (!pCreateProcessInternalW(nullptr, currentProcessPath, commandLine,
                                 nullptr, nullptr, FALSE, NORMAL_PRIORITY_CLASS,
                                 nullptr, nullptr, &si, &pi, nullptr)) {
        Wh_Log(L"CreateProcess failed");
        return;
    }

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);
}

void Wh_ModSettingsChanged() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModSettingsChanged();
}

void Wh_ModUninit() {
    if (g_isToolModProcessLauncher) {
        return;
    }

    WhTool_ModUninit();
    ExitProcess(0);
}
