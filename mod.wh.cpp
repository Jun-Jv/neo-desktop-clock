// ==WindhawkMod==
// @id              neo-desktop-clock
// @name            Neo Desktop Clock
// @description     Minimalist desktop clock and weather widget, drawn on the desktop behind the icons
// @version         1.4
// @author          Jun-Jv
// @github          https://github.com/Jun-Jv/neo-desktop-clock
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lwinhttp -lshell32
// ==/WindhawkMod==

// ==WindhawkModReadme==
/*
# Neo Desktop Clock

A compact, minimalist desktop clock with the date and the current weather,
drawn directly on the desktop behind your icons.

## Layout

- First row: the clock, centered, with optional seconds and 12/24-hour format.
- Second row: the date (Vietnamese day and month names), centered.
- Third row: the weather - a GDI-drawn icon and the temperature on the left,
  the city, humidity, and feels-like temperature as smaller, dimmed details
  on the right. When the weather is disabled the widget shrinks to the
  clock and date rows.

The widget size is computed from the text and settings; there is no fixed
width to tune, and a very long city name is truncated to keep the widget on
screen.

## Weather location

The location comes from **City name** (in the Location section). The name is
resolved to coordinates automatically through Open-Meteo's geocoding service;
results are cached, so refreshes do not re-query for the same city. If the
city cannot be found, the widget shows "City not found" instead of silently
using a different location. Network problems and HTTP errors are shown as
"Weather unavailable" and written to the mod log.

## Weather icons

Icons are drawn with plain GDI primitives, supersampled 4x for smooth edges,
and rebuilt only when the condition or the size changes. No emoji, no images,
no extra dependencies. Conditions: clear, partly cloudy, cloudy, fog, rain,
snow, and thunderstorm.

## Data source

Weather data by [Open-Meteo.com](https://open-meteo.com/), licensed under
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The free Open-Meteo
API is for non-commercial use only and is limited to fewer than 10,000 calls
per day. With the default 30-minute refresh this mod makes about 50 requests
per day. See the
[Open-Meteo terms](https://open-meteo.com/en/terms).

## Notes

- Weather details are in English; the date keeps the Vietnamese day/month
  names used by previous versions.
- Secondary details (city, humidity, feels-like) are drawn in a dimmed version
  of the text color.
- Changing any setting rebuilds the widget and refreshes the weather at once.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Location:
  - cityName: Ho Chi Minh City
    $name: City name
    $description: >-
      Weather location. The name is resolved to coordinates automatically
      through the Open-Meteo geocoding service. If the city cannot be found,
      the widget shows an error instead of silently using another location.
  $name: Location
- Appearance:
  - fontFamily: Segoe UI
    $name: Font
    $description: Font family used for all text, e.g. Segoe UI or Arial.
  - textColor: "#FFFFFF"
    $name: Text color
    $description: >-
      Hex color of the text, e.g. #FFFFFF for white. Secondary weather
      details are drawn in a dimmed version of this color.
  - timeSize: 52
    $name: Clock size (px)
  - dateSize: 24
    $name: Date size (px)
  - weatherSize: 26
    $name: Weather temperature size (px)
    $description: Also sets the size of the weather icon.
  - detailSize: 13
    $name: Weather details size (px)
  $name: Appearance
- Position:
  - marginX: 40
    $name: Horizontal margin (px)
    $description: Distance from the left edge of the primary monitor.
  - marginY: 24
    $name: Vertical margin (px)
    $description: Distance from the top edge of the primary monitor.
  $name: Position
- Clock:
  - use24h: true
    $name: 24-hour format
  - showSeconds: false
    $name: Show seconds
  $name: Clock
- Weather:
  - showWeather: true
    $name: Show weather
  - refreshMinutes: 30
    $name: Refresh interval (minutes)
    $description: >-
      How often the weather is refreshed. A failed request retries after one
      minute. The free Open-Meteo API allows a few thousand requests per day;
      the default uses about 50.
  $name: Weather
*/
// ==/WindhawkModSettings==

#include <windows.h>
#include <winhttp.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <string>
#include <vector>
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

// Weather icon kinds. Painted with GDI primitives into a supersampled
// coverage bitmap; see the icon section below.
enum {
  kIconNone = -1,
  kIconSun = 0,
  kIconPartly,
  kIconCloudy,
  kIconFog,
  kIconRain,
  kIconSnow,
  kIconStorm,
};
// Supersampling factor for icon edges: shapes are drawn 4x wide and tall,
// then box-filtered down, which is the cheapest way to get anti-aliased GDI
// shapes (GDI itself never anti-aliases fills).
static constexpr int kIconSS = 4;
// Share of the text color kept for secondary weather details (city, humidity,
// feels-like). Matches the dimmed gray of the reference design.
static constexpr unsigned kDetailDimPct = 72;

struct Cfg {
  std::wstring city, font;
  int marginX, marginY, timeSize, dateSize, weatherSize, detailSize;
  COLORREF color;
  bool use24h, showSeconds, showWeather;
  int refreshMin;
};
struct Weather {
  int state = 0;  // 0 loading, 1 ok, 2 failed, 3 city not found, 4 no city set
  int temp = 0, feels = 0, hum = 0, code = 0;
  unsigned gen = 0;  // settings generation this result belongs to
};

// Frozen geometry computed by Layout: everything that only depends on the
// settings, the fonts and the DPI. Per-frame variable parts (actual time and
// date strings) are measured in Render and centered against g_w.
struct Geom {
  int yTime, yDate;
  int yBlock, blockH;
  int iconSize, iconX, iconY;
  int tempX, tempY;
  int detailX, detailY0, detailGap;
  int rightW, tempW;
  RECT detailRect, dimRect;
};

// ----------------------------------------------------------------- globals
// Ownership and threading rules:
// - UI thread only: g_cfg, g_cityDisp, g_detailColor, g_gen, g_weather,
//   g_geom, g_lastStamp, fonts, surface, icon cache, g_clock/g_parent/g_mon/
//   g_w/g_h, all timers.
// - Worker thread only: the WinHttp session handle.
// - Shared, lock-guarded: g_job (UI writes, worker reads), g_res (worker
//   writes, UI reads), the geocode cache.
// - g_ctl is atomic: written by the UI thread, read by the worker to post
//   result notifications.
static Cfg g_cfg;
static std::wstring g_cityDisp;  // city as displayed, truncated if oversized
static COLORREF g_detailColor = RGB(184, 184, 184);
static Weather g_weather;
static unsigned g_gen = 0;  // bumped on every settings change
static Geom g_geom{};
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

// Weather icon cache: the final icon is a premultiplied ARGB DIB rebuilt only
// when the condition kind or the pixel size changes; the supersampling buffer
// is reused across rebuilds of the same size.
static HDC g_iconSsDc = nullptr;
static HBITMAP g_iconSsBmp = nullptr;
static HGDIOBJ g_iconSsOld = nullptr;
static uint32_t* g_iconSsPx = nullptr;
static int g_iconSsSize = 0;
static HDC g_iconDc = nullptr;
static HBITMAP g_iconBmp = nullptr;
static HGDIOBJ g_iconOld = nullptr;
static uint32_t* g_iconPx = nullptr;
static int g_iconKind = kIconNone, g_iconSize = 0;

// Single weather worker: event-driven, processes at most one request at a
// time, coalescing any requests that arrive while it is busy (latest wins).
static HANDLE g_worker = nullptr, g_wake = nullptr, g_stopEvt = nullptr;
struct Job {
  bool pending = false;
  unsigned gen = 0;
  std::wstring city;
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
// (channel * coverage, shadow strength * coverage, channel * inverse alpha)
// is <= 255*255, so one table replaces all integer divisions with a byte
// load. Built once on the UI thread at startup.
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
  g_cfg.city = Trim(RawStr(L"Location.cityName"));
  g_cfg.font = Str(L"Appearance.fontFamily", L"Segoe UI");
  g_cfg.color = ParseColor(Str(L"Appearance.textColor", L"#FFFFFF"));
  g_cfg.timeSize = std::clamp(Wh_GetIntSetting(L"Appearance.timeSize"), 16, 200);
  g_cfg.dateSize = std::clamp(Wh_GetIntSetting(L"Appearance.dateSize"), 10, 120);
  g_cfg.weatherSize =
      std::clamp(Wh_GetIntSetting(L"Appearance.weatherSize"), 10, 120);
  g_cfg.detailSize =
      std::clamp(Wh_GetIntSetting(L"Appearance.detailSize"), 8, 72);
  g_cfg.marginX = std::clamp(Wh_GetIntSetting(L"Position.marginX"), 0, 5000);
  g_cfg.marginY = std::clamp(Wh_GetIntSetting(L"Position.marginY"), 0, 5000);
  g_cfg.use24h = Wh_GetIntSetting(L"Clock.use24h") != 0;
  g_cfg.showSeconds = Wh_GetIntSetting(L"Clock.showSeconds") != 0;
  g_cfg.showWeather = Wh_GetIntSetting(L"Weather.showWeather") != 0;
  g_cfg.refreshMin =
      std::clamp(Wh_GetIntSetting(L"Weather.refreshMinutes"), 5, 1440);
  const unsigned r = GetRValue(g_cfg.color) * kDetailDimPct / 100;
  const unsigned gg = GetGValue(g_cfg.color) * kDetailDimPct / 100;
  const unsigned b = GetBValue(g_cfg.color) * kDetailDimPct / 100;
  g_detailColor = RGB(r, gg, b);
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

// One full weather lookup for a job: geocode the city, then fetch the current
// forecast. Runs entirely on the worker thread; the result is returned by
// value. Coordinates never come from anywhere but the geocoder, so the label
// can never name a different place than the data shows.
static Weather RunFetch(HINTERNET session, const Job& j) {
  Weather w;
  w.state = j.city.empty() ? 4 : 2;  // failed until proven otherwise
  w.gen = j.gen;
  if (j.city.empty()) return w;
  std::wstring lat, lon;
  GeoResult r = Geocode(session, j.city, lat, lon);
  if (r == GeoResult::NotFound) {
    w.state = 3;
    return w;
  }
  if (r == GeoResult::Ok) {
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
      session = WinHttpOpen(L"NeoClock/1.4", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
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
  if (!g_cfg.showWeather || g_cfg.city.empty() || !g_wake) return;
  AcquireSRWLockExclusive(&g_jobLock);
  g_job.gen = g_gen;
  g_job.city = g_cfg.city;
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

// ------------------------------------------------------------------ render
static const wchar_t* const kDays[] = {
    L"Ch\u1EE7 nh\u1EADt", L"Th\u1EE9 hai", L"Th\u1EE9 ba", L"Th\u1EE9 t\u01B0",
    L"Th\u1EE9 n\u0103m", L"Th\u1EE9 s\u00E1u", L"Th\u1EE9 b\u1EA3y"};
static constexpr wchar_t kDeg[] = L"\u00B0";

static std::wstring TimeText(const SYSTEMTIME& st) {
  wchar_t b[64]{};
  if (g_cfg.use24h) {
    if (g_cfg.showSeconds) swprintf_s(b, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
    else swprintf_s(b, L"%02u:%02u", st.wHour, st.wMinute);
  } else {
    unsigned h = st.wHour % 12; if (!h) h = 12;
    const wchar_t* sfx = st.wHour >= 12 ? L"PM" : L"AM";
    if (g_cfg.showSeconds) swprintf_s(b, L"%u:%02u:%02u %s", h, st.wMinute, st.wSecond, sfx);
    else swprintf_s(b, L"%u:%02u %s", h, st.wMinute, sfx);
  }
  return b;
}

// ------------------------------------------------------------- weather icon
// Open-Meteo WMO weather code -> icon kind. Every code maps to one of the
// seven supported conditions; unknown codes fall back to a neutral cloud.
static int IconKindForCode(int c) {
  if (c == 0 || c == 1) return kIconSun;
  if (c == 2) return kIconPartly;
  if (c == 3) return kIconCloudy;
  if (c == 45 || c == 48) return kIconFog;
  if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82)) return kIconRain;
  if ((c >= 71 && c <= 77) || c == 85 || c == 86) return kIconSnow;
  if (c >= 95 && c <= 99) return kIconStorm;
  return kIconCloudy;
}

// Two-layer icons: the back layer is drawn first (sun behind a cloud, cloud
// above drops); kinds without a back layer paint everything in the front one.
static bool IconHasBack(int kind) {
  return kind == kIconPartly || kind == kIconRain || kind == kIconSnow ||
         kind == kIconStorm;
}
// Flat palette: warm yellow sun, light gray cloud, cool drops. The cloud tone
// stays the same across kinds so the icon set reads as one family.
static COLORREF IconColor(int kind, bool back) {
  switch (kind) {
    case kIconSun: return RGB(255, 208, 61);
    case kIconPartly: return back ? RGB(255, 208, 61) : RGB(233, 237, 242);
    case kIconCloudy: return RGB(233, 237, 242);
    case kIconFog: return RGB(198, 204, 212);
    case kIconRain: return back ? RGB(233, 237, 242) : RGB(108, 160, 224);
    case kIconSnow: return back ? RGB(233, 237, 242) : RGB(178, 216, 246);
    case kIconStorm: return back ? RGB(205, 210, 218) : RGB(255, 197, 53);
  }
  return RGB(233, 237, 242);
}

// Source-over of two premultiplied ARGB pixels. Also used to blend the icon
// over the composited frame, so layer combining and frame blending share one
// verified kernel.
static uint32_t OverPx(uint32_t d, uint32_t s) {
  const uint8_t* div255 = g_div255;
  const unsigned a = s >> 24;
  const unsigned inv = 255 - a;
  const unsigned da = div255[(d >> 24) * inv];
  const unsigned r = ((s >> 16) & 255) + div255[((d >> 16) & 255) * inv];
  const unsigned g = ((s >> 8) & 255) + div255[((d >> 8) & 255) * inv];
  const unsigned b = (s & 255) + div255[(d & 255) * inv];
  return ((a + da) << 24) | (r << 16) | (g << 8) | b;
}

// Coverage compositing pass. Input: white text (and shapes) on a zeroed DIB,
// where the green channel is the per-pixel coverage; output: premultiplied
// ARGB, tinted with `color`, with a two-tap directional shadow taken from the
// coverage itself (a 140/255 tap at offset o1 and a 77/255 tap at 2*o1).
// `tints` optionally overrides the tint color inside rectangles; the shadow
// stays black regardless, because shadow-only pixels carry no coverage.
static void CompositePixels(uint32_t* px, int w, int h, int inkW, int inkH,
                            COLORREF color, const RECT* tints,
                            const COLORREF* tintCols, int nTints) {
  const int o1 = std::max(1, Scale(2));
  const int o2 = o1 * 2;
  const int bw = std::min(w, inkW + o2 + 2);
  const int bh = std::min(h, inkH + o2 + 2);
  if (bw <= 0 || bh <= 0) return;
  const uint8_t* div255 = g_div255;
  for (int y = bh - 1; y >= 0; --y) {
    uint32_t* row = px + (size_t)y * w;
    for (int x = bw - 1; x >= 0; --x) {
      unsigned a = (row[x] >> 8) & 255;
      unsigned s = 0;
      if (y >= o1 && x >= o1)
        s += div255[(((row - (size_t)o1 * w)[x - o1] >> 8) & 255) * 140];
      if (y >= o2 && x >= o2)
        s += div255[(((row - (size_t)o2 * w)[x - o2] >> 8) & 255) * 77];
      if (!a && !s) continue;
      COLORREF c = color;
      for (int t = 0; t < nTints; ++t) {
        if (x >= tints[t].left && x < tints[t].right && y >= tints[t].top &&
            y < tints[t].bottom) {
          c = tintCols[t];
          break;
        }
      }
      const unsigned alpha = a + div255[s * (255 - a)];
      row[x] = (alpha << 24) | (div255[GetRValue(c) * a] << 16) |
               (div255[GetGValue(c) * a] << 8) | div255[GetBValue(c) * a];
    }
  }
}

// Box-filters a supersampled white-coverage bitmap (ssSize = size*kIconSS)
// down to a size x size coverage bitmap, keeping the green-channel convention
// so CompositePixels can process icon layers unchanged.
static void DownscaleCoverage(const uint32_t* ss, int ssSize, int size,
                              uint32_t* dst) {
  const int f = ssSize / size;
  for (int y = 0; y < size; ++y) {
    for (int x = 0; x < size; ++x) {
      unsigned sum = 0;
      for (int dy = 0; dy < f; ++dy) {
        const uint32_t* row = ss + (size_t)(y * f + dy) * ssSize + x * f;
        for (int dx = 0; dx < f; ++dx) sum += (row[dx] >> 8) & 255;
      }
      dst[(size_t)y * size + x] =
          (uint32_t)((sum + f * f / 2) / (f * f)) << 8;
    }
  }
}

// Eight rays around a center, drawn as round-capped thick lines. r1u/r2u/wu
// are in 0..100 icon units.
static void DrawRays(HDC dc, int S, int cx, int cy, int r1u, int r2u, int wu) {
  static const int RX[8] = {10, 7, 0, -7, -10, -7, 0, 7};
  static const int RY[8] = {0, 7, 10, 7, 0, -7, -10, -7};
  LOGBRUSH lb{BS_SOLID, RGB(255, 255, 255), 0};
  HGDIOBJ pen = ExtCreatePen(PS_GEOMETRIC | PS_ENDCAP_ROUND,
                             MulDiv(wu, S, 100), &lb, 0, nullptr);
  if (!pen) return;
  HGDIOBJ old = SelectObject(dc, pen);
  const int r1 = MulDiv(r1u, S, 100), r2 = MulDiv(r2u, S, 100);
  for (int i = 0; i < 8; ++i) {
    MoveToEx(dc, cx + MulDiv(RX[i], r1, 10), cy + MulDiv(RY[i], r1, 10),
             nullptr);
    LineTo(dc, cx + MulDiv(RX[i], r2, 10), cy + MulDiv(RY[i], r2, 10));
  }
  SelectObject(dc, old);
  DeleteObject(pen);
}

// One slanted rain drop: a short thick line with round caps.
static void DrawDrop(HDC dc, int S, int x, int y) {
  LOGBRUSH lb{BS_SOLID, RGB(255, 255, 255), 0};
  HGDIOBJ pen = ExtCreatePen(PS_GEOMETRIC | PS_ENDCAP_ROUND,
                             MulDiv(7, S, 100), &lb, 0, nullptr);
  if (!pen) return;
  HGDIOBJ old = SelectObject(dc, pen);
  MoveToEx(dc, x, y, nullptr);
  LineTo(dc, x - MulDiv(5, S, 100), y + MulDiv(12, S, 100));
  SelectObject(dc, old);
  DeleteObject(pen);
}

// Paints one icon layer as white shapes on the supersampling bitmap. All
// coordinates are in a 0..100 box scaled by S; shapes are white because the
// green channel doubles as the coverage mask, and the stock white pen keeps
// GDI from outlining fills in black.
static void PaintIconShapes(HDC dc, int S, int kind, bool back) {
  auto U = [S](int v) { return MulDiv(v, S, 100); };
  HGDIOBJ pen = SelectObject(dc, GetStockObject(WHITE_PEN));
  HGDIOBJ brush = SelectObject(dc, GetStockObject(WHITE_BRUSH));
  auto cloudStd = [&]() {  // cloudy, and the back of rain/snow/storm
    Ellipse(dc, U(23), U(37), U(57), U(71));
    Ellipse(dc, U(48), U(36), U(74), U(62));
    RoundRect(dc, U(24), U(52), U(76), U(71), U(16), U(16));
  };
  switch (kind) {
    case kIconSun:
      if (!back) {
        Ellipse(dc, U(25), U(25), U(75), U(75));
        DrawRays(dc, S, U(50), U(50), 36, 47, 9);
      }
      break;
    case kIconPartly:
      if (back) {  // sun peeking from the top-right
        Ellipse(dc, U(49), U(16), U(83), U(50));
        DrawRays(dc, S, U(66), U(33), 24, 33, 7);
      } else {
        Ellipse(dc, U(21), U(42), U(53), U(74));
        Ellipse(dc, U(45), U(41), U(69), U(65));
        RoundRect(dc, U(22), U(56), U(70), U(74), U(14), U(14));
      }
      break;
    case kIconCloudy:
      if (!back) cloudStd();
      break;
    case kIconFog:
      if (!back) {
        Ellipse(dc, U(30), U(22), U(54), U(46));
        Ellipse(dc, U(51), U(21), U(69), U(39));
        RoundRect(dc, U(30), U(32), U(70), U(46), U(12), U(12));
        RoundRect(dc, U(18), U(60), U(82), U(68), U(8), U(8));
        RoundRect(dc, U(26), U(75), U(74), U(83), U(8), U(8));
      }
      break;
    case kIconRain:
      if (back) {
        cloudStd();
      } else {
        DrawDrop(dc, S, U(36), U(78));
        DrawDrop(dc, S, U(52), U(78));
        DrawDrop(dc, S, U(68), U(78));
      }
      break;
    case kIconSnow:
      if (back) {
        cloudStd();
      } else {
        Ellipse(dc, U(30), U(74), U(42), U(86));
        Ellipse(dc, U(46), U(77), U(58), U(89));
        Ellipse(dc, U(62), U(74), U(74), U(86));
      }
      break;
    case kIconStorm: {
      if (back) {
        cloudStd();
      } else {
        POINT bolt[4] = {{U(56), U(64)},
                         {U(44), U(82)},
                         {U(51), U(82)},
                         {U(42), U(98)}};
        Polygon(dc, bolt, 4);
      }
      break;
    }
  }
  SelectObject(dc, brush);
  SelectObject(dc, pen);
}

static void FreeIcon() {
  if (g_iconSsDc) {
    if (g_iconSsOld) SelectObject(g_iconSsDc, g_iconSsOld);
    if (g_iconSsBmp) DeleteObject(g_iconSsBmp);
    DeleteDC(g_iconSsDc);
    g_iconSsDc = nullptr;
    g_iconSsBmp = nullptr;
    g_iconSsOld = nullptr;
    g_iconSsPx = nullptr;
    g_iconSsSize = 0;
  }
  if (g_iconDc) {
    if (g_iconOld) SelectObject(g_iconDc, g_iconOld);
    if (g_iconBmp) DeleteObject(g_iconBmp);
    DeleteDC(g_iconDc);
    g_iconDc = nullptr;
    g_iconBmp = nullptr;
    g_iconOld = nullptr;
    g_iconPx = nullptr;
  }
  g_iconKind = kIconNone;
  g_iconSize = 0;
}

// (Re)creates the supersampling bitmap at ssSize x ssSize. On failure the
// previous buffers are already gone and the null state is restored.
static bool EnsureIconSs(int ssSize) {
  if (g_iconSsDc && g_iconSsSize == ssSize) return true;
  if (g_iconSsDc) {
    SelectObject(g_iconSsDc, g_iconSsOld);
    DeleteObject(g_iconSsBmp);
    DeleteDC(g_iconSsDc);
    g_iconSsDc = nullptr;
    g_iconSsBmp = nullptr;
    g_iconSsOld = nullptr;
    g_iconSsPx = nullptr;
    g_iconSsSize = 0;
  }
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = ssSize;
  bi.bmiHeader.biHeight = -ssSize;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  g_iconSsDc = CreateCompatibleDC(nullptr);
  if (g_iconSsDc)
    g_iconSsBmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS,
                                   (void**)&g_iconSsPx, nullptr, 0);
  if (g_iconSsDc && g_iconSsBmp && g_iconSsPx) {
    g_iconSsOld = SelectObject(g_iconSsDc, g_iconSsBmp);
    g_iconSsSize = ssSize;
    return true;
  }
  if (g_iconSsDc) {
    DeleteDC(g_iconSsDc);
    g_iconSsDc = nullptr;
  }
  if (g_iconSsBmp) {
    DeleteObject(g_iconSsBmp);
    g_iconSsBmp = nullptr;
  }
  g_iconSsPx = nullptr;
  return false;
}

// (Re)creates the final premultiplied ARGB icon bitmap at size x size.
static bool EnsureIconFinal(int size) {
  if (g_iconDc && g_iconSize == size) return true;
  if (g_iconDc) {
    SelectObject(g_iconDc, g_iconOld);
    DeleteObject(g_iconBmp);
    DeleteDC(g_iconDc);
    g_iconDc = nullptr;
    g_iconBmp = nullptr;
    g_iconOld = nullptr;
    g_iconPx = nullptr;
    g_iconSize = 0;
  }
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = size;
  bi.bmiHeader.biHeight = -size;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  g_iconDc = CreateCompatibleDC(nullptr);
  if (g_iconDc)
    g_iconBmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS,
                                 (void**)&g_iconPx, nullptr, 0);
  if (g_iconDc && g_iconBmp && g_iconPx) {
    g_iconOld = SelectObject(g_iconDc, g_iconBmp);
    g_iconSize = size;
    return true;
  }
  if (g_iconDc) {
    DeleteDC(g_iconDc);
    g_iconDc = nullptr;
  }
  if (g_iconBmp) {
    DeleteObject(g_iconBmp);
    g_iconBmp = nullptr;
  }
  g_iconPx = nullptr;
  return false;
}

// Builds the icon for `kind` at `size` px into g_iconPx: paint each layer
// white into the supersampling bitmap, box-filter it down, tint it (with the
// same two-tap shadow the text gets) and combine the layers back-to-front.
// Runs only when the condition or the size changes, never per frame.
static bool BuildIcon(int kind, int size) {
  if (kind < 0 || size <= 0) return false;
  const int ss = size * kIconSS;
  if (!EnsureIconSs(ss) || !EnsureIconFinal(size)) return false;
  const size_t px = (size_t)size * size;
  std::vector<uint32_t> cov(px);
  std::vector<uint32_t> layer(px);
  const bool hasBack = IconHasBack(kind);
  if (hasBack) {
    memset(g_iconSsPx, 0, (size_t)ss * ss * 4);
    PaintIconShapes(g_iconSsDc, ss, kind, true);
    DownscaleCoverage(g_iconSsPx, ss, size, cov.data());
    layer = cov;
    CompositePixels(layer.data(), size, size, size, size, IconColor(kind, true),
                    nullptr, nullptr, 0);
    memcpy(g_iconPx, layer.data(), px * 4);
  }
  memset(g_iconSsPx, 0, (size_t)ss * ss * 4);
  PaintIconShapes(g_iconSsDc, ss, kind, false);
  DownscaleCoverage(g_iconSsPx, ss, size, cov.data());
  layer = cov;
  CompositePixels(layer.data(), size, size, size, size, IconColor(kind, false),
                  nullptr, nullptr, 0);
  if (hasBack) {
    for (size_t i = 0; i < px; ++i) g_iconPx[i] = OverPx(g_iconPx[i], layer[i]);
  } else {
    memcpy(g_iconPx, layer.data(), px * 4);
  }
  return true;
}

// Cache gate for Render. The keys latch on failure too, so a resource error
// does not retry every frame. g_iconPx is only nulled when a build actually
// failed (the DIB is then gone); a hidden icon keeps the old pixels, which
// the local kind check in Render never draws and the next build overwrites.
static void EnsureIcon(int kind, int size) {
  if (kind == g_iconKind && size == g_iconSize) return;
  g_iconKind = kind;
  g_iconSize = size;
  if (kind < 0 || size <= 0) return;
  if (!BuildIcon(kind, size)) g_iconPx = nullptr;
}

// ------------------------------------------------------------------- fonts
static HFONT MakeFont(int size, int weight) {
  return CreateFontW(-Scale(size), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                     DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                     CLEARTYPE_QUALITY, VARIABLE_PITCH | FF_SWISS,
                     g_cfg.font.c_str());
}
static void FreeFonts() {
  for (HFONT& f : g_fonts) {
    if (f) {
      DeleteObject(f);
      f = nullptr;
    }
  }
}

// ----------------------------------------------------------------- surface
// The render surface is created once and reused for every frame; only a size
// change (settings, DPI) recreates it. All text is drawn white on the zeroed
// DIB and tinted during compositing, so the text color never changes here.
static bool EnsureSurface(int w, int h) {
  if (g_surfDc && g_surfW == w && g_surfH == h) return true;
  if (g_surfDc) {
    SelectObject(g_surfDc, g_surfOld);
    DeleteObject(g_surfBmp);
    DeleteDC(g_surfDc);
    g_surfDc = nullptr;
    g_surfBmp = nullptr;
    g_surfOld = nullptr;
    g_px = nullptr;
    g_surfW = g_surfH = 0;
  }
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = w;
  bi.bmiHeader.biHeight = -h;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  g_surfDc = CreateCompatibleDC(nullptr);
  if (g_surfDc)
    g_surfBmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS, (void**)&g_px,
                                 nullptr, 0);
  if (g_surfDc && g_surfBmp && g_px) {
    g_surfOld = SelectObject(g_surfDc, g_surfBmp);
    g_surfW = w;
    g_surfH = h;
    SetTextColor(g_surfDc, RGB(255, 255, 255));
    SetBkMode(g_surfDc, TRANSPARENT);
    return true;
  }
  if (g_surfDc) {
    DeleteDC(g_surfDc);
    g_surfDc = nullptr;
  }
  if (g_surfBmp) {
    DeleteObject(g_surfBmp);
    g_surfBmp = nullptr;
  }
  g_px = nullptr;
  return false;
}
static void FreeSurface() {
  if (!g_surfDc) return;
  SelectObject(g_surfDc, g_surfOld);
  DeleteObject(g_surfBmp);
  DeleteDC(g_surfDc);
  g_surfDc = nullptr;
  g_surfBmp = nullptr;
  g_surfOld = nullptr;
  g_px = nullptr;
  g_surfW = g_surfH = 0;
}

// ------------------------------------------------------------------ layout
// Computes the whole static geometry: fonts, the widget size from worst-case
// string widths (so the size never jumps as digits roll over), and the
// weather block rectangles. The city label is shrunk with an ellipsis if the
// widget would otherwise not fit the monitor (availW).
static void Layout(int availW) {
  FreeFonts();
  g_fonts[0] = MakeFont(g_cfg.timeSize, FW_SEMIBOLD);
  g_fonts[1] = MakeFont(g_cfg.dateSize, FW_SEMIBOLD);
  g_th[0] = g_th[1] = g_th[2] = g_th[3] = 0;
  if (g_cfg.showWeather) {
    g_fonts[2] = MakeFont(g_cfg.weatherSize, FW_SEMIBOLD);
    g_fonts[3] = MakeFont(g_cfg.detailSize, FW_NORMAL);
  }
  int timeW = 0, dateW = 0, tempW = 0, rightW = 0;
  int iconSize = 0;
  const int gapIcon = Scale(10), gapCol = Scale(14), hPad = Scale(12);
  HDC dc = GetDC(nullptr);
  if (dc) {
    auto extent = [&](int fi, const wchar_t* s) {
      if (!g_fonts[fi] || !s || !*s) return 0;
      HGDIOBJ old = SelectObject(dc, g_fonts[fi]);
      SIZE z{};
      int ok = GetTextExtentPoint32W(dc, s, lstrlenW(s), &z);
      SelectObject(dc, old);
      return ok ? (int)z.cx : 0;
    };
    for (int i = 0; i < 4; ++i) {
      if (!g_fonts[i]) continue;
      HGDIOBJ old = SelectObject(dc, g_fonts[i]);
      TEXTMETRICW tm{};
      if (GetTextMetricsW(dc, &tm)) g_th[i] = tm.tmHeight;
      SelectObject(dc, old);
    }
    // Widest-case strings for the active clock format, so the width is
    // stable as the time changes.
    const wchar_t* tmax =
        g_cfg.use24h
            ? (g_cfg.showSeconds ? L"88:88:88" : L"88:88")
            : (g_cfg.showSeconds ? L"88:88:88 PM" : L"88:88 PM");
    timeW = extent(0, tmax);
    for (int d = 0; d < 7; ++d) {
      wchar_t b[96];
      swprintf_s(b, L"%s Thg 55 55", kDays[d]);
      dateW = std::max(dateW, extent(1, b));
    }
    int statusW = 0;
    if (g_cfg.showWeather) {
      tempW = std::max(extent(2, L"-88\u00B0"), extent(2, L"--\u00B0"));
      iconSize = std::clamp(Scale(g_cfg.weatherSize + 6), 16, 160);
      static const wchar_t* const kStatus[] = {
          L"Humidity: 100%", L"Feels like: -88\u00B0", L"Loading weather...",
          L"Weather unavailable", L"City not found", L"No city set",
          L"Set it in mod settings"};
      for (const wchar_t* s : kStatus)
        statusW = std::max(statusW, extent(3, s));
    }
    // Solve the width; shrink the city label with an ellipsis while the
    // widget does not fit. Converges (an empty label is the floor).
    size_t nKeep = g_cfg.city.size();
    g_cityDisp = g_cfg.city;
    for (;;) {
      const int cityW = extent(3, g_cityDisp.c_str());
      rightW = std::max(cityW, statusW);
      const int blockW = g_cfg.showWeather
                             ? iconSize + gapIcon + tempW + gapCol + rightW
                             : 0;
      g_w = std::max({timeW, dateW, blockW}) + 2 * hPad;
      if (availW <= 0 || g_w <= availW || !g_cfg.showWeather) break;
      if (nKeep == 0) break;
      --nKeep;
      g_cityDisp = g_cfg.city.substr(0, nKeep) + L"\u2026";
    }
  } else {
    g_cityDisp = g_cfg.city;
    g_w = Scale(320);  // no screen DC: degenerate fallback
  }
  if (dc) ReleaseDC(nullptr, dc);
  if (availW > 0) g_w = std::min(g_w, availW);

  const int blockH = g_cfg.showWeather
                         ? std::max({iconSize, g_th[2],
                                     3 * g_th[3] + 2 * Scale(2)})
                         : 0;
  g_h = Scale(4) + g_th[0] + Scale(6) + g_th[1] +
        (g_cfg.showWeather ? Scale(12) + blockH : 0) + Scale(6);

  g_geom.yTime = Scale(4);
  g_geom.yDate = g_geom.yTime + g_th[0] + Scale(6);
  g_geom.yBlock = 0;
  g_geom.blockH = 0;
  g_geom.iconSize = 0;
  g_geom.iconX = g_geom.iconY = 0;
  g_geom.tempX = g_geom.tempY = 0;
  g_geom.tempW = g_geom.rightW = 0;
  g_geom.detailX = g_geom.detailY0 = g_geom.detailGap = 0;
  g_geom.detailRect = RECT{};
  g_geom.dimRect = RECT{};
  if (g_cfg.showWeather && blockH > 0) {
    const int colH = 3 * g_th[3] + 2 * Scale(2);
    g_geom.yBlock = g_geom.yDate + g_th[1] + Scale(12);
    g_geom.blockH = blockH;
    g_geom.iconSize = iconSize;
    g_geom.tempW = tempW;
    g_geom.rightW = rightW;
    const int blockW = iconSize + gapIcon + tempW + gapCol + rightW;
    const int blockX = std::max(0, (g_w - blockW) / 2);
    g_geom.iconX = blockX;
    g_geom.iconY = g_geom.yBlock + (blockH - iconSize) / 2;
    g_geom.tempX = blockX + iconSize + gapIcon;
    g_geom.tempY = g_geom.yBlock + (blockH - g_th[2]) / 2;
    g_geom.detailX = g_geom.tempX + tempW + gapCol;
    g_geom.detailY0 = g_geom.yBlock + (blockH - colH) / 2;
    g_geom.detailGap = Scale(2);
    g_geom.detailRect = {g_geom.detailX, g_geom.yBlock,
                         g_geom.detailX + rightW, g_geom.yBlock + blockH};
    g_geom.dimRect = {g_geom.tempX, g_geom.tempY,
                      g_geom.tempX + tempW, g_geom.tempY + g_th[2]};
  }
}

// ------------------------------------------------------------------ Render
static void Render() {
  if (!g_clock || g_w <= 0 || g_h <= 0 || !EnsureSurface(g_w, g_h)) return;
  const int w = g_w, h = g_h;
  uint32_t* px = g_px;
  memset(px, 0, (size_t)w * h * 4);

  SYSTEMTIME st{};
  GetLocalTime(&st);
  const std::wstring l0 = TimeText(st);
  wchar_t l1[96];
  swprintf_s(l1, L"%s Thg %u %u", kDays[st.wDayOfWeek % 7],
             (unsigned)st.wMonth, (unsigned)st.wDay);

  // Weather block strings by state; "--" placeholders keep the block
  // geometry stable while data is missing.
  std::wstring l2, d0, d1, d2;
  int iconKind = kIconNone;
  if (g_cfg.showWeather) {
    switch (g_weather.state) {
      case 1: {
        wchar_t b[64];
        l2 = std::to_wstring(g_weather.temp) + kDeg;
        d0 = g_cityDisp;
        swprintf_s(b, L"Humidity: %u%%", (unsigned)g_weather.hum);
        d1 = b;
        swprintf_s(b, L"Feels like: %d\u00B0", g_weather.feels);
        d2 = b;
        iconKind = IconKindForCode(g_weather.code);
        break;
      }
      case 2:
        l2 = L"--\u00B0";
        d0 = g_cityDisp;
        d1 = L"Weather unavailable";
        break;
      case 3:
        l2 = L"--\u00B0";
        d0 = L"City not found";
        d1 = g_cityDisp;
        break;
      case 4:
        l2 = L"--\u00B0";
        d0 = L"No city set";
        d1 = L"Set it in mod settings";
        break;
      default:  // loading
        l2 = L"--\u00B0";
        d0 = g_cityDisp;
        d1 = L"Loading weather...";
        break;
    }
  }

  HDC dc = g_surfDc;
  auto text = [&](int fi, const wchar_t* s, int x, int y) {
    if (!g_fonts[fi] || !s || !*s) return;
    HGDIOBJ old = SelectObject(dc, g_fonts[fi]);
    TextOutW(dc, x, y, s, lstrlenW(s));
    SelectObject(dc, old);
  };
  auto centered = [&](int fi, const wchar_t* s, int y) {
    if (!g_fonts[fi] || !s || !*s) return;
    HGDIOBJ old = SelectObject(dc, g_fonts[fi]);
    SIZE z{};
    if (GetTextExtentPoint32W(dc, s, lstrlenW(s), &z))
      TextOutW(dc, std::max(0, (int)(w - z.cx) / 2), y, s, lstrlenW(s));
    SelectObject(dc, old);
  };
  centered(0, l0.c_str(), g_geom.yTime);
  centered(1, l1, g_geom.yDate);
  if (g_cfg.showWeather) {
    text(2, l2.c_str(), g_geom.tempX, g_geom.tempY);
    text(3, d0.c_str(), g_geom.detailX, g_geom.detailY0);
    text(3, d1.c_str(), g_geom.detailX,
         g_geom.detailY0 + g_th[3] + g_geom.detailGap);
    text(3, d2.c_str(), g_geom.detailX,
         g_geom.detailY0 + 2 * (g_th[3] + g_geom.detailGap));
  }

  // Tint: the right-hand details (and the "--" placeholder) use the dimmed
  // color, everything else the full text color.
  RECT tints[2];
  COLORREF cols[2];
  int nTints = 0;
  if (g_cfg.showWeather) {
    tints[nTints] = g_geom.detailRect;
    cols[nTints] = g_detailColor;
    ++nTints;
    if (g_weather.state != 1) {
      tints[nTints] = g_geom.dimRect;
      cols[nTints] = g_detailColor;
      ++nTints;
    }
  }
  CompositePixels(px, w, h, w, h, g_cfg.color, tints, cols, nTints);

  // The icon is blended over the composited frame with the same premultiplied
  // source-over kernel used for icon layers.
  EnsureIcon(iconKind, g_geom.iconSize);
  if (iconKind >= 0 && g_iconPx) {
    const int isz = g_geom.iconSize;
    for (int y = 0; y < isz && g_geom.iconY + y < h; ++y) {
      uint32_t* row = px + (size_t)(g_geom.iconY + y) * w + g_geom.iconX;
      const uint32_t* ir = g_iconPx + (size_t)y * isz;
      for (int x = 0; x < isz && g_geom.iconX + x < w; ++x)
        row[x] = OverPx(row[x], ir[x]);
    }
  }

  SIZE sz{w, h};
  BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
  POINT src{0, 0};
  BOOL ulw = UpdateLayeredWindow(g_clock, nullptr, nullptr, &sz, dc, &src, 0,
                                 &bf, ULW_ALPHA);
  if (!ulw) Wh_Log(L"UpdateLayeredWindow failed: %lu", GetLastError());}

// ------------------------------------------------------------------ timer
// Render stamp: changes once per minute, or per second with seconds shown.
static long long Stamp(const SYSTEMTIME& st) {
  const long long day = (long long)st.wDay;
  return g_cfg.showSeconds
             ? day * 86400LL + st.wHour * 3600LL + st.wMinute * 60LL +
                   st.wSecond
             : day * 1440LL + st.wHour * 60LL + st.wMinute;
}

static void Tick(bool force) {
  SYSTEMTIME st{};
  GetLocalTime(&st);
  const long long stamp = Stamp(st);
  if (force || stamp != g_lastStamp) {
    g_lastStamp = stamp;
    Render();
  }
}

// Re-arms the clock timer onto the next second (or minute) wall-clock
// boundary, so frames do not drift with the ~15 ms timer slack.
static void ArmClock(HWND hwnd) {
  SYSTEMTIME st{};
  GetLocalTime(&st);
  int ms = g_cfg.showSeconds
               ? 1000 - (int)st.wMilliseconds
               : (60 - (int)st.wSecond) * 1000 - (int)st.wMilliseconds;
  if (ms < 1) ms = 1;
  SetTimer(hwnd, T_CLOCK, (UINT)ms, nullptr);
}

// ------------------------------------------------------------------ window
static BOOL CALLBACK FindWorkerProc(HWND h, LPARAM lp) {
  if (FindWindowExW(h, nullptr, L"SHELLDLL_DefView", nullptr))
    *reinterpret_cast<HWND*>(lp) =
        FindWindowExW(nullptr, h, L"WorkerW", nullptr);
  return TRUE;
}

// Parent window for the widget: the desktop icon host. Windows 11 24H2+
// keeps SHELLDLL_DefView directly under Progman, so the widget becomes its
// bottom child; older systems put a WorkerW behind the DefView, which is the
// classic behind-the-icons slot. `spawn` sends the WorkerW-creating message
// (idempotent) on rebuilds only, so the keep-alive path never blocks.
static HWND FindHost(HWND* after, bool spawn) {
  *after = HWND_TOP;
  HWND progman = FindWindowW(L"Progman", nullptr);
  if (!progman) return nullptr;
  HWND dv = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
  if (dv) {  // Windows 11 24H2+: không cần gửi thông điệp gì
    return dv;
  }
  if (spawn) {  // chỉ Windows cũ mới cần tạo WorkerW
    DWORD_PTR res = 0;
    SendMessageTimeoutW(progman, 0x052C, 0xD, 1, SMTO_NORMAL, 1000, &res);
  }
  HWND w = nullptr;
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

static void Rebuild() {
  DestroyClock();
  g_dpi = QueryPrimaryDpi();
  MONITORINFO mi{sizeof(mi)};
  HMONITOR m = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  if (!GetMonitorInfoW(m, &mi)) return;
  g_mon = mi.rcMonitor;
  const int sx = mi.rcMonitor.left + Scale(g_cfg.marginX);
  const int sy = mi.rcMonitor.top + Scale(g_cfg.marginY);
  // Pass the usable width so Layout can shrink an oversized city label
  // instead of pushing the widget off screen.
  Layout(mi.rcMonitor.right - sx - Scale(8));

  HWND after = HWND_TOP;
  HWND worker = FindHost(&after, true);
  g_clock = CreateWindowExW(
      WS_EX_LAYERED | WS_EX_TOOLWINDOW | WS_EX_NOACTIVATE | WS_EX_TRANSPARENT,
      kClass, L"NeoDesktopClock", WS_POPUP, sx, sy, g_w, g_h, nullptr,
      nullptr, g_hinst, nullptr);
  if (!g_clock) {
    Wh_Log(L"CreateWindow failed: %lu", GetLastError());
    return;
  }

  if (worker) {
    // Host found: become a child of it, behind the desktop icons.
    LONG_PTR style = GetWindowLongPtrW(g_clock, GWL_STYLE);
    SetWindowLongPtrW(g_clock, GWL_STYLE,
                      (style & ~(LONG_PTR)WS_POPUP) | WS_CHILD);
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

static void Keep() {
  ++g_keepTick;
  MONITORINFO mi{sizeof(mi)};
  HMONITOR m = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  const bool monChanged =
      GetMonitorInfoW(m, &mi) && !EqualRect(&mi.rcMonitor, &g_mon);
  if (!g_clock || !IsWindow(g_clock) || monChanged ||
      (g_parent && !IsWindow(g_parent))) {
    Rebuild();
    return;
  }
  // Cheap checks run every 3 s; the full sweep (DPI, host re-enumeration,
  // z-order) only every kKeepSlowEvery-th tick (~30 s).
  if (g_keepTick % kKeepSlowEvery != 0) return;
  if (QueryPrimaryDpi() != g_dpi) {
    Rebuild();
    return;
  }
  HWND after = HWND_TOP;
  const HWND worker = FindHost(&after, false);
  if (g_parent && worker != g_parent) {
    Rebuild();
    return;
  }
  // Stay behind the desktop icons even if something reordered the host.
  if (g_clock)
    SetWindowPos(g_clock, HWND_TOP, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_TIMER:
      if (wp == T_CLOCK) {
        Tick(false);
        ArmClock(hwnd);
      } else if (wp == T_KEEP) {
        Keep();
      } else if (wp == T_WEATHER) {
        StartFetch();
      }
      return 0;
    case WM_WEATHER: {
      // The payload lives in the shared result slot; the message is only a
      // notification, so one that arrives after teardown is a no-op.
      Weather w{};
      bool fresh = false;
      AcquireSRWLockShared(&g_resLock);
      if (g_resFresh) {
        w = g_res;
        g_resFresh = false;
        fresh = true;
      }
      ReleaseSRWLockShared(&g_resLock);
      if (!fresh || w.gen != g_gen) return 0;  // stale for current settings
      if (w.state == 1)
        g_weather = w;
      else if (w.state == 3 || g_weather.state != 1)
        g_weather.state = w.state;
      // Transient failure: retry in 1 minute; otherwise the normal interval.
      SetTimer(hwnd, T_WEATHER,
               w.state == 2 ? 60000 : (UINT)g_cfg.refreshMin * 60000,
               nullptr);
      Render();
      return 0;
    }
    case WM_SETTINGS:
      ++g_gen;  // results of requests started before this point are stale
      LoadCfg();
      g_weather.state = g_cfg.showWeather ? (g_cfg.city.empty() ? 4 : 0) : 0;
      Rebuild();
      if (g_cfg.showWeather && !g_cfg.city.empty()) {
        if (StartWorker()) StartFetch();
        SetTimer(hwnd, T_WEATHER, (UINT)g_cfg.refreshMin * 60000, nullptr);
      } else {
        KillTimer(hwnd, T_WEATHER);
      }
      ArmClock(hwnd);  // the seconds toggle changes the tick cadence
      return 0;
    case WM_SHUTDOWN:
      KillTimer(hwnd, T_CLOCK);
      KillTimer(hwnd, T_KEEP);
      KillTimer(hwnd, T_WEATHER);
      DestroyClock();
      DestroyWindow(hwnd);
      return 0;
    case WM_DESTROY:
      if (hwnd == g_ctl.load()) {
        g_ctl.store(nullptr);
        PostQuitMessage(0);
      } else if (hwnd == g_clock) {
        g_clock = nullptr;
      }
      return 0;
  }
  return DefWindowProcW(hwnd, msg, wp, lp);
}

static DWORD WINAPI UiThreadProc(void*) {
  SetThreadDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
  for (int i = 0; i <= 255 * 255; ++i)
    g_div255[i] = (uint8_t)(i / 255);  // compositing lookup table

  LoadCfg();
  WNDCLASSW wc{};
  wc.lpfnWndProc = WndProc;
  wc.hInstance = g_hinst;
  wc.lpszClassName = kClass;
  const bool reg = RegisterClassW(&wc) != 0;
  if (reg)
    g_ctl.store(CreateWindowExW(0, kClass, L"", 0, 0, 0, 0, 0, HWND_MESSAGE,
                                nullptr, g_hinst, nullptr));
  if (HWND ctl = g_ctl.load()) {
    g_weather.state = g_cfg.showWeather ? (g_cfg.city.empty() ? 4 : 0) : 0;
    Rebuild();
    ArmClock(ctl);
    SetTimer(ctl, T_KEEP, 3000, nullptr);
    if (g_cfg.showWeather && !g_cfg.city.empty() && StartWorker()) {
      StartFetch();
      SetTimer(ctl, T_WEATHER, (UINT)g_cfg.refreshMin * 60000, nullptr);
    }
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
  StopWorker();
  FreeIcon();
  FreeSurface();
  FreeFonts();
  if (reg) UnregisterClassW(kClass, g_hinst);
  return 0;
}

// ------------------------------------------------------------------- tool
BOOL WhTool_ModInit() {
  if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                          GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                          reinterpret_cast<LPCWSTR>(&g_hinst), &g_hinst)) {
    return FALSE;
  }
  g_ready = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_ready) return FALSE;
  g_thread = CreateThread(nullptr, 0, UiThreadProc, nullptr, 0, &g_threadId);
  if (!g_thread) {
    CloseHandle(g_ready);
    g_ready = nullptr;
    return FALSE;
  }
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

