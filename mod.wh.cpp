// ==WindhawkMod==
// @id              neo-desktop-clock
// @name            Neo Desktop Clock
// @description     Minimalist desktop clock and weather widget, drawn on the desktop above the icons
// @version         2.0
// @author          Jun-Jv
// @github          https://github.com/Jun-Jv/neo-desktop-clock
// @include         windhawk.exe
// @compilerOptions -lgdi32 -luser32 -lwinhttp -lshell32
// ==/WindhawkMod==
// ==WindhawkModReadme==
/*
# Neo Desktop Clock

A compact, customizable desktop clock with date and live weather, drawn on
the desktop layer above your desktop icons using lightweight native Win32 GDI.

## Highlights in 2.0

- **Multi-monitor & Per-Monitor DPI:** Display the widget on your primary
  monitor or any connected secondary display (Monitor 1–4) with crisp native
  DPI scaling per screen.
- **Cross-monitor Custom drag & snap:** In **Custom** position mode, hold
  **Ctrl+Alt** and drag the widget freely across monitors — it adapts live to
  each monitor's DPI, snaps to center lines and screen edges, and remembers
  which display it belongs to.
- **Automatic disconnect fallback:** If a secondary monitor is disconnected,
  the widget safely moves to the primary monitor and automatically returns
  when the display is reconnected.
- **26 One-click Style Presets & Built-in 7-Segment LED:** Includes Neo
  Minimal, Stacked LED, Retro Glow, Mond Hero, Dark Glass Card, Frosted Light,
  Neon Cyber, Amber LED, Cockpit, LCD Game Boy, Matrix Terminal, Sakura Card,
  Pill, and more.

## Data source

Weather data by [Open-Meteo.com](https://open-meteo.com/), licensed under
[CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). The free API is
for non-commercial use only. See the
[Open-Meteo terms](https://open-meteo.com/en/terms).

## Notes

- With the **Custom** position, hold **Ctrl+Alt** and drag the widget with the
  left mouse button (the position and target display are saved when you let
  go). Close to the center lines or edges of the active screen it snaps into
  place.
- Without Ctrl+Alt, all mouse clicks pass straight through to the desktop.
*/
// ==/WindhawkModReadme==

// ==WindhawkModSettings==
/*
- Preset:
  - style: custom
    $name: Style preset
    $description: Pick a ready-made clock style to apply its layout, fonts, sizes, effects, and backdrop immediately (keeps your Location, Position, 24h format, Show seconds, Unit, and Language). Choose Custom to tweak individual settings below.
    $options:
    - custom: Custom (use settings below)
    - neo: Neo Minimal (clean default)
    - stacked_led: Stacked 7-Segment LED (2-tier digital)
    - retro_glow: Retro Glow (monospace + divider + glow)
    - mond_hero: Mond Hero (spaced weekday + compact clock)
    - glass_card: Dark Glass Card (rounded dark backdrop)
    - compact_bar: Compact Horizontal (Clock | Date & Weather)
    - clock_only: Minimal Clock Only (no weather)
    - neon_cyber: Neon Cyber (cyan glow + divider)
    - amber_led: Amber LED (amber 7-segment display)
    - thin_giant: Thin Giant (huge thin-weight clock)
    - elegant_serif: Elegant Serif (classic Georgia)
    - weather_focus: Weather Focus (large weather in a card)
    - frosted_light: Frosted Light (white card, dark text)
    - impact_poster: Impact Poster (oversized weekday)
    - typewriter: Typewriter (vintage typewriter look)
    - whisper: Whisper (thin, faded, right-aligned)
    - night_dim: Night Dim (easy on the eyes at night)
    - pill: Pill (compact clock-only capsule)
    - sunset: Sunset (peach orange + glow)
    - ice_blue: Ice Blue (icy blue, stacked)
    - sakura_card: Sakura Card (pink-purple card)
    - alarm_red: Alarm Clock Red (stacked red LED)
    - lcd_gameboy: LCD Game Boy (green LCD screen)
    - matrix_terminal: Matrix Terminal (neon green terminal)
    - arcade_80s: Arcade 80s (yellow on purple)
    - cockpit: Cockpit (horizontal LED bar)
  $name: Quick Preset
- Location:
  - cityName: Ho Chi Minh City, VN
    $name: City name
    $description: Resolved through Open-Meteo. Use the 2-letter ISO country code for accurate results (e.g., "Paris, FR" or "Ho Chi Minh City, VN"). The ", CC" suffix is hidden on display.
  $name: Location
- Layout:
  - style: standard
    $name: Layout style
    $options:
    - standard: Standard (Clock -> Date -> Weather)
    - stacked: Stacked Clock (HH over MM)
    - hero: Hero Weekday (Weekday -> Date -> Clock)
    - horizontal: Compact Horizontal (Clock | Date & Weather)
  - align: center
    $name: Text alignment
    $description: Auto aligns left/right when anchored to screen edges, and center otherwise.
    $options:
    - center: Center
    - auto: Auto (match screen edge)
    - left: Left
    - right: Right
  - showDivider: false
    $name: Show divider line
    $description: Draws a subtle separator line between the primary clock/weekday block and secondary details.
  $name: Layout (Custom mode)
- Appearance:
  - fontPreset: Segoe UI
    $name: Main / Clock font
    $description: Pick a built-in Windows font, the built-in 7-Segment LED style, or Custom to type an installed font name below.
    $options:
    - Segoe UI: Segoe UI (Windows Default)
    - Segoe UI Light: Segoe UI Light (Thin Modern)
    - Segoe UI Variable Display: Segoe UI Variable (Win11 Modern)
    - Bahnschrift: Bahnschrift (Geometric Clean)
    - Consolas: Consolas (Monospace)
    - Cascadia Mono: Cascadia Mono (Modern Mono)
    - Impact: Impact (Bold Display)
    - Georgia: Georgia (Classic Serif)
    - Trebuchet MS: Trebuchet MS (Humanist)
    - Arial: Arial (Neutral Sans)
    - Calibri: Calibri (Soft Sans)
    - Courier New: Courier New (Retro Typewriter)
    - seg7: 7-Segment LED (Built-in, no font needed)
    - custom: Custom font (enter name below)
  - customFont: ""
    $name: Custom Clock font name
    $description: Used only when Main / Clock font is set to Custom. Must match an installed Windows font name.
  - fontWeight: 600
    $name: Clock font weight
    $description: 400 is normal, 500 is medium, 600 is semibold, 700 is bold.
  - dateFontPreset: same
    $name: Date / Weekday font
    $options:
    - same: Same as Clock font
    - Segoe UI: Segoe UI
    - Segoe UI Light: Segoe UI Light
    - Segoe UI Variable Display: Segoe UI Variable
    - Bahnschrift: Bahnschrift
    - Consolas: Consolas
    - Cascadia Mono: Cascadia Mono
    - Impact: Impact
    - Georgia: Georgia
    - Trebuchet MS: Trebuchet MS
    - Arial: Arial
    - Calibri: Calibri
    - Courier New: Courier New
    - custom: Custom font (enter name below)
  - customDateFont: ""
    $name: Custom Date / Weekday font name
    $description: Used only when Date / Weekday font is set to Custom.
  - dateFontWeight: 600
    $name: Date / Weekday font weight
  - textColor: "#FFFFFF"
    $name: Text color
    $description: Hex color of the text, e.g. #FFFFFF.
  - timeSize: 52
    $name: Clock size (px)
  - dateSize: 32
    $name: Date / Weekday size (px)
  - weatherSize: 26
    $name: Weather temperature size (px)
    $description: Also sets the size of the weather icon.
  - detailSize: 13
    $name: Weather details size (px)
  $name: Appearance (Custom mode)
- Effects:
  - shadowStyle: shadow
    $name: Shadow / Glow style
    $options:
    - shadow: Drop shadow (default)
    - glow: Soft glow (neon halo)
    - none: None (flat)
  - shadowStrength: 100
    $name: Shadow / Glow strength (%)
    $description: Intensity from 0 to 100.
  - opacity: 100
    $name: Overall opacity (%)
    $description: Widget opacity from 20 to 100.
  $name: Effects (Custom mode)
- Backdrop:
  - enabled: false
    $name: Show card backdrop
    $description: Draws a smooth rounded semi-transparent card behind the widget.
  - color: "#000000"
    $name: Card color
  - opacity: 40
    $name: Card opacity (%)
  - cornerRadius: 16
    $name: Corner radius (px)
  - borderOpacity: 15
    $name: Subtle border opacity (%)
  - padding: 16
    $name: Inner padding (px)
  $name: Backdrop (Custom mode)
- Position:
  - monitor: primary
    $name: Display monitor
    $description: Choose which display to place the widget on. Falls back to Primary if disconnected. In Custom mode, you can also drag the widget directly across monitors.
    $options:
    - primary: Primary monitor
    - 1: Monitor 1
    - 2: Monitor 2
    - 3: Monitor 3
    - 4: Monitor 4
  - anchor: topleft
    $name: Screen position
    $description: Choose Custom, then hold Ctrl+Alt and drag the widget with the left mouse button across any monitor. Snaps to center lines and screen edges.
    $options:
    - topleft: Top left
    - topright: Top right
    - bottomleft: Bottom left
    - bottomright: Bottom right
    - center: Center
    - custom: Custom (drag to place)
  - marginX: 25
    $name: Horizontal distance (px)
    $description: Distance from the left or right edge of the usable screen area (taskbar excluded). Ignored for Center and Custom.
  - marginY: 24
    $name: Vertical distance (px)
    $description: Distance from the top or bottom edge of the usable screen area (taskbar excluded). Ignored for Center and Custom.
  $name: Position
- Clock:
  - use24h: true
    $name: 24-hour format
  - showSeconds: false
    $name: Show seconds
  $name: Clock
- Date:
  - showDate: true
    $name: Show date
  - uppercase: false
    $name: Uppercase date / weekday
    $description: Great for Hero Weekday style (e.g. SUNDAY).
  - letterSpacing: 0
    $name: Date / Weekday letter spacing (px)
    $description: Extra spacing between characters (0 to 30).
  $name: Date (Custom mode)
- Weather:
  - showWeather: true
    $name: Show weather
  - unit: c
    $name: Temperature unit
    $options:
    - c: Celsius (°C)
    - f: Fahrenheit (°F)
  - language: auto
    $name: Weather labels language
    $description: Language for weather details. Auto matches your Windows regional format.
    $options:
    - auto: Auto (match system)
    - en: English
    - vi: Tiếng Việt
  - showCity: true
    $name: Show city name
  - showHumidity: true
    $name: Show humidity
  - showFeelsLike: true
    $name: Show feels-like temperature
  - showUpdatedTime: false
    $name: Show last updated time
  - refreshMinutes: 30
    $name: Refresh interval (minutes)
  - colorTemp: true
    $name: Color temperature by value
    $description: Blue when cold, soft green when moderate, orange when warm, soft red when hot. Thresholds below are in °C.
  - coldBelow: 18
    $name: Cold below (deg C)
  - warmFrom: 28
    $name: Warm from (deg C)
  - hotFrom: 34
    $name: Hot from (deg C)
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
static constexpr UINT WM_WEATHER = WM_APP + 3;
static constexpr UINT WM_DRAGMOVE = WM_APP + 4;
static constexpr UINT WM_DRAGEND = WM_APP + 5;
static constexpr UINT WM_DRAGSTART = WM_APP + 6;
static constexpr UINT_PTR T_CLOCK = 1, T_KEEP = 2, T_WEATHER = 3,
                          T_WAKE_WEATHER = 4;
static constexpr unsigned kKeepSlowEvery = 10;
static constexpr DWORD kWorkerJoinMs = 5000;
static constexpr int kCacheMaxAgeSec = 12 * 3600;

enum {
  kIconNone = -1,
  kIconSun = 0,
  kIconPartly,
  kIconCloudy,
  kIconFog,
  kIconRain,
  kIconSnow,
  kIconStorm,
  kIconMoon,
  kIconPartlyNight,
};

enum {
  kLayoutStandard = 0,
  kLayoutStacked = 1,
  kLayoutHero = 2,
  kLayoutHorizontal = 3,
};

enum {
  kAlignAuto = 0,
  kAlignLeft = 1,
  kAlignCenter = 2,
  kAlignRight = 3,
};

enum {
  kShadowNone = 0,
  kShadowDrop = 1,
  kShadowGlow = 2,
};

static constexpr int kIconSS = 4;
static constexpr int kSegSS = 4;
static constexpr unsigned kDetailDimPct = 72;
static constexpr int kSnapCenterPx = 12;
static constexpr int kSnapEdgePx = 8;
static constexpr uint32_t kSnapColor = 0xFF4CA3FFu;

struct Strings {
  const wchar_t* humidityFmt;
  const wchar_t* humidityMax;
  const wchar_t* feelsFmt;
  const wchar_t* feelsMax;
  const wchar_t* updatedFmt;
  const wchar_t* updatedMax;
  const wchar_t* loading;
  const wchar_t* unavailable;
  const wchar_t* notFound;
  const wchar_t* noCity;
  const wchar_t* setInSettings;
};

static const Strings kStringsEn = {
    L"Humidity: %u%%",
    L"Humidity: 100%",
    L"Feels like: %d\u00B0",
    L"Feels like: 118\u00B0",
    L"Updated %02u:%02u",
    L"Updated 23:59",
    L"Loading weather...",
    L"Weather unavailable",
    L"City not found",
    L"No city set",
    L"Set it in mod settings",
};

static const Strings kStringsVi = {
    L"Độ ẩm: %u%%",
    L"Độ ẩm: 100%",
    L"Cảm giác: %d\u00B0",
    L"Cảm giác: 118\u00B0",
    L"Cập nhật %02u:%02u",
    L"Cập nhật 23:59",
    L"Đang tải thời tiết...",
    L"Không có dữ liệu",
    L"Không tìm thấy",
    L"Chưa đặt thành phố",
    L"Cài đặt trong tùy chọn mod",
};

struct Cfg {
  std::wstring preset;
  std::wstring city, font, dateFont;
  bool useSeg7;
  int layoutStyle;
  int align;
  bool showDivider;
  int fontWeight, dateFontWeight;
  int monitor;  // 0 = primary, 1..4 = Monitor 1..4
  int marginX, marginY, timeSize, dateSize, weatherSize, detailSize, anchor;
  COLORREF color;
  int shadowStyle;
  int shadowStrength;
  int opacity;
  bool cardEnabled;
  COLORREF cardColor;
  int cardOpacity;
  int cardRadius;
  int cardBorderOpacity;
  int cardPadding;
  bool use24h, showSeconds;
  bool showDate, uppercaseDate;
  int letterSpacing;
  bool showWeather, useFahrenheit, colorTemp;
  bool showCity, showHumidity, showFeelsLike, showUpdatedTime;
  int lang;
  int refreshMin;
  int coldBelow, warmFrom, hotFrom;
};

struct PresetDef {
  const wchar_t* id;
  int layoutStyle, align;
  bool showDivider, useSeg7;
  const wchar_t* font;
  int fontWeight;
  const wchar_t* dateFont;
  int dateFontWeight;
  COLORREF color;
  int timeSize, dateSize, weatherSize, detailSize;
  int shadowStyle, shadowStrength, opacity;
  bool cardEnabled;
  COLORREF cardColor;
  int cardOpacity, cardRadius, cardBorderOpacity, cardPadding;
  bool showDate, uppercaseDate;
  int letterSpacing;
  bool showWeather, showCity, showHumidity, showFeelsLike, showUpdatedTime;
  bool colorTemp;
};

struct Weather {
  int state = 0;  // 0 loading, 1 ok, 2 failed, 3 city not found, 4 no city set
  int temp = 0, feels = 0, hum = 0, code = 0;
  int isDay = 1;
  int updHour = -1, updMin = -1;
  int updEpoch = 0;
  unsigned gen = 0;
};

struct Geom {
  int effAlign;
  int clockAreaX, clockAreaW;
  int dateAreaX, dateAreaW;
  int weatherAreaX, weatherAreaW;

  int yClock0, yClock1, yClock2;
  int yDate;
  int ySubDate;

  bool hasDivider;
  RECT divRect;

  bool hasWeather;
  int yBlock, blockH;
  int iconSize, iconX, iconY;
  int tempX, tempY, tempW;
  int detailX, detailY0, detailGap, rightW;
  int maxDetailLines;
  RECT detailRect, tempRect;
};

struct MonEntry {
  HMONITOR handle = nullptr;
  RECT rcMonitor{};
  RECT rcWork{};
  bool isPrimary = false;
  int index = 0;      // 0-based enumeration index
  int devHash = 0;    // non-zero FNV-1a hash of szDevice
  int dpi = 96;
};

// ----------------------------------------------------------------- globals
static Cfg g_cfg;
static std::wstring g_cityDisp;
static COLORREF g_detailColor = RGB(184, 184, 184);
static Weather g_weather;
static unsigned g_gen = 0;
static Geom g_geom{};
static HINSTANCE g_hinst = nullptr;
static std::atomic<HWND> g_ctl{nullptr};
static HWND g_clock = nullptr, g_parent = nullptr;
static HWND g_failedHost = nullptr;
static bool g_dragging = false;
static bool g_dragEnding = false;
static bool g_dragMoved = false;
static bool g_snapX = false, g_snapY = false;
static int g_dragDX = 0, g_dragDY = 0;
static POINT g_dragPt{};
static POINT g_dragEndPt{};
static bool g_movePending = false;
static HHOOK g_mouseHook = nullptr;
static HANDLE g_thread = nullptr, g_ready = nullptr;
static DWORD g_threadId = 0;
static bool g_startOk = false;
static int g_dpi = 96, g_w = 0, g_h = 0;
static int g_th[5] = {0, 0, 0, 0, 0};
static HFONT g_fonts[5] = {nullptr, nullptr, nullptr, nullptr, nullptr};
static HMONITOR g_activeMon = nullptr;
static int g_activeMonHash = 0;
static int g_activeMonIdx = 0;
static RECT g_mon{};
static RECT g_work{};
static uint64_t g_topoHash = 0;
static long long g_lastStamp = -1;
static unsigned g_keepTick = 0;
static int g_lastKeepEpoch = 0;

// Render surface & compositing buffers
static HDC g_surfDc = nullptr;
static HBITMAP g_surfBmp = nullptr;
static HGDIOBJ g_surfOld = nullptr;
static uint32_t* g_px = nullptr;
static int g_surfW = 0, g_surfH = 0;
static std::vector<uint8_t> g_covBuf;
static std::vector<uint8_t> g_glowTmp;
static std::vector<uint8_t> g_glowBuf;

// Reusable 4x supersampling buffer for built-in 7-segment LED glyphs
static HDC g_segSsDc = nullptr;
static HBITMAP g_segSsBmp = nullptr;
static HGDIOBJ g_segSsOld = nullptr;
static uint32_t* g_segSsPx = nullptr;
static int g_segSsW = 0, g_segSsH = 0;

// Weather icon cache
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
static bool g_iconLightBg = false;

// Weather worker
static HANDLE g_worker = nullptr, g_wake = nullptr, g_stopEvt = nullptr;
struct Job {
  bool pending = false;
  unsigned gen = 0;
  std::wstring city;
};
static SRWLOCK g_jobLock = SRWLOCK_INIT;
static Job g_job;
static SRWLOCK g_resLock = SRWLOCK_INIT;
static Weather g_res;
static bool g_resFresh = false;

static SRWLOCK g_geoLock = SRWLOCK_INIT;
static std::wstring g_geoCity, g_geoLat, g_geoLon;
struct GeoGuard {
  GeoGuard() { AcquireSRWLockExclusive(&g_geoLock); }
  ~GeoGuard() { ReleaseSRWLockExclusive(&g_geoLock); }
};

static uint8_t g_div255[255 * 255 + 1];

static int Scale(int v) { return MulDiv(v, g_dpi, 96); }
static bool DragActive() { return g_cfg.anchor == 5; }

static int ColorLum(COLORREF c) {
  return (GetRValue(c) * 299 + GetGValue(c) * 587 + GetBValue(c) * 114) / 1000;
}

static bool IsLightSurface() {
  if (g_cfg.cardEnabled && g_cfg.cardOpacity >= 30)
    return ColorLum(g_cfg.cardColor) >= 150;
  return ColorLum(g_cfg.color) < 90 &&
         std::max({GetRValue(g_cfg.color), GetGValue(g_cfg.color),
                   GetBValue(g_cfg.color)}) < 120;
}

static int NowEpoch2000() {
  FILETIME ft{};
  GetSystemTimeAsFileTime(&ft);
  uint64_t ticks = ((uint64_t)ft.dwHighDateTime << 32) | ft.dwLowDateTime;
  constexpr uint64_t kEpoch2000 = 125911584000000000ULL;
  if (ticks <= kEpoch2000) return 0;
  return (int)((ticks - kEpoch2000) / 10000000ULL);
}

static int HashWideStr(const wchar_t* s) {
  uint32_t h = 2166136261u;
  if (s) {
    for (; *s; ++s) {
      h ^= (uint32_t)*s;
      h *= 16777619u;
    }
  }
  return h == 0 ? 1 : (int)h;
}

static int CityHash(const std::wstring& s) { return HashWideStr(s.c_str()); }

static void SaveWeatherCache(const std::wstring& city, const Weather& w) {
  if (w.state != 1 || city.empty()) return;
  Wh_SetIntValue(L"cacheHash", CityHash(city));
  Wh_SetIntValue(L"cacheTemp", w.temp);
  Wh_SetIntValue(L"cacheFeels", w.feels);
  Wh_SetIntValue(L"cacheHum", w.hum);
  Wh_SetIntValue(L"cacheCode", w.code);
  Wh_SetIntValue(L"cacheIsDay", w.isDay);
  Wh_SetIntValue(L"cacheEpoch", w.updEpoch);
  Wh_SetIntValue(L"cacheUpdHour", w.updHour);
  Wh_SetIntValue(L"cacheUpdMin", w.updMin);
}

static bool LoadWeatherCache(const std::wstring& city, Weather& out) {
  if (city.empty()) return false;
  if (Wh_GetIntValue(L"cacheHash", 0) != CityHash(city)) return false;
  const int savedEpoch = Wh_GetIntValue(L"cacheEpoch", 0);
  const int now = NowEpoch2000();
  if (savedEpoch <= 0 || now - savedEpoch > kCacheMaxAgeSec ||
      savedEpoch > now + 300)
    return false;
  const int temp = Wh_GetIntValue(L"cacheTemp", -999);
  const int feels = Wh_GetIntValue(L"cacheFeels", -999);
  const int hum = Wh_GetIntValue(L"cacheHum", -1);
  const int code = Wh_GetIntValue(L"cacheCode", -1);
  if (temp < -100 || temp > 70 || feels < -130 || feels > 90 || hum < 0 ||
      hum > 100 || code < 0 || code > 99)
    return false;
  out.state = 1;
  out.temp = temp;
  out.feels = feels;
  out.hum = hum;
  out.code = code;
  out.isDay = Wh_GetIntValue(L"cacheIsDay", 1) ? 1 : 0;
  out.updEpoch = savedEpoch;
  out.updHour = Wh_GetIntValue(L"cacheUpdHour", -1);
  out.updMin = Wh_GetIntValue(L"cacheUpdMin", -1);
  out.gen = g_gen;
  return true;
}

static bool IsVietnameseLocale() {
  wchar_t loc[LOCALE_NAME_MAX_LENGTH]{};
  if (GetUserDefaultLocaleName(loc, LOCALE_NAME_MAX_LENGTH) >= 2) {
    return (loc[0] == L'v' || loc[0] == L'V') &&
           (loc[1] == L'i' || loc[1] == L'I') &&
           (loc[2] == L'\0' || loc[2] == L'-' || loc[2] == L'_');
  }
  return false;
}

static const Strings& ActiveStrings() {
  if (g_cfg.lang == 2) return kStringsVi;
  if (g_cfg.lang == 1) return kStringsEn;
  return IsVietnameseLocale() ? kStringsVi : kStringsEn;
}

static int DispTemp(int tempC) {
  return g_cfg.useFahrenheit ? (int)lround(tempC * 9.0 / 5.0 + 32.0) : tempC;
}

// ---------------------------------------------------------------- settings
static std::wstring Str(const wchar_t* n, const wchar_t* d) {
  auto v = WindhawkUtils::StringSetting::make(n);
  return *v.get() ? std::wstring(v.get()) : std::wstring(d);
}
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
static COLORREF ParseColor(const std::wstring& s, COLORREF fallback) {
  std::wstring t = Trim(s);
  if (!t.empty() && t[0] == L'#') t.erase(0, 1);
  if (t.size() == 3) {
    std::wstring e;
    for (wchar_t c : t) { e += c; e += c; }
    t = e;
  }
  if (t.size() != 6) return fallback;
  wchar_t* end = nullptr;
  unsigned long v = wcstoul(t.c_str(), &end, 16);
  if (*end) return fallback;
  return RGB((v >> 16) & 255, (v >> 8) & 255, v & 255);
}

static const PresetDef kPresets[] = {
    // id, layout, align, div, seg7, font, fw, dfont, dfw, color,
    // tSz, dSz, wSz, detSz, shStyle, shStr, opac,
    // cardEn, cardCol, cardOp, cardRad, cardBrd, cardPad,
    // showDt, upperDt, spc, showW, city, hum, feels, upd, colTemp
    {L"neo", kLayoutStandard, kAlignCenter, false, false,
     L"Segoe UI", 600, L"Segoe UI", 600, RGB(255, 255, 255),
     52, 32, 26, 13, kShadowDrop, 100, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 0, true, true, true, true, false, true},

    {L"stacked_led", kLayoutStacked, kAlignCenter, false, true,
     L"Bahnschrift", 600, L"Bahnschrift", 400, RGB(255, 255, 255),
     96, 20, 22, 12, kShadowNone, 0, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     false, true, 2, false, false, false, false, false, false},

    {L"retro_glow", kLayoutStandard, kAlignCenter, true, false,
     L"Consolas", 700, L"Consolas", 400, RGB(230, 240, 255),
     64, 22, 24, 13, kShadowGlow, 95, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 1, true, true, true, false, false, true},

    {L"mond_hero", kLayoutHero, kAlignCenter, false, false,
     L"Segoe UI", 500, L"Bahnschrift", 700, RGB(255, 255, 255),
     24, 54, 22, 12, kShadowDrop, 80, 96,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, true, 10, false, false, false, false, false, false},

    {L"glass_card", kLayoutStandard, kAlignLeft, true, false,
     L"Segoe UI", 600, L"Segoe UI", 400, RGB(255, 255, 255),
     50, 20, 24, 13, kShadowNone, 0, 100,
     true, RGB(12, 14, 18), 55, 18, 20, 20,
     true, false, 0, true, true, true, true, false, true},

    {L"compact_bar", kLayoutHorizontal, kAlignLeft, true, false,
     L"Bahnschrift", 600, L"Segoe UI", 400, RGB(255, 255, 255),
     58, 20, 22, 12, kShadowDrop, 85, 100,
     true, RGB(0, 0, 0), 38, 14, 15, 16,
     true, false, 0, true, true, true, false, false, true},

    {L"clock_only", kLayoutStandard, kAlignCenter, false, false,
     L"Bahnschrift", 600, L"Segoe UI", 400, RGB(255, 255, 255),
     68, 22, 22, 12, kShadowDrop, 90, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 2, false, false, false, false, false, false},

    {L"neon_cyber", kLayoutStandard, kAlignCenter, true, false,
     L"Bahnschrift", 600, L"Bahnschrift", 400, RGB(0, 255, 230),
     60, 22, 24, 12, kShadowGlow, 100, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, true, 4, true, true, true, false, false, false},

    {L"amber_led", kLayoutStandard, kAlignCenter, false, true,
     L"Bahnschrift", 600, L"Bahnschrift", 400, RGB(255, 176, 0),
     80, 20, 22, 12, kShadowGlow, 80, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, true, 3, false, false, false, false, false, false},

    {L"thin_giant", kLayoutStandard, kAlignCenter, false, false,
     L"Segoe UI Light", 300, L"Segoe UI Light", 300, RGB(255, 255, 255),
     110, 24, 22, 12, kShadowDrop, 60, 95,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, true, 6, false, false, false, false, false, false},

    {L"elegant_serif", kLayoutStandard, kAlignCenter, true, false,
     L"Georgia", 400, L"Georgia", 400, RGB(245, 235, 220),
     60, 22, 22, 13, kShadowDrop, 80, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 1, true, true, false, false, false, false},

    {L"weather_focus", kLayoutStandard, kAlignLeft, true, false,
     L"Segoe UI", 600, L"Segoe UI", 400, RGB(255, 255, 255),
     44, 18, 40, 15, kShadowNone, 0, 100,
     true, RGB(10, 20, 40), 55, 20, 18, 20,
     true, false, 0, true, true, true, true, true, true},

    {L"frosted_light", kLayoutStandard, kAlignLeft, true, false,
     L"Segoe UI", 600, L"Segoe UI", 400, RGB(20, 24, 30),
     50, 20, 24, 13, kShadowNone, 0, 100,
     true, RGB(255, 255, 255), 72, 20, 18, 20,
     true, false, 0, true, true, true, false, false, false},

    {L"impact_poster", kLayoutHero, kAlignCenter, true, false,
     L"Segoe UI", 600, L"Impact", 400, RGB(255, 255, 255),
     28, 80, 22, 12, kShadowDrop, 90, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, true, 6, false, false, false, false, false, false},

    {L"typewriter", kLayoutStandard, kAlignCenter, true, false,
     L"Courier New", 700, L"Courier New", 400, RGB(237, 230, 214),
     56, 20, 22, 13, kShadowDrop, 60, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 1, true, true, true, false, false, false},

    {L"whisper", kLayoutStandard, kAlignRight, false, false,
     L"Segoe UI Light", 300, L"Segoe UI Light", 300, RGB(255, 255, 255),
     72, 22, 22, 12, kShadowDrop, 40, 80,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 2, false, false, false, false, false, false},

    {L"night_dim", kLayoutStandard, kAlignCenter, false, false,
     L"Segoe UI", 400, L"Segoe UI", 400, RGB(255, 217, 160),
     60, 20, 22, 12, kShadowNone, 0, 40,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 1, false, false, false, false, false, false},

    {L"pill", kLayoutStandard, kAlignCenter, false, false,
     L"Segoe UI", 600, L"Segoe UI", 400, RGB(255, 255, 255),
     34, 18, 20, 12, kShadowNone, 0, 100,
     true, RGB(0, 0, 0), 55, 48, 20, 14,
     false, false, 0, false, false, false, false, false, false},

    {L"sunset", kLayoutStandard, kAlignCenter, false, false,
     L"Bahnschrift", 600, L"Bahnschrift", 400, RGB(255, 178, 122),
     58, 22, 24, 13, kShadowGlow, 55, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, false, 2, true, true, true, false, false, false},

    {L"ice_blue", kLayoutStacked, kAlignCenter, false, false,
     L"Segoe UI Light", 300, L"Segoe UI", 400, RGB(191, 230, 255),
     90, 20, 22, 12, kShadowGlow, 60, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     true, true, 4, false, false, false, false, false, false},

    {L"sakura_card", kLayoutStandard, kAlignCenter, true, false,
     L"Georgia", 400, L"Georgia", 400, RGB(255, 227, 236),
     52, 20, 24, 13, kShadowNone, 0, 100,
     true, RGB(43, 16, 32), 50, 24, 20, 22,
     true, false, 1, true, true, true, true, false, false},

    {L"alarm_red", kLayoutStacked, kAlignCenter, false, true,
     L"Bahnschrift", 600, L"Bahnschrift", 400, RGB(255, 42, 42),
     70, 18, 22, 12, kShadowGlow, 85, 100,
     false, RGB(0, 0, 0), 0, 16, 0, 16,
     false, false, 0, false, false, false, false, false, false},

    {L"lcd_gameboy", kLayoutStandard, kAlignCenter, false, true,
     L"Courier New", 700, L"Courier New", 700, RGB(31, 45, 26),
     64, 18, 20, 12, kShadowNone, 0, 100,
     true, RGB(168, 184, 144), 92, 6, 35, 18,
     true, true, 2, false, false, false, false, false, false},

    {L"matrix_terminal", kLayoutStandard, kAlignLeft, false, false,
     L"Consolas", 700, L"Consolas", 400, RGB(57, 255, 20),
     54, 18, 22, 12, kShadowGlow, 90, 100,
     true, RGB(0, 0, 0), 75, 4, 40, 18,
     true, true, 2, true, true, true, false, false, false},

    {L"arcade_80s", kLayoutStandard, kAlignCenter, false, false,
     L"Courier New", 700, L"Courier New", 700, RGB(255, 230, 0),
     56, 20, 22, 12, kShadowDrop, 100, 100,
     true, RGB(26, 0, 51), 75, 0, 70, 18,
     true, true, 3, true, true, false, false, false, false},

    {L"cockpit", kLayoutHorizontal, kAlignLeft, true, true,
     L"Bahnschrift", 600, L"Bahnschrift", 400, RGB(232, 244, 255),
     56, 20, 22, 12, kShadowGlow, 40, 100,
     true, RGB(5, 8, 15), 70, 12, 25, 16,
     true, false, 0, true, true, true, true, false, true},
};

static void ApplyPreset(const std::wstring& p) {
  for (const auto& d : kPresets) {
    if (p != d.id) continue;
    g_cfg.layoutStyle = d.layoutStyle;
    g_cfg.align = d.align;
    g_cfg.showDivider = d.showDivider;
    g_cfg.useSeg7 = d.useSeg7;
    g_cfg.font = d.font;
    g_cfg.fontWeight = d.fontWeight;
    g_cfg.dateFont = d.dateFont;
    g_cfg.dateFontWeight = d.dateFontWeight;
    g_cfg.color = d.color;
    g_cfg.timeSize = d.timeSize;
    g_cfg.dateSize = d.dateSize;
    g_cfg.weatherSize = d.weatherSize;
    g_cfg.detailSize = d.detailSize;
    g_cfg.shadowStyle = d.shadowStyle;
    g_cfg.shadowStrength = d.shadowStrength;
    g_cfg.opacity = d.opacity;
    g_cfg.cardEnabled = d.cardEnabled;
    g_cfg.cardColor = d.cardColor;
    g_cfg.cardOpacity = d.cardOpacity;
    g_cfg.cardRadius = d.cardRadius;
    g_cfg.cardBorderOpacity = d.cardBorderOpacity;
    g_cfg.cardPadding = d.cardPadding;
    g_cfg.showDate = d.showDate;
    g_cfg.uppercaseDate = d.uppercaseDate;
    g_cfg.letterSpacing = d.letterSpacing;
    g_cfg.showWeather = d.showWeather;
    g_cfg.showCity = d.showCity;
    g_cfg.showHumidity = d.showHumidity;
    g_cfg.showFeelsLike = d.showFeelsLike;
    g_cfg.showUpdatedTime = d.showUpdatedTime;
    g_cfg.colorTemp = d.colorTemp;
    return;
  }
}

static void LoadCfg() {
  g_cfg.preset = Str(L"Preset.style", L"custom");
  g_cfg.city = Trim(RawStr(L"Location.cityName"));

  {
    const std::wstring st = Str(L"Layout.style", L"standard");
    g_cfg.layoutStyle = st == L"stacked"    ? kLayoutStacked
                      : st == L"hero"       ? kLayoutHero
                      : st == L"horizontal" ? kLayoutHorizontal
                                            : kLayoutStandard;
  }
  {
    const std::wstring al = Str(L"Layout.align", L"center");
    g_cfg.align = al == L"auto"  ? kAlignAuto
                : al == L"left"  ? kAlignLeft
                : al == L"right" ? kAlignRight
                                 : kAlignCenter;
  }
  g_cfg.showDivider = Wh_GetIntSetting(L"Layout.showDivider") != 0;

  {
    const std::wstring fp = Trim(Str(L"Appearance.fontPreset", L"Segoe UI"));
    g_cfg.useSeg7 = (fp == L"seg7");
    if (g_cfg.useSeg7) {
      g_cfg.font = L"Bahnschrift";
    } else if (fp == L"custom") {
      std::wstring cf = Trim(RawStr(L"Appearance.customFont"));
      g_cfg.font = cf.empty() ? L"Segoe UI" : cf;
    } else {
      g_cfg.font = fp;
    }
  }
  g_cfg.fontWeight =
      std::clamp(Wh_GetIntSetting(L"Appearance.fontWeight"), 100, 900);

  {
    const std::wstring dfp = Trim(Str(L"Appearance.dateFontPreset", L"same"));
    if (dfp == L"same") {
      g_cfg.dateFont = g_cfg.font;
    } else if (dfp == L"custom") {
      std::wstring cf = Trim(RawStr(L"Appearance.customDateFont"));
      g_cfg.dateFont = cf.empty() ? g_cfg.font : cf;
    } else {
      g_cfg.dateFont = dfp;
    }
  }
  g_cfg.dateFontWeight =
      std::clamp(Wh_GetIntSetting(L"Appearance.dateFontWeight"), 100, 900);
  g_cfg.color = ParseColor(Str(L"Appearance.textColor", L"#FFFFFF"),
                           RGB(255, 255, 255));
  g_cfg.timeSize = std::clamp(Wh_GetIntSetting(L"Appearance.timeSize"), 16, 200);
  g_cfg.dateSize = std::clamp(Wh_GetIntSetting(L"Appearance.dateSize"), 10, 140);
  g_cfg.weatherSize =
      std::clamp(Wh_GetIntSetting(L"Appearance.weatherSize"), 10, 120);
  g_cfg.detailSize =
      std::clamp(Wh_GetIntSetting(L"Appearance.detailSize"), 8, 72);

  {
    const std::wstring ss = Str(L"Effects.shadowStyle", L"shadow");
    g_cfg.shadowStyle = ss == L"none" ? kShadowNone
                      : ss == L"glow" ? kShadowGlow
                                      : kShadowDrop;
  }
  g_cfg.shadowStrength =
      std::clamp(Wh_GetIntSetting(L"Effects.shadowStrength"), 0, 100);
  g_cfg.opacity = std::clamp(Wh_GetIntSetting(L"Effects.opacity"), 20, 100);

  g_cfg.cardEnabled = Wh_GetIntSetting(L"Backdrop.enabled") != 0;
  g_cfg.cardColor =
      ParseColor(Str(L"Backdrop.color", L"#000000"), RGB(0, 0, 0));
  g_cfg.cardOpacity =
      std::clamp(Wh_GetIntSetting(L"Backdrop.opacity"), 0, 100);
  g_cfg.cardRadius =
      std::clamp(Wh_GetIntSetting(L"Backdrop.cornerRadius"), 0, 48);
  g_cfg.cardBorderOpacity =
      std::clamp(Wh_GetIntSetting(L"Backdrop.borderOpacity"), 0, 100);
  g_cfg.cardPadding =
      std::clamp(Wh_GetIntSetting(L"Backdrop.padding"), 0, 48);

  {
    const std::wstring mon = Str(L"Position.monitor", L"primary");
    g_cfg.monitor = mon == L"1" ? 1
                  : mon == L"2" ? 2
                  : mon == L"3" ? 3
                  : mon == L"4" ? 4
                                : 0;
  }
  g_cfg.marginX = std::clamp(Wh_GetIntSetting(L"Position.marginX"), 0, 500);
  g_cfg.marginY = std::clamp(Wh_GetIntSetting(L"Position.marginY"), 0, 500);
  {
    const std::wstring a = Str(L"Position.anchor", L"topleft");
    g_cfg.anchor = a == L"topright"    ? 1
                 : a == L"bottomleft"  ? 2
                 : a == L"bottomright" ? 3
                 : a == L"center"      ? 4
                 : a == L"custom"      ? 5
                                       : 0;
  }

  g_cfg.use24h = Wh_GetIntSetting(L"Clock.use24h") != 0;
  g_cfg.showSeconds = Wh_GetIntSetting(L"Clock.showSeconds") != 0;

  g_cfg.showDate = Wh_GetIntSetting(L"Date.showDate") != 0;
  g_cfg.uppercaseDate = Wh_GetIntSetting(L"Date.uppercase") != 0;
  g_cfg.letterSpacing =
      std::clamp(Wh_GetIntSetting(L"Date.letterSpacing"), 0, 30);

  g_cfg.showWeather = Wh_GetIntSetting(L"Weather.showWeather") != 0;
  g_cfg.useFahrenheit = Str(L"Weather.unit", L"c") == L"f";
  {
    const std::wstring l = Str(L"Weather.language", L"auto");
    g_cfg.lang = l == L"en" ? 1 : l == L"vi" ? 2 : 0;
  }
  g_cfg.showCity = Wh_GetIntSetting(L"Weather.showCity") != 0;
  g_cfg.showHumidity = Wh_GetIntSetting(L"Weather.showHumidity") != 0;
  g_cfg.showFeelsLike = Wh_GetIntSetting(L"Weather.showFeelsLike") != 0;
  g_cfg.showUpdatedTime = Wh_GetIntSetting(L"Weather.showUpdatedTime") != 0;
  g_cfg.colorTemp = Wh_GetIntSetting(L"Weather.colorTemp") != 0;
  g_cfg.refreshMin =
      std::clamp(Wh_GetIntSetting(L"Weather.refreshMinutes"), 5, 1440);

  g_cfg.coldBelow =
      std::clamp(Wh_GetIntSetting(L"Weather.coldBelow"), -50, 60);
  g_cfg.warmFrom =
      std::clamp(Wh_GetIntSetting(L"Weather.warmFrom"), g_cfg.coldBelow, 60);
  g_cfg.hotFrom =
      std::clamp(Wh_GetIntSetting(L"Weather.hotFrom"), g_cfg.warmFrom, 60);

  if (g_cfg.preset != L"custom") {
    ApplyPreset(g_cfg.preset);
  }

  const unsigned cr = GetRValue(g_cfg.color);
  const unsigned cg = GetGValue(g_cfg.color);
  const unsigned cb = GetBValue(g_cfg.color);
  if (ColorLum(g_cfg.color) < 100 && std::max({cr, cg, cb}) < 120) {
    // Dark text (e.g. Frosted Light / LCD Game Boy): soften slightly lighter
    g_detailColor = RGB(cr + (255 - cr) * 28 / 100, cg + (255 - cg) * 28 / 100,
                        cb + (255 - cb) * 28 / 100);
  } else {
    g_detailColor = RGB(cr * kDetailDimPct / 100, cg * kDetailDimPct / 100,
                        cb * kDetailDimPct / 100);
  }
}

// --------------------------------------------------- multi-monitor & DPI
using GetDpiForMonitor_t = HRESULT(WINAPI*)(HMONITOR, int, UINT*, UINT*);
static int QueryMonitorDpi(HMONITOR mon) {
  static GetDpiForMonitor_t pGetDpiForMonitor = []() -> GetDpiForMonitor_t {
    HMODULE m = GetModuleHandleW(L"shcore.dll");
    if (!m) m = LoadLibraryW(L"shcore.dll");
    return m ? reinterpret_cast<GetDpiForMonitor_t>(
                   GetProcAddress(m, "GetDpiForMonitor"))
             : nullptr;
  }();
  if (!mon) mon = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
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

static BOOL CALLBACK EnumMonProc(HMONITOR hm, HDC, LPRECT, LPARAM lp) {
  auto* list = reinterpret_cast<std::vector<MonEntry>*>(lp);
  MONITORINFOEXW mi{};
  mi.cbSize = sizeof(mi);
  if (GetMonitorInfoW(hm, &mi)) {
    MonEntry e;
    e.handle = hm;
    e.rcMonitor = mi.rcMonitor;
    e.rcWork = mi.rcWork;
    e.isPrimary = (mi.dwFlags & MONITORINFOF_PRIMARY) != 0;
    e.index = (int)list->size();
    e.devHash = HashWideStr(mi.szDevice);
    e.dpi = QueryMonitorDpi(hm);
    list->push_back(e);
  }
  return TRUE;
}

static std::vector<MonEntry> EnumMonitors() {
  std::vector<MonEntry> list;
  EnumDisplayMonitors(nullptr, nullptr, EnumMonProc,
                      reinterpret_cast<LPARAM>(&list));
  return list;
}

static MonEntry FindPrimaryMonitor(const std::vector<MonEntry>& list) {
  for (const auto& m : list) {
    if (m.isPrimary) return m;
  }
  if (!list.empty()) return list[0];
  MonEntry fallback;
  fallback.handle = MonitorFromPoint({0, 0}, MONITOR_DEFAULTTOPRIMARY);
  MONITORINFOEXW mi{};
  mi.cbSize = sizeof(mi);
  if (GetMonitorInfoW(fallback.handle, &mi)) {
    fallback.rcMonitor = mi.rcMonitor;
    fallback.rcWork = mi.rcWork;
    fallback.isPrimary = true;
    fallback.devHash = HashWideStr(mi.szDevice);
  }
  fallback.dpi = QueryMonitorDpi(fallback.handle);
  return fallback;
}

static MonEntry ResolveTargetMonitor(const std::vector<MonEntry>& list,
                                     bool& fellBack) {
  fellBack = false;
  if (list.empty()) return FindPrimaryMonitor(list);

  // In Custom drag mode, prefer the saved drop monitor if still connected.
  if (g_cfg.anchor == 5) {
    const int savedHash = Wh_GetIntValue(L"dragMonHash", 0);
    if (savedHash != 0) {
      for (const auto& m : list) {
        if (m.devHash == savedHash) return m;
      }
      fellBack = true;
      return FindPrimaryMonitor(list);
    }
  }

  if (g_cfg.monitor == 0) return FindPrimaryMonitor(list);
  const int idx = g_cfg.monitor - 1;
  if (idx >= 0 && idx < (int)list.size()) return list[idx];

  fellBack = true;
  return FindPrimaryMonitor(list);
}

static uint64_t ComputeMonitorTopologyHash(const std::vector<MonEntry>& list) {
  uint64_t h = 14695981039346656037ULL;
  auto mix = [&](uint64_t v) {
    h ^= v;
    h *= 1099511628211ULL;
  };
  mix((uint64_t)list.size());
  for (const auto& m : list) {
    mix((uint64_t)(uint32_t)m.devHash);
    mix((uint64_t)(uint32_t)m.rcMonitor.left);
    mix((uint64_t)(uint32_t)m.rcMonitor.top);
    mix((uint64_t)(uint32_t)m.rcMonitor.right);
    mix((uint64_t)(uint32_t)m.rcMonitor.bottom);
    mix((uint64_t)(uint32_t)m.rcWork.left);
    mix((uint64_t)(uint32_t)m.rcWork.top);
    mix((uint64_t)(uint32_t)m.rcWork.right);
    mix((uint64_t)(uint32_t)m.rcWork.bottom);
    mix((uint64_t)(uint32_t)m.dpi);
    mix(m.isPrimary ? 1ULL : 0ULL);
  }
  return h;
}

// ----------------------------------------------------------------- weather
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
  const char* q = s.c_str() + p + k.size();
  while (*q == ' ') ++q;
  if (*q != '-' && (*q < '0' || *q > '9')) return false;
  v = atof(q);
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

  std::wstring cityName = city;
  std::wstring country = L"";
  size_t comma = city.find(L',');
  if (comma != std::wstring::npos) {
    cityName = Trim(city.substr(0, comma));
    country = Trim(city.substr(comma + 1));
  }

  std::string encName = UrlEncode(cityName);
  std::string encCountry = UrlEncode(country);

  std::wstring path =
      L"/v1/search?count=1&name=" + std::wstring(encName.begin(), encName.end());
  if (country.size() == 2)
    path += L"&countryCode=" +
            std::wstring(encCountry.begin(), encCountry.end());

  std::string body;
  if (!HttpGet(session, L"geocoding-api.open-meteo.com", path, body)) {
    Wh_Log(L"Geocode: request failed for \"%s\"", city.c_str());
    return GeoResult::Failed;
  }
  double la = 0, lo = 0;
  if (!JsonNum(body, 0, "latitude", la) || !JsonNum(body, 0, "longitude", lo)) {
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

static bool JsonNumIn(const std::string& s, size_t from, const char* key,
                      double lo, double hi, double& v) {
  return JsonNum(s, from, key, v) && v >= lo && v <= hi;
}

static Weather RunFetch(HINTERNET session, const Job& j) {
  Weather w;
  w.state = j.city.empty() ? 4 : 2;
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
                        L"apparent_temperature,weather_code,is_day";
    if (HttpGet(session, L"api.open-meteo.com", path, body)) {
      size_t c = body.find("\"current\":{");
      double t, f, h, code;
      if (c != std::string::npos &&
          JsonNumIn(body, c, "temperature_2m", -100, 70, t) &&
          JsonNumIn(body, c, "apparent_temperature", -130, 90, f) &&
          JsonNumIn(body, c, "relative_humidity_2m", 0, 100, h) &&
          JsonNumIn(body, c, "weather_code", 0, 99, code)) {
        w.state = 1;
        w.temp = (int)lround(t);
        w.feels = (int)lround(f);
        w.hum = (int)lround(h);
        w.code = (int)code;
        double d = 1;
        if (JsonNum(body, c, "is_day", d) && d == 0) w.isDay = 0;
        SYSTEMTIME st{};
        GetLocalTime(&st);
        w.updHour = (int)st.wHour;
        w.updMin = (int)st.wMinute;
        w.updEpoch = NowEpoch2000();
      }
    }
  }
  return w;
}

static DWORD WINAPI WorkerProc(void*) {
  SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_BELOW_NORMAL);
  HINTERNET session = nullptr;
  HANDLE wait[2] = {g_stopEvt, g_wake};
  for (;;) {
    DWORD wr = WaitForMultipleObjects(2, wait, FALSE, INFINITE);
    if (wr != WAIT_OBJECT_0 + 1) break;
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
      session = WinHttpOpen(L"NeoClock/2.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY,
                            WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0);
      if (session) {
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

static bool StartWorker() {
  if (g_worker) return true;
  g_wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  g_stopEvt = CreateEventW(nullptr, TRUE, FALSE, nullptr);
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

static void StartFetch() {
  if (!g_cfg.showWeather || g_cfg.city.empty() || !g_wake) return;
  AcquireSRWLockExclusive(&g_jobLock);
  g_job.gen = g_gen;
  g_job.city = g_cfg.city;
  g_job.pending = true;
  ReleaseSRWLockExclusive(&g_jobLock);
  SetEvent(g_wake);
}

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
    CloseHandle(h);
  }
}

// ------------------------------------------------------------------ text helpers
static constexpr wchar_t kDeg[] = L"\u00B0";

static std::wstring LocaleAmPm(bool pm) {
  wchar_t buf[32]{};
  if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT,
                      pm ? LOCALE_S2359 : LOCALE_S1159, buf, 32) > 1) {
    std::wstring s = Trim(buf);
    if (!s.empty()) return s;
  }
  return pm ? L"PM" : L"AM";
}

static std::wstring TimeText(const SYSTEMTIME& st) {
  wchar_t b[64]{};
  if (g_cfg.use24h) {
    if (g_cfg.showSeconds)
      swprintf_s(b, L"%02u:%02u:%02u", st.wHour, st.wMinute, st.wSecond);
    else
      swprintf_s(b, L"%02u:%02u", st.wHour, st.wMinute);
    return b;
  }
  unsigned h = st.wHour % 12;
  if (!h) h = 12;
  std::wstring sfx = LocaleAmPm(st.wHour >= 12);
  if (g_cfg.showSeconds)
    swprintf_s(b, L"%u:%02u:%02u %s", h, st.wMinute, st.wSecond, sfx.c_str());
  else
    swprintf_s(b, L"%u:%02u %s", h, st.wMinute, sfx.c_str());
  return b;
}

static std::wstring ToUpperCopy(std::wstring s) {
  if (!s.empty()) CharUpperBuffW(&s[0], (DWORD)s.size());
  return s;
}

static std::wstring DatePattern() {
  wchar_t buf[80] = {};
  std::wstring p;
  if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SSHORTDATE, buf, 80))
    p = buf;
  if (p.empty()) return L"dddd, M/d";
  size_t y = p.find(L'y');
  if (y != std::wstring::npos) {
    size_t e = y;
    while (e < p.size() && p[e] == L'y') ++e;
    auto isSep = [](wchar_t c) { return c != L'\'' && !IsCharAlphaW(c); };
    if (y == 0) {
      while (e < p.size() && isSep(p[e])) ++e;
    } else {
      while (y > 0 && isSep(p[y - 1])) --y;
    }
    p.erase(y, e - y);
  }
  return p.empty() ? std::wstring(L"dddd") : L"dddd, " + p;
}

static std::wstring HeroSubDatePattern() {
  wchar_t buf[80] = {};
  std::wstring p;
  if (GetLocaleInfoEx(LOCALE_NAME_USER_DEFAULT, LOCALE_SLONGDATE, buf, 80))
    p = buf;
  if (p.empty()) return L"d MMMM, yyyy";
  size_t ddd = p.find(L"ddd");
  if (ddd != std::wstring::npos) {
    size_t e = ddd;
    while (e < p.size() && p[e] == L'd') ++e;
    auto isSep = [](wchar_t c) { return c != L'\'' && !IsCharAlphaW(c); };
    if (ddd == 0) {
      while (e < p.size() && isSep(p[e])) ++e;
    } else {
      while (ddd > 0 && isSep(p[ddd - 1])) --ddd;
    }
    p.erase(ddd, e - ddd);
  }
  p = Trim(p);
  return p.empty() ? std::wstring(L"d MMMM, yyyy") : p;
}

static std::wstring FormatDateLine(const SYSTEMTIME& st,
                                   const std::wstring& pat) {
  wchar_t buf[128] = {};
  GetDateFormatEx(LOCALE_NAME_USER_DEFAULT, 0, &st, pat.c_str(), buf, 128,
                  nullptr);
  std::wstring s(buf);
  return g_cfg.uppercaseDate ? ToUpperCopy(std::move(s)) : s;
}

// ------------------------------------------------------ built-in 7-segment LED
static void FreeSegSs() {
  if (g_segSsDc) {
    if (g_segSsOld) SelectObject(g_segSsDc, g_segSsOld);
    if (g_segSsBmp) DeleteObject(g_segSsBmp);
    DeleteDC(g_segSsDc);
    g_segSsDc = nullptr;
    g_segSsBmp = nullptr;
    g_segSsOld = nullptr;
    g_segSsPx = nullptr;
    g_segSsW = g_segSsH = 0;
  }
}

static bool EnsureSegSs(int sw, int sh) {
  if (g_segSsDc && g_segSsW == sw && g_segSsH == sh) return true;
  FreeSegSs();
  BITMAPINFO bi{};
  bi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
  bi.bmiHeader.biWidth = sw;
  bi.bmiHeader.biHeight = -sh;
  bi.bmiHeader.biPlanes = 1;
  bi.bmiHeader.biBitCount = 32;
  bi.bmiHeader.biCompression = BI_RGB;
  g_segSsDc = CreateCompatibleDC(nullptr);
  if (g_segSsDc)
    g_segSsBmp = CreateDIBSection(nullptr, &bi, DIB_RGB_COLORS,
                                  (void**)&g_segSsPx, nullptr, 0);
  if (g_segSsDc && g_segSsBmp && g_segSsPx) {
    g_segSsOld = SelectObject(g_segSsDc, g_segSsBmp);
    g_segSsW = sw;
    g_segSsH = sh;
    return true;
  }
  FreeSegSs();
  return false;
}

static int Seg7DigitW(int h) { return std::max(8, h * 54 / 100); }
static int Seg7Gap(int h) { return std::max(2, h * 15 / 100); }
static int Seg7ColonW(int h) { return std::max(4, h * 24 / 100); }

static void DrawSeg7GlyphToPx(uint32_t* dstPx, int dstW, int dstH, int dstX,
                              int dstY, int gw, int gh, wchar_t ch) {
  if (gw <= 0 || gh <= 0) return;
  const int sw = gw * kSegSS;
  const int sh = gh * kSegSS;
  if (!EnsureSegSs(sw, sh)) return;
  memset(g_segSsPx, 0, (size_t)sw * sh * 4);

  HDC dc = g_segSsDc;
  HGDIOBJ oldPen = SelectObject(dc, GetStockObject(WHITE_PEN));
  HGDIOBJ oldBrush = SelectObject(dc, GetStockObject(WHITE_BRUSH));

  const int t = std::max(4, sh * 13 / 100);
  const int ht = std::max(2, t / 2);

  if (ch == L':') {
    const int cx = sw / 2;
    const int r = std::max(3, t * 52 / 100);
    const int y1 = sh * 32 / 100;
    const int y2 = sh * 68 / 100;
    RoundRect(dc, cx - r, y1 - r, cx + r, y1 + r, r / 2, r / 2);
    RoundRect(dc, cx - r, y2 - r, cx + r, y2 + r, r / 2, r / 2);
  } else if (ch >= L'0' && ch <= L'9') {
    static constexpr uint8_t kMask[10] = {
        0x3F, 0x06, 0x5B, 0x4F, 0x66, 0x6D, 0x7D, 0x07, 0x7F, 0x6F};
    const uint8_t m = kMask[ch - L'0'];
    const int g = std::max(2, sh * 22 / 1000);
    const int pad = ht + 2;
    const int xL = pad, xR = sw - pad;
    const int yT = pad, yM = sh / 2, yB = sh - pad;

    auto drawH = [&](int y) {
      const int x0 = xL + g, x1 = xR - g;
      if (x1 - x0 <= ht * 2) return;
      POINT p[6] = {{x0, y},           {x0 + ht, y - ht}, {x1 - ht, y - ht},
                    {x1, y},           {x1 - ht, y + ht}, {x0 + ht, y + ht}};
      Polygon(dc, p, 6);
    };
    auto drawV = [&](int x, int y0, int y1) {
      const int a = y0 + g, b = y1 - g;
      if (b - a <= ht * 2) return;
      POINT p[6] = {{x, a},           {x + ht, a + ht}, {x + ht, b - ht},
                    {x, b},           {x - ht, b - ht}, {x - ht, a + ht}};
      Polygon(dc, p, 6);
    };

    if (m & 0x01) drawH(yT);
    if (m & 0x02) drawV(xR, yT, yM);
    if (m & 0x04) drawV(xR, yM, yB);
    if (m & 0x08) drawH(yB);
    if (m & 0x10) drawV(xL, yM, yB);
    if (m & 0x20) drawV(xL, yT, yM);
    if (m & 0x40) drawH(yM);
  }

  SelectObject(dc, oldBrush);
  SelectObject(dc, oldPen);
  GdiFlush();

  for (int y = 0; y < gh; ++y) {
    const int dy = dstY + y;
    if (dy < 0 || dy >= dstH) continue;
    uint32_t* drow = dstPx + (size_t)dy * dstW;
    for (int x = 0; x < gw; ++x) {
      const int dx = dstX + x;
      if (dx < 0 || dx >= dstW) continue;
      unsigned sum = 0;
      for (int sy = 0; sy < kSegSS; ++sy) {
        const uint32_t* srow =
            g_segSsPx + (size_t)(y * kSegSS + sy) * sw + x * kSegSS;
        for (int sx = 0; sx < kSegSS; ++sx) sum += (srow[sx] >> 8) & 255;
      }
      const unsigned cov = (sum + kSegSS * kSegSS / 2) / (kSegSS * kSegSS);
      const unsigned cur = (drow[dx] >> 8) & 255;
      if (cov > cur) drow[dx] = (uint32_t)cov << 8;
    }
  }
}

// ------------------------------------------------------------- weather icon
static int IconKindForCode(int c, bool day) {
  if (c == 0 || c == 1) return day ? kIconSun : kIconMoon;
  if (c == 2) return day ? kIconPartly : kIconPartlyNight;
  if (c == 3) return kIconCloudy;
  if (c == 45 || c == 48) return kIconFog;
  if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82)) return kIconRain;
  if ((c >= 71 && c <= 77) || c == 85 || c == 86) return kIconSnow;
  if (c >= 95 && c <= 99) return kIconStorm;
  return kIconCloudy;
}

static bool IconHasBack(int kind) {
  return kind == kIconPartly || kind == kIconPartlyNight ||
         kind == kIconRain || kind == kIconSnow || kind == kIconStorm;
}

static COLORREF IconColor(int kind, bool back, bool lightBg) {
  if (lightBg) {
    switch (kind) {
      case kIconSun: return RGB(230, 155, 10);
      case kIconPartly: return back ? RGB(230, 155, 10) : RGB(88, 102, 120);
      case kIconCloudy: return RGB(88, 102, 120);
      case kIconFog: return RGB(105, 118, 134);
      case kIconRain: return back ? RGB(88, 102, 120) : RGB(42, 114, 206);
      case kIconSnow: return back ? RGB(88, 102, 120) : RGB(76, 148, 212);
      case kIconStorm: return back ? RGB(72, 82, 98) : RGB(220, 145, 10);
      case kIconMoon: return RGB(195, 140, 28);
      case kIconPartlyNight: return back ? RGB(195, 140, 28) : RGB(88, 102, 120);
    }
    return RGB(88, 102, 120);
  }
  switch (kind) {
    case kIconSun: return RGB(255, 208, 61);
    case kIconPartly: return back ? RGB(255, 208, 61) : RGB(233, 237, 242);
    case kIconCloudy: return RGB(233, 237, 242);
    case kIconFog: return RGB(198, 204, 212);
    case kIconRain: return back ? RGB(233, 237, 242) : RGB(108, 160, 224);
    case kIconSnow: return back ? RGB(233, 237, 242) : RGB(178, 216, 246);
    case kIconStorm: return back ? RGB(205, 210, 218) : RGB(255, 197, 53);
    case kIconMoon: return RGB(255, 226, 138);
    case kIconPartlyNight: return back ? RGB(255, 226, 138) : RGB(233, 237, 242);
  }
  return RGB(233, 237, 242);
}

static COLORREF TempColor(int tempC) {
  if (IsLightSurface()) {
    if (tempC >= g_cfg.hotFrom) return RGB(204, 48, 42);
    if (tempC >= g_cfg.warmFrom) return RGB(206, 112, 18);
    if (tempC >= g_cfg.coldBelow) return RGB(34, 134, 68);
    return RGB(28, 104, 196);
  }
  if (tempC >= g_cfg.hotFrom) return RGB(255, 138, 128);
  if (tempC >= g_cfg.warmFrom) return RGB(255, 184, 108);
  if (tempC >= g_cfg.coldBelow) return RGB(176, 224, 176);
  return RGB(140, 195, 255);
}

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

static void BoxBlurH(const uint8_t* src, uint8_t* dst, int w, int h, int r) {
  const int diam = 2 * r + 1;
  for (int y = 0; y < h; ++y) {
    const uint8_t* srow = src + (size_t)y * w;
    uint8_t* drow = dst + (size_t)y * w;
    int sum = 0;
    for (int k = -r; k <= r; ++k) sum += srow[std::clamp(k, 0, w - 1)];
    for (int x = 0; x < w; ++x) {
      drow[x] = (uint8_t)(sum / diam);
      sum += (int)srow[std::min(x + r + 1, w - 1)] -
             (int)srow[std::max(x - r, 0)];
    }
  }
}

static void BoxBlurV(const uint8_t* src, uint8_t* dst, int w, int h, int r) {
  const int diam = 2 * r + 1;
  for (int x = 0; x < w; ++x) {
    int sum = 0;
    for (int k = -r; k <= r; ++k)
      sum += src[(size_t)std::clamp(k, 0, h - 1) * w + x];
    for (int y = 0; y < h; ++y) {
      dst[(size_t)y * w + x] = (uint8_t)(sum / diam);
      sum += (int)src[(size_t)std::min(y + r + 1, h - 1) * w + x] -
             (int)src[(size_t)std::max(y - r, 0) * w + x];
    }
  }
}

static void CompositePixels(uint32_t* px, int w, int h, COLORREF color,
                            const RECT* tints, const COLORREF* tintCols,
                            int nTints) {
  if (w <= 0 || h <= 0) return;
  const size_t n = (size_t)w * h;
  if (g_covBuf.size() < n) g_covBuf.resize(n);
  uint8_t* cov = g_covBuf.data();
  for (size_t i = 0; i < n; ++i) cov[i] = (uint8_t)((px[i] >> 8) & 255);

  const int style = g_cfg.shadowStrength > 0 ? g_cfg.shadowStyle : kShadowNone;
  const unsigned str = (unsigned)g_cfg.shadowStrength;
  const uint8_t* div255 = g_div255;

  uint8_t* glow = nullptr;
  if (style == kShadowGlow) {
    if (g_glowTmp.size() < n) g_glowTmp.resize(n);
    if (g_glowBuf.size() < n) g_glowBuf.resize(n);
    const int maxRad = std::max(1, std::min(w, h) / 10);
    const int rad = std::clamp(Scale(3), 1, std::min(12, maxRad));
    BoxBlurH(cov, g_glowTmp.data(), w, h, rad);
    BoxBlurV(g_glowTmp.data(), g_glowBuf.data(), w, h, rad);
    BoxBlurH(g_glowBuf.data(), g_glowTmp.data(), w, h, rad);
    BoxBlurV(g_glowTmp.data(), g_glowBuf.data(), w, h, rad);
    glow = g_glowBuf.data();
  }

  const int o1 = std::max(1, Scale(2));
  const int o2 = o1 * 2;
  const unsigned tap1 = 140u * str / 100u;
  const unsigned tap2 = 77u * str / 100u;

  for (int y = 0; y < h; ++y) {
    uint32_t* row = px + (size_t)y * w;
    const uint8_t* crow = cov + (size_t)y * w;
    const uint8_t* grow = glow ? (glow + (size_t)y * w) : nullptr;
    for (int x = 0; x < w; ++x) {
      const unsigned a = crow[x];
      if (style == kShadowGlow) {
        const unsigned g =
            std::min(255u, (unsigned)grow[x] * str * 175u / 10000u);
        if (!a && !g) { row[x] = 0; continue; }
        COLORREF c = color;
        for (int t = 0; t < nTints; ++t) {
          if (x >= tints[t].left && x < tints[t].right && y >= tints[t].top &&
              y < tints[t].bottom) {
            c = tintCols[t];
            break;
          }
        }
        const unsigned cr = GetRValue(c), cg = GetGValue(c), cb = GetBValue(c);
        const uint32_t glowPx =
            (g << 24) | (div255[cr * g] << 16) | (div255[cg * g] << 8) |
            div255[cb * g];
        const uint32_t fgPx =
            (a << 24) | (div255[cr * a] << 16) | (div255[cg * a] << 8) |
            div255[cb * a];
        row[x] = OverPx(glowPx, fgPx);
      } else {
        unsigned s = 0;
        if (style == kShadowDrop) {
          if (y >= o1 && x >= o1)
            s += div255[cov[(size_t)(y - o1) * w + (x - o1)] * tap1];
          if (y >= o2 && x >= o2)
            s += div255[cov[(size_t)(y - o2) * w + (x - o2)] * tap2];
          if (s > 255) s = 255;
        }
        if (!a && !s) { row[x] = 0; continue; }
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
}

static void CompositeBackdrop(uint32_t* px, int w, int h) {
  if (!g_cfg.cardEnabled ||
      (g_cfg.cardOpacity == 0 && g_cfg.cardBorderOpacity == 0))
    return;
  const float hx = w * 0.5f;
  const float hy = h * 0.5f;
  const float rad = std::min({(float)Scale(g_cfg.cardRadius), hx, hy});
  const float bw = std::max(1.0f, (float)Scale(1));
  const float ix = hx - rad;
  const float iy = hy - rad;

  const unsigned cardA = (unsigned)MulDiv(g_cfg.cardOpacity, 255, 100);
  const unsigned brdA = (unsigned)MulDiv(g_cfg.cardBorderOpacity, 255, 100);
  const unsigned cr = GetRValue(g_cfg.cardColor);
  const unsigned cg = GetGValue(g_cfg.cardColor);
  const unsigned cb = GetBValue(g_cfg.cardColor);
  const bool lightCard = ColorLum(g_cfg.cardColor) >= 150;
  const uint8_t* div255 = g_div255;

  for (int y = 0; y < h; ++y) {
    uint32_t* row = px + (size_t)y * w;
    const float py = fabsf((y + 0.5f) - hy) - iy;
    for (int x = 0; x < w; ++x) {
      const float qx = fabsf((x + 0.5f) - hx) - ix;
      float d;
      if (qx > 0.0f && py > 0.0f) {
        d = sqrtf(qx * qx + py * py) - rad;
      } else {
        d = std::max(qx, py) - rad;
      }
      if (d >= 0.5f) continue;

      const float covF = std::clamp(0.5f - d, 0.0f, 1.0f);
      const unsigned fa = div255[(unsigned)(covF * 255.0f + 0.5f) * cardA];
      uint32_t base =
          (fa << 24) | (div255[cr * fa] << 16) | (div255[cg * fa] << 8) |
          div255[cb * fa];

      if (brdA > 0 && d > -bw - 0.5f) {
        const float inF = std::clamp(d + bw + 0.5f, 0.0f, 1.0f);
        const unsigned ba =
            div255[(unsigned)(covF * inF * 255.0f + 0.5f) * brdA];
        if (ba > 0) {
          const uint32_t bpx = lightCard
                                   ? (ba << 24)
                                   : ((ba << 24) | (ba << 16) | (ba << 8) | ba);
          base = OverPx(base, bpx);
        }
      }
      row[x] = OverPx(base, row[x]);
    }
  }
}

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

static void PaintIconShapes(HDC dc, int S, int kind, bool back) {
  const int off = S * 5 / 100;
  S = S * 85 / 100;
  POINT oldOrg{};
  SetViewportOrgEx(dc, off, off, &oldOrg);
  auto U = [S](int v) { return MulDiv(v, S, 100); };
  HGDIOBJ pen = SelectObject(dc, GetStockObject(WHITE_PEN));
  HGDIOBJ brush = SelectObject(dc, GetStockObject(WHITE_BRUSH));
  auto cloudStd = [&]() {
    Ellipse(dc, U(23), U(37), U(57), U(71));
    Ellipse(dc, U(48), U(36), U(74), U(62));
    RoundRect(dc, U(24), U(52), U(76), U(71), U(16), U(16));
  };
  auto crescent = [&](int x0, int y0, int x1, int y1, int cx0, int cy0,
                      int cx1, int cy1) {
    Ellipse(dc, U(x0), U(y0), U(x1), U(y1));
    SelectObject(dc, GetStockObject(BLACK_PEN));
    SelectObject(dc, GetStockObject(BLACK_BRUSH));
    Ellipse(dc, U(cx0), U(cy0), U(cx1), U(cy1));
    SelectObject(dc, GetStockObject(WHITE_PEN));
    SelectObject(dc, GetStockObject(WHITE_BRUSH));
  };
  auto sparkle = [&](int cx, int cy, int r, int in) {
    POINT p[8] = {{U(cx), U(cy - r)},      {U(cx + in), U(cy - in)},
                  {U(cx + r), U(cy)},      {U(cx + in), U(cy + in)},
                  {U(cx), U(cy + r)},      {U(cx - in), U(cy + in)},
                  {U(cx - r), U(cy)},      {U(cx - in), U(cy - in)}};
    Polygon(dc, p, 8);
  };
  switch (kind) {
    case kIconSun:
      if (!back) {
        Ellipse(dc, U(25), U(25), U(75), U(75));
        DrawRays(dc, S, U(50), U(50), 36, 47, 9);
      }
      break;
    case kIconMoon:
      if (!back) {
        crescent(18, 26, 74, 82, 36, 18, 84, 66);
        sparkle(74, 26, 8, 2);
        sparkle(82, 50, 5, 2);
      }
      break;
    case kIconPartly:
    case kIconPartlyNight:
      if (back) {
        if (kind == kIconPartly) {
          Ellipse(dc, U(49), U(16), U(83), U(50));
          DrawRays(dc, S, U(66), U(33), 24, 33, 7);
        } else {
          crescent(48, 14, 80, 46, 59, 10, 87, 38);
        }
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
    case kIconStorm:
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
  SelectObject(dc, brush);
  SelectObject(dc, pen);
  SetViewportOrgEx(dc, oldOrg.x, oldOrg.y, nullptr);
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
  g_iconLightBg = false;
}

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
  if (g_iconSsDc) { DeleteDC(g_iconSsDc); g_iconSsDc = nullptr; }
  if (g_iconSsBmp) { DeleteObject(g_iconSsBmp); g_iconSsBmp = nullptr; }
  g_iconSsPx = nullptr;
  return false;
}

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
  if (g_iconDc) { DeleteDC(g_iconDc); g_iconDc = nullptr; }
  if (g_iconBmp) { DeleteObject(g_iconBmp); g_iconBmp = nullptr; }
  g_iconPx = nullptr;
  return false;
}

static bool BuildIcon(int kind, int size, bool lightBg) {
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
    CompositePixels(layer.data(), size, size, IconColor(kind, true, lightBg),
                    nullptr, nullptr, 0);
    memcpy(g_iconPx, layer.data(), px * 4);
  }
  memset(g_iconSsPx, 0, (size_t)ss * ss * 4);
  PaintIconShapes(g_iconSsDc, ss, kind, false);
  DownscaleCoverage(g_iconSsPx, ss, size, cov.data());
  layer = cov;
  CompositePixels(layer.data(), size, size, IconColor(kind, false, lightBg),
                  nullptr, nullptr, 0);
  if (hasBack) {
    for (size_t i = 0; i < px; ++i) g_iconPx[i] = OverPx(g_iconPx[i], layer[i]);
  } else {
    memcpy(g_iconPx, layer.data(), px * 4);
  }
  return true;
}

static void EnsureIcon(int kind, int size) {
  const bool lightBg = IsLightSurface();
  if (kind == g_iconKind && size == g_iconSize && lightBg == g_iconLightBg)
    return;
  g_iconKind = kind;
  g_iconSize = size;
  g_iconLightBg = lightBg;
  if (kind < 0 || size <= 0) return;
  if (!BuildIcon(kind, size, lightBg)) g_iconPx = nullptr;
}

// ------------------------------------------------------------------- fonts
static HFONT MakeFont(const std::wstring& family, int size, int weight) {
  return CreateFontW(-Scale(size), 0, 0, 0, weight, FALSE, FALSE, FALSE,
                     DEFAULT_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS,
                     ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                     family.c_str());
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
  if (g_surfDc) { DeleteDC(g_surfDc); g_surfDc = nullptr; }
  if (g_surfBmp) { DeleteObject(g_surfBmp); g_surfBmp = nullptr; }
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
static int EffectiveAlign() {
  if (g_cfg.align != kAlignAuto) return g_cfg.align;
  if (g_cfg.anchor == 0 || g_cfg.anchor == 2) return kAlignLeft;
  if (g_cfg.anchor == 1 || g_cfg.anchor == 3) return kAlignRight;
  return kAlignCenter;
}

static int AlignX(int areaX, int areaW, int itemW, int effAlign) {
  if (effAlign == kAlignLeft) return areaX;
  if (effAlign == kAlignRight) return areaX + std::max(0, areaW - itemW);
  return areaX + std::max(0, (areaW - itemW) / 2);
}

static int MeasureText(HDC dc, int fi, const wchar_t* s, int extraPx) {
  if (!dc || !g_fonts[fi] || !s || !*s) return 0;
  HGDIOBJ old = SelectObject(dc, g_fonts[fi]);
  if (extraPx > 0) SetTextCharacterExtra(dc, extraPx);
  SIZE z{};
  int ok = GetTextExtentPoint32W(dc, s, lstrlenW(s), &z);
  if (extraPx > 0) SetTextCharacterExtra(dc, 0);
  SelectObject(dc, old);
  if (!ok) return 0;
  return std::max(0, (int)z.cx - (extraPx > 0 ? extraPx : 0));
}

static int MeasureClockText(HDC dc, const wchar_t* s) {
  if (!s || !*s) return 0;
  if (!g_cfg.useSeg7) return MeasureText(dc, 0, s, 0);
  const int h = g_th[0];
  const int dw = Seg7DigitW(h);
  const int cw = Seg7ColonW(h);
  const int gap = Seg7Gap(h);
  int w = 0;
  bool prevGlyph = false;
  for (size_t i = 0; s[i]; ++i) {
    const wchar_t c = s[i];
    if (c >= L'0' && c <= L'9') {
      if (prevGlyph) w += gap;
      w += dw;
      prevGlyph = true;
    } else if (c == L':') {
      if (prevGlyph) w += gap;
      w += cw;
      prevGlyph = true;
    } else if (c == L' ') {
      w += gap * 2;
      prevGlyph = false;
    } else {
      w += MeasureText(dc, 0, s + i, 0);
      break;
    }
  }
  return w;
}

static int CountEnabledDetailLines() {
  int n = 0;
  if (g_cfg.showCity) ++n;
  if (g_cfg.showHumidity) ++n;
  if (g_cfg.showFeelsLike) ++n;
  if (g_cfg.showUpdatedTime) ++n;
  return n;
}

static void Layout(int availW) {
  FreeFonts();
  const int clkFontSz =
      g_cfg.useSeg7 ? std::max(10, g_cfg.timeSize * 34 / 100) : g_cfg.timeSize;
  g_fonts[0] = MakeFont(g_cfg.font, clkFontSz, g_cfg.fontWeight);
  g_fonts[1] = MakeFont(g_cfg.dateFont, g_cfg.dateSize, g_cfg.dateFontWeight);
  g_th[0] = g_th[1] = g_th[2] = g_th[3] = g_th[4] = 0;
  if (g_cfg.showWeather) {
    g_fonts[2] = MakeFont(g_cfg.font, g_cfg.weatherSize, g_cfg.fontWeight);
    g_fonts[3] = MakeFont(g_cfg.font, g_cfg.detailSize, FW_NORMAL);
  }
  if (g_cfg.layoutStyle == kLayoutHero && g_cfg.showDate) {
    const int subSize = std::max(g_cfg.detailSize + 2, g_cfg.dateSize * 45 / 100);
    g_fonts[4] = MakeFont(g_cfg.dateFont, subSize, FW_NORMAL);
  }

  std::wstring cityBase = g_cfg.city;
  size_t comma = cityBase.find(L',');
  if (comma != std::wstring::npos) {
    std::wstring before = Trim(cityBase.substr(0, comma));
    if (!before.empty()) cityBase = before;
  }

  const int extraDate = Scale(g_cfg.letterSpacing);
  const int extraSub = extraDate / 2;
  const int gapIcon = Scale(10), gapCol = Scale(14);
  const int glowPad =
      (g_cfg.shadowStyle == kShadowGlow && g_cfg.shadowStrength > 0) ? Scale(8)
                                                                     : Scale(4);
  const int padX = g_cfg.cardEnabled
                       ? std::max(Scale(10), Scale(g_cfg.cardPadding))
                       : Scale(12) + glowPad;
  const int padY = g_cfg.cardEnabled
                       ? std::max(Scale(8), Scale(g_cfg.cardPadding))
                       : Scale(6) + glowPad;

  int clockW = 0, dateW = 0, subDateW = 0, tempW = 0, rightW = 0;
  int iconSize = 0;
  int detailLines = 0;
  bool showDetailCol = false;

  HDC dc = GetDC(nullptr);
  if (dc) {
    for (int i = 0; i < 5; ++i) {
      if (!g_fonts[i]) continue;
      HGDIOBJ old = SelectObject(dc, g_fonts[i]);
      TEXTMETRICW tm{};
      if (GetTextMetricsW(dc, &tm)) g_th[i] = tm.tmHeight;
      if (i == 0 && !g_cfg.useSeg7) {
        wchar_t actualFace[LF_FACESIZE]{};
        if (GetTextFaceW(dc, LF_FACESIZE, actualFace) &&
            _wcsicmp(actualFace, g_cfg.font.c_str()) != 0) {
          Wh_Log(L"Requested font \"%s\" resolved to \"%s\" (not installed?)",
                 g_cfg.font.c_str(), actualFace);
        }
      }
      SelectObject(dc, old);
    }
    if (g_cfg.useSeg7) g_th[0] = std::max(16, Scale(g_cfg.timeSize));

    const std::wstring am = LocaleAmPm(false), pm = LocaleAmPm(true);
    const std::wstring maxSfx =
        MeasureText(dc, 0, pm.c_str(), 0) >= MeasureText(dc, 0, am.c_str(), 0)
            ? pm
            : am;
    if (g_cfg.layoutStyle == kLayoutStacked) {
      std::wstring t0 = L"88";
      std::wstring t1 = g_cfg.use24h ? L"88" : (L"88 " + maxSfx);
      clockW = std::max(MeasureClockText(dc, t0.c_str()),
                        MeasureClockText(dc, t1.c_str()));
    } else {
      std::wstring tmax =
          g_cfg.use24h
              ? (g_cfg.showSeconds ? L"88:88:88" : L"88:88")
              : (std::wstring(g_cfg.showSeconds ? L"88:88:88 " : L"88:88 ") +
                 maxSfx);
      clockW = MeasureClockText(dc, tmax.c_str());
    }

    if (g_cfg.showDate) {
      const std::wstring pat =
          g_cfg.layoutStyle == kLayoutHero ? L"dddd" : DatePattern();
      SYSTEMTIME st{};
      st.wYear = 2023;
      st.wMonth = 12;
      for (int d = 0; d < 7; ++d) {
        st.wDay = 24 + d;
        st.wDayOfWeek = d;
        std::wstring s = FormatDateLine(st, pat);
        dateW = std::max(dateW, MeasureText(dc, 1, s.c_str(), extraDate));
      }
      if (g_cfg.layoutStyle == kLayoutHero) {
        const std::wstring subPat = HeroSubDatePattern();
        st.wDay = 28;
        st.wDayOfWeek = 4;
        for (int m = 1; m <= 12; ++m) {
          st.wMonth = (WORD)m;
          std::wstring s = FormatDateLine(st, subPat);
          subDateW =
              std::max(subDateW, MeasureText(dc, 4, s.c_str(), extraSub));
        }
      }
    }

    int statusW = 0;
    if (g_cfg.showWeather) {
      tempW = std::max({MeasureText(dc, 2, L"-88\u00B0", 0),
                        MeasureText(dc, 2, L"118\u00B0", 0),
                        MeasureText(dc, 2, L"--\u00B0", 0)});
      iconSize = std::clamp(Scale(g_cfg.weatherSize + 6), 16, 160);
      detailLines = CountEnabledDetailLines();
      showDetailCol = (detailLines > 0) || (g_weather.state != 1);
      if (showDetailCol) {
        const Strings& str = ActiveStrings();
        if (g_cfg.showHumidity)
          statusW = std::max(statusW, MeasureText(dc, 3, str.humidityMax, 0));
        if (g_cfg.showFeelsLike)
          statusW = std::max(statusW, MeasureText(dc, 3, str.feelsMax, 0));
        if (g_cfg.showUpdatedTime)
          statusW = std::max(statusW, MeasureText(dc, 3, str.updatedMax, 0));
        if (g_weather.state != 1) {
          const wchar_t* const kErr[] = {str.loading, str.unavailable,
                                         str.notFound, str.noCity,
                                         str.setInSettings};
          for (const wchar_t* s : kErr)
            statusW = std::max(statusW, MeasureText(dc, 3, s, 0));
        }
      }
    }

    size_t nKeep = cityBase.size();
    g_cityDisp = cityBase;
    const bool horiz = g_cfg.layoutStyle == kLayoutHorizontal &&
                       (g_cfg.showDate || g_cfg.showWeather);
    const int hDivW = (horiz && g_cfg.showDivider) ? Scale(26) : Scale(18);
    for (;;) {
      const int cityW =
          (showDetailCol && (g_cfg.showCity || g_weather.state != 1))
              ? MeasureText(dc, 3, g_cityDisp.c_str(), 0)
              : 0;
      rightW = showDetailCol ? std::max(cityW, statusW) : 0;
      const int blockW =
          g_cfg.showWeather
              ? iconSize + gapIcon + tempW +
                    (rightW > 0 ? gapCol + rightW : 0)
              : 0;
      int contentW = 0;
      if (horiz) {
        const int rColW = std::max(dateW, blockW);
        contentW = clockW + hDivW + rColW;
      } else {
        contentW = std::max({clockW, dateW, subDateW, blockW});
      }
      g_w = contentW + 2 * padX;
      if (availW <= 0 || g_w <= availW || !g_cfg.showWeather || rightW == 0)
        break;
      if (nKeep == 0) break;
      --nKeep;
      g_cityDisp = cityBase.substr(0, nKeep) + L"\u2026";
    }
  } else {
    g_cityDisp = cityBase;
    g_w = Scale(320);
  }
  if (dc) ReleaseDC(nullptr, dc);
  if (availW > 0) g_w = std::min(g_w, availW);

  const int effAlign = EffectiveAlign();
  const int nDetLines =
      showDetailCol ? std::max(detailLines, g_weather.state != 1 ? 2 : 0) : 0;
  const int detGap = Scale(2);
  const int colH =
      nDetLines > 0 ? nDetLines * g_th[3] + (nDetLines - 1) * detGap : 0;
  const int blockH =
      g_cfg.showWeather ? std::max({iconSize, g_th[2], colH}) : 0;
  const int blockW =
      g_cfg.showWeather
          ? iconSize + gapIcon + tempW + (rightW > 0 ? gapCol + rightW : 0)
          : 0;

  g_geom = Geom{};
  g_geom.effAlign = effAlign;
  g_geom.hasWeather = g_cfg.showWeather && blockH > 0;
  g_geom.iconSize = iconSize;
  g_geom.tempW = tempW;
  g_geom.rightW = rightW;
  g_geom.detailGap = detGap;
  g_geom.maxDetailLines = nDetLines;
  g_geom.blockH = blockH;

  const int contentW = std::max(0, g_w - 2 * padX);
  const int divThick = std::max(1, Scale(2));

  if (g_cfg.layoutStyle == kLayoutHorizontal &&
      (g_cfg.showDate || g_geom.hasWeather)) {
    const int hDivW = g_cfg.showDivider ? Scale(26) : Scale(18);
    const int rightColW = std::max(0, contentW - clockW - hDivW);
    const int rightColH =
        (g_cfg.showDate ? g_th[1] : 0) +
        (g_cfg.showDate && g_geom.hasWeather ? Scale(8) : 0) +
        (g_geom.hasWeather ? blockH : 0);
    const int totalH = std::max(g_th[0], rightColH);
    g_h = totalH + 2 * padY;

    g_geom.clockAreaX = padX;
    g_geom.clockAreaW = clockW;
    g_geom.yClock0 = padY + (totalH - g_th[0]) / 2;

    if (g_cfg.showDivider) {
      g_geom.hasDivider = true;
      const int dx = padX + clockW + (hDivW - divThick) / 2;
      const int dPad = std::min(Scale(4), totalH / 6);
      g_geom.divRect = {dx, padY + dPad, dx + divThick, padY + totalH - dPad};
    }

    const int rx = padX + clockW + hDivW;
    int cy = padY + (totalH - rightColH) / 2;
    g_geom.dateAreaX = rx;
    g_geom.dateAreaW = rightColW;
    g_geom.weatherAreaX = rx;
    g_geom.weatherAreaW = rightColW;
    if (g_cfg.showDate) {
      g_geom.yDate = cy;
      cy += g_th[1] + Scale(8);
    }
    if (g_geom.hasWeather) {
      g_geom.yBlock = cy;
    }
  } else {
    g_geom.clockAreaX = g_geom.dateAreaX = g_geom.weatherAreaX = padX;
    g_geom.clockAreaW = g_geom.dateAreaW = g_geom.weatherAreaW = contentW;

    int cy = padY;
    auto addDivider = [&]() {
      if (!g_cfg.showDivider) return;
      g_geom.hasDivider = true;
      const int dw = std::max(Scale(40), contentW * 85 / 100);
      const int dx = AlignX(padX, contentW, dw, effAlign);
      g_geom.divRect = {dx, cy, dx + dw, cy + divThick};
      cy += divThick + Scale(10);
    };

    if (g_cfg.layoutStyle == kLayoutHero) {
      if (g_cfg.showDate) {
        g_geom.yDate = cy;
        cy += g_th[1] + Scale(2);
        g_geom.ySubDate = cy;
        cy += g_th[4] + Scale(8);
        addDivider();
      }
      g_geom.yClock0 = cy;
      cy += g_th[0];
      if (!g_cfg.showDate && g_geom.hasWeather) {
        cy += Scale(8);
        addDivider();
      }
      if (g_geom.hasWeather) {
        cy += Scale(10);
        g_geom.yBlock = cy;
        cy += blockH;
      }
    } else if (g_cfg.layoutStyle == kLayoutStacked) {
      const int lineStep =
          g_cfg.useSeg7
              ? g_th[0] + std::max(Scale(8), g_th[0] * 14 / 100)
              : std::max(g_th[0] * 82 / 100, g_th[0] - Scale(12));
      g_geom.yClock0 = cy;
      g_geom.yClock1 = cy + lineStep;
      if (g_cfg.showSeconds) {
        g_geom.yClock2 = g_geom.yClock1 + lineStep;
        cy = g_geom.yClock2 + g_th[0];
      } else {
        cy = g_geom.yClock1 + g_th[0];
      }
      if (g_cfg.showDate || g_geom.hasWeather) {
        cy += Scale(10);
        addDivider();
      }
      if (g_cfg.showDate) {
        g_geom.yDate = cy;
        cy += g_th[1];
      }
      if (g_geom.hasWeather) {
        cy += g_cfg.showDate ? Scale(10) : 0;
        g_geom.yBlock = cy;
        cy += blockH;
      }
    } else {
      g_geom.yClock0 = cy;
      cy += g_th[0];
      if (g_cfg.showDate || g_geom.hasWeather) {
        cy += Scale(6);
        addDivider();
      }
      if (g_cfg.showDate) {
        g_geom.yDate = cy;
        cy += g_th[1];
      }
      if (g_geom.hasWeather) {
        cy += g_cfg.showDate ? Scale(12) : 0;
        g_geom.yBlock = cy;
        cy += blockH;
      }
    }
    g_h = cy + padY;
  }

  if (g_geom.hasWeather) {
    const int blockX =
        AlignX(g_geom.weatherAreaX, g_geom.weatherAreaW, blockW, effAlign);
    g_geom.iconX = blockX;
    g_geom.iconY = g_geom.yBlock + (blockH - iconSize) / 2;
    g_geom.tempX = blockX + iconSize + gapIcon;
    g_geom.tempY = g_geom.yBlock + (blockH - g_th[2]) / 2;
    g_geom.detailX = g_geom.tempX + tempW + gapCol;
    g_geom.detailY0 = g_geom.yBlock + (blockH - colH) / 2;
    g_geom.detailRect = {g_geom.detailX, g_geom.yBlock,
                         g_geom.detailX + rightW, g_geom.yBlock + blockH};
    g_geom.tempRect = {g_geom.tempX, g_geom.tempY, g_geom.tempX + tempW,
                       g_geom.tempY + g_th[2]};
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

  std::wstring clk0, clk1, clk2;
  if (g_cfg.layoutStyle == kLayoutStacked) {
    wchar_t b[64]{};
    unsigned hr = g_cfg.use24h ? st.wHour : (st.wHour % 12 ? st.wHour % 12 : 12);
    swprintf_s(b, L"%02u", hr);
    clk0 = b;
    if (g_cfg.use24h) {
      swprintf_s(b, L"%02u", st.wMinute);
    } else {
      std::wstring sfx = LocaleAmPm(st.wHour >= 12);
      swprintf_s(b, L"%02u %s", st.wMinute, sfx.c_str());
    }
    clk1 = b;
    if (g_cfg.showSeconds) {
      swprintf_s(b, L"%02u", st.wSecond);
      clk2 = b;
    }
  } else {
    clk0 = TimeText(st);
  }

  std::wstring dateStr, subDateStr;
  if (g_cfg.showDate) {
    if (g_cfg.layoutStyle == kLayoutHero) {
      dateStr = FormatDateLine(st, L"dddd");
      subDateStr = FormatDateLine(st, HeroSubDatePattern());
    } else {
      dateStr = FormatDateLine(st, DatePattern());
    }
  }

  std::wstring tempStr;
  std::vector<std::wstring> detLines;
  int iconKind = kIconNone;
  if (g_geom.hasWeather) {
    const Strings& str = ActiveStrings();
    switch (g_weather.state) {
      case 1: {
        wchar_t b[64];
        tempStr = std::to_wstring(DispTemp(g_weather.temp)) + kDeg;
        if (g_cfg.showCity && !g_cityDisp.empty()) detLines.push_back(g_cityDisp);
        if (g_cfg.showHumidity) {
          swprintf_s(b, str.humidityFmt, (unsigned)g_weather.hum);
          detLines.push_back(b);
        }
        if (g_cfg.showFeelsLike) {
          swprintf_s(b, str.feelsFmt, DispTemp(g_weather.feels));
          detLines.push_back(b);
        }
        if (g_cfg.showUpdatedTime && g_weather.updHour >= 0 &&
            g_weather.updMin >= 0) {
          swprintf_s(b, str.updatedFmt, (unsigned)g_weather.updHour,
                     (unsigned)g_weather.updMin);
          detLines.push_back(b);
        }
        iconKind = IconKindForCode(g_weather.code, g_weather.isDay != 0);
        break;
      }
      case 2:
        tempStr = L"--\u00B0";
        detLines.push_back(g_cityDisp);
        detLines.push_back(str.unavailable);
        break;
      case 3:
        tempStr = L"--\u00B0";
        detLines.push_back(str.notFound);
        detLines.push_back(g_cityDisp);
        break;
      case 4:
        tempStr = L"--\u00B0";
        detLines.push_back(str.noCity);
        detLines.push_back(str.setInSettings);
        break;
      default:
        tempStr = L"--\u00B0";
        detLines.push_back(g_cityDisp);
        detLines.push_back(str.loading);
        break;
    }
  }

  HDC dc = g_surfDc;
  auto drawAt = [&](int fi, const wchar_t* s, int x, int y, int extraPx) {
    if (!g_fonts[fi] || !s || !*s) return;
    HGDIOBJ old = SelectObject(dc, g_fonts[fi]);
    if (extraPx > 0) SetTextCharacterExtra(dc, extraPx);
    TextOutW(dc, x, y, s, lstrlenW(s));
    if (extraPx > 0) SetTextCharacterExtra(dc, 0);
    SelectObject(dc, old);
  };
  auto drawAligned = [&](int fi, const wchar_t* s, int areaX, int areaW, int y,
                         int extraPx) {
    if (!g_fonts[fi] || !s || !*s) return;
    const int tw = MeasureText(dc, fi, s, extraPx);
    const int x = AlignX(areaX, areaW, tw, g_geom.effAlign);
    drawAt(fi, s, x, y, extraPx);
  };

  if (!g_cfg.useSeg7) {
    drawAligned(0, clk0.c_str(), g_geom.clockAreaX, g_geom.clockAreaW,
                g_geom.yClock0, 0);
    if (g_cfg.layoutStyle == kLayoutStacked) {
      drawAligned(0, clk1.c_str(), g_geom.clockAreaX, g_geom.clockAreaW,
                  g_geom.yClock1, 0);
      if (!clk2.empty())
        drawAligned(0, clk2.c_str(), g_geom.clockAreaX, g_geom.clockAreaW,
                    g_geom.yClock2, 0);
    }
  }

  if (g_cfg.showDate) {
    const int extraDate = Scale(g_cfg.letterSpacing);
    drawAligned(1, dateStr.c_str(), g_geom.dateAreaX, g_geom.dateAreaW,
                g_geom.yDate, extraDate);
    if (g_cfg.layoutStyle == kLayoutHero && !subDateStr.empty()) {
      drawAligned(4, subDateStr.c_str(), g_geom.dateAreaX, g_geom.dateAreaW,
                  g_geom.ySubDate, extraDate / 2);
    }
  }

  if (g_geom.hasDivider) {
    FillRect(dc, &g_geom.divRect, (HBRUSH)GetStockObject(WHITE_BRUSH));
  }

  if (g_geom.hasWeather) {
    drawAt(2, tempStr.c_str(), g_geom.tempX, g_geom.tempY, 0);
    const int nActual = (int)detLines.size();
    if (nActual > 0 && g_geom.rightW > 0) {
      const int actualH =
          nActual * g_th[3] + (nActual - 1) * g_geom.detailGap;
      const int y0 = g_geom.yBlock + (g_geom.blockH - actualH) / 2;
      for (int i = 0; i < nActual; ++i) {
        drawAt(3, detLines[i].c_str(), g_geom.detailX,
               y0 + i * (g_th[3] + g_geom.detailGap), 0);
      }
    }
  }

  if (g_cfg.useSeg7) {
    auto drawSegLine = [&](const std::wstring& s, int y) {
      if (s.empty()) return;
      const int totalW = MeasureClockText(dc, s.c_str());
      int x = AlignX(g_geom.clockAreaX, g_geom.clockAreaW, totalW,
                     g_geom.effAlign);
      const int sh = g_th[0];
      const int dw = Seg7DigitW(sh);
      const int cw = Seg7ColonW(sh);
      const int gap = Seg7Gap(sh);

      int curX = x;
      bool prevGlyph = false;
      for (size_t i = 0; i < s.size(); ++i) {
        const wchar_t c = s[i];
        if (c >= L'0' && c <= L'9') {
          if (prevGlyph) curX += gap;
          curX += dw;
          prevGlyph = true;
        } else if (c == L':') {
          if (prevGlyph) curX += gap;
          curX += cw;
          prevGlyph = true;
        } else if (c == L' ') {
          curX += gap * 2;
          prevGlyph = false;
        } else {
          TEXTMETRICW tm{};
          HGDIOBJ old = SelectObject(dc, g_fonts[0]);
          GetTextMetricsW(dc, &tm);
          SelectObject(dc, old);
          const int sy = y + std::max(0, sh - (int)tm.tmHeight);
          drawAt(0, s.c_str() + i, curX, sy, 0);
          break;
        }
      }
      GdiFlush();

      curX = x;
      prevGlyph = false;
      for (size_t i = 0; i < s.size(); ++i) {
        const wchar_t c = s[i];
        if (c >= L'0' && c <= L'9') {
          if (prevGlyph) curX += gap;
          DrawSeg7GlyphToPx(px, w, h, curX, y, dw, sh, c);
          curX += dw;
          prevGlyph = true;
        } else if (c == L':') {
          if (prevGlyph) curX += gap;
          DrawSeg7GlyphToPx(px, w, h, curX, y, cw, sh, c);
          curX += cw;
          prevGlyph = true;
        } else if (c == L' ') {
          curX += gap * 2;
          prevGlyph = false;
        } else {
          break;
        }
      }
    };

    drawSegLine(clk0, g_geom.yClock0);
    if (g_cfg.layoutStyle == kLayoutStacked) {
      drawSegLine(clk1, g_geom.yClock1);
      if (!clk2.empty()) drawSegLine(clk2, g_geom.yClock2);
    }
  } else {
    GdiFlush();
  }

  RECT tints[3];
  COLORREF cols[3];
  int nTints = 0;
  if (g_geom.hasDivider) {
    tints[nTints] = g_geom.divRect;
    cols[nTints] = g_detailColor;
    ++nTints;
  }
  if (g_geom.hasWeather) {
    if (g_geom.rightW > 0) {
      tints[nTints] = g_geom.detailRect;
      cols[nTints] = g_detailColor;
      ++nTints;
    }
    if (g_weather.state != 1) {
      tints[nTints] = g_geom.tempRect;
      cols[nTints] = g_detailColor;
      ++nTints;
    } else if (g_cfg.colorTemp) {
      tints[nTints] = g_geom.tempRect;
      cols[nTints] = TempColor(g_weather.temp);
      ++nTints;
    }
  }
  CompositePixels(px, w, h, g_cfg.color, tints, cols, nTints);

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

  CompositeBackdrop(px, w, h);

  if (g_dragging) {
    const uint32_t bg = 0x50000000u;
    const uint32_t edge = 0xC0C0C0C0u;
    const bool snapped = g_snapX || g_snapY;
    const int bt = std::max(1, Scale(1));
    const int gt = std::max(1, Scale(2));
    const int gx0 = w / 2 - gt / 2, gy0 = h / 2 - gt / 2;
    for (int y = 0; y < h; ++y) {
      uint32_t* row = px + (size_t)y * w;
      for (int x = 0; x < w; ++x) {
        const bool onEdge = x < bt || y < bt || x >= w - bt || y >= h - bt;
        const bool onGuide = (g_snapX && x >= gx0 && x < gx0 + gt) ||
                             (g_snapY && y >= gy0 && y < gy0 + gt);
        const uint32_t base = onGuide ? kSnapColor
                              : onEdge ? (snapped ? kSnapColor : edge)
                                       : bg;
        row[x] = OverPx(base, row[x]);
      }
    }
  }

  const BYTE alpha =
      g_dragging ? (BYTE)255 : (BYTE)MulDiv(g_cfg.opacity, 255, 100);
  SIZE sz{w, h};
  BLENDFUNCTION bf{AC_SRC_OVER, 0, alpha, AC_SRC_ALPHA};
  POINT src{0, 0};
  BOOL ulw = UpdateLayeredWindow(g_clock, nullptr, nullptr, &sz, dc, &src, 0,
                                 &bf, ULW_ALPHA);
  if (!ulw) Wh_Log(L"UpdateLayeredWindow failed: %lu", GetLastError());
}

// ------------------------------------------------------------------ timer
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
  if (FindWindowExW(h, nullptr, L"SHELLDLL_DefView", nullptr)) {
    *reinterpret_cast<HWND*>(lp) = h;
    return FALSE;
  }
  return TRUE;
}

static HWND FindHost(HWND* after, bool spawn) {
  *after = HWND_TOP;
  HWND progman = FindWindowW(L"Progman", nullptr);
  if (!progman) return nullptr;
  HWND dv = FindWindowExW(progman, nullptr, L"SHELLDLL_DefView", nullptr);
  if (dv) return dv;
  if (spawn) {
    DWORD_PTR res = 0;
    SendMessageTimeoutW(progman, 0x052C, 0xD, 1, SMTO_NORMAL, 1000, &res);
  }
  HWND w = nullptr;
  EnumWindows(FindWorkerProc, reinterpret_cast<LPARAM>(&w));
  return w;
}

static void DestroyClock() {
  g_dragging = false;
  g_dragEnding = false;
  g_dragMoved = false;
  g_movePending = false;
  g_snapX = g_snapY = false;
  if (g_clock) {
    HWND c = g_clock;
    g_clock = nullptr;
    DestroyWindow(c);
  }
  g_parent = nullptr;
  g_failedHost = nullptr;
}

static void CenterPos(int& cx, int& cy) {
  cx = g_work.left +
       std::max(0, ((int)(g_work.right - g_work.left) - g_w) / 2);
  cy = g_work.top +
       std::max(0, ((int)(g_work.bottom - g_work.top) - g_h) / 2);
}

static void Rebuild() {
  DestroyClock();
  const auto mons = EnumMonitors();
  g_topoHash = ComputeMonitorTopologyHash(mons);

  bool fellBack = false;
  const MonEntry target = ResolveTargetMonitor(mons, fellBack);
  g_activeMon = target.handle;
  g_activeMonHash = target.devHash;
  g_activeMonIdx = target.index;
  g_dpi = target.dpi;
  g_mon = target.rcMonitor;
  g_work = target.rcWork;

  const int mx = Scale(g_cfg.marginX);
  const int my = Scale(g_cfg.marginY);
  const bool center = g_cfg.anchor == 4;
  const bool custom = g_cfg.anchor == 5;

  Layout(g_work.right - g_work.left - ((center || custom) ? 0 : mx * 2));

  int sx = g_work.left + mx;
  int sy = g_work.top + my;
  if (g_cfg.anchor == 1 || g_cfg.anchor == 3) sx = g_work.right - g_w - mx;
  if (g_cfg.anchor == 2 || g_cfg.anchor == 3) sy = g_work.bottom - g_h - my;
  if (center) {
    sx = g_work.left + ((g_work.right - g_work.left) - g_w) / 2;
    sy = g_work.top + ((g_work.bottom - g_work.top) - g_h) / 2;
  }
  if (custom) {
    const int dx = Wh_GetIntValue(L"dragX", -1);
    const int dy = Wh_GetIntValue(L"dragY", -1);
    if (dx >= 0 && dy >= 0) {
      sx = g_work.left + Scale(dx);
      sy = g_work.top + Scale(dy);
    }
    int cx = 0, cy = 0;
    CenterPos(cx, cy);
    if (Wh_GetIntValue(L"dragSnapX", 0) != 0) sx = cx;
    if (Wh_GetIntValue(L"dragSnapY", 0) != 0) sy = cy;
    sx = std::clamp(sx, (int)g_work.left,
                    std::max((int)g_work.left, (int)g_work.right - g_w));
    sy = std::clamp(sy, (int)g_work.top,
                    std::max((int)g_work.top, (int)g_work.bottom - g_h));
  }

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
  g_failedHost = (worker && !g_parent) ? worker : nullptr;
  if (!g_parent) {
    SetWindowPos(g_clock, HWND_BOTTOM, sx, sy, g_w, g_h,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
  }
  g_lastStamp = -1;
  Wh_Log(L"mon=%d (fallback=%d) dpi=%d work=(%ld,%ld,%ld,%ld) pos=(%d,%d) size=%dx%d",
         g_activeMonIdx + 1, (int)fellBack, g_dpi, g_work.left, g_work.top,
         g_work.right, g_work.bottom, sx, sy, g_w, g_h);
  Tick(true);
}

static void Keep(HWND ctl) {
  ++g_keepTick;

  const int nowEpoch = NowEpoch2000();
  if (g_lastKeepEpoch > 0 && (nowEpoch - g_lastKeepEpoch) > 60) {
    Wh_Log(L"Wall-clock jump detected (%ds); syncing clock & scheduling weather refresh",
           nowEpoch - g_lastKeepEpoch);
    g_lastStamp = -1;
    Tick(true);
    ArmClock(ctl);
    if (g_cfg.showWeather && !g_cfg.city.empty())
      SetTimer(ctl, T_WAKE_WEATHER, 6000, nullptr);
  }
  g_lastKeepEpoch = nowEpoch;

  // Detect any monitor plug/unplug, resolution/work-area shift, or DPI change.
  const auto mons = EnumMonitors();
  const uint64_t topo = ComputeMonitorTopologyHash(mons);

  if (!g_clock || !IsWindow(g_clock) || topo != g_topoHash ||
      (g_parent && !IsWindow(g_parent))) {
    if (!g_dragging) {
      Rebuild();
      return;
    }
  }

  if (!g_parent) {
    if (g_failedHost && !IsWindow(g_failedHost)) g_failedHost = nullptr;
    if (!g_failedHost) {
      HWND a = HWND_TOP;
      if (FindHost(&a, false)) {
        Rebuild();
        return;
      }
    }
  }

  if (g_keepTick % kKeepSlowEvery == 0) {
    HWND after = HWND_TOP;
    const HWND worker = FindHost(&after, false);
    if ((g_parent && worker != g_parent) ||
        (!g_parent && worker && worker != g_failedHost)) {
      Rebuild();
      return;
    }
    if (g_clock)
      SetWindowPos(g_clock, HWND_TOP, 0, 0, 0, 0,
                   SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
  }
}

static void MoveClockTo(int sx, int sy) {
  if (!g_clock) return;
  POINT p{sx, sy};
  if (g_parent) ScreenToClient(g_parent, &p);
  SetWindowPos(g_clock, nullptr, p.x, p.y, 0, 0,
               SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
}

static void SaveDragPos() {
  RECT wr{};
  if (!g_clock || !g_dragMoved || !GetWindowRect(g_clock, &wr)) return;
  Wh_SetIntValue(L"dragX", MulDiv((int)(wr.left - g_work.left), 96, g_dpi));
  Wh_SetIntValue(L"dragY", MulDiv((int)(wr.top - g_work.top), 96, g_dpi));
  Wh_SetIntValue(L"dragSnapX", g_snapX ? 1 : 0);
  Wh_SetIntValue(L"dragSnapY", g_snapY ? 1 : 0);
  if (g_activeMonHash != 0) Wh_SetIntValue(L"dragMonHash", g_activeMonHash);
}

// ------------------------------------------------------ Ctrl+Alt + drag
static bool ModifiersHeld() {
  return (GetAsyncKeyState(VK_CONTROL) & 0x8000) &&
         (GetAsyncKeyState(VK_MENU) & 0x8000);
}

static bool PointOnDesktop(POINT pt) {
  HWND h = WindowFromPoint(pt);
  if (!h) return false;
  if (h == g_clock || (g_parent && (h == g_parent || IsChild(g_parent, h))))
    return true;
  wchar_t cls[32] = {};
  GetClassNameW(GetAncestor(h, GA_ROOT), cls, (int)ARRAYSIZE(cls));
  return !wcscmp(cls, L"Progman") || !wcscmp(cls, L"WorkerW");
}

static bool PointOnWidget(POINT pt) {
  RECT r{};
  return g_clock && GetWindowRect(g_clock, &r) && PtInRect(&r, pt) &&
         PointOnDesktop(pt);
}

static void StartDrag(POINT pt) {
  RECT r{};
  if (!g_clock || !GetWindowRect(g_clock, &r)) return;
  g_dragDX = pt.x - r.left;
  g_dragDY = pt.y - r.top;
  g_dragPt = pt;
  g_dragging = true;
  g_dragEnding = false;
  g_dragMoved = false;
  if (HWND ctl = g_ctl.load()) PostMessageW(ctl, WM_DRAGSTART, 0, 0);
}

static void DragTo(POINT pt, bool renderOnSnap = true) {
  HMONITOR targetMon = MonitorFromPoint(pt, MONITOR_DEFAULTTONEAREST);
  MONITORINFOEXW mi{};
  mi.cbSize = sizeof(mi);
  if (targetMon && GetMonitorInfoW(targetMon, &mi)) {
    const int newDpi = QueryMonitorDpi(targetMon);
    if (targetMon != g_activeMon) {
      g_activeMon = targetMon;
      g_activeMonHash = HashWideStr(mi.szDevice);
      g_mon = mi.rcMonitor;
      g_work = mi.rcWork;
      g_dragMoved = true;
    }
    if (newDpi != g_dpi) {
      g_dragDX = MulDiv(g_dragDX, newDpi, g_dpi);
      g_dragDY = MulDiv(g_dragDY, newDpi, g_dpi);
      g_dpi = newDpi;
      Layout(g_work.right - g_work.left);
      if (g_clock) {
        SetWindowPos(g_clock, nullptr, 0, 0, g_w, g_h,
                     SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
      }
      g_dragMoved = true;
      if (renderOnSnap) Render();
    }
  }

  const int minX = (int)g_work.left;
  const int maxX = std::max(minX, (int)g_work.right - g_w);
  const int minY = (int)g_work.top;
  const int maxY = std::max(minY, (int)g_work.bottom - g_h);

  int nx = std::clamp((int)pt.x - g_dragDX, minX, maxX);
  int ny = std::clamp((int)pt.y - g_dragDY, minY, maxY);

  int cx = 0, cy = 0;
  CenterPos(cx, cy);
  const int cThr = std::max(1, Scale(kSnapCenterPx));
  const int eThr = std::max(1, Scale(kSnapEdgePx));

  const bool snapX = std::abs(nx - cx) <= cThr;
  const bool snapY = std::abs(ny - cy) <= cThr;
  if (snapX) {
    nx = cx;
  } else if (std::abs(nx - minX) <= eThr) {
    nx = minX;
  } else if (std::abs(nx - maxX) <= eThr) {
    nx = maxX;
  }

  if (snapY) {
    ny = cy;
  } else if (std::abs(ny - minY) <= eThr) {
    ny = minY;
  } else if (std::abs(ny - maxY) <= eThr) {
    ny = maxY;
  }

  RECT cur{};
  if (g_clock && GetWindowRect(g_clock, &cur) &&
      (cur.left != nx || cur.top != ny)) {
    g_dragMoved = true;
    MoveClockTo(nx, ny);
  }
  if (snapX != g_snapX || snapY != g_snapY) {
    g_snapX = snapX;
    g_snapY = snapY;
    if (renderOnSnap) Render();
  }
}

static LRESULT CALLBACK MouseHookProc(int code, WPARAM wp, LPARAM lp) {
  if (code == HC_ACTION && g_clock && DragActive()) {
    const MSLLHOOKSTRUCT* ms = reinterpret_cast<const MSLLHOOKSTRUCT*>(lp);
    if (wp == WM_LBUTTONDOWN) {
      const bool lostDrag = g_dragging;
      g_dragging = false;
      if (ModifiersHeld() && PointOnWidget(ms->pt)) {
        StartDrag(ms->pt);
        if (g_dragging) return 1;
      } else if (lostDrag) {
        if (HWND ctl = g_ctl.load()) PostMessageW(ctl, WM_DRAGSTART, 0, 0);
      }
    } else if (wp == WM_MOUSEMOVE) {
      if (g_dragging) {
        g_dragPt = ms->pt;
        if (!g_movePending) {
          g_movePending = true;
          if (HWND ctl = g_ctl.load()) PostMessageW(ctl, WM_DRAGMOVE, 0, 0);
          else g_movePending = false;
        }
      }
    } else if (wp == WM_LBUTTONUP) {
      if (g_dragging) {
        g_dragEndPt = ms->pt;
        g_dragging = false;
        g_dragEnding = true;
        if (HWND ctl = g_ctl.load()) PostMessageW(ctl, WM_DRAGEND, 0, 0);
        else g_dragEnding = false;
        return 1;
      }
    }
  }
  return CallNextHookEx(nullptr, code, wp, lp);
}

static void RemoveMouseHook() {
  if (g_mouseHook) {
    UnhookWindowsHookEx(g_mouseHook);
    g_mouseHook = nullptr;
  }
}

static void UpdateMouseHook() {
  if (DragActive()) {
    if (!g_mouseHook) {
      g_mouseHook = SetWindowsHookExW(WH_MOUSE_LL, MouseHookProc, g_hinst, 0);
      if (!g_mouseHook)
        Wh_Log(L"SetWindowsHookEx(WH_MOUSE_LL) failed: %lu", GetLastError());
    }
  } else {
    RemoveMouseHook();
  }
}

static void RefreshMouseHook() {
  if (!g_mouseHook || g_dragging) return;
  RemoveMouseHook();
  UpdateMouseHook();
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
  switch (msg) {
    case WM_TIMER:
      if (wp == T_CLOCK) {
        Tick(false);
        ArmClock(hwnd);
      } else if (wp == T_KEEP) {
        Keep(hwnd);
        if (g_keepTick % kKeepSlowEvery == 0) RefreshMouseHook();
      } else if (wp == T_WEATHER) {
        StartFetch();
      } else if (wp == T_WAKE_WEATHER) {
        KillTimer(hwnd, T_WAKE_WEATHER);
        StartFetch();
      }
      return 0;
    case WM_WEATHER: {
      Weather w{};
      bool fresh = false;
      AcquireSRWLockExclusive(&g_resLock);
      if (g_resFresh) {
        w = g_res;
        g_resFresh = false;
        fresh = true;
      }
      ReleaseSRWLockExclusive(&g_resLock);
      if (!fresh || w.gen != g_gen) return 0;

      const int prevState = g_weather.state;
      if (w.state == 1) {
        g_weather = w;
        SaveWeatherCache(g_cfg.city, g_weather);
      } else if (w.state == 3 || g_weather.state != 1) {
        g_weather.state = w.state;
      }

      SetTimer(hwnd, T_WEATHER,
               w.state == 2 ? 60000 : (UINT)g_cfg.refreshMin * 60000, nullptr);

      if ((prevState == 1) != (g_weather.state == 1) &&
          CountEnabledDetailLines() == 0) {
        Rebuild();
      } else {
        Render();
      }
      return 0;
    }
    case WM_SETTINGS: {
      const std::wstring prevCity = g_cfg.city;
      const bool prevShowWeather = g_cfg.showWeather;
      const int prevShadowStyle = g_cfg.shadowStyle;
      const int prevShadowStr = g_cfg.shadowStrength;
      const int prevMonitor = g_cfg.monitor;

      LoadCfg();
      UpdateMouseHook();

      if (g_cfg.monitor != prevMonitor) {
        Wh_SetIntValue(L"dragMonHash", 0);
      }

      if (g_cfg.shadowStyle != prevShadowStyle ||
          g_cfg.shadowStrength != prevShadowStr) {
        g_iconKind = kIconNone;
      }

      const bool cityChanged = (g_cfg.city != prevCity);
      const bool needFetch =
          g_cfg.showWeather && !g_cfg.city.empty() &&
          (cityChanged || !prevShowWeather || g_weather.state != 1);

      if (cityChanged || !g_cfg.showWeather) {
        ++g_gen;
        g_weather = Weather{};
        if (!g_cfg.showWeather) {
          g_weather.state = 0;
        } else if (g_cfg.city.empty()) {
          g_weather.state = 4;
        } else if (!LoadWeatherCache(g_cfg.city, g_weather)) {
          g_weather.state = 0;
        }
      } else if (g_cfg.showWeather && g_weather.state != 1) {
        if (g_cfg.city.empty()) {
          g_weather.state = 4;
        } else if (!LoadWeatherCache(g_cfg.city, g_weather)) {
          g_weather.state = 0;
        }
      }

      Rebuild();

      KillTimer(hwnd, T_WAKE_WEATHER);
      if (g_cfg.showWeather && !g_cfg.city.empty()) {
        if (needFetch) {
          if (StartWorker()) {
            StartFetch();
          } else if (g_weather.state != 1) {
            g_weather.state = 2;
            Render();
          }
        }
        SetTimer(hwnd, T_WEATHER, (UINT)g_cfg.refreshMin * 60000, nullptr);
      } else {
        KillTimer(hwnd, T_WEATHER);
      }
      ArmClock(hwnd);
      return 0;
    }
    case WM_SHUTDOWN:
      KillTimer(hwnd, T_CLOCK);
      KillTimer(hwnd, T_KEEP);
      KillTimer(hwnd, T_WEATHER);
      KillTimer(hwnd, T_WAKE_WEATHER);
      RemoveMouseHook();
      DestroyClock();
      DestroyWindow(hwnd);
      return 0;
    case WM_DRAGSTART:
      if (g_dragging) {
        g_snapX = Wh_GetIntValue(L"dragSnapX", 0) != 0;
        g_snapY = Wh_GetIntValue(L"dragSnapY", 0) != 0;
      }
      Render();
      return 0;
    case WM_DRAGMOVE:
      g_movePending = false;
      if (g_dragging) DragTo(g_dragPt);
      return 0;
    case WM_DRAGEND:
      if (!g_dragEnding) return 0;
      g_dragEnding = false;
      if (!g_dragging && DragActive()) {
        DragTo(g_dragEndPt, false);
        SaveDragPos();
        Render();
      }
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
  for (int i = 0; i <= 255 * 255; ++i) g_div255[i] = (uint8_t)(i / 255);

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
    g_lastKeepEpoch = NowEpoch2000();
    if (!g_cfg.showWeather) {
      g_weather.state = 0;
    } else if (g_cfg.city.empty()) {
      g_weather.state = 4;
    } else if (!LoadWeatherCache(g_cfg.city, g_weather)) {
      g_weather.state = 0;
    }
    Rebuild();
    UpdateMouseHook();
    ArmClock(ctl);
    SetTimer(ctl, T_KEEP, 3000, nullptr);
    if (g_cfg.showWeather && !g_cfg.city.empty()) {
      if (StartWorker()) {
        StartFetch();
      } else if (g_weather.state != 1) {
        g_weather.state = 2;
        Render();
      }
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
  FreeSegSs();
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
  if (WaitForSingleObject(g_ready, 15000) != WAIT_OBJECT_0) {
    Wh_Log(L"UI thread did not start in time");
    return FALSE;
  }
  CloseHandle(g_ready);
  g_ready = nullptr;
  if (!g_startOk) {
    WaitForSingleObject(g_thread, 10000);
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
    WaitForSingleObject(g_thread, 10000);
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

    IMAGE_DOS_HEADER* dosHeader = (IMAGE_DOS_HEADER*)GetModuleHandle(nullptr);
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
      LPSTARTUPINFOW lpStartupInfo, LPPROCESS_INFORMATION lpProcessInformation,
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
