// ==WindhawkMod==
// @id              neo-desktop-clock
// @name            Neo Desktop Clock
// @description     Desktop clock + weather widget, attached to the wallpaper layer
// @version         1.0
// @author          Jun-Jv
// @github          https://github.com/Jun-Jv/neo-desktop-clock
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lwinhttp -lshell32
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Neo Desktop Clock

Desktop clock and weather widget that sits on the desktop layer, behind
all app windows and icons.

## Features
- Large clock with Vietnamese weekday and date
- Weather from Open-Meteo (free, no API key)
- Configurable city, font, colour, size and margins

## Setup
Set your city name, latitude and longitude in the mod settings.

*Written with Claude's assistance.*
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- cityName: Ho Chi Minh City
  $name: City name
- latitude: "10.8231"
  $name: Latitude
- longitude: "106.6297"
  $name: Longitude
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
static constexpr UINT WM_WEATHER = WM_APP + 3;
static constexpr UINT_PTR T_CLOCK = 1, T_KEEP = 2, T_WEATHER = 3;

struct Cfg {
  std::wstring city, lat, lon, font;
  int marginX, marginY, width, timeSize, dateSize, weatherSize, detailSize;
  COLORREF color;
  bool use24h, showSeconds, showWeather;
  int refreshMin;
};
struct Weather {
  int state = 0;  // 0 loading, 1 ok, 2 failed
  int temp = 0, feels = 0, hum = 0, code = 0;
};

static Cfg g_cfg;
static Weather g_weather;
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

static int Scale(int v) { return MulDiv(v, g_dpi, 96); }

// ---------------------------------------------------------------- settings
static std::wstring Str(const wchar_t* n, const wchar_t* d) {
  auto v = WindhawkUtils::StringSetting::make(n);
  return *v.get() ? std::wstring(v.get()) : std::wstring(d);
}
static COLORREF ParseColor(const std::wstring& s) {
  const wchar_t* p = s.c_str();
  if (*p == L'#') ++p;
  unsigned long v = wcstoul(p, nullptr, 16);
  return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}
static void LoadCfg() {
  g_cfg.city = Str(L"cityName", L"Ho Chi Minh City");
  g_cfg.lat = Str(L"latitude", L"10.8231");
  g_cfg.lon = Str(L"longitude", L"106.6297");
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

// ---------------------------------------------------------------- weather
static bool HttpGet(const std::wstring& path, std::string& out) {
  HINTERNET s = WinHttpOpen(L"NeoClock/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                            WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
  if (!s) return false;
  HINTERNET c = WinHttpConnect(s, L"api.open-meteo.com", INTERNET_DEFAULT_HTTPS_PORT, 0);
  HINTERNET r = c ? WinHttpOpenRequest(c, L"GET", path.c_str(), nullptr,
                                       WINHTTP_NO_REFERER,
                                       WINHTTP_DEFAULT_ACCEPT_TYPES,
                                       WINHTTP_FLAG_SECURE)
                  : nullptr;
  bool ok = false;
  if (r && WinHttpSendRequest(r, WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                              WINHTTP_NO_REQUEST_DATA, 0, 0, 0) &&
      WinHttpReceiveResponse(r, nullptr)) {
    ok = true;
    char buf[2048];
    DWORD n = 0;
    while (WinHttpReadData(r, buf, sizeof(buf), &n) && n) out.append(buf, n);
  }
  if (r) WinHttpCloseHandle(r);
  if (c) WinHttpCloseHandle(c);
  WinHttpCloseHandle(s);
  return ok && !out.empty();
}
static bool JsonNum(const std::string& s, size_t from, const char* key, double& v) {
  std::string k = std::string("\"") + key + "\":";
  size_t p = s.find(k, from);
  if (p == std::string::npos) return false;
  v = atof(s.c_str() + p + k.size());
  return true;
}
struct FetchArgs { std::wstring lat, lon; };
static DWORD WINAPI FetchProc(void* p) {
  auto* a = static_cast<FetchArgs*>(p);
  auto* w = new Weather;
  w->state = 2;
  std::string body;
  std::wstring path = L"/v1/forecast?latitude=" + a->lat + L"&longitude=" + a->lon +
      L"&current=temperature_2m,relative_humidity_2m,apparent_temperature,weather_code";
  if (HttpGet(path, body)) {
    size_t c = body.find("\"current\":{");
    double t, f, h, code;
    if (c != std::string::npos && JsonNum(body, c, "temperature_2m", t) &&
        JsonNum(body, c, "apparent_temperature", f) &&
        JsonNum(body, c, "relative_humidity_2m", h) &&
        JsonNum(body, c, "weather_code", code)) {
      w->state = 1;
      w->temp = (int)lround(t);
      w->feels = (int)lround(f);
      w->hum = (int)lround(h);
      w->code = (int)code;
    }
  }
  delete a;
  HWND ctl = g_ctl.load();
  if (!ctl || !PostMessageW(ctl, WM_WEATHER, 0, (LPARAM)w)) delete w;
  return 0;
}
static void StartFetch() {
  if (!g_cfg.showWeather) return;
  auto* a = new FetchArgs{g_cfg.lat, g_cfg.lon};
  HANDLE h = CreateThread(nullptr, 0, FetchProc, a, 0, nullptr);
  if (h) CloseHandle(h); else delete a;
}
static const wchar_t* Condition(int c) {
  if (c == 0) return L"Tr\u1EDDi quang";
  if (c <= 3) return L"C\u00F3 m\u00E2y";
  if (c == 45 || c == 48) return L"S\u01B0\u01A1ng m\u00F9";
  if (c >= 51 && c <= 57) return L"M\u01B0a ph\u00F9n";
  if (c >= 61 && c <= 67) return L"M\u01B0a";
  if (c >= 71 && c <= 77) return L"Tuy\u1EBFt";
  if (c >= 80 && c <= 82) return L"M\u01B0a r\u00E0o";
  if (c >= 95) return L"D\u00F4ng";
  return L"";
}

// ---------------------------------------------------------------- layout
static void FreeFonts() {
  for (auto& f : g_fonts) { if (f) DeleteObject(f); f = nullptr; }
}
static HFONT MakeFont(int size, int weight) {
  return CreateFontW(-Scale(size), 0, 0, 0, weight, FALSE, FALSE, FALSE,
      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
      ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, g_cfg.font.c_str());
}
static void Layout() {
  FreeFonts();
  g_fonts[0] = MakeFont(g_cfg.timeSize, FW_SEMIBOLD);
  g_fonts[1] = MakeFont(g_cfg.dateSize, FW_NORMAL);
  g_fonts[2] = MakeFont(g_cfg.weatherSize, FW_NORMAL);
  g_fonts[3] = MakeFont(g_cfg.detailSize, FW_NORMAL);
  HDC dc = GetDC(nullptr);
  int total = 0;
  for (int i = 0; i < 4; ++i) {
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

// ---------------------------------------------------------------- render
static const wchar_t* const kDays[] = {
    L"Ch\u1EE7 nh\u1EADt", L"Th\u1EE9 hai", L"Th\u1EE9 ba", L"Th\u1EE9 t\u01B0",
    L"Th\u1EE9 n\u0103m", L"Th\u1EE9 s\u00E1u", L"Th\u1EE9 b\u1EA3y"};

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

static void Render() {
  if (!g_clock || g_w <= 0 || g_h <= 0) return;
  const int w = g_w, h = g_h;
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = w;
  bi.bmiHeader.biHeight = -h;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  HDC dc = CreateCompatibleDC(nullptr);
  if (!dc) return;
  uint32_t* px = nullptr;
  HBITMAP bmp = CreateDIBSection(dc, &bi, DIB_RGB_COLORS, (void**)&px, nullptr, 0);
  if (!bmp || !px) { if (bmp) DeleteObject(bmp); DeleteDC(dc); return; }
  HGDIOBJ oldBmp = SelectObject(dc, bmp);
  memset(px, 0, (size_t)w * h * 4);
  SetBkMode(dc, TRANSPARENT);
  SetTextColor(dc, RGB(255, 255, 255));

  SYSTEMTIME st{};
  GetLocalTime(&st);
  std::wstring l0 = TimeText(st);
  std::wstring l1 = std::wstring(kDays[st.wDayOfWeek % 7]) + L" Thg " +
      std::to_wstring(st.wMonth) + L" " + std::to_wstring(st.wDay);
  std::wstring l2, l3;
  if (g_weather.state == 1) {
    l2 = std::to_wstring(g_weather.temp) + L"\u00B0  " + Condition(g_weather.code);
    l3 = g_cfg.city + L"  \u00B7  \u0110\u1ED9 \u1EA9m " + std::to_wstring(g_weather.hum) +
         L"%  \u00B7  C\u1EA3m gi\u00E1c " + std::to_wstring(g_weather.feels) + L"\u00B0";
  } else if (g_weather.state == 2) {
    l2 = L"Kh\u00F4ng c\u00F3 d\u1EEF li\u1EC7u th\u1EDDi ti\u1EBFt";
    l3 = g_cfg.city;
  } else {
    l2 = L"\u0110ang t\u1EA3i th\u1EDDi ti\u1EBFt...";
    l3 = g_cfg.city;
  }
  const std::wstring* lines[4] = {&l0, &l1, &l2, &l3};
  int y = Scale(4);
  const int x = Scale(6);
  for (int i = 0; i < 4; ++i) {
    if (i >= 2 && !g_cfg.showWeather) break;
    if (i == 2) y += Scale(8);
    SelectObject(dc, g_fonts[i]);
    TextOutW(dc, x, y, lines[i]->c_str(), (int)lines[i]->size());
    y += g_th[i];
  }

  // White-on-black coverage mask (green channel) -> premultiplied ARGB with
  // text colour and a soft drop shadow. Iterate backwards so shadow lookups
  // always read still-unmodified mask pixels.
  const int off = std::max(1, Scale(2));
  const unsigned R = GetRValue(g_cfg.color), G = GetGValue(g_cfg.color),
                 B = GetBValue(g_cfg.color);
  for (long i = (long)w * h - 1; i >= 0; --i) {
    unsigned a = (px[i] >> 8) & 255;
    unsigned s = 0;
    int xi = (int)(i % w), yi = (int)(i / w);
    if (xi >= off && yi >= off)
      s = (((px[i - off - (long)off * w] >> 8) & 255) * 140) / 255;
    unsigned outA = a + s * (255 - a) / 255;
    px[i] = (outA << 24) | ((R * a / 255) << 16) | ((G * a / 255) << 8) | (B * a / 255);
  }

  POINT src{0, 0};
  SIZE sz{w, h};
  BLENDFUNCTION bf{AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
    BOOL ulw = UpdateLayeredWindow(g_clock, nullptr, nullptr, &sz, dc, &src, 0, &bf, ULW_ALPHA);
  RECT rc{};
  GetWindowRect(g_clock, &rc);
  Wh_Log(L"ULW=%d err=%lu rect=%ld,%ld,%ld,%ld vis=%d", (int)ulw, GetLastError(),
         rc.left, rc.top, rc.right, rc.bottom, (int)IsWindowVisible(g_clock));

  SelectObject(dc, oldBmp);
  DeleteObject(bmp);
  DeleteDC(dc);
}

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

// ---------------------------------------------------------------- window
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
  HWND w = nullptr;  // Windows cũ hơn
  EnumWindows(FindWorkerProc, reinterpret_cast<LPARAM>(&w));
  return w;
}

static void DestroyClock() {
  if (g_clock) { HWND c = g_clock; g_clock = nullptr; DestroyWindow(c); }
  g_parent = nullptr;
}

static void Rebuild() {
  DestroyClock();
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
      kClass, L"NeoDesktopClock", WS_POPUP, sx, sy, g_w, g_h,
      nullptr, nullptr, g_hinst, nullptr);
  if (!g_clock) { Wh_Log(L"CreateWindow failed: %lu", GetLastError()); return; }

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
  Wh_Log(L"worker=%p clock=%p parent=%p size=%dx%d visible=%d",
         worker, g_clock, g_parent, g_w, g_h, (int)IsWindowVisible(g_clock));
  Tick(true);
}

static void Keep() {
  MONITORINFO mi{sizeof(mi)};
  HMONITOR m = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  bool monChanged = GetMonitorInfoW(m, &mi) && !EqualRect(&mi.rcMonitor, &g_mon);
  HWND after;
  HWND worker = FindHost(&after, false);
  bool bad = !g_clock || !IsWindow(g_clock) || monChanged ||
             (g_parent && (!IsWindow(g_parent) || worker != g_parent));
  if (bad) Rebuild();
  else if (!g_parent && g_clock)
    SetWindowPos(g_clock, HWND_BOTTOM, 0, 0, 0, 0,
                 SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_TIMER:
      if (wp == T_CLOCK) Tick(false);
      else if (wp == T_KEEP) Keep();
      else if (wp == T_WEATHER) StartFetch();
      return 0;
    case WM_WEATHER: {
      Weather* w = reinterpret_cast<Weather*>(lp);
      if (w->state == 1) {
        g_weather = *w;
        SetTimer(hwnd, T_WEATHER, g_cfg.refreshMin * 60000, nullptr);
      } else {
        if (g_weather.state != 1) g_weather.state = 2;
        SetTimer(hwnd, T_WEATHER, 60000, nullptr);  // retry in 1 minute
      }
      delete w;
      Render();
      return 0;
    }
    case WM_SETTINGS:
      LoadCfg();
      g_weather.state = 0;
      Rebuild();
      StartFetch();
      SetTimer(hwnd, T_WEATHER, g_cfg.refreshMin * 60000, nullptr);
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
  HDC sdc = GetDC(nullptr);
  g_dpi = std::max(96, GetDeviceCaps(sdc, LOGPIXELSX));
  ReleaseDC(nullptr, sdc);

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
    Rebuild();
    StartFetch();
    SetTimer(ctl, T_CLOCK, 1000, nullptr);
    SetTimer(ctl, T_KEEP, 3000, nullptr);
    SetTimer(ctl, T_WEATHER, g_cfg.refreshMin * 60000, nullptr);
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