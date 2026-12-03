// config.h — tunables + persisted settings for smooly.
#pragma once
#include <string>
#include <vector>

struct Config {
    int enabled      = 1;   // master on/off
    int smoothness   = 3;   // 0=Off 1=Low 2=Medium 3=High 4=Very High 5=Buttery
    int speed        = 1;   // 0=Low 1=Medium 2=High         (distance per notch)
    int accel        = 2;   // 0=Off 1=Low 2=Medium 3=High   (builds with sustained scrolling)
    int reverse      = 0;   // natural (reversed) vertical direction
    int horizontal   = 1;   // smooth the horizontal (tilt) wheel too
    int shiftHoriz   = 1;   // Shift + vertical wheel scrolls horizontally
    int hspeed       = 1;   // horizontal scroll speed: 0=Slow 1=Medium 2=Fast
    int ctrlTurbo    = 0;   // legacy: migrated into modCtrl on load, no longer read by the engine
    int modCtrl      = 0;   // Ctrl + wheel  : index into kModActions
    int modAlt       = 0;   // Alt + wheel   : index into kModActions
    int gestures     = 0;   // Shift/Alt/Alt+Shift + click selection gestures
    int shake        = 1;   // shake the mouse to locate: cursor grows big
    int startup      = 0;   // launch with Windows
    int autoUpdate   = 1;   // check GitHub for a newer release shortly after launch
    std::wstring theme;     // cursor theme name ("" / "Windows Default" = system default)
    int size         = 1;   // cursor size: 0=Small 1=Regular 2=Large 3=Extra-Large
    int pointerSpeed = 0;   // OS pointer speed 1..20 (0 = leave the system value alone)
    int noAccel      = 0;   // disable "enhance pointer precision" (linear movement)
    // Executables (bare file name, lower-cased, e.g. "valorant.exe") that smooly leaves
    // completely alone — no smoothing, no button remaps. Games and anything with its own
    // raw-input handling want the untouched hardware wheel.
    std::vector<std::wstring> exclude;

    // Advanced settings (persisted under [advanced] in config.ini).
    int touchpadBypass    = 1; // 1 = pass precision touchpad wheel events through untouched
    int reverseHoriz      = 0; // 1 = invert horizontal (tilt / Shift / Alt) scroll direction
    int frameHz           = 1; // 0=60Hz, 1=120Hz, 2=144Hz, 3=240Hz
    int notchCap          = 1; // 0=4, 1=9, 2=18 queued notch equivalents
    int dragInertia       = 1; // 1 = coast after releasing Scroll/Grab drag
    int dragInvert        = 0; // 1 = invert Scroll/Grab drag-pan direction
    int dragThreshold     = 0; // 0=6px, 1=12px, 2=20px drag engagement deadzone
    int clickWindow       = 1; // 0=180ms, 1=260ms, 2=380ms double/triple click window
    int holdDelay         = 1; // 0=160ms, 1=220ms, 2=350ms hold trigger delay
    int shakeFactor       = 2; // 0=1.8x, 1=2.4x, 2=2.9x, 3=3.5x, 4=4.5x
    int shakeMinDx        = 1; // 0=3px, 1=6px, 2=12px, 3=20px
    int shakeWindowMs     = 1; // 0=350ms, 1=600ms, 2=850ms, 3=1100ms
    int shakeMinReversals = 1; // 0=4, 1=6, 2=8, 3=10
    int shakeHoldMs       = 1; // 0=50ms, 1=100ms, 2=250ms, 3=500ms, 4=1000ms
    int shakeGrowRate     = 1; // 0=10/s, 1=22/s, 2=35/s, 3=50/s
    int shakeShrinkRate   = 1; // 0=6/s, 1=15/s, 2=25/s, 3=40/s
    int hotkey            = 1; // 1 = register global Ctrl+Alt+S settings shortcut
};

template <typename T, size_t N>
inline T cfgPick(const T (&arr)[N], int idx, int defIdx) {
    if (idx >= 0 && idx < (int)N) return arr[idx];
    return arr[defIdx];
}

static const int kMaxExclusions = 16;  // the page grows to fit, then scrolls (see ShowPage)

// A dynamically-registered mouse button and the actions bound to its triggers.
//   button: 3 = Middle, 4 = Back (X1), 5 = Forward (X2)
// keyC/keyD/keyH hold a captured shortcut (packed: (mods<<8)|vk) used when the
// matching Click/Double/Hold action is "Keyboard shortcut".
struct BtnMap {
    int button = 0;
    int click = 0, dbl = 0, tri = 0, hold = 0, scroll = 0, drag = 0;
    int keyC = 0, keyD = 0, keyT = 0, keyH = 0;      // captured combo when action = Keyboard shortcut
    std::wstring txtC, txtD, txtT, txtH;             // text to type when action = Type text
    int gU = 0, gD = 0, gL = 0, gR = 0;              // gesture direction actions (when drag = Gesture)
};

// Actions for Click / Double-Click / Hold.  7 captures a key combo, 8 types a string.
//   0 Default (keep native) · 1 Middle · 2 Copy · 3 Paste · 4 Back · 5 Forward · 6 None (do nothing) · 7 Keyboard shortcut · 8 Type text
static const wchar_t* const kButtonActions[9] = {
    L"Default", L"Middle click", L"Copy", L"Paste", L"Back", L"Forward", L"None", L"Keyboard shortcut", L"Type text"
};
// Action while the button is held and the wheel is turned (Click and Scroll).
//   0 None · 1 Horizontal scroll · 2 Zoom (Ctrl+wheel) · 3 Fast (swift) scroll
static const wchar_t* const kScrollActions[4] = { L"None", L"Horizontal scroll", L"Zoom", L"Fast scroll" };
// Action while the button is held and the mouse is dragged (Click and Drag).
//   0 None · 1 Scroll (pan) · 2 Grab · 3 Switch desktop · 4 Task View · 5 Navigate · 6 Precision · 7 Gesture
static const wchar_t* const kDragActions[8] = { L"None", L"Scroll (drag to pan)", L"Grab (hand pan)", L"Switch desktop", L"Task View", L"Navigate (back/forward)", L"Precision (slow pointer)", L"Gesture (flick)" };

// Actions a gesture direction (Up/Down/Left/Right) can trigger. A curated system
// set — no per-direction key capture needed (keeps the UI simple).
static const wchar_t* const kGestureActions[] = {
    L"None", L"Back", L"Forward", L"Desktop left", L"Desktop right", L"Task View",
    L"Show desktop", L"Next track", L"Previous track", L"Play / Pause",
    L"Volume up", L"Volume down", L"Copy", L"Paste", L"Middle click"
};
static const int kNumGestureActions = 15;

// What holding a modifier does to the wheel (Modifier Keys page). "Native" leaves the
// modifier's own meaning intact — Ctrl+wheel keeps zooming, Alt+wheel keeps whatever the
// app does with it — because overriding those by default would break muscle memory.
//   0 Native · 1 Turbo · 2 Precise · 3 Horizontal
static const wchar_t* const kModActions[4] = { L"Native (app decides)", L"Turbo — scroll far", L"Precise — scroll slowly", L"Scroll sideways" };
static const int kNumModActions = 4;
static const double kPreciseFactor = 0.30;   // wheel distance multiplier for "Precise"

static const int    kGestureMinPx   = 24;    // min net travel (px) for a flick to register
static const double kPrecisionFactor = 0.35; // OS pointer speed multiplier while a Precision button is held

static const int kHoldMs   = 220;   // press longer than this = Hold gesture
static const int kDblMs    = 260;   // second click within this = Double-Click
static const int kDragPx     = 6;   // movement past this while held = a drag
static const int kDeskPx     = 180; // horizontal drag per desktop switch
static const int kNavPx      = 120; // horizontal drag per back/forward navigation
static const int kSwiftMul   = 4;   // Fast (swift) scroll distance multiplier

// Drag-to-scroll (pan/grab) feel — routes through the smooth engine, MMF-style.
static const double kDragPanUnits  = 2.2;   // wheel units emitted per pixel of drag (~content vs hand speed)
static const double kDragGlideMs   = 16.0;  // SHORT cruise while dragging — tight tracking, no lag balloon
static const double kInertiaMinVel = 1.2;   // min release speed (units/ms) to start a coast
static const double kInertiaCap    = 4000.0;// max coast distance (wheel units)
static const int    kTouchpadWindowMs = 150; // after touchpad activity, pass wheel through untouched this long

// Cursor sizes. Regular/Large/Extra-Large are bundled folders; "Small" has no
// folder and is produced by runtime-downscaling. kSizeScale is the scale applied
// when there's no native folder for the chosen size (always for Small, and for
// every non-Regular size of the bare Windows scheme).
static const wchar_t* const kSizeNames[4] = { L"Small", L"Regular", L"Large", L"Extra-Large" };
static const double         kSizeScale[4] = { 0.72,     1.0,        1.4,      1.85 };

// Shake-to-locate: detect rapid back-and-forth wiggling and grow the cursor.
static const double kShakeFactor       = 2.9;   // how many times bigger the cursor gets
static const int    kShakeMinDx        = 6;     // px of horizontal travel that counts as a move
static const int    kShakeWindowMs     = 600;   // reversals must land within this window
static const int    kShakeMinReversals = 6;     // direction flips needed to trigger
static const int    kShakeHoldMs       = 100;   // stay big this long after the last wiggle
static const double kShakeGrowRate     = 22.0;  // ease-in speed of the zoom (per second)
static const double kShakeShrinkRate   = 15.0;  // ease-out speed back to normal (per second)

// ---- scroll physics: the Mac Mouse Fix "HybridCurve" model ------------------
// A notch first CRUISES at a constant speed (MMF's linear "base curve"), then hands
// off to a physical DRAG curve
//        v'(t) = -a · v(t)^b
// that decays to a stop. The cruise gives an immediate, controlled response; the
// drag tail is what makes the glide read as real momentum rather than a timed
// animation landing on a mark — that asymptotic tail is the thing a fixed-duration
// ease can never reproduce, and it is the core of how MMF feels.
//
// The split is chosen per notch so the two phases together cover exactly the owed
// distance: cruise pays (D - dragDistance(v)), then drag pays the rest.
//
// Constants are ported from Mac Mouse Fix's ScrollConfig.swift, which works in px/s.
// Converting to smooly's units/ms (120 wheel units = one notch, ~2 units per pixel):
//        a_ms = a_px · 500^(b-1) / 1000        v_ms = v_px · 0.002
// e.g. MMF's most-used pair (dragCoefficient 15, dragExponent 1.05) -> a_ms 0.0205.
//   0 Off · 1 Low · 2 Medium · 3 High · 4 Very High · 5 Buttery
static const double kBaseMsBySmoothness[6] = { 0.0, 90.0,   140.0,  190.0,  220.0,   260.0   };
static const double kDragExp[6]            = { 1.0, 1.05,   1.05,   1.00,   0.90,    0.70    };
static const double kDragCoef[6]           = { 0.0, 0.0205, 0.0205, 0.0170, 0.01343, 0.00620 };
// Speed below which the curve is considered stopped (units/ms). A sub-linear
// exponent decays very slowly at the tail, so the gentler levels need this floor
// to actually settle; the snappier levels use a higher one to cut the tail short.
static const double kDragStop[6]           = { 0.0, 0.15,   0.10,   0.06,   0.06,    0.06    };

// Drag-to-scroll (pan/grab) uses the same machinery with a much heavier drag, so
// the content stays glued to the hand instead of floating behind it.
static const double kDragPanA  = 0.08;
static const double kDragPanB  = 1.0;
static const double kDragPanVs = 0.30;

// Base scroll distance per physical notch (a native notch is 120 units).
static const double kStepBySpeed[3] = { 90.0, 150.0, 240.0 };

// Horizontal scroll speed multiplier (tilt wheel + Shift+wheel). Horizontal tends
// to feel slow, so even "Slow" is 1:1 and the default steps it up.
static const wchar_t* const kHSpeedNames[3] = { L"Slow", L"Medium", L"Fast" };
static const double         kHSpeedMul[3]   = { 1.0, 1.8, 3.0 };

// Acceleration builds with *sustained* fast scrolling rather than reacting to a
// single notch, so a short quick flick no longer overshoots. A per-axis counter
// rises with each notch and decays over time; the boost ramps in with it.
//   accel level -> extra multiplier at full ramp (Off/Low/Medium/High)
static const double kAccelByLevel[4] = { 0.0, 0.8, 1.6, 2.6 };
static const double kAccelRamp   = 5.0;    // rapid notches needed to reach full boost
static const double kAccelDecay  = 5.0;    // per-second decay of the built-up scroll rate
static const double kTurboFactor = 3.0;    // Ctrl-scroll distance multiplier

static const double kMaxNotchStack = 9.0;  // owed-distance ceiling, in notch-equivalents
static const int    kFrameHz       = 120;  // animation frame rate

// Preset tables for Advanced Settings dropdowns (defaults match the constants above).
static const wchar_t* const kFrameHzNames[4]      = { L"60 Hz (Power saver)", L"120 Hz (Default)", L"144 Hz", L"240 Hz" };
static const int            kFrameHzVals[4]       = { 60, 120, 144, 240 };

static const wchar_t* const kNotchCapNames[3]     = { L"Tight (4 notches)", L"Default (9 notches)", L"Long (18 notches)" };
static const double         kNotchCapVals[3]      = { 4.0, 9.0, 18.0 };

static const wchar_t* const kDragPxNames[3]       = { L"Default (6 px)", L"Medium (12 px)", L"Firm (20 px)" };
static const int            kDragPxVals[3]        = { 6, 12, 20 };

static const wchar_t* const kClickWinNames[3]     = { L"Fast (180 ms)", L"Default (260 ms)", L"Relaxed (380 ms)" };
static const int            kClickWinVals[3]      = { 180, 260, 380 };

static const wchar_t* const kHoldDelayNames[3]    = { L"Fast (160 ms)", L"Default (220 ms)", L"Relaxed (350 ms)" };
static const int            kHoldDelayVals[3]     = { 160, 220, 350 };

static const wchar_t* const kShakeFactorNames[5]  = { L"1.8\u00D7", L"2.4\u00D7", L"2.9\u00D7 (Default)", L"3.5\u00D7", L"4.5\u00D7" };
static const double         kShakeFactorVals[5]   = { 1.8, 2.4, 2.9, 3.5, 4.5 };

static const wchar_t* const kShakeMinDxNames[4]   = { L"3 px (Sensitive)", L"6 px (Default)", L"12 px", L"20 px (Firm)" };
static const int            kShakeMinDxVals[4]    = { 3, 6, 12, 20 };

static const wchar_t* const kShakeWinNames[4]     = { L"350 ms (Fast)", L"600 ms (Default)", L"850 ms", L"1100 ms (Relaxed)" };
static const int            kShakeWinVals[4]      = { 350, 600, 850, 1100 };

static const wchar_t* const kShakeRevNames[4]     = { L"4 flips (Easy)", L"6 flips (Default)", L"8 flips", L"10 flips (Hard)" };
static const int            kShakeRevVals[4]      = { 4, 6, 8, 10 };

static const wchar_t* const kShakeHoldNames[5]    = { L"50 ms", L"100 ms (Default)", L"250 ms", L"500 ms", L"1000 ms" };
static const int            kShakeHoldVals[5]     = { 50, 100, 250, 500, 1000 };

static const wchar_t* const kShakeGrowNames[4]    = { L"10 /s (Gentle)", L"22 /s (Default)", L"35 /s (Snappy)", L"50 /s (Instant)" };
static const double         kShakeGrowVals[4]     = { 10.0, 22.0, 35.0, 50.0 };

static const wchar_t* const kShakeShrinkNames[4]  = { L"6 /s (Slow fade)", L"15 /s (Default)", L"25 /s (Fast)", L"40 /s (Snap back)" };
static const double         kShakeShrinkVals[4]   = { 6.0, 15.0, 25.0, 40.0 };
