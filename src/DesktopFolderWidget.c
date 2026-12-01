#include "winlite.h"

/*
   Desktop Folder Widget v0.9.0
   Native Win32, x64, no CRT, no .NET, no Rainmeter, no Electron.
   Adds touch-first edit access for handheld PCs plus an optional transparent CoverFlow
   view with touch navigation and low-frequency XInput support. XInput is polled only
   while CoverFlow is enabled; no permanent animation loop or heavy UI framework is used.
*/

#define APP_NAME L"Desktop Folder Widget"
#define CONTROLLER_CLASS L"DesktopFolderWidget.Controller.v1"
#define WIDGET_CLASS L"DesktopFolderWidget.Widget.v1"
#define BACKGROUND_CLASS L"DesktopFolderWidget.Background.v1"
#define EDIT_OVERLAY_CLASS L"DesktopFolderWidget.EditOverlay.v1"
#define COVERFLOW_CAPTURE_CLASS L"DesktopFolderWidget.CoverFlowCapture.v1"
#define SETTINGS_CLASS L"DesktopFolderWidget.Settings.v1"
#define RENAME_CLASS L"DesktopFolderWidget.Rename.v1"
#define MUTEX_NAME L"Local\\DesktopFolderWidget.SingleInstance.v1"
#define RUN_VALUE_NAME L"DesktopFolderWidget"

#define MAX_FOLDERS 32
#define MAX_PATH_CHARS 32768

#define WM_APP_FOLDER_CHANGED (WM_APP + 10)
#define WM_APP_TOGGLE_EDIT (WM_APP + 11)
#define WM_APP_TRAY (WM_APP + 12)
#define TIMER_RELOAD 1
#define TIMER_REATTACH 2
#define TIMER_ICON_ANIMATION 3
#define TIMER_LONG_PRESS 4
#define TIMER_XINPUT 5
#define TIMER_COVERFLOW_ANIMATION 6
#define XINPUT_POLL_MS 50
#define HOTKEY_EDIT_MODE 1
#define EDIT_OVERLAY_ALPHA 1
#define COVERFLOW_CAPTURE_ALPHA 1
#define LONG_PRESS_EDIT_MS 700
#define EDIT_BUTTON_HIT_LOGICAL 48
#define EDIT_BUTTON_VISUAL_LOGICAL 40
#define EDIT_RESIZE_GRIP_LOGICAL 52
#define ANIMATION_FRAME_COUNT 8
#define ANIMATION_INTERVAL_MS 24

#define MENU_SETTINGS 40001
#define MENU_REFRESH 40002
#define MENU_SHOW_TEXT 40003
#define MENU_LOCK 40004
#define MENU_STARTUP 40005
#define MENU_SHOW_FOLDER_NAMES 40006
#define MENU_TRANSPARENT_THEME 40007
#define MENU_EDIT_MODE 40008
#define MENU_SHOW_EDIT_BUTTON 40009
#define MENU_LONG_PRESS_EDIT 40010
#define MENU_SHOW_TRAY_ICON 40011
#define MENU_COVERFLOW 40012
#define MENU_CF_SHOW_CONTROLS 40100
#define MENU_CF_EXPANDED 40101
#define MENU_CF_REFLECTION 40102
#define MENU_CF_SIDE_LABELS 40103
#define MENU_CF_DEEP 40104
#define MENU_CF_SPEED_FAST 40105
#define MENU_CF_SPEED_NORMAL 40106
#define MENU_CF_SPEED_CINEMATIC 40107
#define MENU_CF_XINPUT 40108
#define MENU_CF_RESET 40109
#define MENU_EXIT 40099

#define IDC_ICON_SIZE 1001
#define IDC_COLUMNS 1002
#define IDC_GAP 1003
#define IDC_SHOW_TEXT 1004
#define IDC_LOCKED 1005
#define IDC_STARTUP 1006
#define IDC_FOLDER_LIST 1007
#define IDC_ADD_FOLDER 1008
#define IDC_REMOVE_FOLDER 1009
#define IDC_RENAME_FOLDER 1010
#define IDC_MOVE_UP 1011
#define IDC_MOVE_DOWN 1012
#define IDC_RENAME_EDIT 1013
#define IDC_GROUP_APPEARANCE 1020
#define IDC_GROUP_BEHAVIOR 1021
#define IDC_GROUP_FOLDERS 1022
#define IDC_THEME 1023
#define IDC_SHOW_FOLDER_NAMES 1024
#define IDC_ANIMATION 1025
#define IDC_FONT_BUTTON 1026
#define IDC_FONT_SUMMARY 1027
#define IDC_FONT_SIZE 1028
#define IDC_ICON_SHAPE 1029
#define IDC_ICON_COLOR_MODE 1030
#define IDC_ICON_SHADOW 1031
#define IDC_BACKGROUND_COLOR 1032
#define IDC_BACKGROUND_COLOR_VALUE 1033
#define IDC_BACKGROUND_OPACITY 1034
#define IDC_BACKGROUND_MARGIN 1035
#define IDC_SOUND_ENABLED 1036
#define IDC_SOUND_FILE 1037
#define IDC_SOUND_BROWSE 1038
#define IDC_SOUND_TEST 1039
#define IDC_SHOW_EDIT_BUTTON 1040
#define IDC_LONG_PRESS_EDIT 1041
#define IDC_SHOW_TRAY_ICON 1042
#define IDC_VIEW_MODE 1043
#define IDC_XINPUT_ENABLED 1044
#define IDC_COVERFLOW_CONTROLS 1045
#define IDC_COVERFLOW_EXPANDED 1046
#define IDC_PAGE_ICONS 1050
#define IDC_PAGE_TEXT_BACKGROUND 1051
#define IDC_PAGE_BEHAVIOR 1052
#define IDC_PAGE_FOLDERS 1053

#define IDC_LBL_ICON_SIZE 1100
#define IDC_LBL_COLUMNS 1101
#define IDC_LBL_GAP 1102
#define IDC_LBL_ICON_SHAPE 1103
#define IDC_LBL_ICON_COLOR 1104
#define IDC_ICONS_HELP 1105
#define IDC_LBL_VIEW_MODE 1106

#define IDC_LBL_FONT 1110
#define IDC_LBL_FONT_SIZE 1111
#define IDC_LBL_THEME 1112
#define IDC_LBL_OPACITY 1113
#define IDC_LBL_MARGIN 1114
#define IDC_BACKGROUND_HELP 1115

#define IDC_LBL_ANIMATION 1120
#define IDC_LBL_SOUND_FILE 1121
#define IDC_SOUND_HELP 1122
#define IDC_TOUCH_HELP 1123

#define IDC_FOLDER_HELP 1130

#define SETTINGS_PAGE_ICONS 0
#define SETTINGS_PAGE_TEXT_BACKGROUND 1
#define SETTINGS_PAGE_BEHAVIOR 2
#define SETTINGS_PAGE_FOLDERS 3
#define SETTINGS_PAGE_COUNT 4

#define OUTER_MARGIN 10
#define PANEL_PADDING 12
#define HEADER_HEIGHT_MIN 28
#define SECTION_GAP 10
#define MIN_WINDOW_WIDTH 260
#define MIN_WINDOW_HEIGHT 160
#define RESIZE_GRIP 16
#define TRAY_ICON_ID 1

#define NIM_ADD 0x00000000UL
#define NIM_DELETE 0x00000002UL
#define NIF_MESSAGE 0x00000001UL
#define NIF_ICON 0x00000002UL
#define NIF_TIP 0x00000004UL

#define THEME_CUSTOM 0
#define THEME_TRANSPARENT 1
#define THEME_MAX THEME_TRANSPARENT

#define ICON_SHAPE_ORIGINAL 0
#define ICON_SHAPE_ROUNDED 1
#define ICON_SHAPE_CIRCLE 2
#define ICON_SHAPE_HEXAGON 3
#define ICON_SHAPE_DIAMOND 4
#define ICON_SHAPE_MAX ICON_SHAPE_DIAMOND

#define ICON_COLOR_NORMAL 0
#define ICON_COLOR_GRAYSCALE 1
#define ICON_COLOR_WHITE 2
#define ICON_COLOR_BLACK 3
#define ICON_COLOR_MAX ICON_COLOR_BLACK

#define ANIMATION_NONE 0
#define ANIMATION_PULSE 1
#define ANIMATION_BOUNCE 2
#define ANIMATION_WIGGLE 3
#define ANIMATION_PRESS 4
#define ANIMATION_MAX ANIMATION_PRESS

#define VIEW_GRID 0
#define VIEW_COVERFLOW 1
#define VIEW_MAX VIEW_COVERFLOW

#define SND_ASYNC 0x0001UL
#define SND_NODEFAULT 0x0002UL
#define SND_FILENAME 0x00020000UL

#define XINPUT_GAMEPAD_DPAD_LEFT  0x0004
#define XINPUT_GAMEPAD_DPAD_RIGHT 0x0008
#define XINPUT_GAMEPAD_A          0x1000
#define XINPUT_THUMB_THRESHOLD    16000
#define XINPUT_REPEAT_INITIAL_MS  340
#define XINPUT_REPEAT_MS          150
#define COVERFLOW_TEXTURE_SIZE     256
#define COVERFLOW_MAX_CENTER_SIZE  288
#define COVERFLOW_CONTROL_SAFE_GAP 44
#define COVERFLOW_ANIMATION_MS 240
#define COVERFLOW_ANIMATION_FRAME_MS 16
#define COVERFLOW_TEXTURE_CACHE 9
#define COVERFLOW_SPEED_FAST 0
#define COVERFLOW_SPEED_NORMAL 1
#define COVERFLOW_SPEED_CINEMATIC 2
#define COVERFLOW_SPEED_MAX COVERFLOW_SPEED_CINEMATIC

#define D3D_SDK_VERSION 32
#define D3DADAPTER_DEFAULT 0
#define D3DDEVTYPE_HAL 1
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x00000020UL
#define D3DCREATE_HARDWARE_VERTEXPROCESSING 0x00000040UL
#define D3DSWAPEFFECT_DISCARD 1
#define D3DFMT_UNKNOWN 0
#define D3DFMT_A8R8G8B8 21
#define D3DMULTISAMPLE_NONE 0
#define D3DPOOL_DEFAULT 0
#define D3DPOOL_MANAGED 1
#define D3DPOOL_SYSTEMMEM 2
#define D3DUSAGE_RENDERTARGET 0x00000001UL
#define D3DCLEAR_TARGET 0x00000001UL
#define D3DPT_TRIANGLESTRIP 5
#define D3DFVF_XYZ 0x0002UL
#define D3DFVF_DIFFUSE 0x0040UL
#define D3DFVF_TEX1 0x0100UL
#define D3DTS_VIEW 2
#define D3DTS_PROJECTION 3
#define D3DTS_WORLD 256
#define D3DRS_ZENABLE 7
#define D3DRS_SRCBLEND 19
#define D3DRS_DESTBLEND 20
#define D3DRS_CULLMODE 22
#define D3DRS_ALPHABLENDENABLE 27
#define D3DRS_LIGHTING 137
#define D3DBLEND_ONE 2
#define D3DBLEND_INVSRCALPHA 6
#define D3DCULL_NONE 1
#define D3DTSS_COLOROP 1
#define D3DTSS_COLORARG1 2
#define D3DTSS_COLORARG2 3
#define D3DTSS_ALPHAOP 4
#define D3DTSS_ALPHAARG1 5
#define D3DTSS_ALPHAARG2 6
#define D3DTOP_MODULATE 4
#define D3DTA_DIFFUSE 0
#define D3DTA_TEXTURE 2
#define D3DSAMP_MAGFILTER 5
#define D3DSAMP_MINFILTER 6
#define D3DSAMP_MIPFILTER 7
#define D3DTEXF_NONE 0
#define D3DTEXF_LINEAR 2
#define D3DPRESENT_INTERVAL_IMMEDIATE 0x80000000UL

#define TRANSPARENT_KEY RGB(1, 2, 3)

#define CSTR_LESS_THAN 1
#define CSTR_EQUAL 2
#define CSTR_GREATER_THAN 3

#define PTR_FROM_ID(id) ((HMENU)(ULONG_PTR)(id))
#ifndef DT_RIGHT
#define DT_RIGHT 0x00000002L
#endif

static const GUID CLSID_ShellLink_Value = {
    0x00021401UL, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};
static const GUID IID_IShellLinkW_Value = {
    0x000214F9UL, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};
static const GUID IID_IPersistFile_Value = {
    0x0000010BUL, 0x0000, 0x0000, {0xC0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46}
};

typedef struct FolderConfig {
    WCHAR* name;
    WCHAR* path;
} FolderConfig;

typedef struct AppConfig {
    INT iconSize;
    INT columns;
    INT gap;
    BOOL showText;
    BOOL showFolderNames;
    INT theme;
    INT animation;
    BOOL soundEnabled;
    WCHAR* soundFile;
    BOOL showEditButton;
    BOOL longPressEdit;
    BOOL showTrayIcon;
    INT viewMode;
    BOOL xinputEnabled;
    BOOL coverflowShowControls;
    BOOL coverflowExpanded;
    BOOL coverflowReflection;
    BOOL coverflowSideLabels;
    BOOL coverflowDeep;
    INT coverflowAnimationSpeed;
    WCHAR fontName[LF_FACESIZE];
    INT fontSize;
    INT fontWeight;
    BOOL fontItalic;
    INT iconShape;
    INT iconColorMode;
    BOOL iconShadow;
    COLORREF backgroundColor;
    INT backgroundOpacity;
    INT backgroundMargin;
    BOOL locked;
    BOOL startWithWindows;
    INT x;
    INT y;
    INT width;
    INT height;
    INT folderCount;
    FolderConfig folders[MAX_FOLDERS];
} AppConfig;

typedef struct LauncherItem {
    WCHAR* name;
    WCHAR* shortcutPath;
    HICON icon;
    RECT cellRect;
} LauncherItem;

typedef struct Section {
    FolderConfig* folder;
    LauncherItem* items;
    INT itemCount;
    INT itemCapacity;
    RECT panelRect;
    INT columns;
} Section;

typedef struct HitResult {
    INT section;
    INT item;
} HitResult;

typedef enum PointerAction {
    POINTER_NONE = 0,
    POINTER_PRESS_ITEM,
    POINTER_EDIT_BUTTON,
    POINTER_COVERFLOW_TOUCH,
    POINTER_DRAG_WIDGET,
    POINTER_RESIZE_WIDGET
} PointerAction;

typedef struct WatchContext {
    HANDLE stopEvent;
    HWND notifyWindow;
    INT pathCount;
    WCHAR* paths[MAX_FOLDERS];
} WatchContext;

typedef struct SettingsState {
    AppConfig config;
    BOOL accepted;
    INT activePage;
    HFONT uiFont;
    HFONT uiFontBold;
    HFONT listFont;
    UINT dpi;
} SettingsState;

typedef struct RenameState {
    WCHAR* initial;
    WCHAR* result;
    BOOL accepted;
} RenameState;

typedef struct NotifyIconDataWLite {
    DWORD cbSize;
    HWND hWnd;
    UINT uID;
    UINT uFlags;
    UINT uCallbackMessage;
    HICON hIcon;
    WCHAR szTip[128];
    DWORD dwState;
    DWORD dwStateMask;
    WCHAR szInfo[256];
    UINT uTimeoutOrVersion;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
    GUID guidItem;
    HICON hBalloonIcon;
} NotifyIconDataWLite;

typedef char NotifyIconDataWLiteSizeCheck[(sizeof(NotifyIconDataWLite) == 976) ? 1 : -1];

typedef struct XInputGamepadLite {
    WORD wButtons;
    BYTE bLeftTrigger;
    BYTE bRightTrigger;
    SHORT sThumbLX;
    SHORT sThumbLY;
    SHORT sThumbRX;
    SHORT sThumbRY;
} XInputGamepadLite;

typedef struct XInputStateLite {
    DWORD dwPacketNumber;
    XInputGamepadLite Gamepad;
} XInputStateLite;

typedef DWORD (WINAPI *XInputGetStateFunction)(DWORD, XInputStateLite*);
typedef HWND (WINAPI *GetForegroundWindowFunction)(void);
typedef HWND (WINAPI *GetShellWindowFunction)(void);

typedef struct D3DPresentParametersLite {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    INT BackBufferFormat;
    UINT BackBufferCount;
    INT MultiSampleType;
    DWORD MultiSampleQuality;
    INT SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    INT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT PresentationInterval;
} D3DPresentParametersLite;

typedef struct D3DLockedRectLite {
    INT Pitch;
    void* pBits;
} D3DLockedRectLite;

typedef struct D3DMatrixLite {
    float m[4][4];
} D3DMatrixLite;

typedef struct D3DVertexLite {
    float x;
    float y;
    float z;
    DWORD color;
    float u;
    float v;
} D3DVertexLite;

typedef void* (WINAPI *Direct3DCreate9Function)(UINT);

typedef struct CoverFlowTextureSlot {
    HICON icon;
    void* texture;
    DWORD stamp;
} CoverFlowTextureSlot;

static HINSTANCE g_instance;
/* MSVC emits a reference to _fltused when native floating-point operations are used.
   Defining it locally keeps the executable CRT-free while supporting Direct3D matrices. */
int _fltused = 0;
/* Forces a base relocation entry so Windows can randomize the x64 image. */
static HINSTANCE* volatile g_relocationAnchor = &g_instance;
static HWND g_controller;
static HWND g_widget;
static HWND g_background;
static HWND g_editOverlay;
static HWND g_coverflowCapture;
static HWND g_desktopHost;
static HANDLE g_singleInstance;
static HANDLE g_watchThread;
static HANDLE g_watchStopEvent;
static UINT g_taskbarCreatedMessage;
static BOOL g_exiting;
static BOOL g_editMode;
static BOOL g_hotkeyRegistered;
static BOOL g_trayIconAdded;
static BOOL g_startInEditMode;

static WCHAR* g_exePath;
static WCHAR* g_exeDir;
static WCHAR* g_iniPath;

static AppConfig g_config;
static Section* g_sections;
static INT g_sectionCount;
static HFONT g_headerFont;
static HFONT g_labelFont;
static INT g_headerAreaHeight;
static INT g_labelAreaHeight;
static INT g_contentHeight;

/* Two reusable DIBs are allocated only when a styled icon is drawn.
   They avoid one bitmap per shortcut and keep memory bounded by icon size. */
static HDC g_iconScratchDc;
static HDC g_shadowScratchDc;
static HBITMAP g_iconScratchBitmap;
static HBITMAP g_shadowScratchBitmap;
static HGDIOBJ g_iconScratchOldBitmap;
static HGDIOBJ g_shadowScratchOldBitmap;
static BYTE* g_iconScratchPixels;
static BYTE* g_shadowScratchPixels;
static INT g_iconScratchSize;

static COLORREF g_customColors[16];
static INT g_scrollY;

typedef BOOL (WINAPI *PlaySoundWFunction)(LPCWSTR, HMODULE, DWORD);
typedef BOOL (WINAPI *ShellNotifyIconWFunction)(DWORD, NotifyIconDataWLite*);
static HMODULE g_winmmModule;
static PlaySoundWFunction g_playSoundW;
static ShellNotifyIconWFunction g_shellNotifyIconW;
static HMODULE g_xinputModule;
static XInputGetStateFunction g_xinputGetState;
static HMODULE g_user32InputModule;
static GetForegroundWindowFunction g_getForegroundWindow;
static GetShellWindowFunction g_getShellWindow;
static WORD g_xinputPreviousButtons;
static INT g_xinputPreviousDirection;
static DWORD g_xinputNextRepeatTick;
static INT g_coverflowIndex;
static BOOL g_coverflowAnimating;
static float g_coverflowAnimOffset;
static DWORD g_coverflowAnimStartTick;

static HMODULE g_d3d9Module;
static Direct3DCreate9Function g_direct3DCreate9;
static void* g_d3d9;
static void* g_d3dDevice;
static void* g_d3dRenderTarget;
static void* g_d3dReadback;
static INT g_d3dWidth;
static INT g_d3dHeight;
static CoverFlowTextureSlot g_coverflowTextures[COVERFLOW_TEXTURE_CACHE];
static DWORD g_coverflowTextureStamp;
static HDC g_coverflowFrameDc;
static HBITMAP g_coverflowFrameBitmap;
static HGDIOBJ g_coverflowFrameOldBitmap;
static BYTE* g_coverflowFramePixels;
static INT g_coverflowFrameWidth;
static INT g_coverflowFrameHeight;
static HFONT g_coverflowNameFont;
static HFONT g_coverflowSideFont;

static PointerAction g_pointerAction;
static HitResult g_pressedItem;
static POINT g_pointerStartScreen;
static INT g_startX;
static INT g_startY;
static INT g_startWidth;
static INT g_startHeight;
static BOOL g_pointerMoved;
static BOOL g_longPressTriggered;
static DWORD g_suppressContextMenuUntil;

static BOOL g_animationActive;
static HitResult g_animationHit;
static INT g_animationFrame;

static HWND g_settingsWindow;
static SettingsState* g_settingsState;
static BOOL g_settingsDone;
static HWND g_renameWindow;
static RenameState* g_renameState;
static BOOL g_renameDone;

static LRESULT CALLBACK ControllerProc(HWND, UINT, WPARAM, LPARAM);
static LRESULT CALLBACK WidgetProc(HWND, UINT, WPARAM, LPARAM);
static LRESULT CALLBACK BackgroundProc(HWND, UINT, WPARAM, LPARAM);
static LRESULT CALLBACK EditOverlayProc(HWND, UINT, WPARAM, LPARAM);
static LRESULT CALLBACK CoverFlowCaptureProc(HWND, UINT, WPARAM, LPARAM);
static LRESULT CALLBACK SettingsProc(HWND, UINT, WPARAM, LPARAM);
static LRESULT CALLBACK RenameProc(HWND, UINT, WPARAM, LPARAM);
static void stop_icon_animation(void);
static void apply_widget_theme(HWND hwnd);
static void invalidate_animation_area(HWND hwnd);
static void update_background_window(void);
static void sync_background_bounds(HWND hwnd);
static HWND create_background_window(HWND widget);
static void sync_edit_overlay_bounds(HWND widget);
static void sync_coverflow_capture_bounds(HWND widget);
static void update_coverflow_capture(void);
static void set_edit_mode(BOOL enabled);
static void release_sound_engine(void);
static INT scale_px(INT value, UINT dpi);
static void get_edit_button_rect(HWND hwnd, RECT* rect);
static BOOL point_in_edit_button(HWND hwnd, POINT point);
static BOOL command_line_has_edit_switch(void);
static void update_tray_icon(void);
static void remove_tray_icon(void);
static void update_xinput_polling(void);
static void release_xinput_engine(void);
static BOOL hit_valid(HitResult hit);
static INT coverflow_total_items(void);
static HitResult coverflow_hit_from_index(INT flatIndex);
static HitResult coverflow_selected_hit(void);
static void coverflow_move(INT delta);
static void coverflow_control_rects(HWND hwnd, RECT* left, RECT* select, RECT* right);
static void launch_shortcut(HitResult hit);
static void show_widget_context_menu(HWND hwnd, POINT screenPoint);
static void show_coverflow_options_menu(HWND hwnd, POINT screenPoint);
static void coverflow_options_rect(HWND hwnd, RECT* rect);
static BOOL get_monitor_work_area(HWND window, RECT* workArea);
static void release_coverflow_textures(void);
static void release_coverflow_d3d(void);
static BOOL draw_coverflow_d3d(HDC target, INT width, INT height, float animationOffset);
static float coverflow_current_animation_offset(void);

/* CRT-free compiler support. */
void* memcpy(void* destination, const void* source, SIZE_T count) {
    BYTE* out = (BYTE*)destination;
    const BYTE* in = (const BYTE*)source;
    SIZE_T index;
    for (index = 0; index < count; ++index) out[index] = in[index];
    return destination;
}

void* memset(void* destination, int value, SIZE_T count) {
    BYTE* out = (BYTE*)destination;
    SIZE_T index;
    for (index = 0; index < count; ++index) out[index] = (BYTE)value;
    return destination;
}

void* memmove(void* destination, const void* source, SIZE_T count) {
    BYTE* out = (BYTE*)destination;
    const BYTE* in = (const BYTE*)source;
    SIZE_T index;
    if (out < in) {
        for (index = 0; index < count; ++index) out[index] = in[index];
    } else if (out > in) {
        for (index = count; index > 0; --index) out[index - 1] = in[index - 1];
    }
    return destination;
}

static void* mem_alloc(SIZE_T size) {
    if (size == 0) size = 1;
    return HeapAlloc(GetProcessHeap(), 0, size);
}

static void* mem_calloc(SIZE_T size) {
    if (size == 0) size = 1;
    return HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, size);
}

static void* mem_realloc(void* pointer, SIZE_T size) {
    if (!pointer) return mem_alloc(size);
    if (size == 0) size = 1;
    return HeapReAlloc(GetProcessHeap(), 0, pointer, size);
}

static void mem_free(void* pointer) {
    if (pointer) HeapFree(GetProcessHeap(), 0, pointer);
}

static INT int_max(INT a, INT b) { return a > b ? a : b; }
static INT int_min(INT a, INT b) { return a < b ? a : b; }
static INT int_abs(INT value) { return value < 0 ? -value : value; }
static INT int_clamp(INT value, INT minimum, INT maximum) {
    if (value < minimum) return minimum;
    if (value > maximum) return maximum;
    return value;
}

static SIZE_T wlen(LPCWSTR text) {
    SIZE_T length = 0;
    if (!text) return 0;
    while (text[length]) ++length;
    return length;
}

static WCHAR* wdup_n(LPCWSTR text, SIZE_T length) {
    WCHAR* copy;
    if (!text) return NULL;
    copy = (WCHAR*)mem_alloc((length + 1) * sizeof(WCHAR));
    if (!copy) return NULL;
    if (length) memcpy(copy, text, length * sizeof(WCHAR));
    copy[length] = 0;
    return copy;
}

static WCHAR* wdup(LPCWSTR text) {
    return text ? wdup_n(text, wlen(text)) : NULL;
}

static BOOL wis_space(WCHAR ch) {
    return ch == L' ' || ch == L'\t' || ch == L'\r' || ch == L'\n' || ch == L'\v' || ch == L'\f';
}

static WCHAR* wtrim_dup(LPCWSTR text) {
    const WCHAR* start;
    const WCHAR* end;
    if (!text) return wdup(L"");
    start = text;
    while (*start && wis_space(*start)) ++start;
    end = start + wlen(start);
    while (end > start && wis_space(end[-1])) --end;
    return wdup_n(start, (SIZE_T)(end - start));
}

static BOOL wequal_i(LPCWSTR left, LPCWSTR right) {
    if (!left || !right) return left == right;
    return CompareStringOrdinal(left, -1, right, -1, TRUE) == CSTR_EQUAL;
}

static BOOL command_token_equals(LPCWSTR token, SIZE_T length, LPCWSTR expected) {
    SIZE_T expectedLength = wlen(expected);
    return token && expected && length == expectedLength &&
           CompareStringOrdinal(token, (INT)length, expected, (INT)expectedLength, TRUE) == CSTR_EQUAL;
}

static BOOL command_line_has_edit_switch(void) {
    LPCWSTR cursor = GetCommandLineW();
    if (!cursor) return FALSE;
    while (*cursor) {
        LPCWSTR start;
        SIZE_T length;
        while (*cursor && wis_space(*cursor)) ++cursor;
        if (!*cursor) break;
        if (*cursor == L'"') {
            ++cursor;
            start = cursor;
            while (*cursor && *cursor != L'"') ++cursor;
            length = (SIZE_T)(cursor - start);
            if (*cursor == L'"') ++cursor;
        } else {
            start = cursor;
            while (*cursor && !wis_space(*cursor)) ++cursor;
            length = (SIZE_T)(cursor - start);
        }
        if (command_token_equals(start, length, L"--edit") ||
            command_token_equals(start, length, L"/edit") ||
            command_token_equals(start, length, L"-edit") ||
            command_token_equals(start, length, L"--toggle-edit")) {
            return TRUE;
        }
    }
    return FALSE;
}

static BOOL suppress_context_menu_active(void) {
    DWORD now;
    if (!g_suppressContextMenuUntil) return FALSE;
    now = GetTickCount();
    if ((INT)(g_suppressContextMenuUntil - now) > 0) return TRUE;
    g_suppressContextMenuUntil = 0;
    return FALSE;
}

static INT wcompare_i(LPCWSTR left, LPCWSTR right) {
    INT result = CompareStringOrdinal(left ? left : L"", -1, right ? right : L"", -1, TRUE);
    if (result == CSTR_LESS_THAN) return -1;
    if (result == CSTR_GREATER_THAN) return 1;
    return 0;
}

static BOOL wcopy_to(WCHAR* destination, INT capacity, LPCWSTR source) {
    SIZE_T length;
    if (!destination || capacity <= 0) return FALSE;
    if (!source) source = L"";
    length = wlen(source);
    if (length >= (SIZE_T)capacity) length = (SIZE_T)capacity - 1;
    if (length) memcpy(destination, source, length * sizeof(WCHAR));
    destination[length] = 0;
    return source[length] == 0;
}

static WCHAR* wconcat2(LPCWSTR first, LPCWSTR second) {
    SIZE_T firstLength = wlen(first);
    SIZE_T secondLength = wlen(second);
    WCHAR* result = (WCHAR*)mem_alloc((firstLength + secondLength + 1) * sizeof(WCHAR));
    if (!result) return NULL;
    if (firstLength) memcpy(result, first, firstLength * sizeof(WCHAR));
    if (secondLength) memcpy(result + firstLength, second, secondLength * sizeof(WCHAR));
    result[firstLength + secondLength] = 0;
    return result;
}

static WCHAR* wconcat3(LPCWSTR first, LPCWSTR second, LPCWSTR third) {
    WCHAR* partial = wconcat2(first, second);
    WCHAR* result;
    if (!partial) return NULL;
    result = wconcat2(partial, third);
    mem_free(partial);
    return result;
}

static BOOL path_is_relative(LPCWSTR path) {
    if (!path || !path[0]) return TRUE;
    if (path[0] == L'\\' || path[0] == L'/') return FALSE;
    if (path[1] == L':') return FALSE;
    return TRUE;
}

static WCHAR* path_combine(LPCWSTR left, LPCWSTR right) {
    SIZE_T leftLength;
    SIZE_T rightLength;
    BOOL separator;
    WCHAR* result;
    if (!right || !right[0]) return wdup(left ? left : L"");
    if (!path_is_relative(right)) return wdup(right);
    if (!left || !left[0]) return wdup(right);
    leftLength = wlen(left);
    rightLength = wlen(right);
    separator = left[leftLength - 1] != L'\\' && left[leftLength - 1] != L'/';
    result = (WCHAR*)mem_alloc((leftLength + rightLength + (separator ? 2 : 1)) * sizeof(WCHAR));
    if (!result) return NULL;
    memcpy(result, left, leftLength * sizeof(WCHAR));
    if (separator) result[leftLength++] = L'\\';
    memcpy(result + leftLength, right, rightLength * sizeof(WCHAR));
    result[leftLength + rightLength] = 0;
    return result;
}

static WCHAR* path_directory(LPCWSTR path) {
    SIZE_T length;
    SIZE_T index;
    if (!path) return wdup(L"");
    length = wlen(path);
    for (index = length; index > 0; --index) {
        if (path[index - 1] == L'\\' || path[index - 1] == L'/') {
            /* Preserve drive and filesystem roots: C:\app.exe -> C:\, /app -> /. */
            if (index == 3 && path[1] == L':') return wdup_n(path, 3);
            if (index == 1) return wdup_n(path, 1);
            return wdup_n(path, index - 1);
        }
    }
    return wdup(L"");
}

static LPCWSTR path_filename_ptr(LPCWSTR path) {
    LPCWSTR result = path ? path : L"";
    LPCWSTR cursor = result;
    while (*cursor) {
        if (*cursor == L'\\' || *cursor == L'/') result = cursor + 1;
        ++cursor;
    }
    return result;
}

static WCHAR* path_filename(LPCWSTR path) {
    return wdup(path_filename_ptr(path));
}

static WCHAR* path_stem(LPCWSTR path) {
    LPCWSTR name = path_filename_ptr(path);
    SIZE_T length = wlen(name);
    SIZE_T index;
    for (index = length; index > 0; --index) {
        if (name[index - 1] == L'.') return wdup_n(name, index - 1);
    }
    return wdup_n(name, length);
}

static BOOL file_exists(LPCWSTR path) {
    DWORD attributes = GetFileAttributesW(path);
    return attributes != 0xFFFFFFFFUL && (attributes & FILE_ATTRIBUTE_DIRECTORY) == 0;
}

static BOOL directory_exists(LPCWSTR path) {
    DWORD attributes = GetFileAttributesW(path);
    return attributes != 0xFFFFFFFFUL && (attributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
}

static BOOL create_unicode_ini_if_missing(void) {
    HANDLE file;
    WCHAR bom = 0xFEFF;
    DWORD written = 0;
    BOOL ok;
    if (file_exists(g_iniPath)) return TRUE;
    file = CreateFileW(g_iniPath, GENERIC_WRITE, FILE_SHARE_READ, NULL,
                       CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (file == INVALID_HANDLE_VALUE) return FALSE;
    ok = WriteFile(file, &bom, sizeof(bom), &written, NULL);
    CloseHandle(file);
    return ok && written == sizeof(bom);
}

static WCHAR* expand_environment(LPCWSTR source) {
    DWORD required;
    WCHAR* result;
    if (!source) return wdup(L"");
    required = ExpandEnvironmentStringsW(source, NULL, 0);
    if (!required) return wdup(source);
    result = (WCHAR*)mem_alloc((SIZE_T)required * sizeof(WCHAR));
    if (!result) return NULL;
    if (!ExpandEnvironmentStringsW(source, result, required)) {
        mem_free(result);
        return wdup(source);
    }
    return result;
}

static WCHAR* resolve_folder_path(LPCWSTR configuredPath) {
    WCHAR* expanded = expand_environment(configuredPath ? configuredPath : L"");
    WCHAR* trimmed;
    WCHAR* result;
    if (!expanded) return NULL;
    trimmed = wtrim_dup(expanded);
    mem_free(expanded);
    if (!trimmed) return NULL;
    if (!trimmed[0] || !path_is_relative(trimmed)) return trimmed;
    result = path_combine(g_exeDir, trimmed);
    mem_free(trimmed);
    return result;
}

static BOOL path_has_wav_extension(LPCWSTR path) {
    SIZE_T length = wlen(path);
    if (length < 4) return FALSE;
    return CompareStringOrdinal(path + length - 4, 4, L".wav", 4, TRUE) == CSTR_EQUAL;
}

static WCHAR* resolve_app_file_path(LPCWSTR configuredPath) {
    WCHAR* expanded = expand_environment(configuredPath ? configuredPath : L"");
    WCHAR* trimmed;
    WCHAR* unquoted;
    WCHAR* result;
    SIZE_T length;
    if (!expanded) return NULL;
    trimmed = wtrim_dup(expanded);
    mem_free(expanded);
    if (!trimmed) return NULL;
    length = wlen(trimmed);
    if (length >= 2 && trimmed[0] == L'"' && trimmed[length - 1] == L'"') {
        unquoted = wdup_n(trimmed + 1, length - 2);
        mem_free(trimmed);
        trimmed = unquoted;
    }
    if (!trimmed || !trimmed[0] || !path_is_relative(trimmed)) return trimmed;
    result = path_combine(g_exeDir, trimmed);
    mem_free(trimmed);
    return result;
}

static WCHAR* make_portable_app_path(LPCWSTR absolutePath) {
    SIZE_T directoryLength;
    SIZE_T offset;
    if (!absolutePath) return wdup(L"");
    if (!g_exeDir || !g_exeDir[0]) return wdup(absolutePath);
    directoryLength = wlen(g_exeDir);
    if (wlen(absolutePath) < directoryLength) return wdup(absolutePath);
    if (CompareStringOrdinal(absolutePath, (INT)directoryLength,
                             g_exeDir, (INT)directoryLength, TRUE) != CSTR_EQUAL) {
        return wdup(absolutePath);
    }
    offset = directoryLength;
    if (offset > 0 && (g_exeDir[offset - 1] == L'\\' || g_exeDir[offset - 1] == L'/')) {
        return wdup(absolutePath + offset);
    }
    if (absolutePath[offset] == L'\\' || absolutePath[offset] == L'/') {
        return wdup(absolutePath + offset + 1);
    }
    return wdup(absolutePath);
}

static WCHAR* resolve_icon_path(LPCWSTR configuredPath, LPCWSTR shortcutPath) {
    WCHAR* expanded = expand_environment(configuredPath ? configuredPath : L"");
    WCHAR* trimmed;
    WCHAR* unquoted;
    WCHAR* shortcutDirectory;
    WCHAR* result;
    SIZE_T length;
    if (!expanded) return NULL;
    trimmed = wtrim_dup(expanded);
    mem_free(expanded);
    if (!trimmed) return NULL;
    length = wlen(trimmed);
    if (length >= 2 && trimmed[0] == L'\"' && trimmed[length - 1] == L'\"') {
        unquoted = wdup_n(trimmed + 1, length - 2);
        mem_free(trimmed);
        trimmed = unquoted;
    }
    if (!trimmed || !trimmed[0] || !path_is_relative(trimmed)) return trimmed;
    shortcutDirectory = path_directory(shortcutPath);
    result = path_combine(shortcutDirectory, trimmed);
    mem_free(shortcutDirectory);
    mem_free(trimmed);
    return result;
}

static INT parse_unsigned(LPCWSTR text, BOOL* valid) {
    INT value = 0;
    BOOL any = FALSE;
    if (valid) *valid = FALSE;
    if (!text) return 0;
    while (*text && wis_space(*text)) ++text;
    while (*text >= L'0' && *text <= L'9') {
        any = TRUE;
        if (value > 1000000) return 0;
        value = value * 10 + (*text - L'0');
        ++text;
    }
    while (*text && wis_space(*text)) ++text;
    if (!any || *text) return 0;
    if (valid) *valid = TRUE;
    return value;
}

static void int_to_wstr(INT value, WCHAR buffer[32]) {
    WCHAR temporary[32];
    INT count = 0;
    BOOL negative = value < 0;
    unsigned int current = negative ? (unsigned int)(-value) : (unsigned int)value;
    do {
        temporary[count++] = (WCHAR)(L'0' + (current % 10));
        current /= 10;
    } while (current && count < 30);
    if (negative) temporary[count++] = L'-';
    {
        INT index;
        for (index = 0; index < count; ++index) buffer[index] = temporary[count - 1 - index];
        buffer[count] = 0;
    }
}

static WCHAR* read_ini_string(LPCWSTR section, LPCWSTR key, LPCWSTR fallback) {
    WCHAR* buffer = (WCHAR*)mem_alloc(MAX_PATH_CHARS * sizeof(WCHAR));
    if (!buffer) return NULL;
    GetPrivateProfileStringW(section, key, fallback ? fallback : L"", buffer, MAX_PATH_CHARS, g_iniPath);
    return buffer;
}

static void write_ini_int(LPCWSTR section, LPCWSTR key, INT value) {
    WCHAR buffer[32];
    int_to_wstr(value, buffer);
    WritePrivateProfileStringW(section, key, buffer, g_iniPath);
}

static void folder_free(FolderConfig* folder) {
    if (!folder) return;
    mem_free(folder->name);
    mem_free(folder->path);
    folder->name = NULL;
    folder->path = NULL;
}

static BOOL folder_set(FolderConfig* folder, LPCWSTR name, LPCWSTR path) {
    WCHAR* newName = wdup(name ? name : L"");
    WCHAR* newPath = wdup(path ? path : L"");
    if (!newName || !newPath) {
        mem_free(newName);
        mem_free(newPath);
        return FALSE;
    }
    folder_free(folder);
    folder->name = newName;
    folder->path = newPath;
    return TRUE;
}

static void config_zero(AppConfig* config) {
    memset(config, 0, sizeof(*config));
}

static void config_defaults(AppConfig* config) {
    config_zero(config);
    config->iconSize = 64;
    config->columns = 0;
    config->gap = 10;
    config->showText = TRUE;
    config->showFolderNames = TRUE;
    config->theme = THEME_TRANSPARENT;
    config->animation = ANIMATION_NONE;
    config->soundEnabled = FALSE;
    config->soundFile = wdup(L"Sonidos\\Abrir.wav");
    config->showEditButton = TRUE;
    config->longPressEdit = TRUE;
    config->showTrayIcon = TRUE;
    config->viewMode = VIEW_GRID;
    config->xinputEnabled = TRUE;
    config->coverflowShowControls = TRUE;
    config->coverflowExpanded = FALSE;
    config->coverflowReflection = TRUE;
    config->coverflowSideLabels = TRUE;
    config->coverflowDeep = FALSE;
    config->coverflowAnimationSpeed = COVERFLOW_SPEED_NORMAL;
    wcopy_to(config->fontName, LF_FACESIZE, L"Segoe UI");
    config->fontSize = 9;
    config->fontWeight = FW_NORMAL;
    config->fontItalic = FALSE;
    config->iconShape = ICON_SHAPE_ORIGINAL;
    config->iconColorMode = ICON_COLOR_NORMAL;
    config->iconShadow = FALSE;
    config->backgroundColor = RGB(20, 21, 24);
    config->backgroundOpacity = 88;
    config->backgroundMargin = 0;
    config->locked = FALSE;
    config->startWithWindows = FALSE;
    config->x = 70;
    config->y = 70;
    config->width = 520;
    config->height = 470;
}

static void config_free(AppConfig* config) {
    INT index;
    if (!config) return;
    mem_free(config->soundFile);
    config->soundFile = NULL;
    for (index = 0; index < config->folderCount; ++index) folder_free(&config->folders[index]);
    config_zero(config);
}

static BOOL config_clone(AppConfig* destination, const AppConfig* source) {
    INT index;
    config_zero(destination);
    destination->iconSize = source->iconSize;
    destination->columns = source->columns;
    destination->gap = source->gap;
    destination->showText = source->showText;
    destination->showFolderNames = source->showFolderNames;
    destination->theme = source->theme;
    destination->animation = source->animation;
    destination->soundEnabled = source->soundEnabled;
    destination->soundFile = wdup(source->soundFile ? source->soundFile : L"");
    destination->showEditButton = source->showEditButton;
    destination->longPressEdit = source->longPressEdit;
    destination->showTrayIcon = source->showTrayIcon;
    destination->viewMode = source->viewMode;
    destination->xinputEnabled = source->xinputEnabled;
    destination->coverflowShowControls = source->coverflowShowControls;
    destination->coverflowExpanded = source->coverflowExpanded;
    destination->coverflowReflection = source->coverflowReflection;
    destination->coverflowSideLabels = source->coverflowSideLabels;
    destination->coverflowDeep = source->coverflowDeep;
    destination->coverflowAnimationSpeed = source->coverflowAnimationSpeed;
    if (!destination->soundFile) {
        config_free(destination);
        return FALSE;
    }
    wcopy_to(destination->fontName, LF_FACESIZE, source->fontName);
    destination->fontSize = source->fontSize;
    destination->fontWeight = source->fontWeight;
    destination->fontItalic = source->fontItalic;
    destination->iconShape = source->iconShape;
    destination->iconColorMode = source->iconColorMode;
    destination->iconShadow = source->iconShadow;
    destination->backgroundColor = source->backgroundColor;
    destination->backgroundOpacity = source->backgroundOpacity;
    destination->backgroundMargin = source->backgroundMargin;
    destination->locked = source->locked;
    destination->startWithWindows = source->startWithWindows;
    destination->x = source->x;
    destination->y = source->y;
    destination->width = source->width;
    destination->height = source->height;
    for (index = 0; index < source->folderCount; ++index) {
        if (!folder_set(&destination->folders[index], source->folders[index].name, source->folders[index].path)) {
            config_free(destination);
            return FALSE;
        }
        destination->folderCount++;
    }
    return TRUE;
}

static BOOL config_add_folder(AppConfig* config, LPCWSTR name, LPCWSTR path) {
    if (config->folderCount >= MAX_FOLDERS) return FALSE;
    if (!folder_set(&config->folders[config->folderCount], name, path)) return FALSE;
    config->folderCount++;
    return TRUE;
}

static void config_remove_folder(AppConfig* config, INT index) {
    INT cursor;
    if (!config || index < 0 || index >= config->folderCount) return;
    folder_free(&config->folders[index]);
    for (cursor = index; cursor + 1 < config->folderCount; ++cursor) {
        config->folders[cursor] = config->folders[cursor + 1];
    }
    memset(&config->folders[config->folderCount - 1], 0, sizeof(FolderConfig));
    config->folderCount--;
}

static void config_swap_folders(AppConfig* config, INT left, INT right) {
    FolderConfig temporary;
    if (!config || left < 0 || right < 0 || left >= config->folderCount || right >= config->folderCount) return;
    temporary = config->folders[left];
    config->folders[left] = config->folders[right];
    config->folders[right] = temporary;
}

static void create_default_folders(AppConfig* config) {
    WCHAR* accessRoot = path_combine(g_exeDir, L"Accesos");
    WCHAR* games = path_combine(accessRoot, L"Games");
    WCHAR* emulators = path_combine(accessRoot, L"Emulators");
    if (games) SHCreateDirectoryExW(NULL, games, NULL);
    if (emulators) SHCreateDirectoryExW(NULL, emulators, NULL);
    config_add_folder(config, L"Games", L"Accesos\\Juegos");
    config_add_folder(config, L"Emulators", L"Accesos\\Emuladores");
    mem_free(accessRoot);
    mem_free(games);
    mem_free(emulators);
}

static void save_config(void) {
    INT index;
    write_ini_int(L"General", L"IconSize", g_config.iconSize);
    write_ini_int(L"General", L"Columns", g_config.columns);
    write_ini_int(L"General", L"Gap", g_config.gap);
    write_ini_int(L"General", L"ShowText", g_config.showText ? 1 : 0);
    write_ini_int(L"General", L"ShowFolderNames", g_config.showFolderNames ? 1 : 0);
    write_ini_int(L"General", L"Theme", g_config.theme);
    write_ini_int(L"General", L"Animation", g_config.animation);
    write_ini_int(L"General", L"SoundEnabled", g_config.soundEnabled ? 1 : 0);
    WritePrivateProfileStringW(L"General", L"SoundFile", g_config.soundFile ? g_config.soundFile : L"", g_iniPath);
    write_ini_int(L"General", L"ShowEditButton", g_config.showEditButton ? 1 : 0);
    write_ini_int(L"General", L"LongPressEdit", g_config.longPressEdit ? 1 : 0);
    write_ini_int(L"General", L"ShowTrayIcon", g_config.showTrayIcon ? 1 : 0);
    write_ini_int(L"General", L"ViewMode", g_config.viewMode);
    write_ini_int(L"General", L"XInputEnabled", g_config.xinputEnabled ? 1 : 0);
    write_ini_int(L"General", L"CoverFlowShowControls", g_config.coverflowShowControls ? 1 : 0);
    write_ini_int(L"General", L"CoverFlowExpanded", g_config.coverflowExpanded ? 1 : 0);
    write_ini_int(L"General", L"CoverFlowReflection", g_config.coverflowReflection ? 1 : 0);
    write_ini_int(L"General", L"CoverFlowSideLabels", g_config.coverflowSideLabels ? 1 : 0);
    write_ini_int(L"General", L"CoverFlowDeep", g_config.coverflowDeep ? 1 : 0);
    write_ini_int(L"General", L"CoverFlowAnimationSpeed", g_config.coverflowAnimationSpeed);
    WritePrivateProfileStringW(L"General", L"FontName", g_config.fontName, g_iniPath);
    write_ini_int(L"General", L"FontSize", g_config.fontSize);
    write_ini_int(L"General", L"FontWeight", g_config.fontWeight);
    write_ini_int(L"General", L"FontItalic", g_config.fontItalic ? 1 : 0);
    write_ini_int(L"General", L"IconShape", g_config.iconShape);
    write_ini_int(L"General", L"IconColorMode", g_config.iconColorMode);
    write_ini_int(L"General", L"IconShadow", g_config.iconShadow ? 1 : 0);
    write_ini_int(L"General", L"BackgroundColor", (INT)g_config.backgroundColor);
    write_ini_int(L"General", L"BackgroundOpacity", g_config.backgroundOpacity);
    write_ini_int(L"General", L"BackgroundMargin", g_config.backgroundMargin);
    write_ini_int(L"General", L"Locked", g_config.locked ? 1 : 0);
    write_ini_int(L"General", L"StartWithWindows", g_config.startWithWindows ? 1 : 0);
    write_ini_int(L"General", L"X", g_config.x);
    write_ini_int(L"General", L"Y", g_config.y);
    write_ini_int(L"General", L"Width", g_config.width);
    write_ini_int(L"General", L"Height", g_config.height);
    write_ini_int(L"General", L"FolderCount", g_config.folderCount);
    for (index = 0; index < g_config.folderCount; ++index) {
        WCHAR section[32];
        WCHAR number[32];
        wcopy_to(section, 32, L"Folder");
        int_to_wstr(index + 1, number);
        {
            SIZE_T base = wlen(section);
            SIZE_T extra = wlen(number);
            if (base + extra < 31) {
                memcpy(section + base, number, (extra + 1) * sizeof(WCHAR));
            }
        }
        WritePrivateProfileStringW(section, L"Name", g_config.folders[index].name, g_iniPath);
        WritePrivateProfileStringW(section, L"Path", g_config.folders[index].path, g_iniPath);
    }
}

static void load_config(void) {
    AppConfig loaded;
    INT folderCount;
    INT index;
    config_defaults(&loaded);
    if (!file_exists(g_iniPath)) {
        create_unicode_ini_if_missing();
        create_default_folders(&loaded);
        g_config = loaded;
        save_config();
        return;
    }
    loaded.iconSize = int_clamp((INT)GetPrivateProfileIntW(L"General", L"IconSize", 64, g_iniPath), 16, 256);
    loaded.columns = int_clamp((INT)GetPrivateProfileIntW(L"General", L"Columns", 0, g_iniPath), 0, 20);
    loaded.gap = int_clamp((INT)GetPrivateProfileIntW(L"General", L"Gap", 10, g_iniPath), 0, 64);
    loaded.showText = GetPrivateProfileIntW(L"General", L"ShowText", 1, g_iniPath) != 0;
    loaded.showFolderNames = GetPrivateProfileIntW(L"General", L"ShowFolderNames", 1, g_iniPath) != 0;
    loaded.theme = int_clamp((INT)GetPrivateProfileIntW(L"General", L"Theme", THEME_TRANSPARENT, g_iniPath), THEME_CUSTOM, THEME_MAX);
    loaded.animation = int_clamp((INT)GetPrivateProfileIntW(L"General", L"Animation", ANIMATION_NONE, g_iniPath), ANIMATION_NONE, ANIMATION_MAX);
    loaded.soundEnabled = GetPrivateProfileIntW(L"General", L"SoundEnabled", 0, g_iniPath) != 0;
    loaded.showEditButton = GetPrivateProfileIntW(L"General", L"ShowEditButton", 1, g_iniPath) != 0;
    loaded.longPressEdit = GetPrivateProfileIntW(L"General", L"LongPressEdit", 1, g_iniPath) != 0;
    loaded.showTrayIcon = GetPrivateProfileIntW(L"General", L"ShowTrayIcon", 1, g_iniPath) != 0;
    loaded.viewMode = int_clamp((INT)GetPrivateProfileIntW(L"General", L"ViewMode", VIEW_GRID, g_iniPath), VIEW_GRID, VIEW_MAX);
    loaded.xinputEnabled = GetPrivateProfileIntW(L"General", L"XInputEnabled", 1, g_iniPath) != 0;
    loaded.coverflowShowControls = GetPrivateProfileIntW(L"General", L"CoverFlowShowControls", 1, g_iniPath) != 0;
    loaded.coverflowExpanded = GetPrivateProfileIntW(L"General", L"CoverFlowExpanded", 0, g_iniPath) != 0;
    loaded.coverflowReflection = GetPrivateProfileIntW(L"General", L"CoverFlowReflection", 1, g_iniPath) != 0;
    loaded.coverflowSideLabels = GetPrivateProfileIntW(L"General", L"CoverFlowSideLabels", 1, g_iniPath) != 0;
    loaded.coverflowDeep = GetPrivateProfileIntW(L"General", L"CoverFlowDeep", 0, g_iniPath) != 0;
    loaded.coverflowAnimationSpeed = int_clamp((INT)GetPrivateProfileIntW(L"General", L"CoverFlowAnimationSpeed", COVERFLOW_SPEED_NORMAL, g_iniPath), COVERFLOW_SPEED_FAST, COVERFLOW_SPEED_MAX);
    {
        WCHAR* soundFile = read_ini_string(L"General", L"SoundFile", L"Sonidos\\Abrir.wav");
        WCHAR* trimmedSound = wtrim_dup(soundFile ? soundFile : L"");
        mem_free(soundFile);
        mem_free(loaded.soundFile);
        loaded.soundFile = trimmedSound ? trimmedSound : wdup(L"Sonidos\\Abrir.wav");
    }
    {
        WCHAR* fontName = read_ini_string(L"General", L"FontName", L"Segoe UI");
        WCHAR* trimmedFont = wtrim_dup(fontName ? fontName : L"");
        if (trimmedFont && trimmedFont[0]) wcopy_to(loaded.fontName, LF_FACESIZE, trimmedFont);
        mem_free(trimmedFont);
        mem_free(fontName);
    }
    loaded.fontSize = int_clamp((INT)GetPrivateProfileIntW(L"General", L"FontSize", 9, g_iniPath), 6, 72);
    loaded.fontWeight = int_clamp((INT)GetPrivateProfileIntW(L"General", L"FontWeight", FW_NORMAL, g_iniPath), 100, 900);
    loaded.fontItalic = GetPrivateProfileIntW(L"General", L"FontItalic", 0, g_iniPath) != 0;
    loaded.iconShape = int_clamp((INT)GetPrivateProfileIntW(L"General", L"IconShape", ICON_SHAPE_ORIGINAL, g_iniPath), ICON_SHAPE_ORIGINAL, ICON_SHAPE_MAX);
    loaded.iconColorMode = int_clamp((INT)GetPrivateProfileIntW(L"General", L"IconColorMode", ICON_COLOR_NORMAL, g_iniPath), ICON_COLOR_NORMAL, ICON_COLOR_MAX);
    loaded.iconShadow = GetPrivateProfileIntW(L"General", L"IconShadow", 0, g_iniPath) != 0;
    loaded.backgroundColor = (COLORREF)GetPrivateProfileIntW(L"General", L"BackgroundColor", (INT)RGB(20, 21, 24), g_iniPath) & 0x00FFFFFFUL;
    loaded.backgroundOpacity = int_clamp((INT)GetPrivateProfileIntW(L"General", L"BackgroundOpacity", 88, g_iniPath), 0, 100);
    loaded.backgroundMargin = int_clamp((INT)GetPrivateProfileIntW(L"General", L"BackgroundMargin", 0, g_iniPath), 0, 64);
    loaded.locked = GetPrivateProfileIntW(L"General", L"Locked", 0, g_iniPath) != 0;
    loaded.startWithWindows = GetPrivateProfileIntW(L"General", L"StartWithWindows", 0, g_iniPath) != 0;
    loaded.x = (INT)GetPrivateProfileIntW(L"General", L"X", 70, g_iniPath);
    loaded.y = (INT)GetPrivateProfileIntW(L"General", L"Y", 70, g_iniPath);
    loaded.width = int_clamp((INT)GetPrivateProfileIntW(L"General", L"Width", 520, g_iniPath), MIN_WINDOW_WIDTH, 4000);
    loaded.height = int_clamp((INT)GetPrivateProfileIntW(L"General", L"Height", 470, g_iniPath), MIN_WINDOW_HEIGHT, 4000);
    folderCount = int_clamp((INT)GetPrivateProfileIntW(L"General", L"FolderCount", 0, g_iniPath), 0, MAX_FOLDERS);
    for (index = 0; index < folderCount; ++index) {
        WCHAR section[32];
        WCHAR number[32];
        WCHAR* name;
        WCHAR* path;
        WCHAR* trimmedName;
        WCHAR* trimmedPath;
        wcopy_to(section, 32, L"Folder");
        int_to_wstr(index + 1, number);
        {
            SIZE_T base = wlen(section);
            SIZE_T extra = wlen(number);
            memcpy(section + base, number, (extra + 1) * sizeof(WCHAR));
        }
        name = read_ini_string(section, L"Name", L"");
        path = read_ini_string(section, L"Path", L"");
        trimmedName = wtrim_dup(name ? name : L"");
        trimmedPath = wtrim_dup(path ? path : L"");
        mem_free(name);
        mem_free(path);
        if (trimmedPath && trimmedPath[0]) {
            WCHAR* fallback = NULL;
            LPCWSTR finalName = trimmedName;
            if (!trimmedName || !trimmedName[0]) {
                fallback = path_filename(trimmedPath);
                finalName = fallback ? fallback : L"Folder";
            }
            config_add_folder(&loaded, finalName, trimmedPath);
            mem_free(fallback);
        }
        mem_free(trimmedName);
        mem_free(trimmedPath);
    }
    g_config = loaded;
}

static BOOL set_start_with_windows(BOOL enabled, BOOL showError) {
    HKEY key = NULL;
    LONG opened = RegCreateKeyExW(HKEY_CURRENT_USER,
                                   L"Software\\Microsoft\\Windows\\CurrentVersion\\Run",
                                   0, NULL, 0, KEY_SET_VALUE, NULL, &key, NULL);
    LONG result;
    if (opened != ERROR_SUCCESS) {
        if (showError) MessageBoxW(g_widget, L"Windows startup registry key could not be opened.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    if (enabled) {
        SIZE_T length = wlen(g_exePath);
        WCHAR* command = (WCHAR*)mem_alloc((length + 3) * sizeof(WCHAR));
        if (!command) {
            RegCloseKey(key);
            return FALSE;
        }
        command[0] = L'\"';
        memcpy(command + 1, g_exePath, length * sizeof(WCHAR));
        command[length + 1] = L'\"';
        command[length + 2] = 0;
        result = RegSetValueExW(key, RUN_VALUE_NAME, 0, REG_SZ,
                                (CONST BYTE*)command,
                                (DWORD)((length + 3) * sizeof(WCHAR)));
        mem_free(command);
    } else {
        result = RegDeleteValueW(key, RUN_VALUE_NAME);
        if (result == ERROR_FILE_NOT_FOUND) result = ERROR_SUCCESS;
    }
    RegCloseKey(key);
    if (result != ERROR_SUCCESS && showError) {
        MessageBoxW(g_widget, L"Windows startup setting could not be changed.", APP_NAME, MB_ICONERROR);
    }
    return result == ERROR_SUCCESS;
}

static BOOL validate_sound_file(LPCWSTR configuredPath, HWND owner, BOOL showError,
                                WCHAR** resolvedPath) {
    WCHAR* resolved = resolve_app_file_path(configuredPath);
    if (resolvedPath) *resolvedPath = NULL;
    if (!resolved || !resolved[0]) {
        mem_free(resolved);
        if (showError) {
            MessageBoxW(owner, L"Select a WAV file for the launch sound.",
                        APP_NAME, MB_ICONWARNING);
        }
        return FALSE;
    }
    if (!path_has_wav_extension(resolved)) {
        if (showError) {
            MessageBoxW(owner,
                        L"To keep resource usage minimal, the sound must be a WAV file.",
                        APP_NAME, MB_ICONWARNING);
        }
        mem_free(resolved);
        return FALSE;
    }
    if (!file_exists(resolved)) {
        if (showError) {
            MessageBoxW(owner, L"The selected WAV file was not found.",
                        APP_NAME, MB_ICONWARNING);
        }
        mem_free(resolved);
        return FALSE;
    }
    if (resolvedPath) *resolvedPath = resolved;
    else mem_free(resolved);
    return TRUE;
}

static BOOL ensure_sound_engine(HWND owner, BOOL showError) {
    FARPROC address;
    if (g_playSoundW) return TRUE;
    g_winmmModule = LoadLibraryW(L"winmm.dll");
    if (!g_winmmModule) {
        if (showError) {
            MessageBoxW(owner, L"Windows could not load the native sound engine.",
                        APP_NAME, MB_ICONERROR);
        }
        return FALSE;
    }
    address = GetProcAddress(g_winmmModule, "PlaySoundW");
    g_playSoundW = NULL;
    memcpy(&g_playSoundW, &address, sizeof(g_playSoundW));
    if (!g_playSoundW) {
        FreeLibrary(g_winmmModule);
        g_winmmModule = NULL;
        if (showError) {
            MessageBoxW(owner, L"Windows could not find the native PlaySoundW function.",
                        APP_NAME, MB_ICONERROR);
        }
        return FALSE;
    }
    return TRUE;
}

static BOOL play_sound_path(LPCWSTR configuredPath, HWND owner, BOOL showError) {
    WCHAR* resolved = NULL;
    BOOL played;
    if (!validate_sound_file(configuredPath, owner, showError, &resolved)) return FALSE;
    if (!ensure_sound_engine(owner, showError)) {
        mem_free(resolved);
        return FALSE;
    }
    played = g_playSoundW(resolved, NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
    mem_free(resolved);
    if (!played && showError) {
        MessageBoxW(owner, L"Windows could not play the WAV file.",
                    APP_NAME, MB_ICONERROR);
    }
    return played;
}

static void play_configured_sound(void) {
    if (!g_config.soundEnabled || !g_config.soundFile || !g_config.soundFile[0]) return;
    play_sound_path(g_config.soundFile, g_widget, FALSE);
}

static void release_sound_engine(void) {
    if (g_playSoundW) g_playSoundW(NULL, NULL, 0);
    g_playSoundW = NULL;
    if (g_winmmModule) {
        FreeLibrary(g_winmmModule);
        g_winmmModule = NULL;
    }
}

static BOOL ensure_xinput_engine(void) {
    static LPCWSTR libraries[] = {
        L"xinput1_4.dll", L"xinput1_3.dll", L"xinput9_1_0.dll"
    };
    INT index;
    FARPROC address;
    if (g_xinputGetState) return TRUE;
    for (index = 0; index < (INT)(sizeof(libraries) / sizeof(libraries[0])); ++index) {
        g_xinputModule = LoadLibraryW(libraries[index]);
        if (!g_xinputModule) continue;
        address = GetProcAddress(g_xinputModule, "XInputGetState");
        g_xinputGetState = NULL;
        memcpy(&g_xinputGetState, &address, sizeof(g_xinputGetState));
        if (g_xinputGetState) break;
        FreeLibrary(g_xinputModule);
        g_xinputModule = NULL;
    }
    if (!g_xinputGetState) return FALSE;

    if (!g_user32InputModule) {
        g_user32InputModule = LoadLibraryW(L"user32.dll");
        if (g_user32InputModule) {
            address = GetProcAddress(g_user32InputModule, "GetForegroundWindow");
            g_getForegroundWindow = NULL;
            memcpy(&g_getForegroundWindow, &address, sizeof(g_getForegroundWindow));
            address = GetProcAddress(g_user32InputModule, "GetShellWindow");
            g_getShellWindow = NULL;
            memcpy(&g_getShellWindow, &address, sizeof(g_getShellWindow));
        }
    }
    return TRUE;
}

static void release_xinput_engine(void) {
    g_xinputGetState = NULL;
    if (g_xinputModule) {
        FreeLibrary(g_xinputModule);
        g_xinputModule = NULL;
    }
    g_getForegroundWindow = NULL;
    g_getShellWindow = NULL;
    if (g_user32InputModule) {
        FreeLibrary(g_user32InputModule);
        g_user32InputModule = NULL;
    }
    g_xinputPreviousButtons = 0;
    g_xinputPreviousDirection = 0;
    g_xinputNextRepeatTick = 0;
}

static BOOL coverflow_controller_allowed(void) {
    HWND foreground;
    HWND shell;
    if (!g_widget || !IsWindow(g_widget) || g_editMode ||
        g_config.viewMode != VIEW_COVERFLOW || !g_config.xinputEnabled) {
        return FALSE;
    }
    if (!g_getForegroundWindow) return TRUE;
    foreground = g_getForegroundWindow();
    if (!foreground) return TRUE;
    if (foreground == g_widget || foreground == g_desktopHost) return TRUE;
    shell = g_getShellWindow ? g_getShellWindow() : NULL;
    if (shell && foreground == shell) return TRUE;
    return FALSE;
}

static void process_xinput_state(void) {
    XInputStateLite state;
    WORD buttons;
    INT direction = 0;
    DWORD now;
    BOOL aPressed;
    BOOL aWasPressed;
    if (!coverflow_controller_allowed()) {
        g_xinputPreviousButtons = 0;
        g_xinputPreviousDirection = 0;
        g_xinputNextRepeatTick = 0;
        return;
    }
    if (!ensure_xinput_engine()) return;
    memset(&state, 0, sizeof(state));
    if (g_xinputGetState(0, &state) != 0) {
        g_xinputPreviousButtons = 0;
        g_xinputPreviousDirection = 0;
        g_xinputNextRepeatTick = 0;
        return;
    }

    buttons = state.Gamepad.wButtons;
    if ((buttons & XINPUT_GAMEPAD_DPAD_LEFT) ||
        state.Gamepad.sThumbLX < -XINPUT_THUMB_THRESHOLD) {
        direction = -1;
    } else if ((buttons & XINPUT_GAMEPAD_DPAD_RIGHT) ||
               state.Gamepad.sThumbLX > XINPUT_THUMB_THRESHOLD) {
        direction = 1;
    }

    now = GetTickCount();
    if (direction != g_xinputPreviousDirection) {
        if (direction != 0) {
            coverflow_move(direction);
            g_xinputNextRepeatTick = now + XINPUT_REPEAT_INITIAL_MS;
        } else {
            g_xinputNextRepeatTick = 0;
        }
    } else if (direction != 0 && g_xinputNextRepeatTick &&
               (INT)(now - g_xinputNextRepeatTick) >= 0) {
        coverflow_move(direction);
        g_xinputNextRepeatTick = now + XINPUT_REPEAT_MS;
    }

    aPressed = (buttons & XINPUT_GAMEPAD_A) != 0;
    aWasPressed = (g_xinputPreviousButtons & XINPUT_GAMEPAD_A) != 0;
    if (aPressed && !aWasPressed) {
        HitResult selected = coverflow_selected_hit();
        if (hit_valid(selected)) launch_shortcut(selected);
    }

    g_xinputPreviousDirection = direction;
    g_xinputPreviousButtons = buttons;
}

static void update_xinput_polling(void) {
    if (!g_controller) return;
    KillTimer(g_controller, TIMER_XINPUT);
    g_xinputPreviousButtons = 0;
    g_xinputPreviousDirection = 0;
    g_xinputNextRepeatTick = 0;
    if (g_config.viewMode == VIEW_COVERFLOW && g_config.xinputEnabled) {
        if (ensure_xinput_engine()) {
            SetTimer(g_controller, TIMER_XINPUT, XINPUT_POLL_MS, NULL);
        }
    } else {
        release_xinput_engine();
        if (g_config.viewMode != VIEW_COVERFLOW) release_coverflow_d3d();
    }
}

static HICON generic_application_icon(void) {
    HICON shared = LoadIconW(NULL, IDI_APPLICATION);
    return shared ? CopyIcon(shared) : NULL;
}

static HICON extract_icon_at_size(LPCWSTR path, INT iconIndex, INT size) {
    HICON icon = NULL;
    UINT iconId = 0;
    UINT extracted;
    HICON large = NULL;
    HICON small = NULL;
    if (!path || !path[0]) return NULL;
    extracted = PrivateExtractIconsW(path, iconIndex, size, size, &icon, &iconId, 1, LR_DEFAULTCOLOR);
    if (extracted != 0 && extracted != 0xFFFFFFFFUL && icon) return icon;
    if (ExtractIconExW(path, iconIndex, &large, &small, 1) > 0) {
        if (large) {
            if (small) DestroyIcon(small);
            return large;
        }
        if (small) return small;
    }
    return NULL;
}

static HICON load_shortcut_icon(LPCWSTR shortcutPath, INT requestedSize) {
    IShellLinkW* shellLink = NULL;
    IPersistFile* persistFile = NULL;
    HRESULT result;
    HICON icon = NULL;
    WCHAR* iconLocation = NULL;
    WCHAR* target = NULL;
    WIN32_FIND_DATAW targetData;
    INT iconIndex = 0;

    result = CoCreateInstance(&CLSID_ShellLink_Value, NULL, CLSCTX_INPROC_SERVER,
                              &IID_IShellLinkW_Value, (void**)&shellLink);
    if (FAILED(result) || !shellLink) return generic_application_icon();

    result = shellLink->lpVtbl->QueryInterface(shellLink, &IID_IPersistFile_Value, (void**)&persistFile);
    if (FAILED(result) || !persistFile) {
        shellLink->lpVtbl->Release(shellLink);
        return generic_application_icon();
    }

    result = persistFile->lpVtbl->Load(persistFile, shortcutPath, STGM_READ);
    persistFile->lpVtbl->Release(persistFile);
    if (FAILED(result)) {
        shellLink->lpVtbl->Release(shellLink);
        return generic_application_icon();
    }

    iconLocation = (WCHAR*)mem_calloc(MAX_PATH_CHARS * sizeof(WCHAR));
    target = (WCHAR*)mem_calloc(MAX_PATH_CHARS * sizeof(WCHAR));
    if (!iconLocation || !target) goto cleanup;

    if (SUCCEEDED(shellLink->lpVtbl->GetIconLocation(shellLink, iconLocation, MAX_PATH_CHARS, &iconIndex)) && iconLocation[0]) {
        WCHAR* resolvedIcon = resolve_icon_path(iconLocation, shortcutPath);
        if (resolvedIcon) {
            icon = extract_icon_at_size(resolvedIcon, iconIndex, requestedSize);
            mem_free(resolvedIcon);
            if (icon) goto cleanup;
        }
    }

    memset(&targetData, 0, sizeof(targetData));
    if (SUCCEEDED(shellLink->lpVtbl->GetPath(shellLink, target, MAX_PATH_CHARS, &targetData, SLGP_RAWPATH)) && target[0]) {
        WCHAR* resolvedTarget = expand_environment(target);
        if (resolvedTarget) {
            SHFILEINFOW fileInfo;
            icon = extract_icon_at_size(resolvedTarget, 0, requestedSize);
            if (!icon) {
                memset(&fileInfo, 0, sizeof(fileInfo));
                if (SHGetFileInfoW(resolvedTarget, 0, &fileInfo, sizeof(fileInfo), SHGFI_ICON | SHGFI_LARGEICON) && fileInfo.hIcon) {
                    icon = fileInfo.hIcon;
                }
            }
            mem_free(resolvedTarget);
            if (icon) goto cleanup;
        }
    }

    {
        PIDLIST_ABSOLUTE itemIdList = NULL;
        if (SUCCEEDED(shellLink->lpVtbl->GetIDList(shellLink, &itemIdList)) && itemIdList) {
            SHFILEINFOW fileInfo;
            memset(&fileInfo, 0, sizeof(fileInfo));
            if (SHGetFileInfoW((LPCWSTR)itemIdList, 0, &fileInfo, sizeof(fileInfo),
                               SHGFI_PIDL | SHGFI_ICON | SHGFI_LARGEICON) && fileInfo.hIcon) {
                icon = fileInfo.hIcon;
            }
            CoTaskMemFree(itemIdList);
        }
    }

cleanup:
    mem_free(iconLocation);
    mem_free(target);
    shellLink->lpVtbl->Release(shellLink);
    if (!icon) icon = generic_application_icon();
    return icon;
}

static void destroy_sections(void) {
    INT sectionIndex;
    stop_icon_animation();
    release_coverflow_textures();
    if (!g_sections) {
        g_sectionCount = 0;
        return;
    }
    for (sectionIndex = 0; sectionIndex < g_sectionCount; ++sectionIndex) {
        Section* section = &g_sections[sectionIndex];
        INT itemIndex;
        for (itemIndex = 0; itemIndex < section->itemCount; ++itemIndex) {
            LauncherItem* item = &section->items[itemIndex];
            mem_free(item->name);
            mem_free(item->shortcutPath);
            if (item->icon) DestroyIcon(item->icon);
        }
        mem_free(section->items);
    }
    mem_free(g_sections);
    g_sections = NULL;
    g_sectionCount = 0;
}

static BOOL section_append_item(Section* section, LauncherItem* item) {
    LauncherItem* resized;
    INT newCapacity;
    if (section->itemCount >= section->itemCapacity) {
        newCapacity = section->itemCapacity ? section->itemCapacity * 2 : 16;
        resized = (LauncherItem*)mem_realloc(section->items, (SIZE_T)newCapacity * sizeof(LauncherItem));
        if (!resized) return FALSE;
        section->items = resized;
        section->itemCapacity = newCapacity;
    }
    section->items[section->itemCount++] = *item;
    memset(item, 0, sizeof(*item));
    return TRUE;
}

static void sort_section_items(Section* section) {
    INT index;
    for (index = 1; index < section->itemCount; ++index) {
        LauncherItem current = section->items[index];
        INT position = index;
        while (position > 0 && wcompare_i(section->items[position - 1].name, current.name) > 0) {
            section->items[position] = section->items[position - 1];
            --position;
        }
        section->items[position] = current;
    }
}

static void enumerate_shortcuts(Section* section) {
    WCHAR* folderPath;
    WCHAR* searchPattern;
    HANDLE search;
    WIN32_FIND_DATAW findData;
    if (!section || !section->folder) return;
    folderPath = resolve_folder_path(section->folder->path);
    if (!folderPath || !directory_exists(folderPath)) {
        mem_free(folderPath);
        return;
    }
    searchPattern = path_combine(folderPath, L"*.lnk");
    if (!searchPattern) {
        mem_free(folderPath);
        return;
    }
    memset(&findData, 0, sizeof(findData));
    search = FindFirstFileW(searchPattern, &findData);
    if (search != INVALID_HANDLE_VALUE) {
        do {
            LauncherItem item;
            if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
            memset(&item, 0, sizeof(item));
            item.name = path_stem(findData.cFileName);
            item.shortcutPath = path_combine(folderPath, findData.cFileName);
            if (!item.name || !item.shortcutPath) {
                mem_free(item.name);
                mem_free(item.shortcutPath);
                continue;
            }
            {
                INT requestedIconSize = g_config.viewMode == VIEW_COVERFLOW
                                      ? int_max(g_config.iconSize, COVERFLOW_TEXTURE_SIZE)
                                      : g_config.iconSize;
                item.icon = load_shortcut_icon(item.shortcutPath, requestedIconSize);
            }
            if (!section_append_item(section, &item)) {
                mem_free(item.name);
                mem_free(item.shortcutPath);
                if (item.icon) DestroyIcon(item.icon);
                break;
            }
        } while (FindNextFileW(search, &findData));
        FindClose(search);
    }
    sort_section_items(section);
    mem_free(searchPattern);
    mem_free(folderPath);
}

static void clamp_scroll(HWND hwnd) {
    RECT client;
    INT visibleHeight;
    INT maximum;
    if (!hwnd) return;
    GetClientRect(hwnd, &client);
    visibleHeight = client.bottom - client.top;
    maximum = int_max(0, g_contentHeight - visibleHeight);
    g_scrollY = int_clamp(g_scrollY, 0, maximum);
}

static void layout_items(HWND hwnd) {
    RECT client;
    INT clientWidth;
    INT panelWidth;
    INT innerWidth;
    INT y;
    INT labelHeight;
    INT headerHeight;
    INT minimumCellWidth;
    INT cellHeight;
    INT sectionIndex;
    if (!hwnd) return;
    GetClientRect(hwnd, &client);
    clientWidth = int_max(1, client.right - client.left);
    panelWidth = int_max(120, clientWidth - OUTER_MARGIN * 2);
    innerWidth = int_max(40, panelWidth - PANEL_PADDING * 2);
    y = OUTER_MARGIN;
    labelHeight = g_config.showText ? g_labelAreaHeight : 0;
    headerHeight = g_config.showFolderNames ? g_headerAreaHeight : 0;
    minimumCellWidth = g_config.iconSize + 18;
    cellHeight = g_config.iconSize + labelHeight + 10;

    for (sectionIndex = 0; sectionIndex < g_sectionCount; ++sectionIndex) {
        Section* section = &g_sections[sectionIndex];
        INT columns = g_config.columns;
        INT cellWidth;
        INT rows;
        INT contentBlockHeight;
        INT panelHeight;
        INT gridX;
        INT gridY;
        INT itemIndex;
        if (columns <= 0) {
            columns = int_max(1, (innerWidth + g_config.gap) /
                                 int_max(1, minimumCellWidth + g_config.gap));
        }
        columns = int_max(1, columns);
        while (columns > 1) {
            INT testCellWidth = (innerWidth - (columns - 1) * g_config.gap) / columns;
            if (testCellWidth >= g_config.iconSize + 4) break;
            --columns;
        }
        section->columns = columns;
        cellWidth = int_max(g_config.iconSize + 4,
                            (innerWidth - (columns - 1) * g_config.gap) / columns);
        rows = section->itemCount == 0 ? 0 : (section->itemCount + columns - 1) / columns;
        contentBlockHeight = rows == 0 ? 38 : rows * cellHeight + int_max(0, rows - 1) * g_config.gap;
        panelHeight = headerHeight + PANEL_PADDING + contentBlockHeight + PANEL_PADDING;
        section->panelRect.left = OUTER_MARGIN;
        section->panelRect.top = y;
        section->panelRect.right = OUTER_MARGIN + panelWidth;
        section->panelRect.bottom = y + panelHeight;
        gridX = section->panelRect.left + PANEL_PADDING;
        gridY = section->panelRect.top + headerHeight + PANEL_PADDING;
        for (itemIndex = 0; itemIndex < section->itemCount; ++itemIndex) {
            INT row = itemIndex / columns;
            INT column = itemIndex % columns;
            INT left = gridX + column * (cellWidth + g_config.gap);
            INT top = gridY + row * (cellHeight + g_config.gap);
            section->items[itemIndex].cellRect.left = left;
            section->items[itemIndex].cellRect.top = top;
            section->items[itemIndex].cellRect.right = left + cellWidth;
            section->items[itemIndex].cellRect.bottom = top + cellHeight;
        }
        y += panelHeight + SECTION_GAP;
    }
    if (g_sectionCount == 0) y += 90;
    g_contentHeight = y + OUTER_MARGIN - SECTION_GAP;
    clamp_scroll(hwnd);
}

static void reload_items(void) {
    INT index;
    destroy_sections();
    g_sectionCount = g_config.folderCount;
    if (g_sectionCount > 0) {
        g_sections = (Section*)mem_calloc((SIZE_T)g_sectionCount * sizeof(Section));
        if (!g_sections) {
            g_sectionCount = 0;
            return;
        }
        for (index = 0; index < g_sectionCount; ++index) {
            g_sections[index].folder = &g_config.folders[index];
            enumerate_shortcuts(&g_sections[index]);
        }
    }
    {
        INT total = coverflow_total_items();
        if (total <= 0) g_coverflowIndex = 0;
        else g_coverflowIndex = int_clamp(g_coverflowIndex, 0, total - 1);
    }
    if (g_widget) {
        layout_items(g_widget);
        InvalidateRect(g_widget, NULL, FALSE);
    }
}

static void recreate_fonts(HWND hwnd) {
    UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
    INT labelPointSize = int_clamp(g_config.fontSize, 6, 72);
    INT headerPointSize = labelPointSize;
    INT coverNamePointSize = int_clamp(int_max(13, labelPointSize + 4), 8, 72);
    INT coverSidePointSize = int_clamp(int_max(9, labelPointSize), 8, 72);
    INT labelHeight = -int_max(1, (labelPointSize * (INT)dpi + 36) / 72);
    INT headerHeight = -int_max(1, (headerPointSize * (INT)dpi + 36) / 72);
    INT coverNameHeight = -int_max(1, (coverNamePointSize * (INT)dpi + 36) / 72);
    INT coverSideHeight = -int_max(1, (coverSidePointSize * (INT)dpi + 36) / 72);
    INT headerWeight = int_max(g_config.fontWeight, FW_SEMIBOLD);
    if (g_headerFont) DeleteObject(g_headerFont);
    if (g_labelFont) DeleteObject(g_labelFont);
    if (g_coverflowNameFont) DeleteObject(g_coverflowNameFont);
    if (g_coverflowSideFont) DeleteObject(g_coverflowSideFont);
    g_headerFont = CreateFontW(headerHeight, 0, 0, 0, headerWeight,
                               g_config.fontItalic, FALSE, FALSE,
                               DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                               g_config.fontName[0] ? g_config.fontName : L"Segoe UI");
    g_labelFont = CreateFontW(labelHeight, 0, 0, 0, g_config.fontWeight,
                              g_config.fontItalic, FALSE, FALSE,
                              DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                              ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                              g_config.fontName[0] ? g_config.fontName : L"Segoe UI");
    g_coverflowNameFont = CreateFontW(coverNameHeight, 0, 0, 0, FW_SEMIBOLD,
                                      FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                      g_config.fontName[0] ? g_config.fontName : L"Segoe UI");
    g_coverflowSideFont = CreateFontW(coverSideHeight, 0, 0, 0, FW_NORMAL,
                                      FALSE, FALSE, FALSE,
                                      DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                      CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                      g_config.fontName[0] ? g_config.fontName : L"Segoe UI");
    g_labelAreaHeight = int_max(18, (labelPointSize * (INT)dpi + 36) / 72 + (9 * (INT)dpi + 48) / 96);
    g_headerAreaHeight = int_max((HEADER_HEIGHT_MIN * (INT)dpi + 48) / 96,
                                (headerPointSize * (INT)dpi + 36) / 72 + (12 * (INT)dpi + 48) / 96);
}

static void apply_background_region(HWND hwnd) {
    RECT client;
    INT width;
    INT height;
    INT margin;
    INT radius;
    HRGN region;
    if (!hwnd) return;
    GetClientRect(hwnd, &client);
    width = int_max(1, client.right - client.left);
    height = int_max(1, client.bottom - client.top);
    margin = int_clamp(g_config.backgroundMargin, 0, 64);
    margin = int_min(margin, int_max(0, (int_min(width, height) - 2) / 2));
    radius = int_max(8, int_min(24, int_min(width, height) / 8));
    region = CreateRoundRectRgn(margin, margin,
                                int_max(margin + 1, width - margin + 1),
                                int_max(margin + 1, height - margin + 1),
                                radius, radius);
    if (region && !SetWindowRgn(hwnd, region, TRUE)) DeleteObject(region);
}

static void sync_background_bounds(HWND hwnd) {
    RECT windowRect;
    POINT topLeft;
    HWND parent;
    INT width;
    INT height;
    if (!hwnd || !g_background || !IsWindow(g_background)) return;
    if (!GetWindowRect(hwnd, &windowRect)) return;
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    parent = GetParent(g_background);
    if (parent) ScreenToClient(parent, &topLeft);
    width = int_max(1, windowRect.right - windowRect.left);
    height = int_max(1, windowRect.bottom - windowRect.top);
    SetWindowPos(g_background, hwnd, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE);
    apply_background_region(g_background);
}

static BOOL ensure_shell_notify_icon(void) {
    HMODULE module;
    FARPROC address;
    if (g_shellNotifyIconW) return TRUE;
    module = GetModuleHandleW(L"shell32.dll");
    if (!module) return FALSE;
    address = GetProcAddress(module, "Shell_NotifyIconW");
    if (!address) return FALSE;
    memcpy(&g_shellNotifyIconW, &address, sizeof(g_shellNotifyIconW));
    return g_shellNotifyIconW != NULL;
}

static void fill_tray_icon_data(NotifyIconDataWLite* data) {
    memset(data, 0, sizeof(*data));
    data->cbSize = sizeof(*data);
    data->hWnd = g_controller;
    data->uID = TRAY_ICON_ID;
    data->uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    data->uCallbackMessage = WM_APP_TRAY;
    data->hIcon = LoadIconW(NULL, IDI_APPLICATION);
    wcopy_to(data->szTip, 128, L"Desktop Folder Widget — tap to edit");
}

static void remove_tray_icon(void) {
    NotifyIconDataWLite data;
    if (!g_trayIconAdded) return;
    if (ensure_shell_notify_icon() && g_controller) {
        fill_tray_icon_data(&data);
        g_shellNotifyIconW(NIM_DELETE, &data);
    }
    g_trayIconAdded = FALSE;
}

static void update_tray_icon(void) {
    NotifyIconDataWLite data;
    if (!g_controller || !IsWindow(g_controller)) return;
    if (!g_config.showTrayIcon) {
        remove_tray_icon();
        return;
    }
    if (g_trayIconAdded || !ensure_shell_notify_icon()) return;
    fill_tray_icon_data(&data);
    if (g_shellNotifyIconW(NIM_ADD, &data)) g_trayIconAdded = TRUE;
}

static void sync_edit_overlay_bounds(HWND widget) {
    RECT windowRect;
    POINT topLeft;
    HWND parent;
    INT width;
    INT height;
    if (!widget || !g_editOverlay || !IsWindow(g_editOverlay)) return;
    if (!GetWindowRect(widget, &windowRect)) return;
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    parent = GetParent(g_editOverlay);
    if (parent) ScreenToClient(parent, &topLeft);
    width = int_max(1, windowRect.right - windowRect.left);
    height = int_max(1, windowRect.bottom - windowRect.top);
    SetWindowPos(g_editOverlay, HWND_TOP, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

static void sync_coverflow_capture_bounds(HWND widget) {
    RECT windowRect;
    POINT topLeft;
    HWND parent;
    INT width;
    INT height;
    if (!widget || !g_coverflowCapture || !IsWindow(g_coverflowCapture)) return;
    if (!GetWindowRect(widget, &windowRect)) return;
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    parent = GetParent(g_coverflowCapture);
    if (parent) ScreenToClient(parent, &topLeft);
    width = int_max(1, windowRect.right - windowRect.left);
    height = int_max(1, windowRect.bottom - windowRect.top);
    SetWindowPos(g_coverflowCapture, widget, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

static HWND create_coverflow_capture_window(HWND widget) {
    HWND parent;
    DWORD style;
    RECT windowRect;
    POINT topLeft;
    INT width;
    INT height;
    HWND capture;
    if (!widget) return NULL;
    parent = GetParent(widget);
    if (!GetWindowRect(widget, &windowRect)) return NULL;
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    if (parent) ScreenToClient(parent, &topLeft);
    width = int_max(1, windowRect.right - windowRect.left);
    height = int_max(1, windowRect.bottom - windowRect.top);
    style = parent ? (WS_CHILD | WS_CLIPSIBLINGS) : WS_POPUP;
    capture = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
                              COVERFLOW_CAPTURE_CLASS, L"", style,
                              topLeft.x, topLeft.y, width, height,
                              parent, NULL, g_instance, NULL);
    if (!capture) return NULL;
    g_coverflowCapture = capture;
    SetLayeredWindowAttributes(capture, 0, COVERFLOW_CAPTURE_ALPHA, LWA_ALPHA);
    SetWindowPos(capture, widget, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ShowWindow(capture, SW_SHOWNOACTIVATE);
    return capture;
}

static void update_coverflow_capture(void) {
    BOOL needed = g_config.viewMode == VIEW_COVERFLOW && !g_editMode &&
                  g_widget && IsWindow(g_widget);
    if (needed) {
        if (!g_coverflowCapture || !IsWindow(g_coverflowCapture)) {
            create_coverflow_capture_window(g_widget);
        } else {
            sync_coverflow_capture_bounds(g_widget);
        }
    } else if (g_coverflowCapture && IsWindow(g_coverflowCapture)) {
        DestroyWindow(g_coverflowCapture);
        g_coverflowCapture = NULL;
    }
}

static HWND create_edit_overlay_window(HWND widget) {
    HWND parent;
    DWORD style;
    RECT windowRect;
    POINT topLeft;
    INT width;
    INT height;
    HWND overlay;
    if (!widget) return NULL;
    parent = GetParent(widget);
    if (!GetWindowRect(widget, &windowRect)) return NULL;
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    if (parent) ScreenToClient(parent, &topLeft);
    width = int_max(1, windowRect.right - windowRect.left);
    height = int_max(1, windowRect.bottom - windowRect.top);
    style = parent ? (WS_CHILD | WS_CLIPSIBLINGS) : WS_POPUP;
    overlay = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_LAYERED | WS_EX_NOACTIVATE,
                              EDIT_OVERLAY_CLASS, L"", style,
                              topLeft.x, topLeft.y, width, height,
                              parent, NULL, g_instance, NULL);
    if (!overlay) return NULL;
    g_editOverlay = overlay;
    SetLayeredWindowAttributes(overlay, 0, EDIT_OVERLAY_ALPHA, LWA_ALPHA);
    SetWindowPos(overlay, HWND_TOP, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE | SWP_SHOWWINDOW);
    ShowWindow(overlay, SW_SHOWNOACTIVATE);
    UpdateWindow(overlay);
    return overlay;
}

static void set_edit_mode(BOOL enabled) {
    if (!enabled) {
        g_editMode = FALSE;
        if (g_editOverlay && IsWindow(g_editOverlay)) DestroyWindow(g_editOverlay);
        g_editOverlay = NULL;
        update_coverflow_capture();
        if (g_widget && IsWindow(g_widget)) InvalidateRect(g_widget, NULL, FALSE);
        return;
    }
    g_editMode = TRUE;
    update_coverflow_capture();
    if (!g_widget || !IsWindow(g_widget)) return;
    if ((!g_editOverlay || !IsWindow(g_editOverlay)) &&
        !create_edit_overlay_window(g_widget)) {
        g_editMode = FALSE;
        MessageBoxW(g_widget,
                    L"Edit mode could not be enabled. The widget is still working normally.",
                    APP_NAME, MB_ICONERROR);
    }
    if (g_widget && IsWindow(g_widget)) InvalidateRect(g_widget, NULL, FALSE);
}

static void update_background_window(void) {
    BYTE alpha;
    BOOL visible;
    if (!g_background || !IsWindow(g_background)) return;
    visible = g_config.viewMode != VIEW_COVERFLOW &&
              g_config.theme == THEME_CUSTOM && g_config.backgroundOpacity > 0;
    alpha = (BYTE)int_clamp((g_config.backgroundOpacity * 255 + 50) / 100, 0, 255);
    SetLayeredWindowAttributes(g_background, 0, alpha, LWA_ALPHA);
    apply_background_region(g_background);
    InvalidateRect(g_background, NULL, FALSE);
    if (visible) {
        sync_background_bounds(g_widget);
        ShowWindow(g_background, SW_SHOWNOACTIVATE);
    } else {
        ShowWindow(g_background, SW_HIDE);
    }
}

static void apply_widget_theme(HWND hwnd) {
    LONG_PTR exStyle;
    if (!hwnd) return;
    exStyle = GetWindowLongPtrW(hwnd, GWL_EXSTYLE);
    if ((exStyle & WS_EX_LAYERED) == 0) {
        SetWindowLongPtrW(hwnd, GWL_EXSTYLE, exStyle | WS_EX_LAYERED);
        SetWindowPos(hwnd, NULL, 0, 0, 0, 0,
                     SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE | SWP_FRAMECHANGED);
    }
    SetLayeredWindowAttributes(hwnd, TRANSPARENT_KEY, 255, LWA_COLORKEY);
    SetWindowRgn(hwnd, NULL, TRUE);
    if (g_config.viewMode != VIEW_COVERFLOW &&
        g_config.theme == THEME_CUSTOM && g_config.backgroundOpacity > 0) {
        if (!g_background || !IsWindow(g_background)) create_background_window(hwnd);
        else update_background_window();
    } else if (g_background && IsWindow(g_background)) {
        DestroyWindow(g_background);
    }
    sync_edit_overlay_bounds(hwnd);
    update_coverflow_capture();
    InvalidateRect(hwnd, NULL, FALSE);
}

static void rect_offset(RECT* rect, INT x, INT y) {
    rect->left += x;
    rect->right += x;
    rect->top += y;
    rect->bottom += y;
}

static BOOL point_in_rect(CONST RECT* rect, POINT point) {
    return point.x >= rect->left && point.x < rect->right && point.y >= rect->top && point.y < rect->bottom;
}

static BOOL get_animation_area(HWND hwnd, RECT* area) {
    RECT client;
    INT padding;
    Section* section;
    if (!hwnd || !area || !g_animationActive || g_animationHit.section < 0 || g_animationHit.item < 0) return FALSE;
    if (g_animationHit.section >= g_sectionCount) return FALSE;
    section = &g_sections[g_animationHit.section];
    if (g_animationHit.item >= section->itemCount) return FALSE;
    *area = section->items[g_animationHit.item].cellRect;
    rect_offset(area, 0, -g_scrollY);
    padding = int_max(8, g_config.iconSize / 4);
    area->left -= padding;
    area->right += padding;
    area->top -= padding;
    area->bottom += padding;
    GetClientRect(hwnd, &client);
    area->left = int_max(area->left, client.left);
    area->top = int_max(area->top, client.top);
    area->right = int_min(area->right, client.right);
    area->bottom = int_min(area->bottom, client.bottom);
    return area->right > area->left && area->bottom > area->top;
}

static void invalidate_animation_area(HWND hwnd) {
    RECT area;
    if (get_animation_area(hwnd, &area)) InvalidateRect(hwnd, &area, FALSE);
    else if (hwnd) InvalidateRect(hwnd, NULL, FALSE);
}

static void draw_text_shadowed(HDC target, LPCWSTR text, RECT* rect, UINT format,
                               COLORREF color, COLORREF shadowColor) {
    RECT shadow = *rect;
    shadow.left += 1; shadow.right += 1; shadow.top += 1; shadow.bottom += 1;
    SetTextColor(target, shadowColor);
    DrawTextW(target, text, -1, &shadow, format);
    SetTextColor(target, color);
    DrawTextW(target, text, -1, rect, format);
}

static void animated_icon_geometry(INT sectionIndex, INT itemIndex,
                                   INT baseX, INT baseY,
                                   INT* drawX, INT* drawY, INT* drawSize) {
    static CONST INT wave[ANIMATION_FRAME_COUNT] = {0, 1, 2, 3, 3, 2, 1, 0};
    static CONST INT wiggle[ANIMATION_FRAME_COUNT] = {0, -3, 3, -2, 2, -1, 1, 0};
    INT frame;
    INT phase;
    INT delta;
    *drawX = baseX;
    *drawY = baseY;
    *drawSize = g_config.iconSize;
    if (!g_animationActive || g_animationHit.section != sectionIndex || g_animationHit.item != itemIndex) return;
    frame = int_clamp(g_animationFrame, 0, ANIMATION_FRAME_COUNT - 1);
    phase = wave[frame];
    switch (g_config.animation) {
        case ANIMATION_PULSE:
            delta = int_max(1, (g_config.iconSize * phase) / 24);
            *drawSize += delta;
            *drawX -= delta / 2;
            *drawY -= delta / 2;
            break;
        case ANIMATION_BOUNCE:
            *drawY -= (int_max(4, g_config.iconSize / 6) * phase) / 3;
            break;
        case ANIMATION_WIGGLE:
            *drawX += int_max(2, g_config.iconSize / 22) * wiggle[frame];
            break;
        case ANIMATION_PRESS:
            delta = int_max(1, (g_config.iconSize * phase) / 20);
            *drawSize = int_max(8, g_config.iconSize - delta);
            *drawX += delta / 2;
            *drawY += delta / 2;
            break;
        default:
            break;
    }
}

static void destroy_icon_scratch(void) {
    if (g_iconScratchDc && g_iconScratchOldBitmap) {
        SelectObject(g_iconScratchDc, g_iconScratchOldBitmap);
    }
    if (g_shadowScratchDc && g_shadowScratchOldBitmap) {
        SelectObject(g_shadowScratchDc, g_shadowScratchOldBitmap);
    }
    if (g_iconScratchBitmap) DeleteObject(g_iconScratchBitmap);
    if (g_shadowScratchBitmap) DeleteObject(g_shadowScratchBitmap);
    if (g_iconScratchDc) DeleteDC(g_iconScratchDc);
    if (g_shadowScratchDc) DeleteDC(g_shadowScratchDc);
    g_iconScratchDc = NULL;
    g_shadowScratchDc = NULL;
    g_iconScratchBitmap = NULL;
    g_shadowScratchBitmap = NULL;
    g_iconScratchOldBitmap = NULL;
    g_shadowScratchOldBitmap = NULL;
    g_iconScratchPixels = NULL;
    g_shadowScratchPixels = NULL;
    g_iconScratchSize = 0;
}

static BOOL ensure_icon_scratch(INT requiredSize) {
    BITMAPINFO info;
    INT newSize;
    if (requiredSize <= 0) return FALSE;
    if (g_iconScratchDc && g_shadowScratchDc && g_iconScratchSize >= requiredSize) return TRUE;
    newSize = 64;
    while (newSize < requiredSize && newSize < 512) newSize *= 2;
    if (newSize < requiredSize) newSize = requiredSize;
    destroy_icon_scratch();
    memset(&info, 0, sizeof(info));
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = newSize;
    info.bmiHeader.biHeight = -newSize;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    g_iconScratchDc = CreateCompatibleDC(NULL);
    g_shadowScratchDc = CreateCompatibleDC(NULL);
    if (!g_iconScratchDc || !g_shadowScratchDc) {
        destroy_icon_scratch();
        return FALSE;
    }
    g_iconScratchBitmap = CreateDIBSection(g_iconScratchDc, &info, DIB_RGB_COLORS,
                                            (VOID**)&g_iconScratchPixels, NULL, 0);
    g_shadowScratchBitmap = CreateDIBSection(g_shadowScratchDc, &info, DIB_RGB_COLORS,
                                              (VOID**)&g_shadowScratchPixels, NULL, 0);
    if (!g_iconScratchBitmap || !g_shadowScratchBitmap ||
        !g_iconScratchPixels || !g_shadowScratchPixels) {
        destroy_icon_scratch();
        return FALSE;
    }
    g_iconScratchOldBitmap = SelectObject(g_iconScratchDc, g_iconScratchBitmap);
    g_shadowScratchOldBitmap = SelectObject(g_shadowScratchDc, g_shadowScratchBitmap);
    g_iconScratchSize = newSize;
    return TRUE;
}

static INT edge_coverage(INT metric, INT inner, INT outer) {
    if (metric <= inner) return 255;
    if (metric >= outer || outer <= inner) return 0;
    return ((outer - metric) * 255) / (outer - inner);
}

static INT icon_shape_coverage(INT shape, INT x, INT y, INT size) {
    INT dx;
    INT dy;
    if (shape == ICON_SHAPE_ORIGINAL || size <= 2) return 255;
    if (shape == ICON_SHAPE_ROUNDED) {
        INT radius = int_max(3, size / 5);
        INT cornerX = 0;
        INT cornerY = 0;
        INT distanceSquared;
        INT outer;
        INT inner;
        if (x < radius) cornerX = radius - x;
        else if (x >= size - radius) cornerX = x - (size - radius - 1);
        if (y < radius) cornerY = radius - y;
        else if (y >= size - radius) cornerY = y - (size - radius - 1);
        if (cornerX == 0 || cornerY == 0) return 255;
        distanceSquared = cornerX * cornerX + cornerY * cornerY;
        outer = radius * radius;
        inner = int_max(0, radius - 1);
        inner *= inner;
        return edge_coverage(distanceSquared, inner, outer);
    }
    dx = int_abs(2 * x + 1 - size);
    dy = int_abs(2 * y + 1 - size);
    if (shape == ICON_SHAPE_CIRCLE) {
        INT metric = dx * dx + dy * dy;
        INT outer = size * size;
        INT innerRadius = int_max(0, size - 2);
        return edge_coverage(metric, innerRadius * innerRadius, outer);
    }
    if (shape == ICON_SHAPE_HEXAGON) {
        INT metric = 2 * dx + dy;
        INT outer = 2 * size;
        return edge_coverage(metric, int_max(0, outer - 4), outer);
    }
    if (shape == ICON_SHAPE_DIAMOND) {
        INT metric = dx + dy;
        INT outer = size;
        return edge_coverage(metric, int_max(0, outer - 2), outer);
    }
    return 255;
}

static BOOL prepare_styled_icon(HICON icon, INT size) {
    SIZE_T totalBytes;
    INT x;
    INT y;
    if (!icon || !ensure_icon_scratch(size)) return FALSE;
    totalBytes = (SIZE_T)g_iconScratchSize * (SIZE_T)g_iconScratchSize * 4;
    memset(g_iconScratchPixels, 0, totalBytes);
    memset(g_shadowScratchPixels, 0xFF, totalBytes);
    DrawIconEx(g_iconScratchDc, 0, 0, icon, size, size, 0, NULL, DI_NORMAL);
    DrawIconEx(g_shadowScratchDc, 0, 0, icon, size, size, 0, NULL, DI_NORMAL);
    for (y = 0; y < size; ++y) {
        BYTE* blackRow = g_iconScratchPixels + (SIZE_T)y * (SIZE_T)g_iconScratchSize * 4;
        BYTE* whiteRow = g_shadowScratchPixels + (SIZE_T)y * (SIZE_T)g_iconScratchSize * 4;
        for (x = 0; x < size; ++x) {
            BYTE* black = blackRow + x * 4;
            BYTE* white = whiteRow + x * 4;
            INT deltaBlue = int_clamp((INT)white[0] - (INT)black[0], 0, 255);
            INT deltaGreen = int_clamp((INT)white[1] - (INT)black[1], 0, 255);
            INT deltaRed = int_clamp((INT)white[2] - (INT)black[2], 0, 255);
            INT transparentPart = int_max(deltaBlue, int_max(deltaGreen, deltaRed));
            INT alpha = 255 - transparentPart;
            INT coverage = icon_shape_coverage(g_config.iconShape, x, y, size);
            if (coverage < 255) {
                black[0] = (BYTE)(((INT)black[0] * coverage + 127) / 255);
                black[1] = (BYTE)(((INT)black[1] * coverage + 127) / 255);
                black[2] = (BYTE)(((INT)black[2] * coverage + 127) / 255);
                alpha = (alpha * coverage + 127) / 255;
            }
            if (g_config.iconColorMode == ICON_COLOR_GRAYSCALE) {
                INT gray = ((INT)black[2] * 77 + (INT)black[1] * 150 + (INT)black[0] * 29) >> 8;
                black[0] = black[1] = black[2] = (BYTE)gray;
            } else if (g_config.iconColorMode == ICON_COLOR_WHITE) {
                black[0] = black[1] = black[2] = (BYTE)alpha;
            } else if (g_config.iconColorMode == ICON_COLOR_BLACK) {
                black[0] = black[1] = black[2] = 0;
            }
            black[3] = (BYTE)alpha;
            white[0] = 0;
            white[1] = 0;
            white[2] = 0;
            white[3] = (BYTE)((alpha * 96 + 127) / 255);
        }
    }
    return TRUE;
}

static void draw_styled_icon(HDC target, HICON icon, INT x, INT y, INT drawSize) {
    BLENDFUNCTION blend;
    INT baseSize = int_max(g_config.iconSize, int_min(drawSize, 256));
    if (!target || !icon || drawSize <= 0) return;
    if (g_config.iconShape == ICON_SHAPE_ORIGINAL &&
        g_config.iconColorMode == ICON_COLOR_NORMAL &&
        !g_config.iconShadow) {
        DrawIconEx(target, x, y, icon, drawSize, drawSize, 0, NULL, DI_NORMAL);
        return;
    }
    if (!prepare_styled_icon(icon, baseSize)) {
        DrawIconEx(target, x, y, icon, drawSize, drawSize, 0, NULL, DI_NORMAL);
        return;
    }
    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;
    if (g_config.iconShadow) {
        INT offset = int_max(2, drawSize / 24 + 1);
        GdiAlphaBlend(target, x + offset, y + offset, drawSize, drawSize,
                      g_shadowScratchDc, 0, 0, baseSize, baseSize, blend);
    }
    GdiAlphaBlend(target, x, y, drawSize, drawSize,
                  g_iconScratchDc, 0, 0, baseSize, baseSize, blend);
}


static FARPROC d3d_method(void* object, INT index) {
    if (!object) return NULL;
    return (*(FARPROC**)object)[index];
}

static ULONG d3d_release_object(void* object) {
    typedef ULONG (WINAPI *ReleaseFunction)(void*);
    ReleaseFunction releaseFunction;
    FARPROC address;
    if (!object) return 0;
    address = d3d_method(object, 2);
    releaseFunction = NULL;
    memcpy(&releaseFunction, &address, sizeof(releaseFunction));
    return releaseFunction ? releaseFunction(object) : 0;
}

static void d3d_identity(D3DMatrixLite* matrix) {
    INT row;
    INT column;
    if (!matrix) return;
    memset(matrix, 0, sizeof(*matrix));
    for (row = 0; row < 4; ++row) {
        for (column = 0; column < 4; ++column) {
            matrix->m[row][column] = row == column ? 1.0f : 0.0f;
        }
    }
}

static void release_coverflow_frame(void) {
    if (g_coverflowFrameDc && g_coverflowFrameOldBitmap) {
        SelectObject(g_coverflowFrameDc, g_coverflowFrameOldBitmap);
    }
    if (g_coverflowFrameBitmap) DeleteObject(g_coverflowFrameBitmap);
    if (g_coverflowFrameDc) DeleteDC(g_coverflowFrameDc);
    g_coverflowFrameDc = NULL;
    g_coverflowFrameBitmap = NULL;
    g_coverflowFrameOldBitmap = NULL;
    g_coverflowFramePixels = NULL;
    g_coverflowFrameWidth = 0;
    g_coverflowFrameHeight = 0;
}

static BOOL ensure_coverflow_frame(INT width, INT height) {
    BITMAPINFO info;
    if (width <= 0 || height <= 0) return FALSE;
    if (g_coverflowFrameDc && g_coverflowFramePixels &&
        g_coverflowFrameWidth == width && g_coverflowFrameHeight == height) {
        return TRUE;
    }
    release_coverflow_frame();
    memset(&info, 0, sizeof(info));
    info.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    info.bmiHeader.biWidth = width;
    info.bmiHeader.biHeight = -height;
    info.bmiHeader.biPlanes = 1;
    info.bmiHeader.biBitCount = 32;
    info.bmiHeader.biCompression = BI_RGB;
    g_coverflowFrameDc = CreateCompatibleDC(NULL);
    if (!g_coverflowFrameDc) return FALSE;
    g_coverflowFrameBitmap = CreateDIBSection(g_coverflowFrameDc, &info, DIB_RGB_COLORS,
                                               (VOID**)&g_coverflowFramePixels, NULL, 0);
    if (!g_coverflowFrameBitmap || !g_coverflowFramePixels) {
        release_coverflow_frame();
        return FALSE;
    }
    g_coverflowFrameOldBitmap = SelectObject(g_coverflowFrameDc, g_coverflowFrameBitmap);
    g_coverflowFrameWidth = width;
    g_coverflowFrameHeight = height;
    return TRUE;
}

static void release_coverflow_textures(void) {
    INT index;
    for (index = 0; index < COVERFLOW_TEXTURE_CACHE; ++index) {
        if (g_coverflowTextures[index].texture) {
            d3d_release_object(g_coverflowTextures[index].texture);
        }
        g_coverflowTextures[index].icon = NULL;
        g_coverflowTextures[index].texture = NULL;
        g_coverflowTextures[index].stamp = 0;
    }
    g_coverflowTextureStamp = 0;
}

static void release_coverflow_d3d(void) {
    release_coverflow_textures();
    if (g_d3dReadback) d3d_release_object(g_d3dReadback);
    if (g_d3dRenderTarget) d3d_release_object(g_d3dRenderTarget);
    if (g_d3dDevice) d3d_release_object(g_d3dDevice);
    if (g_d3d9) d3d_release_object(g_d3d9);
    g_d3dReadback = NULL;
    g_d3dRenderTarget = NULL;
    g_d3dDevice = NULL;
    g_d3d9 = NULL;
    g_d3dWidth = 0;
    g_d3dHeight = 0;
    g_direct3DCreate9 = NULL;
    if (g_d3d9Module) {
        FreeLibrary(g_d3d9Module);
        g_d3d9Module = NULL;
    }
    release_coverflow_frame();
}

static BOOL ensure_coverflow_d3d(INT width, INT height) {
    typedef HRESULT (WINAPI *CreateDeviceFunction)(void*, UINT, INT, HWND, DWORD,
                                                   D3DPresentParametersLite*, void**);
    typedef HRESULT (WINAPI *CreateRenderTargetFunction)(void*, UINT, UINT, INT, INT,
                                                         DWORD, BOOL, void**, HANDLE*);
    typedef HRESULT (WINAPI *CreateOffscreenFunction)(void*, UINT, UINT, INT, INT,
                                                      void**, HANDLE*);
    FARPROC address;
    CreateDeviceFunction createDevice;
    CreateRenderTargetFunction createRenderTarget;
    CreateOffscreenFunction createOffscreen;
    D3DPresentParametersLite present;
    HRESULT result;
    if (!g_widget || width <= 0 || height <= 0) return FALSE;
    if (g_d3dDevice && g_d3dRenderTarget && g_d3dReadback &&
        g_d3dWidth == width && g_d3dHeight == height) {
        return ensure_coverflow_frame(width, height);
    }

    release_coverflow_d3d();
    g_d3d9Module = LoadLibraryW(L"d3d9.dll");
    if (!g_d3d9Module) return FALSE;
    address = GetProcAddress(g_d3d9Module, "Direct3DCreate9");
    g_direct3DCreate9 = NULL;
    memcpy(&g_direct3DCreate9, &address, sizeof(g_direct3DCreate9));
    if (!g_direct3DCreate9) {
        release_coverflow_d3d();
        return FALSE;
    }
    g_d3d9 = g_direct3DCreate9(D3D_SDK_VERSION);
    if (!g_d3d9) {
        release_coverflow_d3d();
        return FALSE;
    }

    memset(&present, 0, sizeof(present));
    present.BackBufferWidth = (UINT)width;
    present.BackBufferHeight = (UINT)height;
    present.BackBufferFormat = D3DFMT_UNKNOWN;
    present.BackBufferCount = 1;
    present.MultiSampleType = D3DMULTISAMPLE_NONE;
    present.SwapEffect = D3DSWAPEFFECT_DISCARD;
    present.hDeviceWindow = g_widget;
    present.Windowed = TRUE;
    present.EnableAutoDepthStencil = FALSE;
    present.PresentationInterval = D3DPRESENT_INTERVAL_IMMEDIATE;

    address = d3d_method(g_d3d9, 16);
    createDevice = NULL;
    memcpy(&createDevice, &address, sizeof(createDevice));
    if (!createDevice) {
        release_coverflow_d3d();
        return FALSE;
    }
    result = createDevice(g_d3d9, D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, g_widget,
                          D3DCREATE_HARDWARE_VERTEXPROCESSING, &present, &g_d3dDevice);
    if (FAILED(result) || !g_d3dDevice) {
        result = createDevice(g_d3d9, D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, g_widget,
                              D3DCREATE_SOFTWARE_VERTEXPROCESSING, &present, &g_d3dDevice);
    }
    if (FAILED(result) || !g_d3dDevice) {
        release_coverflow_d3d();
        return FALSE;
    }

    address = d3d_method(g_d3dDevice, 28);
    createRenderTarget = NULL;
    memcpy(&createRenderTarget, &address, sizeof(createRenderTarget));
    address = d3d_method(g_d3dDevice, 36);
    createOffscreen = NULL;
    memcpy(&createOffscreen, &address, sizeof(createOffscreen));
    if (!createRenderTarget || !createOffscreen) {
        release_coverflow_d3d();
        return FALSE;
    }

    result = createRenderTarget(g_d3dDevice, (UINT)width, (UINT)height, D3DFMT_A8R8G8B8,
                                D3DMULTISAMPLE_NONE, 0, FALSE, &g_d3dRenderTarget, NULL);
    if (FAILED(result) || !g_d3dRenderTarget) {
        release_coverflow_d3d();
        return FALSE;
    }
    result = createOffscreen(g_d3dDevice, (UINT)width, (UINT)height, D3DFMT_A8R8G8B8,
                             D3DPOOL_SYSTEMMEM, &g_d3dReadback, NULL);
    if (FAILED(result) || !g_d3dReadback || !ensure_coverflow_frame(width, height)) {
        release_coverflow_d3d();
        return FALSE;
    }

    g_d3dWidth = width;
    g_d3dHeight = height;
    return TRUE;
}

static void* coverflow_d3d_texture(HICON icon) {
    typedef HRESULT (WINAPI *CreateTextureFunction)(void*, UINT, UINT, UINT, DWORD, INT, INT,
                                                    void**, HANDLE*);
    typedef HRESULT (WINAPI *LockTextureFunction)(void*, UINT, D3DLockedRectLite*, const RECT*, DWORD);
    typedef HRESULT (WINAPI *UnlockTextureFunction)(void*, UINT);
    INT index;
    INT replaceIndex = 0;
    DWORD oldestStamp = 0xFFFFFFFFUL;
    FARPROC unused = NULL;
    FARPROC address;
    CreateTextureFunction createTexture;
    LockTextureFunction lockTexture;
    UnlockTextureFunction unlockTexture;
    D3DLockedRectLite locked;
    void* texture = NULL;
    HRESULT result;
    if (!icon || !g_d3dDevice) return NULL;

    ++g_coverflowTextureStamp;
    if (!g_coverflowTextureStamp) ++g_coverflowTextureStamp;
    for (index = 0; index < COVERFLOW_TEXTURE_CACHE; ++index) {
        if (g_coverflowTextures[index].texture && g_coverflowTextures[index].icon == icon) {
            g_coverflowTextures[index].stamp = g_coverflowTextureStamp;
            return g_coverflowTextures[index].texture;
        }
        if (!g_coverflowTextures[index].texture) {
            replaceIndex = index;
            oldestStamp = 0;
            break;
        }
        if (g_coverflowTextures[index].stamp < oldestStamp) {
            oldestStamp = g_coverflowTextures[index].stamp;
            replaceIndex = index;
        }
    }

    if (!prepare_styled_icon(icon, COVERFLOW_TEXTURE_SIZE)) return NULL;
    address = d3d_method(g_d3dDevice, 23);
    createTexture = NULL;
    memcpy(&createTexture, &address, sizeof(createTexture));
    if (!createTexture) return NULL;
    result = createTexture(g_d3dDevice, COVERFLOW_TEXTURE_SIZE, COVERFLOW_TEXTURE_SIZE, 1, 0,
                           D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &texture, NULL);
    if (FAILED(result) || !texture) return NULL;

    address = d3d_method(texture, 19);
    lockTexture = NULL;
    memcpy(&lockTexture, &address, sizeof(lockTexture));
    address = d3d_method(texture, 20);
    unlockTexture = NULL;
    memcpy(&unlockTexture, &address, sizeof(unlockTexture));
    if (!lockTexture || !unlockTexture) {
        d3d_release_object(texture);
        return NULL;
    }
    memset(&locked, 0, sizeof(locked));
    result = lockTexture(texture, 0, &locked, NULL, 0);
    if (FAILED(result) || !locked.pBits) {
        d3d_release_object(texture);
        return NULL;
    }
    for (index = 0; index < COVERFLOW_TEXTURE_SIZE; ++index) {
        BYTE* destination = (BYTE*)locked.pBits + (SIZE_T)index * (SIZE_T)locked.Pitch;
        BYTE* source = g_iconScratchPixels +
                       (SIZE_T)index * (SIZE_T)g_iconScratchSize * 4;
        memcpy(destination, source, COVERFLOW_TEXTURE_SIZE * 4);
    }
    unlockTexture(texture, 0);

    if (g_coverflowTextures[replaceIndex].texture) {
        d3d_release_object(g_coverflowTextures[replaceIndex].texture);
    }
    g_coverflowTextures[replaceIndex].icon = icon;
    g_coverflowTextures[replaceIndex].texture = texture;
    g_coverflowTextures[replaceIndex].stamp = g_coverflowTextureStamp;
    (void)unused;
    return texture;
}

static float float_abs(float value) {
    return value < 0.0f ? -value : value;
}

static float float_min(float a, float b) {
    return a < b ? a : b;
}

static DWORD coverflow_animation_duration(void) {
    if (g_config.coverflowAnimationSpeed == COVERFLOW_SPEED_FAST) return 170;
    if (g_config.coverflowAnimationSpeed == COVERFLOW_SPEED_CINEMATIC) return 340;
    return COVERFLOW_ANIMATION_MS;
}

static float coverflow_current_animation_offset(void) {
    DWORD elapsed;
    DWORD duration = coverflow_animation_duration();
    float t;
    float eased;
    if (!g_coverflowAnimating) return 0.0f;
    elapsed = GetTickCount() - g_coverflowAnimStartTick;
    if (elapsed >= duration) {
        g_coverflowAnimating = FALSE;
        g_coverflowAnimOffset = 0.0f;
        if (g_widget) KillTimer(g_widget, TIMER_COVERFLOW_ANIMATION);
        return 0.0f;
    }
    t = (float)elapsed / (float)duration;
    eased = t * t * (3.0f - 2.0f * t);
    return g_coverflowAnimOffset * (1.0f - eased);
}

static BOOL draw_coverflow_d3d(HDC target, INT width, INT height, float animationOffset) {
    typedef HRESULT (WINAPI *SetRenderTargetFunction)(void*, DWORD, void*);
    typedef HRESULT (WINAPI *ClearFunction)(void*, DWORD, const void*, DWORD, DWORD, float, DWORD);
    typedef HRESULT (WINAPI *BeginEndFunction)(void*);
    typedef HRESULT (WINAPI *SetTransformFunction)(void*, INT, const D3DMatrixLite*);
    typedef HRESULT (WINAPI *SetRenderStateFunction)(void*, INT, DWORD);
    typedef HRESULT (WINAPI *SetTextureFunction)(void*, DWORD, void*);
    typedef HRESULT (WINAPI *SetTextureStageStateFunction)(void*, DWORD, INT, DWORD);
    typedef HRESULT (WINAPI *SetSamplerStateFunction)(void*, DWORD, INT, DWORD);
    typedef HRESULT (WINAPI *SetFVFFunction)(void*, DWORD);
    typedef HRESULT (WINAPI *DrawPrimitiveUPFunction)(void*, INT, UINT, const void*, UINT);
    typedef HRESULT (WINAPI *GetRenderTargetDataFunction)(void*, void*, void*);
    typedef HRESULT (WINAPI *LockSurfaceFunction)(void*, D3DLockedRectLite*, const RECT*, DWORD);
    typedef HRESULT (WINAPI *UnlockSurfaceFunction)(void*);
    FARPROC address;
    SetRenderTargetFunction setRenderTarget;
    ClearFunction clearFunction;
    BeginEndFunction beginScene;
    BeginEndFunction endScene;
    SetTransformFunction setTransform;
    SetRenderStateFunction setRenderState;
    SetTextureFunction setTexture;
    SetTextureStageStateFunction setTextureStageState;
    SetSamplerStateFunction setSamplerState;
    SetFVFFunction setFVF;
    DrawPrimitiveUPFunction drawPrimitiveUP;
    GetRenderTargetDataFunction getRenderTargetData;
    LockSurfaceFunction lockSurface;
    UnlockSurfaceFunction unlockSurface;
    D3DMatrixLite identity;
    D3DMatrixLite projection;
    INT total;
    INT order;
    INT slots[9] = { -4, 4, -3, 3, -2, 2, -1, 1, 0 };
    INT slotCount = g_config.coverflowExpanded ? 9 : 7;
    INT slotStart = g_config.coverflowExpanded ? 0 : 2;
    D3DLockedRectLite locked;
    BLENDFUNCTION blend;
    HRESULT result;
    if (!target || !ensure_coverflow_d3d(width, height)) return FALSE;

    address = d3d_method(g_d3dDevice, 37); setRenderTarget = NULL; memcpy(&setRenderTarget, &address, sizeof(setRenderTarget));
    address = d3d_method(g_d3dDevice, 43); clearFunction = NULL; memcpy(&clearFunction, &address, sizeof(clearFunction));
    address = d3d_method(g_d3dDevice, 41); beginScene = NULL; memcpy(&beginScene, &address, sizeof(beginScene));
    address = d3d_method(g_d3dDevice, 42); endScene = NULL; memcpy(&endScene, &address, sizeof(endScene));
    address = d3d_method(g_d3dDevice, 44); setTransform = NULL; memcpy(&setTransform, &address, sizeof(setTransform));
    address = d3d_method(g_d3dDevice, 57); setRenderState = NULL; memcpy(&setRenderState, &address, sizeof(setRenderState));
    address = d3d_method(g_d3dDevice, 65); setTexture = NULL; memcpy(&setTexture, &address, sizeof(setTexture));
    address = d3d_method(g_d3dDevice, 67); setTextureStageState = NULL; memcpy(&setTextureStageState, &address, sizeof(setTextureStageState));
    address = d3d_method(g_d3dDevice, 69); setSamplerState = NULL; memcpy(&setSamplerState, &address, sizeof(setSamplerState));
    address = d3d_method(g_d3dDevice, 89); setFVF = NULL; memcpy(&setFVF, &address, sizeof(setFVF));
    address = d3d_method(g_d3dDevice, 83); drawPrimitiveUP = NULL; memcpy(&drawPrimitiveUP, &address, sizeof(drawPrimitiveUP));
    address = d3d_method(g_d3dDevice, 32); getRenderTargetData = NULL; memcpy(&getRenderTargetData, &address, sizeof(getRenderTargetData));
    address = d3d_method(g_d3dReadback, 13); lockSurface = NULL; memcpy(&lockSurface, &address, sizeof(lockSurface));
    address = d3d_method(g_d3dReadback, 14); unlockSurface = NULL; memcpy(&unlockSurface, &address, sizeof(unlockSurface));
    if (!setRenderTarget || !clearFunction || !beginScene || !endScene || !setTransform ||
        !setRenderState || !setTexture || !setTextureStageState || !setSamplerState ||
        !setFVF || !drawPrimitiveUP || !getRenderTargetData || !lockSurface || !unlockSurface) {
        release_coverflow_d3d();
        return FALSE;
    }

    if (FAILED(setRenderTarget(g_d3dDevice, 0, g_d3dRenderTarget))) return FALSE;
    if (FAILED(clearFunction(g_d3dDevice, 0, NULL, D3DCLEAR_TARGET, 0x00000000UL, 1.0f, 0))) return FALSE;

    d3d_identity(&identity);
    memset(&projection, 0, sizeof(projection));
    {
        float aspect = height > 0 ? (float)width / (float)height : 1.7777778f;
        float f = 1.72f;
        float nearPlane = 1.0f;
        float farPlane = 20.0f;
        projection.m[0][0] = f / aspect;
        projection.m[1][1] = f;
        projection.m[2][2] = farPlane / (farPlane - nearPlane);
        projection.m[2][3] = 1.0f;
        projection.m[3][2] = (-nearPlane * farPlane) / (farPlane - nearPlane);
    }
    setTransform(g_d3dDevice, D3DTS_WORLD, &identity);
    setTransform(g_d3dDevice, D3DTS_VIEW, &identity);
    setTransform(g_d3dDevice, D3DTS_PROJECTION, &projection);
    setRenderState(g_d3dDevice, D3DRS_ZENABLE, FALSE);
    setRenderState(g_d3dDevice, D3DRS_CULLMODE, D3DCULL_NONE);
    setRenderState(g_d3dDevice, D3DRS_LIGHTING, FALSE);
    setRenderState(g_d3dDevice, D3DRS_ALPHABLENDENABLE, TRUE);
    setRenderState(g_d3dDevice, D3DRS_SRCBLEND, D3DBLEND_ONE);
    setRenderState(g_d3dDevice, D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    setTextureStageState(g_d3dDevice, 0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    setTextureStageState(g_d3dDevice, 0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    setTextureStageState(g_d3dDevice, 0, D3DTSS_COLORARG2, D3DTA_DIFFUSE);
    setTextureStageState(g_d3dDevice, 0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    setTextureStageState(g_d3dDevice, 0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    setTextureStageState(g_d3dDevice, 0, D3DTSS_ALPHAARG2, D3DTA_DIFFUSE);
    setSamplerState(g_d3dDevice, 0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    setSamplerState(g_d3dDevice, 0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    setSamplerState(g_d3dDevice, 0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
    setFVF(g_d3dDevice, D3DFVF_XYZ | D3DFVF_DIFFUSE | D3DFVF_TEX1);

    total = coverflow_total_items();
    if (total <= 0) return FALSE;
    if (FAILED(beginScene(g_d3dDevice))) return FALSE;

    for (order = 0; order < slotCount; ++order) {
        INT slot = slots[slotStart + order];
        INT flat = g_coverflowIndex + slot;
        HitResult hit;
        LauncherItem* item;
        float position = (float)slot + animationOffset;
        float absPosition = float_abs(position);
        float sign;
        float t;
        float cosValue;
        float sinValue;
        float centerX;
        float centerY = 0.24f;
        float centerZ;
        float scale;
        float halfWidth;
        float halfHeight;
        BYTE opacity;
        DWORD color;
        void* texture;
        D3DVertexLite vertices[4];
        INT vertexIndex;
        float localX[4] = { -1.0f, 1.0f, -1.0f, 1.0f };
        float localY[4] = { 1.0f, 1.0f, -1.0f, -1.0f };
        float texU[4] = { 0.0f, 1.0f, 0.0f, 1.0f };
        float texV[4] = { 0.0f, 0.0f, 1.0f, 1.0f };

        if (absPosition > (g_config.coverflowExpanded ? 4.25f : 2.75f)) continue;
        while (flat < 0) flat += total;
        while (flat >= total) flat -= total;
        hit = coverflow_hit_from_index(flat);
        if (!hit_valid(hit)) continue;
        item = &g_sections[hit.section].items[hit.item];
        if (!item->icon) continue;
        texture = coverflow_d3d_texture(item->icon);
        if (!texture) continue;

        sign = position < 0.0f ? -1.0f : (position > 0.0f ? 1.0f : 0.0f);
        t = float_min(absPosition, 1.0f);
        cosValue = 1.0f - (g_config.coverflowDeep ? 0.62f : 0.50f) * t;
        sinValue = (g_config.coverflowDeep ? 0.95f : 0.86f) * t * sign;
        if (absPosition > 1.0f) {
            float extra = float_min(absPosition - 1.0f, 1.5f);
            cosValue -= 0.07f * extra;
            sinValue += 0.05f * extra * sign;
        }
        if (g_config.coverflowExpanded) {
            if (absPosition <= 1.0f) {
                centerX = sign * 1.34f * absPosition;
            } else {
                centerX = sign * (1.34f + 0.58f * (absPosition - 1.0f));
            }
            centerZ = (g_config.coverflowDeep ? 3.34f : 3.22f) +
                      (g_config.coverflowDeep ? 0.86f : 0.74f) * absPosition;
            scale = 1.0f - (g_config.coverflowDeep ? 0.095f : 0.085f) *
                    float_min(absPosition, 3.5f);
        } else {
            if (absPosition <= 1.0f) {
                centerX = sign * 1.48f * absPosition;
            } else {
                centerX = sign * (1.48f + 0.78f * (absPosition - 1.0f));
            }
            centerZ = (g_config.coverflowDeep ? 3.28f : 3.15f) +
                      (g_config.coverflowDeep ? 1.06f : 0.92f) * absPosition;
            scale = 1.0f - (g_config.coverflowDeep ? 0.115f : 0.10f) *
                    float_min(absPosition, 2.0f);
        }
        halfWidth = 0.92f * scale;
        halfHeight = 0.92f * scale;
        opacity = absPosition < 0.30f ? 255 :
                  (absPosition < 1.30f ? 226 : 176);
        color = ((DWORD)opacity << 24) | ((DWORD)opacity << 16) |
                ((DWORD)opacity << 8) | (DWORD)opacity;

        for (vertexIndex = 0; vertexIndex < 4; ++vertexIndex) {
            float lx = localX[vertexIndex] * halfWidth;
            float ly = localY[vertexIndex] * halfHeight;
            float rotatedX = lx * cosValue;
            float rotatedZ = -lx * sinValue;
            vertices[vertexIndex].x = centerX + rotatedX;
            vertices[vertexIndex].y = centerY + ly;
            vertices[vertexIndex].z = centerZ + rotatedZ;
            vertices[vertexIndex].color = color;
            vertices[vertexIndex].u = texU[vertexIndex];
            vertices[vertexIndex].v = texV[vertexIndex];
        }

        setTexture(g_d3dDevice, 0, texture);
        drawPrimitiveUP(g_d3dDevice, D3DPT_TRIANGLESTRIP, 2,
                        vertices, sizeof(D3DVertexLite));

        if (g_config.coverflowReflection) {
            DWORD topAlpha = absPosition < 0.35f ? 92 : (absPosition < 1.35f ? 62 : 38);
            DWORD topColor = (topAlpha << 24) | (topAlpha << 16) |
                             (topAlpha << 8) | topAlpha;
            float reflectionCenterY = centerY - halfHeight * 2.12f - 0.10f;
            float reflectionHalfHeight = halfHeight * 0.46f;
            for (vertexIndex = 0; vertexIndex < 4; ++vertexIndex) {
                float lx = localX[vertexIndex] * halfWidth;
                float ly = localY[vertexIndex] * reflectionHalfHeight;
                float rotatedX = lx * cosValue;
                float rotatedZ = -lx * sinValue;
                vertices[vertexIndex].x = centerX + rotatedX;
                vertices[vertexIndex].y = reflectionCenterY + ly;
                vertices[vertexIndex].z = centerZ + rotatedZ + 0.03f;
                vertices[vertexIndex].color = vertexIndex < 2 ? topColor : 0x00000000UL;
                vertices[vertexIndex].u = texU[vertexIndex];
                vertices[vertexIndex].v = 1.0f - texV[vertexIndex];
            }
            drawPrimitiveUP(g_d3dDevice, D3DPT_TRIANGLESTRIP, 2,
                            vertices, sizeof(D3DVertexLite));
        }
    }
    endScene(g_d3dDevice);

    result = getRenderTargetData(g_d3dDevice, g_d3dRenderTarget, g_d3dReadback);
    if (FAILED(result)) return FALSE;
    memset(&locked, 0, sizeof(locked));
    result = lockSurface(g_d3dReadback, &locked, NULL, 0);
    if (FAILED(result) || !locked.pBits) return FALSE;
    {
        INT row;
        for (row = 0; row < height; ++row) {
            BYTE* destination = g_coverflowFramePixels + (SIZE_T)row * (SIZE_T)width * 4;
            BYTE* source = (BYTE*)locked.pBits + (SIZE_T)row * (SIZE_T)locked.Pitch;
            memcpy(destination, source, (SIZE_T)width * 4);
        }
    }
    unlockSurface(g_d3dReadback);

    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;
    GdiAlphaBlend(target, 0, 0, width, height,
                  g_coverflowFrameDc, 0, 0, width, height, blend);
    return TRUE;
}

static void coverflow_bilinear_sample(const BYTE* source, INT stridePixels, INT size,
                                      INT fixedX, INT fixedY, BYTE* output) {
    INT x0 = int_clamp(fixedX >> 16, 0, size - 1);
    INT y0 = int_clamp(fixedY >> 16, 0, size - 1);
    INT x1 = int_min(size - 1, x0 + 1);
    INT y1 = int_min(size - 1, y0 + 1);
    INT fx = fixedX & 0xFFFF;
    INT fy = fixedY & 0xFFFF;
    INT invX = 65536 - fx;
    INT invY = 65536 - fy;
    const BYTE* p00 = source + ((SIZE_T)y0 * (SIZE_T)stridePixels + x0) * 4;
    const BYTE* p10 = source + ((SIZE_T)y0 * (SIZE_T)stridePixels + x1) * 4;
    const BYTE* p01 = source + ((SIZE_T)y1 * (SIZE_T)stridePixels + x0) * 4;
    const BYTE* p11 = source + ((SIZE_T)y1 * (SIZE_T)stridePixels + x1) * 4;
    INT channel;
    for (channel = 0; channel < 4; ++channel) {
        unsigned __int64 top = (unsigned __int64)p00[channel] * (unsigned)invX +
                               (unsigned __int64)p10[channel] * (unsigned)fx;
        unsigned __int64 bottom = (unsigned __int64)p01[channel] * (unsigned)invX +
                                  (unsigned __int64)p11[channel] * (unsigned)fx;
        unsigned __int64 value = top * (unsigned)invY + bottom * (unsigned)fy;
        output[channel] = (BYTE)((value + 0x80000000ULL) >> 32);
    }
}

static void draw_coverflow_card_3d(HDC target, HICON icon, const RECT* destination,
                                   INT side, INT perspectivePercent, BYTE opacity) {
    INT width;
    INT height;
    INT required;
    INT sourceSize = COVERFLOW_TEXTURE_SIZE;
    SIZE_T clearBytes;
    INT x;
    INT y;
    BLENDFUNCTION blend;
    if (!target || !icon || !destination) return;
    width = destination->right - destination->left;
    height = destination->bottom - destination->top;
    if (width <= 1 || height <= 1) return;
    required = int_max(sourceSize, int_max(width, height));
    if (!ensure_icon_scratch(required)) return;
    if (!prepare_styled_icon(icon, sourceSize)) return;

    clearBytes = (SIZE_T)g_iconScratchSize * (SIZE_T)g_iconScratchSize * 4;
    memset(g_shadowScratchPixels, 0, clearBytes);

    for (x = 0; x < width; ++x) {
        INT normalized = width <= 1 ? 0 : (x * 65535) / (width - 1);
        INT farWeight;
        INT inset;
        INT top;
        INT bottom;
        if (side < 0) farWeight = 65535 - normalized;
        else if (side > 0) farWeight = normalized;
        else farWeight = 0;
        inset = (height * perspectivePercent * farWeight) / (100 * 65535 * 2);
        top = inset;
        bottom = height - inset;
        if (bottom <= top + 1) continue;
        for (y = top; y < bottom; ++y) {
            INT fixedV = (INT)(((unsigned __int64)(y - top) * (unsigned)(sourceSize - 1) << 16) /
                               (unsigned)int_max(1, bottom - top - 1));
            INT fixedX = (INT)(((unsigned __int64)x * (unsigned)(sourceSize - 1) << 16) /
                               (unsigned)int_max(1, width - 1));
            BYTE sample[4];
            BYTE* pixel = g_shadowScratchPixels +
                          ((SIZE_T)y * (SIZE_T)g_iconScratchSize + x) * 4;
            coverflow_bilinear_sample(g_iconScratchPixels, g_iconScratchSize,
                                      sourceSize, fixedX, fixedV, sample);
            pixel[0] = (BYTE)(((INT)sample[0] * opacity + 127) / 255);
            pixel[1] = (BYTE)(((INT)sample[1] * opacity + 127) / 255);
            pixel[2] = (BYTE)(((INT)sample[2] * opacity + 127) / 255);
            pixel[3] = (BYTE)(((INT)sample[3] * opacity + 127) / 255);
        }
    }

    blend.BlendOp = AC_SRC_OVER;
    blend.BlendFlags = 0;
    blend.SourceConstantAlpha = 255;
    blend.AlphaFormat = AC_SRC_ALPHA;
    GdiAlphaBlend(target, destination->left, destination->top, width, height,
                  g_shadowScratchDc, 0, 0, width, height, blend);
}

static INT coverflow_safe_bottom(HWND hwnd) {
    RECT client;
    RECT windowRect;
    RECT workArea;
    INT bottom;
    if (!hwnd || !GetClientRect(hwnd, &client)) return 0;
    bottom = client.bottom;
    if (GetWindowRect(hwnd, &windowRect) && get_monitor_work_area(hwnd, &workArea)) {
        INT workBottomInClient = workArea.bottom - windowRect.top;
        bottom = int_min(bottom, workBottomInClient);
    }
    return int_max(client.top, bottom);
}

static INT color_luminance(COLORREF color) {
    INT red = (INT)(color & 0xFF);
    INT green = (INT)((color >> 8) & 0xFF);
    INT blue = (INT)((color >> 16) & 0xFF);
    return (red * 77 + green * 150 + blue * 29) >> 8;
}

static void widget_text_colors(COLORREF* heading, COLORREF* label,
                               COLORREF* muted, COLORREF* shadow) {
    BOOL useDarkText = g_config.theme == THEME_CUSTOM &&
                       g_config.backgroundOpacity >= 55 &&
                       color_luminance(g_config.backgroundColor) >= 165;
    if (useDarkText) {
        *heading = RGB(18, 19, 21);
        *label = RGB(25, 26, 29);
        *muted = RGB(70, 72, 77);
        *shadow = RGB(245, 245, 245);
    } else {
        *heading = RGB(247, 248, 250);
        *label = RGB(238, 239, 242);
        *muted = RGB(174, 178, 187);
        *shadow = RGB(0, 0, 0);
    }
}

static void get_edit_button_rect(HWND hwnd, RECT* rect) {
    RECT client;
    UINT dpi;
    INT hitSize;
    INT inset;
    if (!rect) return;
    memset(rect, 0, sizeof(*rect));
    if (!hwnd || !GetClientRect(hwnd, &client)) return;
    dpi = GetDpiForWindow(hwnd);
    hitSize = scale_px(EDIT_BUTTON_HIT_LOGICAL, dpi);
    inset = scale_px(4, dpi);
    rect->right = int_max(1, client.right - inset);
    rect->left = int_max(client.left, rect->right - hitSize);
    rect->top = int_max(client.top, inset);
    rect->bottom = int_min(client.bottom, rect->top + hitSize);
}

static BOOL point_in_edit_button(HWND hwnd, POINT point) {
    RECT rect;
    if (!g_config.showEditButton) return FALSE;
    get_edit_button_rect(hwnd, &rect);
    return point.x >= rect.left && point.x < rect.right &&
           point.y >= rect.top && point.y < rect.bottom;
}

static void draw_touch_edit_button(HDC target, HWND hwnd) {
    RECT hit;
    RECT visual;
    UINT dpi;
    INT visualSize;
    INT radius;
    INT centerX;
    INT centerY;
    INT stroke;
    COLORREF fillColor;
    HBRUSH fillBrush;
    HPEN borderPen;
    HPEN glyphPen;
    HGDIOBJ previousBrush;
    HGDIOBJ previousPen;
    if (!target || !hwnd || !g_config.showEditButton) return;
    get_edit_button_rect(hwnd, &hit);
    if (hit.right <= hit.left || hit.bottom <= hit.top) return;
    dpi = GetDpiForWindow(hwnd);
    visualSize = scale_px(EDIT_BUTTON_VISUAL_LOGICAL, dpi);
    visualSize = int_min(visualSize, int_min(hit.right - hit.left, hit.bottom - hit.top));
    visual.left = hit.left + ((hit.right - hit.left) - visualSize) / 2;
    visual.top = hit.top + ((hit.bottom - hit.top) - visualSize) / 2;
    visual.right = visual.left + visualSize;
    visual.bottom = visual.top + visualSize;
    radius = int_max(8, visualSize / 2);
    fillColor = g_editMode ? RGB(28, 153, 88) : RGB(34, 137, 230);
    fillBrush = CreateSolidBrush(fillColor);
    borderPen = CreatePen(PS_SOLID, int_max(1, scale_px(1, dpi)), RGB(245, 248, 252));
    previousBrush = SelectObject(target, fillBrush);
    previousPen = SelectObject(target, borderPen);
    RoundRect(target, visual.left, visual.top, visual.right, visual.bottom, radius, radius);
    SelectObject(target, previousPen);
    SelectObject(target, previousBrush);
    DeleteObject(borderPen);
    DeleteObject(fillBrush);

    centerX = (visual.left + visual.right) / 2;
    centerY = (visual.top + visual.bottom) / 2;
    stroke = int_max(2, scale_px(2, dpi));
    glyphPen = CreatePen(PS_SOLID, stroke, RGB(255, 255, 255));
    previousPen = SelectObject(target, glyphPen);
    if (g_editMode) {
        MoveToEx(target, centerX - visualSize / 5, centerY, NULL);
        LineTo(target, centerX - visualSize / 18, centerY + visualSize / 6);
        LineTo(target, centerX + visualSize / 4, centerY - visualSize / 5);
    } else {
        INT offset = visualSize / 5;
        MoveToEx(target, centerX - offset, centerY + offset, NULL);
        LineTo(target, centerX + offset, centerY - offset);
        MoveToEx(target, centerX - offset + stroke, centerY + offset + stroke, NULL);
        LineTo(target, centerX + offset + stroke, centerY - offset + stroke);
        MoveToEx(target, centerX - offset - stroke, centerY + offset + stroke * 2, NULL);
        LineTo(target, centerX - offset + stroke * 2, centerY + offset - stroke);
    }
    SelectObject(target, previousPen);
    DeleteObject(glyphPen);
}

static void draw_edit_mode_frame(HDC target, INT width, INT height) {
    COLORREF accent = RGB(34, 137, 230);
    COLORREF accentDark = RGB(10, 63, 112);
    HBRUSH accentBrush;
    HPEN gripPen;
    HGDIOBJ previous;
    RECT strip;
    RECT labelRect;
    UINT dpi = g_widget ? GetDpiForWindow(g_widget) : 96;
    INT border = int_max(2, scale_px(3, dpi));
    INT buttonReserve = g_config.showEditButton ? scale_px(EDIT_BUTTON_HIT_LOGICAL + 8, dpi) : scale_px(8, dpi);
    INT labelWidth;
    INT gripSize = scale_px(EDIT_RESIZE_GRIP_LOGICAL, dpi);
    INT offset;
    LPCWSTR message;
    if (!g_editMode || width <= 0 || height <= 0) return;
    accentBrush = CreateSolidBrush(accent);
    strip.left = 0; strip.top = 0; strip.right = width; strip.bottom = border;
    FillRect(target, &strip, accentBrush);
    strip.left = 0; strip.top = int_max(0, height - border); strip.right = width; strip.bottom = height;
    FillRect(target, &strip, accentBrush);
    strip.left = 0; strip.top = 0; strip.right = border; strip.bottom = height;
    FillRect(target, &strip, accentBrush);
    strip.left = int_max(0, width - border); strip.top = 0; strip.right = width; strip.bottom = height;
    FillRect(target, &strip, accentBrush);

    labelWidth = int_min(int_max(scale_px(150, dpi), width - buttonReserve - scale_px(16, dpi)), scale_px(610, dpi));
    labelRect.left = scale_px(8, dpi);
    labelRect.top = scale_px(8, dpi);
    labelRect.right = int_min(width - buttonReserve, labelRect.left + labelWidth);
    labelRect.bottom = int_min(height - scale_px(8, dpi), labelRect.top + scale_px(32, dpi));
    if (labelRect.right > labelRect.left && labelRect.bottom > labelRect.top) {
        FillRect(target, &labelRect, accentBrush);
        previous = SelectObject(target, g_labelFont);
        SetTextColor(target, RGB(255, 255, 255));
        SetBkMode(target, TRANSPARENT);
        labelRect.left += scale_px(9, dpi);
        labelRect.right -= scale_px(8, dpi);
        message = g_config.showEditButton
                  ? L"EDIT MODE · drag to move · use the bottom-right corner to resize · tap ✓ to exit"
                  : L"EDIT MODE · drag to move · use the bottom-right corner to resize · double tap to exit";
        DrawTextW(target, message, -1, &labelRect,
                  DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);
        SelectObject(target, previous);
    }

    strip.left = int_max(0, width - gripSize);
    strip.top = int_max(0, height - gripSize);
    strip.right = width - border;
    strip.bottom = height - border;
    FillRect(target, &strip, accentBrush);
    gripPen = CreatePen(PS_SOLID, int_max(2, scale_px(2, dpi)), accentDark);
    previous = SelectObject(target, gripPen);
    for (offset = 0; offset < 5; ++offset) {
        INT step = scale_px(7, dpi);
        MoveToEx(target, width - scale_px(8, dpi) - offset * step, height - scale_px(5, dpi), NULL);
        LineTo(target, width - scale_px(5, dpi), height - scale_px(8, dpi) - offset * step);
    }
    SelectObject(target, previous);
    DeleteObject(gripPen);
    DeleteObject(accentBrush);
}

static void draw_coverflow_options_button(HDC target, HWND hwnd,
                                         COLORREF label, COLORREF shadow) {
    RECT area;
    RECT text;
    UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
    HBRUSH brush;
    HPEN pen;
    HGDIOBJ previousBrush;
    HGDIOBJ previousPen;
    HGDIOBJ previousFont;
    coverflow_options_rect(hwnd, &area);
    brush = CreateSolidBrush(RGB(28, 32, 38));
    pen = CreatePen(PS_SOLID, int_max(1, scale_px(1, dpi)), RGB(106, 116, 132));
    previousBrush = SelectObject(target, brush);
    previousPen = SelectObject(target, pen);
    RoundRect(target, area.left, area.top, area.right, area.bottom,
              scale_px(16, dpi), scale_px(16, dpi));
    SelectObject(target, previousPen);
    SelectObject(target, previousBrush);
    DeleteObject(pen);
    DeleteObject(brush);
    text = area;
    previousFont = SelectObject(target, g_coverflowSideFont ? g_coverflowSideFont : g_labelFont);
    draw_text_shadowed(target, L"3D \u22EE", &text,
                       DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX,
                       label, shadow);
    SelectObject(target, previousFont);
}

static void draw_coverflow_folder_header(HDC target, INT width, HitResult selected,
                                         COLORREF label, COLORREF shadow) {
    RECT area;
    UINT dpi = g_widget ? GetDpiForWindow(g_widget) : 96;
    HGDIOBJ previousFont;
    LPCWSTR folderName;
    if (!hit_valid(selected) || selected.section >= g_sectionCount) return;
    if (!g_sections[selected.section].folder || !g_sections[selected.section].folder->name) return;
    folderName = g_sections[selected.section].folder->name;
    area.left = int_max(width / 2, width - scale_px(360, dpi));
    area.right = width - scale_px(18, dpi);
    area.top = scale_px(14, dpi);
    area.bottom = area.top + scale_px(38, dpi);
    previousFont = SelectObject(target, g_coverflowNameFont ? g_coverflowNameFont : g_headerFont);
    draw_text_shadowed(target, folderName, &area,
                       DT_RIGHT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                       label, shadow);
    SelectObject(target, previousFont);
}

static void draw_coverflow_controls(HDC target, HWND hwnd,
                                    COLORREF label, COLORREF shadow) {
    if (!g_config.coverflowShowControls) return;
    RECT left;
    RECT select;
    RECT right;
    RECT panel;
    RECT text;
    RECT* rects[3] = { &left, &select, &right };
    LPCWSTR glyphs[3] = { L"\u25C0", L"A", L"\u25B6" };
    INT index;
    UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
    INT radius;
    HPEN panelPen;
    HBRUSH panelBrush;
    HPEN buttonPen;
    HBRUSH buttonBrush;
    HBRUSH selectBrush;
    HGDIOBJ previousPen;
    HGDIOBJ previousBrush;
    HGDIOBJ previousFont;

    coverflow_control_rects(hwnd, &left, &select, &right);
    panel.left = left.left - scale_px(14, dpi);
    panel.top = left.top - scale_px(10, dpi);
    panel.right = right.right + scale_px(14, dpi);
    panel.bottom = left.bottom + scale_px(10, dpi);
    radius = scale_px(30, dpi);

    panelBrush = CreateSolidBrush(RGB(20, 23, 28));
    panelPen = CreatePen(PS_SOLID, int_max(1, scale_px(1, dpi)), RGB(78, 84, 94));
    previousBrush = SelectObject(target, panelBrush);
    previousPen = SelectObject(target, panelPen);
    RoundRect(target, panel.left, panel.top, panel.right, panel.bottom, radius, radius);
    SelectObject(target, previousPen);
    SelectObject(target, previousBrush);
    DeleteObject(panelPen);
    DeleteObject(panelBrush);

    buttonBrush = CreateSolidBrush(RGB(40, 45, 53));
    selectBrush = CreateSolidBrush(RGB(50, 104, 176));
    buttonPen = CreatePen(PS_SOLID, int_max(1, scale_px(1, dpi)), RGB(210, 216, 224));
    previousPen = SelectObject(target, buttonPen);
    previousFont = SelectObject(target, g_coverflowNameFont ? g_coverflowNameFont : g_headerFont);
    for (index = 0; index < 3; ++index) {
        RECT* area = rects[index];
        HBRUSH useBrush = index == 1 ? selectBrush : buttonBrush;
        previousBrush = SelectObject(target, useBrush);
        Ellipse(target, area->left, area->top, area->right, area->bottom);
        SelectObject(target, previousBrush);
        text = *area;
        draw_text_shadowed(target, glyphs[index], &text,
                           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_NOPREFIX,
                           label, shadow);
    }
    SelectObject(target, previousFont);
    SelectObject(target, previousPen);
    DeleteObject(buttonPen);
    DeleteObject(selectBrush);
    DeleteObject(buttonBrush);
}

static void draw_coverflow_fallback(HDC target, INT width, INT controlsTop,
                                    UINT dpi, float animationOffset) {
    INT total = coverflow_total_items();
    INT centerSize;
    INT centerX = width / 2;
    INT imageTop;
    INT availableHeight = int_max(scale_px(160, dpi), controlsTop - scale_px(26, dpi));
    INT order;
    static const INT drawOrder[9] = { -4, 4, -3, 3, -2, 2, -1, 1, 0 };
    INT orderStart = g_config.coverflowExpanded ? 0 : 4;
    INT orderCount = g_config.coverflowExpanded ? 9 : 5;
    (void)animationOffset;
    if (total <= 0) return;
    centerSize = int_min(scale_px(COVERFLOW_MAX_CENTER_SIZE, dpi),
                         int_min(width * 29 / 100, availableHeight * 62 / 100));
    centerSize = int_max(scale_px(112, dpi), centerSize);
    imageTop = int_max(scale_px(12, dpi),
                       (availableHeight - centerSize - scale_px(42, dpi)) / 2);
    for (order = 0; order < orderCount; ++order) {
        INT slot = drawOrder[orderStart + order];
        INT flat = g_coverflowIndex + slot;
        HitResult hit;
        INT absSlot = int_abs(slot);
        INT cardHeight;
        INT cardWidth;
        INT offset;
        INT x;
        INT y;
        RECT card;
        INT perspective;
        BYTE opacity;
        while (flat < 0) flat += total;
        while (flat >= total) flat -= total;
        hit = coverflow_hit_from_index(flat);
        if (!hit_valid(hit)) continue;
        if (slot == 0) {
            cardHeight = centerSize;
            cardWidth = centerSize;
            offset = 0;
            perspective = 0;
            opacity = 255;
        } else if (absSlot == 1) {
            cardHeight = centerSize * 80 / 100;
            cardWidth = centerSize * 52 / 100;
            offset = centerSize * 74 / 100;
            perspective = 36;
            opacity = 228;
        } else if (absSlot == 2) {
            cardHeight = centerSize * 59 / 100;
            cardWidth = centerSize * 35 / 100;
            offset = centerSize * 108 / 100;
            perspective = 48;
            opacity = 176;
        } else {
            cardHeight = centerSize * int_max(38, 54 - absSlot * 4) / 100;
            cardWidth = centerSize * int_max(22, 31 - absSlot * 2) / 100;
            offset = centerSize * (112 + (absSlot - 2) * 30) / 100;
            perspective = 52;
            opacity = (BYTE)int_max(100, 170 - absSlot * 18);
        }
        x = centerX + (slot < 0 ? -offset : offset) - cardWidth / 2;
        y = imageTop + (centerSize - cardHeight) / 2 + absSlot * scale_px(7, dpi);
        card.left = x;
        card.top = y;
        card.right = x + cardWidth;
        card.bottom = y + cardHeight;
        if (g_sections[hit.section].items[hit.item].icon) {
            draw_coverflow_card_3d(target, g_sections[hit.section].items[hit.item].icon,
                                   &card, slot < 0 ? -1 : (slot > 0 ? 1 : 0),
                                   perspective, opacity);
        }
    }
}

static void draw_coverflow(HDC target, INT width, INT height,
                           COLORREF heading, COLORREF label,
                           COLORREF muted, COLORREF shadow) {
    INT total = coverflow_total_items();
    INT controlsTop;
    INT safeBottom;
    INT neighborTop;
    HitResult selected;
    RECT leftControl;
    RECT selectControl;
    RECT rightControl;
    RECT nameRect;
    RECT folderRect;
    HGDIOBJ previousFont;
    UINT dpi = g_widget ? GetDpiForWindow(g_widget) : 96;
    float animationOffset = coverflow_current_animation_offset();
    BOOL d3dDrawn = FALSE;

    safeBottom = coverflow_safe_bottom(g_widget);
    if (g_config.coverflowShowControls) {
        coverflow_control_rects(g_widget, &leftControl, &selectControl, &rightControl);
        controlsTop = leftControl.top;
        if (controlsTop <= 0) controlsTop = safeBottom - scale_px(104, dpi);
    } else {
        memset(&leftControl, 0, sizeof(leftControl));
        memset(&selectControl, 0, sizeof(selectControl));
        memset(&rightControl, 0, sizeof(rightControl));
        controlsTop = safeBottom - scale_px(18, dpi);
    }

    if (total <= 0) {
        RECT title = {18, 24, width - 18, 24 + g_headerAreaHeight};
        RECT message = {24, 32 + g_headerAreaHeight, width - 24, controlsTop - scale_px(16, dpi)};
        previousFont = SelectObject(target, g_coverflowNameFont ? g_coverflowNameFont : g_headerFont);
        draw_text_shadowed(target, L"Desktop Folder Widget", &title,
                           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                           heading, shadow);
        SelectObject(target, g_labelFont);
        draw_text_shadowed(target,
                           L"Add .lnk shortcuts from Settings to use CoverFlow.",
                           &message, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX, muted, shadow);
        SelectObject(target, previousFont);
        if (g_config.coverflowShowControls) {
            draw_coverflow_controls(target, g_widget, label, shadow);
        }
        return;
    }

    g_coverflowIndex = int_clamp(g_coverflowIndex, 0, total - 1);
    selected = coverflow_selected_hit();
    d3dDrawn = draw_coverflow_d3d(target, width, height, animationOffset);
    if (!d3dDrawn) {
        draw_coverflow_fallback(target, width, controlsTop, dpi, animationOffset);
    }

    /* Names are intentionally always visible in CoverFlow, independent of Grid's ShowText. */
    if (hit_valid(selected)) {
        LauncherItem* item = &g_sections[selected.section].items[selected.item];
        nameRect.left = scale_px(90, dpi);
        nameRect.right = width - scale_px(90, dpi);
        nameRect.bottom = controlsTop - scale_px(48, dpi);
        nameRect.top = nameRect.bottom - scale_px(34, dpi);
        folderRect = nameRect;
        folderRect.top = nameRect.bottom;
        folderRect.bottom = controlsTop - scale_px(16, dpi);

        previousFont = SelectObject(target, g_coverflowNameFont ? g_coverflowNameFont : g_headerFont);
        draw_text_shadowed(target, item->name, &nameRect,
                           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                           heading, shadow);
        if (g_config.showFolderNames && g_sections[selected.section].folder) {
            SelectObject(target, g_coverflowSideFont ? g_coverflowSideFont : g_labelFont);
            draw_text_shadowed(target, g_sections[selected.section].folder->name, &folderRect,
                               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                               muted, shadow);
        }
        SelectObject(target, previousFont);
    }

    /* Expanded 16:9 mode exposes a wider title browser: three labels on each side. */
    neighborTop = int_max(scale_px(18, dpi),
                          int_min(controlsTop - scale_px(g_config.coverflowExpanded ? 132 : 118, dpi),
                                  height * (g_config.coverflowExpanded ? 58 : 64) / 100));
    previousFont = SelectObject(target, g_coverflowSideFont ? g_coverflowSideFont : g_labelFont);
    {
        INT sideDepth = g_config.coverflowExpanded ? 3 : 1;
        INT side;
        INT depth;
        for (side = -1; side <= 1; side += 2) {
            for (depth = 1; depth <= sideDepth; ++depth) {
                INT relative = side * depth;
                INT flat = g_coverflowIndex + relative;
                HitResult hit;
                RECT sideRect;
                INT rowHeight = scale_px(g_config.coverflowExpanded ? 25 : 28, dpi);
                INT rowGap = scale_px(3, dpi);
                while (flat < 0) flat += total;
                while (flat >= total) flat -= total;
                hit = coverflow_hit_from_index(flat);
                if (!hit_valid(hit)) continue;
                if (side < 0) {
                    sideRect.left = scale_px(10, dpi);
                    sideRect.right = width * 35 / 100;
                } else {
                    sideRect.left = width * 65 / 100;
                    sideRect.right = width - scale_px(10, dpi);
                }
                sideRect.top = neighborTop + (depth - 1) * (rowHeight + rowGap);
                sideRect.bottom = sideRect.top + rowHeight;
                draw_text_shadowed(target, g_sections[hit.section].items[hit.item].name, &sideRect,
                                   DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                                   depth == 1 ? label : muted, shadow);
            }
        }
    }
    SelectObject(target, previousFont);

    if (g_config.coverflowShowControls) {
        draw_coverflow_controls(target, g_widget, label, shadow);
    }
}

static void draw_widget(HDC target, INT width, INT height) {
    COLORREF heading;
    COLORREF label;
    COLORREF muted;
    COLORREF shadow;
    HBRUSH transparentBrush;
    RECT full;
    INT headerHeight = g_config.showFolderNames ? g_headerAreaHeight : 0;
    INT sectionIndex;
    widget_text_colors(&heading, &label, &muted, &shadow);
    full.left = 0;
    full.top = 0;
    full.right = width;
    full.bottom = height;
    transparentBrush = CreateSolidBrush(TRANSPARENT_KEY);
    FillRect(target, &full, transparentBrush);
    DeleteObject(transparentBrush);
    SetBkMode(target, TRANSPARENT);

    if (g_config.viewMode == VIEW_COVERFLOW && !g_editMode) {
        draw_coverflow(target, width, height, heading, label, muted, shadow);
        draw_touch_edit_button(target, g_widget);
        return;
    }

    if (g_sectionCount == 0) {
        HGDIOBJ previous = SelectObject(target, g_headerFont);
        RECT title = {18, 24, width - 18, 24 + g_headerAreaHeight};
        RECT message = {24, 32 + g_headerAreaHeight, width - 24, height - 24};
        draw_text_shadowed(target, L"Desktop Folder Widget", &title,
                           DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                           heading, shadow);
        SelectObject(target, g_labelFont);
        draw_text_shadowed(target,
                           L"Right-click → Settings to add folders containing .lnk shortcuts.",
                           &message, DT_CENTER | DT_WORDBREAK | DT_NOPREFIX, muted, shadow);
        SelectObject(target, previous);
    }

    for (sectionIndex = 0; sectionIndex < g_sectionCount; ++sectionIndex) {
        Section* section = &g_sections[sectionIndex];
        RECT panelRect = section->panelRect;
        HGDIOBJ previousFont;
        rect_offset(&panelRect, 0, -g_scrollY);
        if (panelRect.bottom < 0 || panelRect.top > height) continue;
        previousFont = SelectObject(target, g_headerFont);
        if (g_config.showFolderNames) {
            RECT headerRect = {panelRect.left + 12, panelRect.top,
                               panelRect.right - 12, panelRect.top + headerHeight};
            draw_text_shadowed(target, section->folder->name, &headerRect,
                               DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                               heading, shadow);
        }

        if (section->itemCount == 0) {
            RECT emptyRect = {panelRect.left + 12, panelRect.top + headerHeight + 8,
                              panelRect.right - 12, panelRect.bottom - 8};
            SelectObject(target, g_labelFont);
            draw_text_shadowed(target, L"Empty folder — add .lnk shortcuts", &emptyRect,
                               DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                               muted, shadow);
        } else {
            INT saved = SaveDC(target);
            INT itemIndex;
            IntersectClipRect(target, panelRect.left + 1, panelRect.top + headerHeight,
                              panelRect.right - 1, panelRect.bottom - 1);
            SelectObject(target, g_labelFont);
            for (itemIndex = 0; itemIndex < section->itemCount; ++itemIndex) {
                LauncherItem* item = &section->items[itemIndex];
                RECT cell = item->cellRect;
                INT cellWidth;
                INT iconX;
                INT iconY;
                INT drawX;
                INT drawY;
                INT drawSize;
                rect_offset(&cell, 0, -g_scrollY);
                if (cell.bottom < panelRect.top || cell.top > panelRect.bottom) continue;
                if (cell.bottom < 0 || cell.top > height) continue;
                cellWidth = cell.right - cell.left;
                iconX = cell.left + int_max(0, (cellWidth - g_config.iconSize) / 2);
                iconY = cell.top + 5;
                animated_icon_geometry(sectionIndex, itemIndex, iconX, iconY,
                                       &drawX, &drawY, &drawSize);
                if (item->icon) draw_styled_icon(target, item->icon, drawX, drawY, drawSize);
                if (g_config.showText) {
                    RECT textRect = {cell.left + 2, iconY + g_config.iconSize + 4,
                                     cell.right - 2, cell.bottom};
                    draw_text_shadowed(target, item->name, &textRect,
                                       DT_CENTER | DT_TOP | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX,
                                       label, shadow);
                }
            }
            RestoreDC(target, saved);
        }
        SelectObject(target, previousFont);
    }

    if (g_contentHeight > height) {
        INT trackTop = 10;
        INT trackBottom = height - 10;
        INT trackHeight = int_max(1, trackBottom - trackTop);
        INT thumbHeight = int_max(24, (height * trackHeight) / int_max(height, g_contentHeight));
        INT maximumScroll = int_max(1, g_contentHeight - height);
        INT thumbTravel;
        INT thumbTop;
        RECT thumb;
        HBRUSH scrollBrush;
        thumbHeight = int_min(trackHeight, thumbHeight);
        thumbTravel = int_max(0, trackHeight - thumbHeight);
        thumbTop = trackTop + (g_scrollY * thumbTravel) / maximumScroll;
        thumb.left = width - 6;
        thumb.top = thumbTop;
        thumb.right = width - 3;
        thumb.bottom = thumbTop + thumbHeight;
        scrollBrush = CreateSolidBrush(muted);
        FillRect(target, &thumb, scrollBrush);
        DeleteObject(scrollBrush);
    }

    if (!g_config.locked && !g_editMode) {
        HPEN gripPen = CreatePen(PS_SOLID, 1, muted);
        HGDIOBJ previous = SelectObject(target, gripPen);
        INT offset;
        for (offset = 0; offset < 3; ++offset) {
            MoveToEx(target, width - 5 - offset * 4, height - 2, NULL);
            LineTo(target, width - 2, height - 5 - offset * 4);
        }
        SelectObject(target, previous);
        DeleteObject(gripPen);
    }
    draw_edit_mode_frame(target, width, height);
    draw_touch_edit_button(target, g_widget);
}

static void paint_widget(HWND hwnd) {
    PAINTSTRUCT paint;
    HDC windowDc = BeginPaint(hwnd, &paint);
    RECT client;
    RECT dirty;
    INT width;
    INT height;
    INT dirtyWidth;
    INT dirtyHeight;
    HDC memoryDc;
    HBITMAP bitmap;
    HGDIOBJ previousBitmap;
    POINT previousOrigin;
    GetClientRect(hwnd, &client);
    width = int_max(1, client.right - client.left);
    height = int_max(1, client.bottom - client.top);
    dirty = paint.rcPaint;
    if (dirty.right <= dirty.left || dirty.bottom <= dirty.top) dirty = client;
    dirtyWidth = int_max(1, dirty.right - dirty.left);
    dirtyHeight = int_max(1, dirty.bottom - dirty.top);
    memoryDc = CreateCompatibleDC(windowDc);
    bitmap = memoryDc ? CreateCompatibleBitmap(windowDc, dirtyWidth, dirtyHeight) : NULL;
    if (!memoryDc || !bitmap) {
        draw_widget(windowDc, width, height);
        if (bitmap) DeleteObject(bitmap);
        if (memoryDc) DeleteDC(memoryDc);
        EndPaint(hwnd, &paint);
        return;
    }
    previousBitmap = SelectObject(memoryDc, bitmap);
    previousOrigin.x = 0;
    previousOrigin.y = 0;
    SetViewportOrgEx(memoryDc, -dirty.left, -dirty.top, &previousOrigin);
    draw_widget(memoryDc, width, height);
    SetViewportOrgEx(memoryDc, previousOrigin.x, previousOrigin.y, NULL);
    BitBlt(windowDc, dirty.left, dirty.top, dirtyWidth, dirtyHeight, memoryDc, 0, 0, SRCCOPY);
    SelectObject(memoryDc, previousBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDc);
    EndPaint(hwnd, &paint);
}

static DWORD WINAPI watch_thread_proc(LPVOID parameter) {
    WatchContext* context = (WatchContext*)parameter;
    HANDLE waits[MAX_FOLDERS + 1];
    INT waitCount = 0;
    INT index;
    if (!context || !context->stopEvent) return 0;
    waits[waitCount++] = context->stopEvent;
    for (index = 0; index < context->pathCount && waitCount < MAXIMUM_WAIT_OBJECTS; ++index) {
        HANDLE change = FindFirstChangeNotificationW(
            context->paths[index], FALSE,
            FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME |
            FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_SIZE);
        if (change != INVALID_HANDLE_VALUE) waits[waitCount++] = change;
    }
    while (waitCount > 1) {
        DWORD result = WaitForMultipleObjects((DWORD)waitCount, waits, FALSE, INFINITE);
        if (result == WAIT_OBJECT_0) break;
        if (result >= WAIT_OBJECT_0 + 1 && result < WAIT_OBJECT_0 + (DWORD)waitCount) {
            INT changedIndex = (INT)(result - WAIT_OBJECT_0);
            if (context->notifyWindow) PostMessageW(context->notifyWindow, WM_APP_FOLDER_CHANGED, 0, 0);
            if (!FindNextChangeNotification(waits[changedIndex])) break;
        } else {
            break;
        }
    }
    for (index = 1; index < waitCount; ++index) FindCloseChangeNotification(waits[index]);
    for (index = 0; index < context->pathCount; ++index) mem_free(context->paths[index]);
    mem_free(context);
    return 0;
}

static void stop_folder_watcher(void) {
    if (g_watchStopEvent) SetEvent(g_watchStopEvent);
    if (g_watchThread) {
        WaitForSingleObject(g_watchThread, INFINITE);
        CloseHandle(g_watchThread);
        g_watchThread = NULL;
    }
    if (g_watchStopEvent) {
        CloseHandle(g_watchStopEvent);
        g_watchStopEvent = NULL;
    }
}

static void start_folder_watcher(void) {
    WatchContext* context;
    INT index;
    stop_folder_watcher();
    context = (WatchContext*)mem_calloc(sizeof(WatchContext));
    if (!context) return;
    for (index = 0; index < g_config.folderCount; ++index) {
        WCHAR* resolved = resolve_folder_path(g_config.folders[index].path);
        if (resolved && directory_exists(resolved)) {
            context->paths[context->pathCount++] = resolved;
        } else {
            mem_free(resolved);
        }
    }
    if (context->pathCount == 0) {
        mem_free(context);
        return;
    }
    g_watchStopEvent = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (!g_watchStopEvent) {
        for (index = 0; index < context->pathCount; ++index) mem_free(context->paths[index]);
        mem_free(context);
        return;
    }
    context->stopEvent = g_watchStopEvent;
    context->notifyWindow = g_controller;
    g_watchThread = CreateThread(NULL, 128 * 1024, watch_thread_proc, context,
                                 STACK_SIZE_PARAM_IS_A_RESERVATION, NULL);
    if (!g_watchThread) {
        for (index = 0; index < context->pathCount; ++index) mem_free(context->paths[index]);
        mem_free(context);
        CloseHandle(g_watchStopEvent);
        g_watchStopEvent = NULL;
    }
}

static BOOL CALLBACK find_desktop_host_callback(HWND hwnd, LPARAM parameter) {
    HWND shellView = FindWindowExW(hwnd, NULL, L"SHELLDLL_DefView", NULL);
    if (shellView) {
        *((HWND*)parameter) = hwnd;
        return FALSE;
    }
    return TRUE;
}

static HWND find_desktop_host(void) {
    HWND programManager = FindWindowW(L"Progman", NULL);
    HWND host = NULL;
    if (programManager) {
        DWORD_PTR ignored = 0;
        SendMessageTimeoutW(programManager, 0x052C, 0, 0, SMTO_NORMAL, 1000, &ignored);
    }
    EnumWindows(find_desktop_host_callback, (LPARAM)&host);
    if (!host) host = GetShellWindow();
    if (!host) host = programManager;
    return host;
}

static BOOL attach_widget_to_desktop(HWND hwnd) {
    HWND host = find_desktop_host();
    LONG_PTR style;
    if (!host) return FALSE;
    style = GetWindowLongPtrW(hwnd, GWL_STYLE);
    style &= ~(WS_POPUP | WS_CAPTION | WS_THICKFRAME | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_SYSMENU);
    style |= WS_CHILD | WS_CLIPSIBLINGS;
    SetWindowLongPtrW(hwnd, GWL_STYLE, style);
    SetLastError(ERROR_SUCCESS);
    SetParent(hwnd, host);
    if (GetParent(hwnd) != host) return FALSE;
    g_desktopHost = host;
    SetWindowPos(hwnd, HWND_TOP, g_config.x, g_config.y, g_config.width, g_config.height,
                 SWP_FRAMECHANGED | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    return TRUE;
}

static void update_config_from_window(HWND hwnd) {
    RECT windowRect;
    POINT topLeft;
    HWND parent;
    if (!hwnd || !IsWindow(hwnd) || !GetWindowRect(hwnd, &windowRect)) return;
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    parent = GetParent(hwnd);
    if (parent) ScreenToClient(parent, &topLeft);
    g_config.x = topLeft.x;
    g_config.y = topLeft.y;
    g_config.width = int_max(MIN_WINDOW_WIDTH, windowRect.right - windowRect.left);
    g_config.height = int_max(MIN_WINDOW_HEIGHT, windowRect.bottom - windowRect.top);
}

static HitResult invalid_hit(void) {
    HitResult hit;
    hit.section = -1;
    hit.item = -1;
    return hit;
}

static BOOL hit_valid(HitResult hit) {
    return hit.section >= 0 && hit.item >= 0;
}

static BOOL hit_equal(HitResult left, HitResult right) {
    return left.section == right.section && left.item == right.item;
}

static HitResult hit_test_item(POINT clientPoint) {
    INT sectionIndex;
    POINT contentPoint;
    contentPoint.x = clientPoint.x;
    contentPoint.y = clientPoint.y + g_scrollY;
    for (sectionIndex = 0; sectionIndex < g_sectionCount; ++sectionIndex) {
        Section* section = &g_sections[sectionIndex];
        INT itemIndex;
        if (!point_in_rect(&section->panelRect, contentPoint)) continue;
        for (itemIndex = 0; itemIndex < section->itemCount; ++itemIndex) {
            if (point_in_rect(&section->items[itemIndex].cellRect, contentPoint)) {
                HitResult hit;
                hit.section = sectionIndex;
                hit.item = itemIndex;
                return hit;
            }
        }
    }
    return invalid_hit();
}

static BOOL point_in_resize_grip(HWND hwnd, POINT point) {
    RECT client;
    UINT dpi = hwnd ? GetDpiForWindow(hwnd) : 96;
    INT grip = scale_px(g_editMode ? EDIT_RESIZE_GRIP_LOGICAL : RESIZE_GRIP, dpi);
    GetClientRect(hwnd, &client);
    return point.x >= client.right - grip && point.y >= client.bottom - grip;
}

static INT coverflow_total_items(void) {
    INT sectionIndex;
    INT total = 0;
    for (sectionIndex = 0; sectionIndex < g_sectionCount; ++sectionIndex) {
        total += g_sections[sectionIndex].itemCount;
    }
    return total;
}

static HitResult coverflow_hit_from_index(INT flatIndex) {
    INT sectionIndex;
    HitResult hit = invalid_hit();
    if (flatIndex < 0) return hit;
    for (sectionIndex = 0; sectionIndex < g_sectionCount; ++sectionIndex) {
        INT count = g_sections[sectionIndex].itemCount;
        if (flatIndex < count) {
            hit.section = sectionIndex;
            hit.item = flatIndex;
            return hit;
        }
        flatIndex -= count;
    }
    return hit;
}

static HitResult coverflow_selected_hit(void) {
    INT total = coverflow_total_items();
    if (total <= 0) return invalid_hit();
    g_coverflowIndex = int_clamp(g_coverflowIndex, 0, total - 1);
    return coverflow_hit_from_index(g_coverflowIndex);
}

static void coverflow_move(INT delta) {
    INT total = coverflow_total_items();
    if (total <= 0 || delta == 0) return;
    g_coverflowIndex += delta;
    while (g_coverflowIndex < 0) g_coverflowIndex += total;
    while (g_coverflowIndex >= total) g_coverflowIndex -= total;
    g_coverflowAnimOffset = (float)delta;
    g_coverflowAnimStartTick = GetTickCount();
    g_coverflowAnimating = TRUE;
    if (g_widget) {
        SetTimer(g_widget, TIMER_COVERFLOW_ANIMATION, COVERFLOW_ANIMATION_FRAME_MS, NULL);
        InvalidateRect(g_widget, NULL, FALSE);
    }
}

static void coverflow_options_rect(HWND hwnd, RECT* rect) {
    RECT client;
    UINT dpi;
    if (!rect) return;
    memset(rect, 0, sizeof(*rect));
    if (!hwnd || !GetClientRect(hwnd, &client)) return;
    dpi = GetDpiForWindow(hwnd);
    if (!dpi) dpi = 96;
    rect->left = client.left + scale_px(16, dpi);
    rect->top = client.top + scale_px(14, dpi);
    rect->right = rect->left + scale_px(78, dpi);
    rect->bottom = rect->top + scale_px(40, dpi);
}

static void coverflow_control_rects(HWND hwnd, RECT* left, RECT* select, RECT* right) {
    RECT client;
    UINT dpi;
    INT size;
    INT gap;
    INT totalWidth;
    INT x;
    INT y;
    INT safeBottom;
    if (!hwnd || !GetClientRect(hwnd, &client)) return;
    dpi = GetDpiForWindow(hwnd);
    if (!dpi) dpi = 96;
    size = scale_px(56, dpi);
    gap = scale_px(20, dpi);
    totalWidth = size * 3 + gap * 2;
    x = client.left + int_max(0, ((client.right - client.left) - totalWidth) / 2);
    safeBottom = coverflow_safe_bottom(hwnd);
    y = safeBottom - size - scale_px(COVERFLOW_CONTROL_SAFE_GAP, dpi);
    y = int_clamp(y, client.top + scale_px(6, dpi),
                  int_max(client.top + scale_px(6, dpi), client.bottom - size - scale_px(6, dpi)));
    if (left) {
        left->left = x; left->top = y; left->right = x + size; left->bottom = y + size;
    }
    x += size + gap;
    if (select) {
        select->left = x; select->top = y; select->right = x + size; select->bottom = y + size;
    }
    x += size + gap;
    if (right) {
        right->left = x; right->top = y; right->right = x + size; right->bottom = y + size;
    }
}

static INT coverflow_touch_command(HWND hwnd, POINT point) {
    RECT left;
    RECT select;
    RECT right;
    RECT options;
    coverflow_options_rect(hwnd, &options);
    if (point_in_rect(&options, point)) return 3;
    if (g_config.coverflowShowControls) {
        coverflow_control_rects(hwnd, &left, &select, &right);
        if (point_in_rect(&left, point)) return -1;
        if (point_in_rect(&right, point)) return 1;
        if (point_in_rect(&select, point)) return 2;
    }
    {
        RECT client;
        INT third;
        if (!GetClientRect(hwnd, &client)) return 0;
        third = int_max(1, (client.right - client.left) / 3);
        if (point.x < client.left + third) return -1;
        if (point.x >= client.right - third) return 1;
    }
    return 2;
}

static void complete_coverflow_touch(HWND hwnd, POINT clientPoint) {
    POINT cursorScreen;
    INT dx = 0;
    INT swipeThreshold;
    INT command;
    HitResult selected;
    if (!hwnd) hwnd = g_widget;
    swipeThreshold = scale_px(34, hwnd ? GetDpiForWindow(hwnd) : 96);
    if (GetCursorPos(&cursorScreen)) dx = cursorScreen.x - g_pointerStartScreen.x;
    if (int_abs(dx) >= swipeThreshold) {
        coverflow_move(dx < 0 ? 1 : -1);
        return;
    }
    command = coverflow_touch_command(g_widget ? g_widget : hwnd, clientPoint);
    if (command == -1) {
        coverflow_move(-1);
    } else if (command == 1) {
        coverflow_move(1);
    } else if (command == 2) {
        selected = coverflow_selected_hit();
        if (hit_valid(selected)) launch_shortcut(selected);
    } else if (command == 3) {
        POINT screenPoint = clientPoint;
        if (g_widget && IsWindow(g_widget)) {
            ClientToScreen(g_widget, &screenPoint);
            show_coverflow_options_menu(g_widget, screenPoint);
        }
    }
}

static void stop_icon_animation(void) {
    if (g_widget) KillTimer(g_widget, TIMER_ICON_ANIMATION);
    g_animationActive = FALSE;
    g_animationHit.section = -1;
    g_animationHit.item = -1;
    g_animationFrame = 0;
}

static void start_icon_animation(HitResult hit) {
    if (!g_widget || g_config.viewMode == VIEW_COVERFLOW ||
        g_config.animation == ANIMATION_NONE || !hit_valid(hit)) return;
    if (g_animationActive) invalidate_animation_area(g_widget);
    stop_icon_animation();
    g_animationActive = TRUE;
    g_animationHit = hit;
    g_animationFrame = 0;
    SetTimer(g_widget, TIMER_ICON_ANIMATION, ANIMATION_INTERVAL_MS, NULL);
    invalidate_animation_area(g_widget);
}

static void launch_shortcut(HitResult hit) {
    HINSTANCE result;
    if (!hit_valid(hit) || hit.section >= g_sectionCount) return;
    if (hit.item >= g_sections[hit.section].itemCount) return;
    result = ShellExecuteW(g_widget, L"open",
                           g_sections[hit.section].items[hit.item].shortcutPath,
                           NULL, NULL, SW_SHOWNORMAL);
    if ((INT_PTR)result <= 32) {
        MessageBoxW(g_widget, L"Windows could not open this shortcut.", APP_NAME, MB_ICONERROR);
    } else {
        play_configured_sound();
        start_icon_animation(hit);
    }
}

static void apply_configuration(AppConfig* incoming, BOOL updateWatcher) {
    AppConfig moved;
    BOOL previousStartup;
    if (!incoming) return;
    previousStartup = g_config.startWithWindows;
    moved = *incoming;
    config_zero(incoming);
    stop_folder_watcher();
    destroy_sections();
    config_free(&g_config);
    g_config = moved;
    if (!g_config.soundEnabled) release_sound_engine();
    destroy_icon_scratch();
    if (!set_start_with_windows(g_config.startWithWindows, TRUE)) {
        g_config.startWithWindows = previousStartup;
    }
    save_config();
    update_tray_icon();
    update_xinput_polling();
    if (g_widget && IsWindow(g_widget)) {
        recreate_fonts(g_widget);
        SetWindowPos(g_widget, HWND_TOP, g_config.x, g_config.y, g_config.width, g_config.height,
                     SWP_NOACTIVATE | SWP_SHOWWINDOW);
        sync_background_bounds(g_widget);
        sync_edit_overlay_bounds(g_widget);
        apply_widget_theme(g_widget);
        reload_items();
    }
    if (updateWatcher) start_folder_watcher();
}

static WCHAR* pick_folder(HWND owner) {
    BROWSEINFOW info;
    PIDLIST_ABSOLUTE item;
    WCHAR displayName[MAX_PATH];
    WCHAR* path;
    memset(&info, 0, sizeof(info));
    memset(displayName, 0, sizeof(displayName));
    info.hwndOwner = owner;
    info.pszDisplayName = displayName;
    info.lpszTitle = L"Select a folder containing .lnk shortcuts";
    info.ulFlags = BIF_RETURNONLYFSDIRS | BIF_NEWDIALOGSTYLE | BIF_EDITBOX;
    item = SHBrowseForFolderW(&info);
    if (!item) return NULL;
    path = (WCHAR*)mem_calloc(MAX_PATH_CHARS * sizeof(WCHAR));
    if (!path) {
        CoTaskMemFree(item);
        return NULL;
    }
    if (!SHGetPathFromIDListW(item, path) || !path[0]) {
        mem_free(path);
        path = NULL;
    }
    CoTaskMemFree(item);
    return path;
}

typedef BOOL (WINAPI *GetOpenFileNameWFunction)(LPOPENFILENAMEW);

static WCHAR* pick_wav_file(HWND owner, LPCWSTR currentPath) {
    HMODULE module;
    FARPROC address;
    GetOpenFileNameWFunction getOpenFileName;
    OPENFILENAMEW dialog;
    WCHAR* buffer;
    WCHAR* resolvedCurrent;
    module = LoadLibraryW(L"comdlg32.dll");
    if (!module) {
        MessageBoxW(owner, L"Windows could not load the file picker.",
                    APP_NAME, MB_ICONERROR);
        return NULL;
    }
    address = GetProcAddress(module, "GetOpenFileNameW");
    getOpenFileName = NULL;
    memcpy(&getOpenFileName, &address, sizeof(getOpenFileName));
    if (!getOpenFileName) {
        FreeLibrary(module);
        MessageBoxW(owner, L"Windows could not open the file picker.",
                    APP_NAME, MB_ICONERROR);
        return NULL;
    }
    buffer = (WCHAR*)mem_calloc(MAX_PATH_CHARS * sizeof(WCHAR));
    if (!buffer) {
        FreeLibrary(module);
        return NULL;
    }
    resolvedCurrent = resolve_app_file_path(currentPath ? currentPath : L"");
    if (resolvedCurrent) {
        wcopy_to(buffer, MAX_PATH_CHARS, resolvedCurrent);
        mem_free(resolvedCurrent);
    }
    memset(&dialog, 0, sizeof(dialog));
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpstrFilter = L"WAV Sounds (*.wav)\0*.wav\0All Files (*.*)\0*.*\0\0";
    dialog.nFilterIndex = 1;
    dialog.lpstrFile = buffer;
    dialog.nMaxFile = MAX_PATH_CHARS;
    dialog.lpstrInitialDir = g_exeDir;
    dialog.lpstrTitle = L"Select launch sound";
    dialog.Flags = OFN_EXPLORER | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST |
                   OFN_HIDEREADONLY | OFN_NOCHANGEDIR;
    dialog.lpstrDefExt = L"wav";
    if (getOpenFileName(&dialog)) {
        WCHAR* portable = make_portable_app_path(buffer);
        FreeLibrary(module);
        if (portable) {
            mem_free(buffer);
            return portable;
        }
        return buffer;
    }
    mem_free(buffer);
    FreeLibrary(module);
    return NULL;
}

static INT scale_px(INT value, UINT dpi) {
    return (INT)((value * dpi + 48) / 96);
}

static void set_control_font(HWND control) {
    SendMessageW(control, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), TRUE);
}

static HWND create_control(HWND parent, LPCWSTR className, LPCWSTR text, DWORD style,
                           DWORD exStyle, INT x, INT y, INT width, INT height, INT id, UINT dpi) {
    HWND control = CreateWindowExW(exStyle, className, text,
                                   WS_CHILD | WS_VISIBLE | style,
                                   scale_px(x, dpi), scale_px(y, dpi),
                                   scale_px(width, dpi), scale_px(height, dpi),
                                   parent, PTR_FROM_ID(id), g_instance, NULL);
    if (control) set_control_font(control);
    return control;
}

static HWND get_child(HWND parent, INT id) {
    HWND child = NULL;
    /* Child controls can be found by walking FindWindowEx and checking IDs only if GetDlgItem is absent.
       We store them in fixed window properties through GWLP_USERDATA only for top-level states; use a tiny search. */
    while ((child = FindWindowExW(parent, child, NULL, NULL)) != NULL) {
        /* HMENU child ID is returned by GetWindowLongPtr(GWLP_ID = -12). */
        if ((INT)GetWindowLongPtrW(child, -12) == id) return child;
    }
    return NULL;
}

static void set_edit_int(HWND parent, INT id, INT value) {
    WCHAR buffer[32];
    HWND edit = get_child(parent, id);
    int_to_wstr(value, buffer);
    if (edit) SetWindowTextW(edit, buffer);
}

static BOOL get_edit_int(HWND parent, INT id, INT* value) {
    WCHAR buffer[64];
    BOOL valid;
    HWND edit = get_child(parent, id);
    if (!edit) return FALSE;
    memset(buffer, 0, sizeof(buffer));
    GetWindowTextW(edit, buffer, 64);
    *value = parse_unsigned(buffer, &valid);
    return valid;
}

static WCHAR* get_edit_text_trimmed(HWND parent, INT id) {
    HWND edit = get_child(parent, id);
    INT length;
    WCHAR* buffer;
    WCHAR* trimmed;
    if (!edit) return wdup(L"");
    length = GetWindowTextLengthW(edit);
    if (length < 0 || length >= MAX_PATH_CHARS) return NULL;
    buffer = (WCHAR*)mem_alloc((SIZE_T)(length + 1) * sizeof(WCHAR));
    if (!buffer) return NULL;
    GetWindowTextW(edit, buffer, length + 1);
    trimmed = wtrim_dup(buffer);
    mem_free(buffer);
    return trimmed;
}

static void set_checkbox(HWND parent, INT id, BOOL checked) {
    HWND control = get_child(parent, id);
    if (control) SendMessageW(control, BM_SETCHECK, checked ? BST_CHECKED : BST_UNCHECKED, 0);
}

static BOOL get_checkbox(HWND parent, INT id) {
    HWND control = get_child(parent, id);
    return control && SendMessageW(control, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

static void combo_add(HWND parent, INT id, LPCWSTR text) {
    HWND control = get_child(parent, id);
    if (control) SendMessageW(control, CB_ADDSTRING, 0, (LPARAM)text);
}

static void combo_set_selection(HWND parent, INT id, INT selection) {
    HWND control = get_child(parent, id);
    if (control) SendMessageW(control, CB_SETCURSEL, (WPARAM)selection, 0);
}

static INT combo_selection(HWND parent, INT id, INT fallback) {
    HWND control = get_child(parent, id);
    LRESULT result = control ? SendMessageW(control, CB_GETCURSEL, 0, 0) : CB_ERR;
    return result == CB_ERR ? fallback : (INT)result;
}

static void refresh_folder_list(HWND window, SettingsState* state, INT preferredSelection) {
    HWND list = get_child(window, IDC_FOLDER_LIST);
    INT index;
    if (!list || !state) return;
    SendMessageW(list, LB_RESETCONTENT, 0, 0);
    for (index = 0; index < state->config.folderCount; ++index) {
        WCHAR* line = wconcat3(state->config.folders[index].name, L"  —  ", state->config.folders[index].path);
        if (line) {
            SendMessageW(list, LB_ADDSTRING, 0, (LPARAM)line);
            mem_free(line);
        }
    }
    if (state->config.folderCount > 0) {
        INT selection = preferredSelection;
        if (selection < 0) selection = 0;
        selection = int_min(selection, state->config.folderCount - 1);
        SendMessageW(list, LB_SETCURSEL, selection, 0);
    }
}

static INT folder_list_selection(HWND window) {
    HWND list = get_child(window, IDC_FOLDER_LIST);
    LRESULT selection = list ? SendMessageW(list, LB_GETCURSEL, 0, 0) : LB_ERR;
    return selection == LB_ERR ? -1 : (INT)selection;
}

static void update_folder_buttons(HWND window, SettingsState* state) {
    INT selection = folder_list_selection(window);
    BOOL has = selection >= 0;
    HWND control;
    control = get_child(window, IDC_REMOVE_FOLDER); if (control) EnableWindow(control, has);
    control = get_child(window, IDC_RENAME_FOLDER); if (control) EnableWindow(control, has);
    control = get_child(window, IDC_MOVE_UP); if (control) EnableWindow(control, has && selection > 0);
    control = get_child(window, IDC_MOVE_DOWN); if (control) EnableWindow(control, has && state && selection + 1 < state->config.folderCount);
}

static BOOL show_rename_dialog(HWND owner, LPCWSTR initialName, WCHAR** resultName) {
    RenameState state;
    MSG message;
    BOOL sawQuit = FALSE;
    INT quitCode = 0;
    RECT ownerRect;
    UINT dpi = owner ? GetDpiForWindow(owner) : GetDpiForSystem();
    INT width = scale_px(430, dpi);
    INT height = scale_px(210, dpi);
    INT x = 200;
    INT y = 200;
    memset(&state, 0, sizeof(state));
    state.initial = wdup(initialName ? initialName : L"");
    if (!state.initial) return FALSE;
    if (owner && GetWindowRect(owner, &ownerRect)) {
        x = ownerRect.left + ((ownerRect.right - ownerRect.left) - width) / 2;
        y = ownerRect.top + ((ownerRect.bottom - ownerRect.top) - height) / 2;
    }
    g_renameState = &state;
    g_renameDone = FALSE;
    if (owner) EnableWindow(owner, FALSE);
    g_renameWindow = CreateWindowExW(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT,
                                     RENAME_CLASS, L"Section Name",
                                     WS_POPUP | WS_CAPTION | WS_SYSMENU,
                                     x, y, width, height,
                                     owner, NULL, g_instance, &state);
    if (!g_renameWindow) {
        if (owner) EnableWindow(owner, TRUE);
        g_renameState = NULL;
        mem_free(state.initial);
        return FALSE;
    }
    ShowWindow(g_renameWindow, SW_SHOW);
    UpdateWindow(g_renameWindow);
    SetForegroundWindow(g_renameWindow);
    while (!g_renameDone) {
        INT result = GetMessageW(&message, NULL, 0, 0);
        if (result <= 0) {
            if (result == 0) {
                sawQuit = TRUE;
                quitCode = (INT)message.wParam;
            }
            break;
        }
        if (!g_renameWindow || !IsDialogMessageW(g_renameWindow, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    if (g_renameWindow && IsWindow(g_renameWindow)) DestroyWindow(g_renameWindow);
    if (owner && IsWindow(owner)) {
        EnableWindow(owner, TRUE);
        SetForegroundWindow(owner);
    }
    g_renameWindow = NULL;
    g_renameState = NULL;
    mem_free(state.initial);
    if (state.accepted && state.result) {
        *resultName = state.result;
    } else {
        mem_free(state.result);
    }
    if (sawQuit) PostQuitMessage(quitCode);
    return state.accepted;
}

static LRESULT CALLBACK RenameProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    UINT dpi;
    switch (message) {
        case WM_CREATE: {
            HWND edit;
            dpi = GetDpiForWindow(hwnd);
            create_control(hwnd, L"STATIC", L"Section name:", SS_LEFT,
                           0, 18, 18, 260, 28, 0, dpi);
            edit = create_control(hwnd, L"EDIT", g_renameState ? g_renameState->initial : L"",
                                  WS_TABSTOP | ES_AUTOHSCROLL, WS_EX_CLIENTEDGE,
                                  18, 48, 394, 42, IDC_RENAME_EDIT, dpi);
            create_control(hwnd, L"BUTTON", L"OK", WS_TABSTOP | BS_DEFPUSHBUTTON,
                           0, 18, 108, 190, 46, IDOK, dpi);
            create_control(hwnd, L"BUTTON", L"Cancel", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 222, 108, 190, 46, IDCANCEL, dpi);
            if (edit) {
                SetFocus(edit);
                SendMessageW(edit, EM_SETSEL, 0, -1);
            }
            return 0;
        }
        case WM_COMMAND:
            if (LOWORD(wParam) == IDOK) {
                HWND edit = get_child(hwnd, IDC_RENAME_EDIT);
                INT length = edit ? GetWindowTextLengthW(edit) : 0;
                WCHAR* buffer = (WCHAR*)mem_alloc((SIZE_T)(length + 1) * sizeof(WCHAR));
                WCHAR* trimmed;
                if (!buffer) return 0;
                GetWindowTextW(edit, buffer, length + 1);
                trimmed = wtrim_dup(buffer);
                mem_free(buffer);
                if (!trimmed || !trimmed[0]) {
                    mem_free(trimmed);
                    MessageBoxW(hwnd, L"The name cannot be empty.", APP_NAME, MB_ICONWARNING);
                    if (edit) SetFocus(edit);
                    return 0;
                }
                if (g_renameState) {
                    mem_free(g_renameState->result);
                    g_renameState->result = trimmed;
                    g_renameState->accepted = TRUE;
                } else {
                    mem_free(trimmed);
                }
                DestroyWindow(hwnd);
                return 0;
            }
            if (LOWORD(wParam) == IDCANCEL) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_NCDESTROY:
            if (g_renameWindow == hwnd) g_renameWindow = NULL;
            g_renameDone = TRUE;
            break;
        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

typedef BOOL (WINAPI *ChooseColorWFunction)(LPCHOOSECOLORW);
typedef BOOL (WINAPI *ChooseFontWFunction)(LPCHOOSEFONTW);

static WCHAR hex_digit(INT value) {
    value &= 15;
    return (WCHAR)(value < 10 ? (L'0' + value) : (L'A' + value - 10));
}

static void format_color_hex(COLORREF color, WCHAR buffer[8]) {
    INT red = (INT)(color & 0xFF);
    INT green = (INT)((color >> 8) & 0xFF);
    INT blue = (INT)((color >> 16) & 0xFF);
    buffer[0] = L'#';
    buffer[1] = hex_digit(red >> 4);
    buffer[2] = hex_digit(red);
    buffer[3] = hex_digit(green >> 4);
    buffer[4] = hex_digit(green);
    buffer[5] = hex_digit(blue >> 4);
    buffer[6] = hex_digit(blue);
    buffer[7] = 0;
}

static void update_font_summary(HWND window, SettingsState* state) {
    HWND summary = get_child(window, IDC_FONT_SUMMARY);
    LPCWSTR face;
    LPCWSTR style;
    WCHAR* text;
    if (!summary || !state) return;
    face = state->config.fontName[0] ? state->config.fontName : L"Segoe UI";
    if (state->config.fontWeight >= FW_SEMIBOLD && state->config.fontItalic) style = L"Bold Italic";
    else if (state->config.fontWeight >= FW_SEMIBOLD) style = L"Bold";
    else if (state->config.fontItalic) style = L"Italic";
    else style = L"Normal";
    text = wconcat3(face, L" — ", style);
    SetWindowTextW(summary, text ? text : face);
    mem_free(text);
}

static void update_color_summary(HWND window, SettingsState* state) {
    HWND summary = get_child(window, IDC_BACKGROUND_COLOR_VALUE);
    WCHAR buffer[8];
    if (!summary || !state) return;
    format_color_hex(state->config.backgroundColor, buffer);
    SetWindowTextW(summary, buffer);
}

static void update_background_controls(HWND window) {
    BOOL enabled = combo_selection(window, IDC_THEME, THEME_TRANSPARENT) == THEME_CUSTOM;
    INT ids[] = {
        IDC_BACKGROUND_COLOR, IDC_BACKGROUND_COLOR_VALUE,
        IDC_BACKGROUND_OPACITY, IDC_BACKGROUND_MARGIN
    };
    INT index;
    for (index = 0; index < (INT)(sizeof(ids) / sizeof(ids[0])); ++index) {
        HWND control = get_child(window, ids[index]);
        if (control) EnableWindow(control, enabled);
    }
}

static void update_sound_controls(HWND window) {
    BOOL enabled = get_checkbox(window, IDC_SOUND_ENABLED);
    INT ids[] = { IDC_SOUND_FILE, IDC_SOUND_BROWSE, IDC_SOUND_TEST };
    INT index;
    for (index = 0; index < (INT)(sizeof(ids) / sizeof(ids[0])); ++index) {
        HWND control = get_child(window, ids[index]);
        if (control) EnableWindow(control, enabled);
    }
}

static BOOL choose_color_value(HWND owner, COLORREF* value) {
    HMODULE module;
    ChooseColorWFunction chooseColor;
    CHOOSECOLORW dialog;
    if (!value) return FALSE;
    module = LoadLibraryW(L"comdlg32.dll");
    if (!module) {
        MessageBoxW(owner, L"Windows could not load the color picker.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    {
        FARPROC address = GetProcAddress(module, "ChooseColorW");
        chooseColor = NULL;
        memcpy(&chooseColor, &address, sizeof(chooseColor));
    }
    if (!chooseColor) {
        FreeLibrary(module);
        MessageBoxW(owner, L"Windows could not open the color picker.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    memset(&dialog, 0, sizeof(dialog));
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.rgbResult = *value;
    dialog.lpCustColors = g_customColors;
    dialog.Flags = CC_RGBINIT | CC_FULLOPEN;
    if (chooseColor(&dialog)) {
        *value = dialog.rgbResult & 0x00FFFFFFUL;
        FreeLibrary(module);
        return TRUE;
    }
    FreeLibrary(module);
    return FALSE;
}

static BOOL choose_font_value(HWND owner, AppConfig* config) {
    HMODULE module;
    ChooseFontWFunction chooseFont;
    LOGFONTW font;
    CHOOSEFONTW dialog;
    UINT dpi;
    if (!config) return FALSE;
    module = LoadLibraryW(L"comdlg32.dll");
    if (!module) {
        MessageBoxW(owner, L"Windows could not load the font picker.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    {
        FARPROC address = GetProcAddress(module, "ChooseFontW");
        chooseFont = NULL;
        memcpy(&chooseFont, &address, sizeof(chooseFont));
    }
    if (!chooseFont) {
        FreeLibrary(module);
        MessageBoxW(owner, L"Windows could not open the font picker.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    dpi = owner ? GetDpiForWindow(owner) : GetDpiForSystem();
    memset(&font, 0, sizeof(font));
    font.lfHeight = -int_max(1, (config->fontSize * (INT)dpi + 36) / 72);
    font.lfWeight = int_clamp(config->fontWeight, 100, 900);
    font.lfItalic = config->fontItalic ? 1 : 0;
    font.lfCharSet = DEFAULT_CHARSET;
    font.lfOutPrecision = OUT_DEFAULT_PRECIS;
    font.lfClipPrecision = CLIP_DEFAULT_PRECIS;
    font.lfQuality = ANTIALIASED_QUALITY;
    font.lfPitchAndFamily = DEFAULT_PITCH | FF_DONTCARE;
    wcopy_to(font.lfFaceName, LF_FACESIZE,
             config->fontName[0] ? config->fontName : L"Segoe UI");

    memset(&dialog, 0, sizeof(dialog));
    dialog.lStructSize = sizeof(dialog);
    dialog.hwndOwner = owner;
    dialog.lpLogFont = &font;
    dialog.iPointSize = int_clamp(config->fontSize, 6, 72) * 10;
    dialog.Flags = CF_SCREENFONTS | CF_INITTOLOGFONTSTRUCT |
                   CF_FORCEFONTEXIST | CF_LIMITSIZE | CF_NOSCRIPTSEL;
    dialog.nSizeMin = 6;
    dialog.nSizeMax = 72;
    if (chooseFont(&dialog)) {
        wcopy_to(config->fontName, LF_FACESIZE,
                 font.lfFaceName[0] ? font.lfFaceName : L"Segoe UI");
        config->fontSize = int_clamp((dialog.iPointSize + 5) / 10, 6, 72);
        config->fontWeight = int_clamp((INT)font.lfWeight, 100, 900);
        config->fontItalic = font.lfItalic != 0;
        FreeLibrary(module);
        return TRUE;
    }
    FreeLibrary(module);
    return FALSE;
}

static INT settings_control_page(INT id) {
    switch (id) {
        case IDC_LBL_ICON_SIZE:
        case IDC_ICON_SIZE:
        case IDC_LBL_COLUMNS:
        case IDC_COLUMNS:
        case IDC_LBL_GAP:
        case IDC_GAP:
        case IDC_SHOW_TEXT:
        case IDC_SHOW_FOLDER_NAMES:
        case IDC_LBL_ICON_SHAPE:
        case IDC_ICON_SHAPE:
        case IDC_LBL_ICON_COLOR:
        case IDC_ICON_COLOR_MODE:
        case IDC_ICON_SHADOW:
        case IDC_ICONS_HELP:
        case IDC_LBL_VIEW_MODE:
        case IDC_VIEW_MODE:
        case IDC_XINPUT_ENABLED:
        case IDC_COVERFLOW_CONTROLS:
        case IDC_COVERFLOW_EXPANDED:
            return SETTINGS_PAGE_ICONS;

        case IDC_LBL_FONT:
        case IDC_FONT_SUMMARY:
        case IDC_FONT_BUTTON:
        case IDC_LBL_FONT_SIZE:
        case IDC_FONT_SIZE:
        case IDC_LBL_THEME:
        case IDC_THEME:
        case IDC_BACKGROUND_COLOR:
        case IDC_BACKGROUND_COLOR_VALUE:
        case IDC_LBL_OPACITY:
        case IDC_BACKGROUND_OPACITY:
        case IDC_LBL_MARGIN:
        case IDC_BACKGROUND_MARGIN:
        case IDC_BACKGROUND_HELP:
            return SETTINGS_PAGE_TEXT_BACKGROUND;

        case IDC_LOCKED:
        case IDC_STARTUP:
        case IDC_LBL_ANIMATION:
        case IDC_ANIMATION:
        case IDC_SHOW_EDIT_BUTTON:
        case IDC_LONG_PRESS_EDIT:
        case IDC_SHOW_TRAY_ICON:
        case IDC_TOUCH_HELP:
        case IDC_SOUND_ENABLED:
        case IDC_LBL_SOUND_FILE:
        case IDC_SOUND_FILE:
        case IDC_SOUND_BROWSE:
        case IDC_SOUND_TEST:
        case IDC_SOUND_HELP:
            return SETTINGS_PAGE_BEHAVIOR;

        case IDC_FOLDER_LIST:
        case IDC_ADD_FOLDER:
        case IDC_REMOVE_FOLDER:
        case IDC_RENAME_FOLDER:
        case IDC_MOVE_UP:
        case IDC_MOVE_DOWN:
        case IDC_FOLDER_HELP:
            return SETTINGS_PAGE_FOLDERS;

        default:
            return -1;
    }
}

static BOOL settings_bold_control(INT id) {
    return id == IDC_PAGE_ICONS || id == IDC_PAGE_TEXT_BACKGROUND ||
           id == IDC_PAGE_BEHAVIOR || id == IDC_PAGE_FOLDERS || id == IDOK;
}

static void settings_destroy_fonts(SettingsState* state) {
    if (!state) return;
    if (state->uiFont) DeleteObject(state->uiFont);
    if (state->uiFontBold) DeleteObject(state->uiFontBold);
    if (state->listFont) DeleteObject(state->listFont);
    state->uiFont = NULL;
    state->uiFontBold = NULL;
    state->listFont = NULL;
}

static void settings_rebuild_fonts(HWND window, SettingsState* state) {
    HWND child = NULL;
    INT uiHeight;
    INT listHeight;
    UINT dpi;
    if (!window || !state) return;
    dpi = GetDpiForWindow(window);
    if (!dpi) dpi = 96;
    settings_destroy_fonts(state);
    uiHeight = -int_max(1, (11 * (INT)dpi + 36) / 72);
    listHeight = -int_max(1, (13 * (INT)dpi + 36) / 72);
    state->uiFont = CreateFontW(uiHeight, 0, 0, 0, FW_NORMAL,
                                FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                L"Segoe UI");
    state->uiFontBold = CreateFontW(uiHeight, 0, 0, 0, FW_SEMIBOLD,
                                    FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                    OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                    CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                    L"Segoe UI");
    state->listFont = CreateFontW(listHeight, 0, 0, 0, FW_NORMAL,
                                  FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                  OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                  CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                                  L"Segoe UI");
    state->dpi = dpi;
    while ((child = FindWindowExW(window, child, NULL, NULL)) != NULL) {
        INT id = (INT)GetWindowLongPtrW(child, -12);
        HFONT font = state->uiFont;
        if (id == IDC_FOLDER_LIST && state->listFont) font = state->listFont;
        else if (settings_bold_control(id) && state->uiFontBold) font = state->uiFontBold;
        if (!font) font = (HFONT)GetStockObject(DEFAULT_GUI_FONT);
        SendMessageW(child, WM_SETFONT, (WPARAM)font, TRUE);
    }
}

static void settings_apply_touch_metrics(HWND window, SettingsState* state) {
    INT comboIds[] = { IDC_ICON_SHAPE, IDC_ICON_COLOR_MODE, IDC_THEME, IDC_ANIMATION, IDC_VIEW_MODE };
    INT index;
    UINT dpi = state && state->dpi ? state->dpi : GetDpiForWindow(window);
    HWND list;
    if (!dpi) dpi = 96;
    for (index = 0; index < (INT)(sizeof(comboIds) / sizeof(comboIds[0])); ++index) {
        HWND combo = get_child(window, comboIds[index]);
        if (combo) {
            SendMessageW(combo, CB_SETITEMHEIGHT, (WPARAM)(INT_PTR)-1,
                         (LPARAM)scale_px(30, dpi));
            SendMessageW(combo, CB_SETITEMHEIGHT, 0,
                         (LPARAM)scale_px(36, dpi));
        }
    }
    list = get_child(window, IDC_FOLDER_LIST);
    if (list) SendMessageW(list, LB_SETITEMHEIGHT, 0, (LPARAM)scale_px(36, dpi));
}

static void settings_move_control(HWND window, INT id, INT x, INT y, INT width, INT height) {
    HWND control = get_child(window, id);
    if (!control) return;
    SetWindowPos(control, NULL, x, y, int_max(1, width), int_max(1, height),
                 SWP_NOZORDER | SWP_NOACTIVATE);
}

static void settings_show_control(HWND window, INT id, BOOL show) {
    HWND control = get_child(window, id);
    if (control) ShowWindow(control, show ? SW_SHOW : SW_HIDE);
}

static void settings_update_page_visibility(HWND window, SettingsState* state) {
    HWND child = NULL;
    if (!window || !state) return;
    while ((child = FindWindowExW(window, child, NULL, NULL)) != NULL) {
        INT id = (INT)GetWindowLongPtrW(child, -12);
        INT page = settings_control_page(id);
        if (page >= 0) ShowWindow(child, page == state->activePage ? SW_SHOW : SW_HIDE);
    }
    set_checkbox(window, IDC_PAGE_ICONS, state->activePage == SETTINGS_PAGE_ICONS);
    set_checkbox(window, IDC_PAGE_TEXT_BACKGROUND,
                 state->activePage == SETTINGS_PAGE_TEXT_BACKGROUND);
    set_checkbox(window, IDC_PAGE_BEHAVIOR, state->activePage == SETTINGS_PAGE_BEHAVIOR);
    set_checkbox(window, IDC_PAGE_FOLDERS, state->activePage == SETTINGS_PAGE_FOLDERS);
}

static void settings_set_page(HWND window, SettingsState* state, INT page) {
    if (!window || !state) return;
    state->activePage = int_clamp(page, 0, SETTINGS_PAGE_COUNT - 1);
    settings_update_page_visibility(window, state);
}

static void settings_place_help(HWND window, INT id, INT x, INT y, INT width, INT height,
                                INT pageBottom) {
    BOOL fits = y + height <= pageBottom;
    settings_show_control(window, id, fits);
    if (fits) settings_move_control(window, id, x, y, width, height);
}

static void layout_settings_icons(HWND window, SettingsState* state,
                                  INT x, INT y, INT width, INT height) {
    UINT dpi = state && state->dpi ? state->dpi : 96;
    BOOL compactHeight = height < scale_px(360, dpi);
    INT gap = scale_px(compactHeight ? 4 : 7, dpi);
    INT rowHeight = scale_px(compactHeight ? 36 : 42, dpi);
    INT controlHeight = scale_px(compactHeight ? 34 : 38, dpi);
    INT labelOffset = scale_px(compactHeight ? 7 : 9, dpi);
    INT bottom = y + height;
    BOOL wide = width >= scale_px(compactHeight ? 560 : 650, dpi);
    INT currentY = y;

    {
        INT labelWidth = int_min(scale_px(92, dpi), width / 4);
        INT comboWidth = int_min(scale_px(220, dpi), int_max(scale_px(140, dpi), width / 3));
        INT checkX = x + labelWidth + gap + comboWidth + gap;
        settings_move_control(window, IDC_LBL_VIEW_MODE, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_VIEW_MODE, x + labelWidth + gap, currentY,
                              comboWidth, scale_px(140, dpi));
        if (width >= scale_px(520, dpi)) {
            settings_move_control(window, IDC_XINPUT_ENABLED, checkX, currentY,
                                  int_max(scale_px(180, dpi), x + width - checkX), rowHeight);
        } else {
            settings_move_control(window, IDC_XINPUT_ENABLED, x, currentY + rowHeight + gap,
                                  width, rowHeight);
            currentY += rowHeight + gap;
        }
        currentY += rowHeight + gap;

        if (width >= scale_px(500, dpi)) {
            INT half = (width - gap) / 2;
            settings_move_control(window, IDC_COVERFLOW_CONTROLS, x, currentY, half, rowHeight);
            settings_move_control(window, IDC_COVERFLOW_EXPANDED, x + half + gap,
                                  currentY, half, rowHeight);
        } else {
            settings_move_control(window, IDC_COVERFLOW_CONTROLS, x, currentY, width, rowHeight);
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_COVERFLOW_EXPANDED, x, currentY, width, rowHeight);
        }
        currentY += rowHeight + gap;
    }

    if (wide) {
        INT blockWidth = (width - gap * 2) / 3;
        INT editWidth = scale_px(72, dpi);
        INT labelWidth = blockWidth - editWidth - gap;
        settings_move_control(window, IDC_LBL_ICON_SIZE, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_ICON_SIZE, x + labelWidth + gap, currentY,
                              editWidth, controlHeight);
        settings_move_control(window, IDC_LBL_COLUMNS, x + blockWidth + gap,
                              currentY + labelOffset, labelWidth, controlHeight);
        settings_move_control(window, IDC_COLUMNS,
                              x + blockWidth + gap + labelWidth + gap, currentY,
                              editWidth, controlHeight);
        settings_move_control(window, IDC_LBL_GAP, x + (blockWidth + gap) * 2,
                              currentY + labelOffset, labelWidth, controlHeight);
        settings_move_control(window, IDC_GAP,
                              x + (blockWidth + gap) * 2 + labelWidth + gap, currentY,
                              editWidth, controlHeight);
        currentY += rowHeight + gap;

        {
            INT half = (width - gap) / 2;
            settings_move_control(window, IDC_SHOW_TEXT, x, currentY, half, rowHeight);
            settings_move_control(window, IDC_SHOW_FOLDER_NAMES, x + half + gap,
                                  currentY, half, rowHeight);
        }
        currentY += rowHeight + gap;

        {
            INT half = (width - gap) / 2;
            INT labelWidth2 = scale_px(128, dpi);
            settings_move_control(window, IDC_LBL_ICON_SHAPE, x,
                                  currentY + labelOffset, labelWidth2, controlHeight);
            settings_move_control(window, IDC_ICON_SHAPE, x + labelWidth2 + gap,
                                  currentY, half - labelWidth2 - gap, scale_px(180, dpi));
            settings_move_control(window, IDC_LBL_ICON_COLOR, x + half + gap,
                                  currentY + labelOffset, labelWidth2, controlHeight);
            settings_move_control(window, IDC_ICON_COLOR_MODE,
                                  x + half + gap + labelWidth2 + gap, currentY,
                                  half - labelWidth2 - gap, scale_px(180, dpi));
        }
        currentY += rowHeight + gap;
        settings_move_control(window, IDC_ICON_SHADOW, x, currentY, width, rowHeight);
        currentY += rowHeight + gap;
    } else {
        INT editWidth = scale_px(86, dpi);
        INT labelWidth = width - editWidth - gap;
        settings_move_control(window, IDC_LBL_ICON_SIZE, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_ICON_SIZE, x + labelWidth + gap, currentY,
                              editWidth, controlHeight);
        currentY += rowHeight + gap;
        settings_move_control(window, IDC_LBL_COLUMNS, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_COLUMNS, x + labelWidth + gap, currentY,
                              editWidth, controlHeight);
        currentY += rowHeight + gap;
        settings_move_control(window, IDC_LBL_GAP, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_GAP, x + labelWidth + gap, currentY,
                              editWidth, controlHeight);
        currentY += rowHeight + gap;

        if (width >= scale_px(500, dpi)) {
            INT half = (width - gap) / 2;
            settings_move_control(window, IDC_SHOW_TEXT, x, currentY, half, rowHeight);
            settings_move_control(window, IDC_SHOW_FOLDER_NAMES, x + half + gap,
                                  currentY, half, rowHeight);
            currentY += rowHeight + gap;
        } else {
            settings_move_control(window, IDC_SHOW_TEXT, x, currentY, width, rowHeight);
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_SHOW_FOLDER_NAMES, x, currentY, width, rowHeight);
            currentY += rowHeight + gap;
        }

        {
            INT labelWidth2 = int_min(scale_px(150, dpi), width / 2);
            settings_move_control(window, IDC_LBL_ICON_SHAPE, x,
                                  currentY + labelOffset, labelWidth2, controlHeight);
            settings_move_control(window, IDC_ICON_SHAPE, x + labelWidth2 + gap,
                                  currentY, width - labelWidth2 - gap, scale_px(180, dpi));
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_LBL_ICON_COLOR, x,
                                  currentY + labelOffset, labelWidth2, controlHeight);
            settings_move_control(window, IDC_ICON_COLOR_MODE, x + labelWidth2 + gap,
                                  currentY, width - labelWidth2 - gap, scale_px(180, dpi));
        }
        currentY += rowHeight + gap;
        settings_move_control(window, IDC_ICON_SHADOW, x, currentY, width, rowHeight);
        currentY += rowHeight + gap;
    }

    settings_place_help(window, IDC_ICONS_HELP, x, currentY, width,
                        scale_px(44, dpi), bottom);
}

static void layout_settings_text_background(HWND window, SettingsState* state,
                                             INT x, INT y, INT width, INT height) {
    UINT dpi = state && state->dpi ? state->dpi : 96;
    BOOL compactHeight = height < scale_px(360, dpi);
    INT gap = scale_px(compactHeight ? 4 : 7, dpi);
    INT rowHeight = scale_px(compactHeight ? 36 : 42, dpi);
    INT controlHeight = scale_px(compactHeight ? 34 : 38, dpi);
    INT labelOffset = scale_px(compactHeight ? 7 : 9, dpi);
    INT bottom = y + height;
    BOOL wide = width >= scale_px(compactHeight ? 560 : 680, dpi);
    INT currentY = y;

    if (wide) {
        INT fontLabel = scale_px(58, dpi);
        INT chooseWidth = scale_px(142, dpi);
        INT sizeLabel = scale_px(92, dpi);
        INT sizeEdit = scale_px(72, dpi);
        INT summaryWidth = width - fontLabel - chooseWidth - sizeLabel - sizeEdit - gap * 4;
        settings_move_control(window, IDC_LBL_FONT, x, currentY + labelOffset,
                              fontLabel, controlHeight);
        settings_move_control(window, IDC_FONT_SUMMARY, x + fontLabel + gap, currentY,
                              summaryWidth, controlHeight);
        settings_move_control(window, IDC_FONT_BUTTON,
                              x + fontLabel + gap + summaryWidth + gap, currentY,
                              chooseWidth, controlHeight);
        settings_move_control(window, IDC_LBL_FONT_SIZE,
                              x + fontLabel + gap + summaryWidth + gap + chooseWidth + gap,
                              currentY + labelOffset, sizeLabel, controlHeight);
        settings_move_control(window, IDC_FONT_SIZE, x + width - sizeEdit, currentY,
                              sizeEdit, controlHeight);
        currentY += rowHeight + gap;

        {
            INT themeLabel = scale_px(58, dpi);
            INT themeWidth = scale_px(210, dpi);
            INT colorButton = scale_px(150, dpi);
            INT colorValue = scale_px(92, dpi);
            settings_move_control(window, IDC_LBL_THEME, x, currentY + labelOffset,
                                  themeLabel, controlHeight);
            settings_move_control(window, IDC_THEME, x + themeLabel + gap, currentY,
                                  themeWidth, scale_px(130, dpi));
            settings_move_control(window, IDC_BACKGROUND_COLOR,
                                  x + themeLabel + gap + themeWidth + gap, currentY,
                                  colorButton, controlHeight);
            settings_move_control(window, IDC_BACKGROUND_COLOR_VALUE,
                                  x + themeLabel + gap + themeWidth + gap + colorButton + gap,
                                  currentY, colorValue, controlHeight);
        }
        currentY += rowHeight + gap;

        {
            INT half = (width - gap) / 2;
            INT fieldWidth = scale_px(78, dpi);
            INT labelWidth = half - fieldWidth - gap;
            settings_move_control(window, IDC_LBL_OPACITY, x,
                                  currentY + labelOffset, labelWidth, controlHeight);
            settings_move_control(window, IDC_BACKGROUND_OPACITY,
                                  x + labelWidth + gap, currentY, fieldWidth, controlHeight);
            settings_move_control(window, IDC_LBL_MARGIN, x + half + gap,
                                  currentY + labelOffset, labelWidth, controlHeight);
            settings_move_control(window, IDC_BACKGROUND_MARGIN,
                                  x + half + gap + labelWidth + gap, currentY,
                                  fieldWidth, controlHeight);
        }
        currentY += rowHeight + gap;
    } else {
        INT labelWidth = int_min(scale_px(105, dpi), width / 3);
        settings_move_control(window, IDC_LBL_FONT, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_FONT_SUMMARY, x + labelWidth + gap, currentY,
                              width - labelWidth - gap, controlHeight);
        currentY += rowHeight + gap;

        {
            INT chooseWidth = int_min(scale_px(180, dpi), (width - gap) * 2 / 3);
            INT sizeLabel = scale_px(92, dpi);
            INT sizeEdit = width - chooseWidth - gap - sizeLabel;
            settings_move_control(window, IDC_FONT_BUTTON, x, currentY,
                                  chooseWidth, controlHeight);
            settings_move_control(window, IDC_LBL_FONT_SIZE, x + chooseWidth + gap,
                                  currentY + labelOffset, sizeLabel, controlHeight);
            settings_move_control(window, IDC_FONT_SIZE,
                                  x + chooseWidth + gap + sizeLabel, currentY,
                                  int_max(scale_px(54, dpi), sizeEdit), controlHeight);
        }
        currentY += rowHeight + gap;

        settings_move_control(window, IDC_LBL_THEME, x, currentY + labelOffset,
                              labelWidth, controlHeight);
        settings_move_control(window, IDC_THEME, x + labelWidth + gap, currentY,
                              width - labelWidth - gap, scale_px(130, dpi));
        currentY += rowHeight + gap;

        {
            INT colorButton = width - scale_px(102, dpi) - gap;
            settings_move_control(window, IDC_BACKGROUND_COLOR, x, currentY,
                                  colorButton, controlHeight);
            settings_move_control(window, IDC_BACKGROUND_COLOR_VALUE,
                                  x + colorButton + gap, currentY,
                                  width - colorButton - gap, controlHeight);
        }
        currentY += rowHeight + gap;

        {
            INT half = (width - gap) / 2;
            INT fieldWidth = scale_px(70, dpi);
            INT fieldLabel = half - fieldWidth - gap;
            settings_move_control(window, IDC_LBL_OPACITY, x,
                                  currentY + labelOffset, fieldLabel, controlHeight);
            settings_move_control(window, IDC_BACKGROUND_OPACITY,
                                  x + fieldLabel + gap, currentY, fieldWidth, controlHeight);
            settings_move_control(window, IDC_LBL_MARGIN, x + half + gap,
                                  currentY + labelOffset, fieldLabel, controlHeight);
            settings_move_control(window, IDC_BACKGROUND_MARGIN,
                                  x + half + gap + fieldLabel + gap, currentY,
                                  fieldWidth, controlHeight);
        }
        currentY += rowHeight + gap;
    }

    settings_place_help(window, IDC_BACKGROUND_HELP, x, currentY, width,
                        scale_px(58, dpi), bottom);
}

static void layout_settings_behavior(HWND window, SettingsState* state,
                                     INT x, INT y, INT width, INT height) {
    UINT dpi = state && state->dpi ? state->dpi : 96;
    BOOL compactHeight = height < scale_px(360, dpi);
    INT gap = scale_px(compactHeight ? 4 : 7, dpi);
    INT rowHeight = scale_px(compactHeight ? 36 : 42, dpi);
    INT controlHeight = scale_px(compactHeight ? 34 : 38, dpi);
    INT labelOffset = scale_px(compactHeight ? 7 : 9, dpi);
    INT bottom = y + height;
    BOOL wide = width >= scale_px(compactHeight ? 560 : 680, dpi);
    INT currentY = y;

    if (wide) {
        INT third = (width - gap * 2) / 3;
        INT animationLabel = scale_px(90, dpi);
        settings_move_control(window, IDC_LOCKED, x, currentY, third, rowHeight);
        settings_move_control(window, IDC_STARTUP, x + third + gap, currentY,
                              third, rowHeight);
        settings_move_control(window, IDC_LBL_ANIMATION, x + (third + gap) * 2,
                              currentY + labelOffset, animationLabel, controlHeight);
        settings_move_control(window, IDC_ANIMATION,
                              x + (third + gap) * 2 + animationLabel + gap,
                              currentY, third - animationLabel - gap, scale_px(170, dpi));
        currentY += rowHeight + gap;

        settings_move_control(window, IDC_SHOW_EDIT_BUTTON, x, currentY, third, rowHeight);
        settings_move_control(window, IDC_LONG_PRESS_EDIT, x + third + gap,
                              currentY, third, rowHeight);
        settings_move_control(window, IDC_SHOW_TRAY_ICON, x + (third + gap) * 2,
                              currentY, third, rowHeight);
        currentY += rowHeight + gap;
        if (!compactHeight) {
            settings_place_help(window, IDC_TOUCH_HELP, x, currentY, width,
                                scale_px(38, dpi), bottom);
            if (currentY + scale_px(38, dpi) <= bottom) {
                currentY += scale_px(38, dpi) + gap;
            }
        } else {
            settings_show_control(window, IDC_TOUCH_HELP, FALSE);
        }

        settings_move_control(window, IDC_SOUND_ENABLED, x, currentY, width, rowHeight);
        currentY += rowHeight + gap;

        {
            INT labelWidth = scale_px(105, dpi);
            INT browseWidth = scale_px(126, dpi);
            INT testWidth = scale_px(86, dpi);
            INT editWidth = width - labelWidth - browseWidth - testWidth - gap * 3;
            settings_move_control(window, IDC_LBL_SOUND_FILE, x,
                                  currentY + labelOffset, labelWidth, controlHeight);
            settings_move_control(window, IDC_SOUND_FILE, x + labelWidth + gap,
                                  currentY, editWidth, controlHeight);
            settings_move_control(window, IDC_SOUND_BROWSE,
                                  x + labelWidth + gap + editWidth + gap, currentY,
                                  browseWidth, controlHeight);
            settings_move_control(window, IDC_SOUND_TEST,
                                  x + width - testWidth, currentY, testWidth, controlHeight);
        }
        currentY += rowHeight + gap;
    } else {
        if (width >= scale_px(500, dpi)) {
            INT half = (width - gap) / 2;
            settings_move_control(window, IDC_LOCKED, x, currentY, half, rowHeight);
            settings_move_control(window, IDC_STARTUP, x + half + gap, currentY,
                                  half, rowHeight);
            currentY += rowHeight + gap;
        } else {
            settings_move_control(window, IDC_LOCKED, x, currentY, width, rowHeight);
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_STARTUP, x, currentY, width, rowHeight);
            currentY += rowHeight + gap;
        }

        {
            INT labelWidth = int_min(scale_px(120, dpi), width / 3);
            settings_move_control(window, IDC_LBL_ANIMATION, x,
                                  currentY + labelOffset, labelWidth, controlHeight);
            settings_move_control(window, IDC_ANIMATION, x + labelWidth + gap,
                                  currentY, width - labelWidth - gap, scale_px(170, dpi));
        }
        currentY += rowHeight + gap;

        if (width >= scale_px(500, dpi)) {
            INT half = (width - gap) / 2;
            settings_move_control(window, IDC_SHOW_EDIT_BUTTON, x, currentY,
                                  half, rowHeight);
            settings_move_control(window, IDC_LONG_PRESS_EDIT, x + half + gap,
                                  currentY, half, rowHeight);
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_SHOW_TRAY_ICON, x, currentY,
                                  width, rowHeight);
        } else {
            settings_move_control(window, IDC_SHOW_EDIT_BUTTON, x, currentY,
                                  width, rowHeight);
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_LONG_PRESS_EDIT, x, currentY,
                                  width, rowHeight);
            currentY += rowHeight + gap;
            settings_move_control(window, IDC_SHOW_TRAY_ICON, x, currentY,
                                  width, rowHeight);
        }
        currentY += rowHeight + gap;
        if (!compactHeight) {
            settings_place_help(window, IDC_TOUCH_HELP, x, currentY, width,
                                scale_px(42, dpi), bottom);
            if (currentY + scale_px(42, dpi) <= bottom) {
                currentY += scale_px(42, dpi) + gap;
            }
        } else {
            settings_show_control(window, IDC_TOUCH_HELP, FALSE);
        }

        settings_move_control(window, IDC_SOUND_ENABLED, x, currentY, width, rowHeight);
        currentY += rowHeight + gap;

        {
            INT labelWidth = int_min(scale_px(105, dpi), width / 3);
            settings_move_control(window, IDC_LBL_SOUND_FILE, x,
                                  currentY + labelOffset, labelWidth, controlHeight);
            settings_move_control(window, IDC_SOUND_FILE, x + labelWidth + gap,
                                  currentY, width - labelWidth - gap, controlHeight);
        }
        currentY += rowHeight + gap;

        {
            INT half = (width - gap) / 2;
            settings_move_control(window, IDC_SOUND_BROWSE, x, currentY,
                                  half, controlHeight);
            settings_move_control(window, IDC_SOUND_TEST, x + half + gap,
                                  currentY, half, controlHeight);
        }
        currentY += rowHeight + gap;
    }

    settings_place_help(window, IDC_SOUND_HELP, x, currentY, width,
                        scale_px(52, dpi), bottom);
}

static void layout_settings_folders(HWND window, SettingsState* state,
                                    INT x, INT y, INT width, INT height) {
    UINT dpi = state && state->dpi ? state->dpi : 96;
    INT gap = scale_px(8, dpi);
    INT buttonHeight = scale_px(44, dpi);
    INT helpHeight = scale_px(42, dpi);
    INT listY = y + helpHeight + gap;
    INT availableHeight = int_max(1, height - helpHeight - gap);
    BOOL wide = width >= scale_px(650, dpi);

    settings_move_control(window, IDC_FOLDER_HELP, x, y, width, helpHeight);

    if (wide) {
        INT buttonWidth = scale_px(164, dpi);
        INT listWidth = width - buttonWidth - gap;
        INT buttonY = listY;
        settings_move_control(window, IDC_FOLDER_LIST, x, listY,
                              listWidth, availableHeight);
        settings_move_control(window, IDC_ADD_FOLDER, x + listWidth + gap,
                              buttonY, buttonWidth, buttonHeight);
        buttonY += buttonHeight + gap;
        settings_move_control(window, IDC_REMOVE_FOLDER, x + listWidth + gap,
                              buttonY, buttonWidth, buttonHeight);
        buttonY += buttonHeight + gap;
        settings_move_control(window, IDC_RENAME_FOLDER, x + listWidth + gap,
                              buttonY, buttonWidth, buttonHeight);
        buttonY += buttonHeight + gap;
        settings_move_control(window, IDC_MOVE_UP, x + listWidth + gap,
                              buttonY, buttonWidth, buttonHeight);
        buttonY += buttonHeight + gap;
        settings_move_control(window, IDC_MOVE_DOWN, x + listWidth + gap,
                              buttonY, buttonWidth, buttonHeight);
    } else {
        INT buttonsHeight = buttonHeight * 2 + gap;
        INT listHeight = int_max(scale_px(70, dpi), availableHeight - buttonsHeight - gap);
        INT rowY = listY + listHeight + gap;
        INT third = (width - gap * 2) / 3;
        INT half = (width - gap) / 2;
        settings_move_control(window, IDC_FOLDER_LIST, x, listY, width, listHeight);
        settings_move_control(window, IDC_ADD_FOLDER, x, rowY, third, buttonHeight);
        settings_move_control(window, IDC_REMOVE_FOLDER, x + third + gap,
                              rowY, third, buttonHeight);
        settings_move_control(window, IDC_RENAME_FOLDER, x + (third + gap) * 2,
                              rowY, third, buttonHeight);
        rowY += buttonHeight + gap;
        settings_move_control(window, IDC_MOVE_UP, x, rowY, half, buttonHeight);
        settings_move_control(window, IDC_MOVE_DOWN, x + half + gap,
                              rowY, half, buttonHeight);
    }
}

static void layout_settings_controls(HWND window, SettingsState* state) {
    RECT client;
    UINT dpi;
    INT width;
    INT height;
    INT margin;
    INT gap;
    INT navHeight;
    INT navWidth;
    INT footerHeight;
    INT footerY;
    INT pageX;
    INT pageY;
    INT pageWidth;
    INT pageHeight;
    INT index;
    INT navIds[SETTINGS_PAGE_COUNT] = {
        IDC_PAGE_ICONS, IDC_PAGE_TEXT_BACKGROUND,
        IDC_PAGE_BEHAVIOR, IDC_PAGE_FOLDERS
    };
    if (!window || !state || !GetClientRect(window, &client)) return;
    dpi = state->dpi ? state->dpi : GetDpiForWindow(window);
    if (!dpi) dpi = 96;
    width = int_max(1, client.right - client.left);
    height = int_max(1, client.bottom - client.top);
    if (height < scale_px(560, dpi)) {
        margin = scale_px(8, dpi);
        gap = scale_px(6, dpi);
        navHeight = scale_px(42, dpi);
        footerHeight = scale_px(44, dpi);
    } else {
        margin = scale_px(12, dpi);
        gap = scale_px(8, dpi);
        navHeight = scale_px(46, dpi);
        footerHeight = scale_px(48, dpi);
    }
    navWidth = int_max(1, (width - margin * 2 - gap * 3) / 4);

    for (index = 0; index < SETTINGS_PAGE_COUNT; ++index) {
        settings_move_control(window, navIds[index],
                              margin + index * (navWidth + gap), margin,
                              navWidth, navHeight);
    }

    footerY = int_max(margin + navHeight + gap, height - margin - footerHeight);
    {
        INT footerAvailable = int_max(1, width - margin * 2);
        INT buttonWidth = int_min(scale_px(170, dpi), (footerAvailable - gap) / 2);
        if (buttonWidth < scale_px(104, dpi)) buttonWidth = (footerAvailable - gap) / 2;
        settings_move_control(window, IDOK,
                              width - margin - buttonWidth * 2 - gap, footerY,
                              buttonWidth, footerHeight);
        settings_move_control(window, IDCANCEL,
                              width - margin - buttonWidth, footerY,
                              buttonWidth, footerHeight);
    }

    pageX = margin;
    pageY = margin + navHeight + gap;
    pageWidth = int_max(1, width - margin * 2);
    pageHeight = int_max(1, footerY - gap - pageY);

    if (state->activePage == SETTINGS_PAGE_ICONS) {
        layout_settings_icons(window, state, pageX, pageY, pageWidth, pageHeight);
    } else if (state->activePage == SETTINGS_PAGE_TEXT_BACKGROUND) {
        layout_settings_text_background(window, state, pageX, pageY, pageWidth, pageHeight);
    } else if (state->activePage == SETTINGS_PAGE_BEHAVIOR) {
        layout_settings_behavior(window, state, pageX, pageY, pageWidth, pageHeight);
    } else {
        layout_settings_folders(window, state, pageX, pageY, pageWidth, pageHeight);
    }
}

static void settings_focus_page_control(HWND window, SettingsState* state,
                                        INT page, INT controlId) {
    HWND control;
    settings_set_page(window, state, page);
    layout_settings_controls(window, state);
    control = get_child(window, controlId);
    if (control) {
        SetFocus(control);
        SendMessageW(control, EM_SETSEL, 0, -1);
    }
}

static BOOL get_monitor_work_area(HWND window, RECT* workArea) {
    MONITORINFO info;
    HMONITOR monitor;
    if (!workArea) return FALSE;
    monitor = MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST);
    memset(&info, 0, sizeof(info));
    info.cbSize = sizeof(info);
    if (monitor && GetMonitorInfoW(monitor, &info)) {
        *workArea = info.rcWork;
        return TRUE;
    }
    workArea->left = 0;
    workArea->top = 0;
    workArea->right = GetSystemMetrics(SM_CXSCREEN);
    workArea->bottom = GetSystemMetrics(SM_CYSCREEN);
    return workArea->right > workArea->left && workArea->bottom > workArea->top;
}

static void settings_clamp_to_work_area(HWND window) {
    RECT workArea;
    RECT rect;
    INT width;
    INT height;
    INT workWidth;
    INT workHeight;
    INT x;
    INT y;
    if (!window || !GetWindowRect(window, &rect) || !get_monitor_work_area(window, &workArea)) return;
    width = rect.right - rect.left;
    height = rect.bottom - rect.top;
    workWidth = int_max(1, workArea.right - workArea.left);
    workHeight = int_max(1, workArea.bottom - workArea.top);
    width = int_min(width, workWidth);
    height = int_min(height, workHeight);
    x = int_clamp(rect.left, workArea.left, int_max(workArea.left, workArea.right - width));
    y = int_clamp(rect.top, workArea.top, int_max(workArea.top, workArea.bottom - height));
    if (x != rect.left || y != rect.top || width != rect.right - rect.left ||
        height != rect.bottom - rect.top) {
        SetWindowPos(window, NULL, x, y, width, height,
                     SWP_NOZORDER | SWP_NOACTIVATE);
    }
}

static BOOL read_settings_controls(HWND window, SettingsState* state) {
    INT iconSize;
    INT columns;
    INT gap;
    INT fontSize;
    INT opacity;
    INT margin;
    BOOL soundEnabled;
    WCHAR* soundFile;
    if (!get_edit_int(window, IDC_ICON_SIZE, &iconSize) || iconSize < 16 || iconSize > 256) {
        MessageBoxW(window, L"Icon size must be between 16 and 256 pixels.", APP_NAME, MB_ICONWARNING);
        settings_focus_page_control(window, state, SETTINGS_PAGE_ICONS, IDC_ICON_SIZE);
        return FALSE;
    }
    if (!get_edit_int(window, IDC_COLUMNS, &columns) || columns < 0 || columns > 20) {
        MessageBoxW(window, L"Columns must be between 0 and 20. Use 0 for automatic layout.", APP_NAME, MB_ICONWARNING);
        settings_focus_page_control(window, state, SETTINGS_PAGE_ICONS, IDC_COLUMNS);
        return FALSE;
    }
    if (!get_edit_int(window, IDC_GAP, &gap) || gap < 0 || gap > 64) {
        MessageBoxW(window, L"Spacing must be between 0 and 64 pixels.", APP_NAME, MB_ICONWARNING);
        settings_focus_page_control(window, state, SETTINGS_PAGE_ICONS, IDC_GAP);
        return FALSE;
    }
    if (!get_edit_int(window, IDC_FONT_SIZE, &fontSize) || fontSize < 6 || fontSize > 72) {
        MessageBoxW(window, L"Font size must be between 6 and 72 points.", APP_NAME, MB_ICONWARNING);
        settings_focus_page_control(window, state, SETTINGS_PAGE_TEXT_BACKGROUND, IDC_FONT_SIZE);
        return FALSE;
    }
    if (!get_edit_int(window, IDC_BACKGROUND_OPACITY, &opacity) || opacity < 0 || opacity > 100) {
        MessageBoxW(window, L"Background opacity must be between 0 and 100 percent.", APP_NAME, MB_ICONWARNING);
        settings_focus_page_control(window, state, SETTINGS_PAGE_TEXT_BACKGROUND, IDC_BACKGROUND_OPACITY);
        return FALSE;
    }
    if (!get_edit_int(window, IDC_BACKGROUND_MARGIN, &margin) || margin < 0 || margin > 64) {
        MessageBoxW(window, L"Transparent margin must be between 0 and 64 pixels.", APP_NAME, MB_ICONWARNING);
        settings_focus_page_control(window, state, SETTINGS_PAGE_TEXT_BACKGROUND, IDC_BACKGROUND_MARGIN);
        return FALSE;
    }
    soundEnabled = get_checkbox(window, IDC_SOUND_ENABLED);
    soundFile = get_edit_text_trimmed(window, IDC_SOUND_FILE);
    if (!soundFile) {
        MessageBoxW(window, L"The sound file path could not be read.", APP_NAME, MB_ICONERROR);
        settings_focus_page_control(window, state, SETTINGS_PAGE_BEHAVIOR, IDC_SOUND_FILE);
        return FALSE;
    }
    if (soundEnabled && !validate_sound_file(soundFile, window, TRUE, NULL)) {
        mem_free(soundFile);
        settings_focus_page_control(window, state, SETTINGS_PAGE_BEHAVIOR, IDC_SOUND_FILE);
        return FALSE;
    }
    state->config.iconSize = iconSize;
    state->config.columns = columns;
    state->config.gap = gap;
    state->config.showText = get_checkbox(window, IDC_SHOW_TEXT);
    state->config.showFolderNames = get_checkbox(window, IDC_SHOW_FOLDER_NAMES);
    state->config.showEditButton = get_checkbox(window, IDC_SHOW_EDIT_BUTTON);
    state->config.longPressEdit = get_checkbox(window, IDC_LONG_PRESS_EDIT);
    state->config.showTrayIcon = get_checkbox(window, IDC_SHOW_TRAY_ICON);
    state->config.viewMode = int_clamp(combo_selection(window, IDC_VIEW_MODE, VIEW_GRID), VIEW_GRID, VIEW_MAX);
    state->config.xinputEnabled = get_checkbox(window, IDC_XINPUT_ENABLED);
    state->config.coverflowShowControls = get_checkbox(window, IDC_COVERFLOW_CONTROLS);
    state->config.coverflowExpanded = get_checkbox(window, IDC_COVERFLOW_EXPANDED);
    state->config.fontSize = fontSize;
    state->config.theme = int_clamp(combo_selection(window, IDC_THEME, THEME_TRANSPARENT), THEME_CUSTOM, THEME_MAX);
    state->config.iconShape = int_clamp(combo_selection(window, IDC_ICON_SHAPE, ICON_SHAPE_ORIGINAL),
                                        ICON_SHAPE_ORIGINAL, ICON_SHAPE_MAX);
    state->config.iconColorMode = int_clamp(combo_selection(window, IDC_ICON_COLOR_MODE, ICON_COLOR_NORMAL),
                                            ICON_COLOR_NORMAL, ICON_COLOR_MAX);
    state->config.iconShadow = get_checkbox(window, IDC_ICON_SHADOW);
    state->config.backgroundOpacity = opacity;
    state->config.backgroundMargin = margin;
    state->config.animation = int_clamp(combo_selection(window, IDC_ANIMATION, ANIMATION_NONE), ANIMATION_NONE, ANIMATION_MAX);
    state->config.soundEnabled = soundEnabled;
    mem_free(state->config.soundFile);
    state->config.soundFile = soundFile;
    state->config.locked = get_checkbox(window, IDC_LOCKED);
    state->config.startWithWindows = get_checkbox(window, IDC_STARTUP);
    return TRUE;
}

static LRESULT CALLBACK SettingsProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    SettingsState* state = g_settingsState;
    switch (message) {
        case WM_CREATE: {
            UINT dpi = GetDpiForWindow(hwnd);
            if (!dpi) dpi = 96;

            create_control(hwnd, L"BUTTON", L"Icons",
                           WS_TABSTOP | WS_GROUP | BS_AUTORADIOBUTTON | BS_PUSHLIKE,
                           0, 0, 0, 100, 46, IDC_PAGE_ICONS, dpi);
            create_control(hwnd, L"BUTTON", L"Text & Background",
                           WS_TABSTOP | BS_AUTORADIOBUTTON | BS_PUSHLIKE,
                           0, 0, 0, 130, 46, IDC_PAGE_TEXT_BACKGROUND, dpi);
            create_control(hwnd, L"BUTTON", L"Behavior & Sound",
                           WS_TABSTOP | BS_AUTORADIOBUTTON | BS_PUSHLIKE,
                           0, 0, 0, 130, 46, IDC_PAGE_BEHAVIOR, dpi);
            create_control(hwnd, L"BUTTON", L"Folders",
                           WS_TABSTOP | BS_AUTORADIOBUTTON | BS_PUSHLIKE,
                           0, 0, 0, 110, 46, IDC_PAGE_FOLDERS, dpi);

            create_control(hwnd, L"STATIC", L"View:", SS_LEFT,
                           0, 0, 0, 90, 36, IDC_LBL_VIEW_MODE, dpi);
            create_control(hwnd, L"COMBOBOX", L"",
                           WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                           0, 0, 0, 230, 120, IDC_VIEW_MODE, dpi);
            create_control(hwnd, L"BUTTON", L"Enable XInput controller in CoverFlow",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 330, 42, IDC_XINPUT_ENABLED, dpi);
            create_control(hwnd, L"BUTTON", L"Show CoverFlow controls",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 280, 42, IDC_COVERFLOW_CONTROLS, dpi);
            create_control(hwnd, L"BUTTON", L"Expanded 16:9 layout",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 280, 42, IDC_COVERFLOW_EXPANDED, dpi);

            create_control(hwnd, L"STATIC", L"Size (px):", SS_LEFT,
                           0, 0, 0, 160, 36, IDC_LBL_ICON_SIZE, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                           WS_EX_CLIENTEDGE, 0, 0, 80, 38, IDC_ICON_SIZE, dpi);
            create_control(hwnd, L"STATIC", L"Columns (0 = auto):", SS_LEFT,
                           0, 0, 0, 190, 36, IDC_LBL_COLUMNS, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                           WS_EX_CLIENTEDGE, 0, 0, 80, 38, IDC_COLUMNS, dpi);
            create_control(hwnd, L"STATIC", L"Spacing (px):", SS_LEFT,
                           0, 0, 0, 185, 36, IDC_LBL_GAP, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                           WS_EX_CLIENTEDGE, 0, 0, 80, 38, IDC_GAP, dpi);
            create_control(hwnd, L"BUTTON", L"Show labels below icons",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 280, 42, IDC_SHOW_TEXT, dpi);
            create_control(hwnd, L"BUTTON", L"Show folder names",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 280, 42, IDC_SHOW_FOLDER_NAMES, dpi);
            create_control(hwnd, L"STATIC", L"Icon shape:", SS_LEFT,
                           0, 0, 0, 140, 36, IDC_LBL_ICON_SHAPE, dpi);
            create_control(hwnd, L"COMBOBOX", L"",
                                        WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                                        0, 0, 0, 230, 180, IDC_ICON_SHAPE, dpi);
            create_control(hwnd, L"STATIC", L"Color appearance:", SS_LEFT,
                           0, 0, 0, 150, 36, IDC_LBL_ICON_COLOR, dpi);
            create_control(hwnd, L"COMBOBOX", L"",
                                            WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                                            0, 0, 0, 240, 180, IDC_ICON_COLOR_MODE, dpi);
            create_control(hwnd, L"BUTTON", L"Add a light shadow to icons",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 300, 42, IDC_ICON_SHADOW, dpi);
            create_control(hwnd, L"STATIC",
                           L"Shape, color and shadow are calculated only while drawing; they do not keep animations or extra processes running.",
                           SS_LEFT, 0, 0, 0, 600, 44, IDC_ICONS_HELP, dpi);

            create_control(hwnd, L"STATIC", L"Font:", SS_LEFT,
                           0, 0, 0, 90, 36, IDC_LBL_FONT, dpi);
            create_control(hwnd, L"STATIC", L"", SS_LEFT | SS_NOPREFIX,
                           WS_EX_CLIENTEDGE, 0, 0, 280, 38, IDC_FONT_SUMMARY, dpi);
            create_control(hwnd, L"BUTTON", L"Choose font…", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 150, 38, IDC_FONT_BUTTON, dpi);
            create_control(hwnd, L"STATIC", L"Size (pt):", SS_LEFT,
                           0, 0, 0, 100, 36, IDC_LBL_FONT_SIZE, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                           WS_EX_CLIENTEDGE, 0, 0, 72, 38, IDC_FONT_SIZE, dpi);
            create_control(hwnd, L"STATIC", L"Background:", SS_LEFT,
                           0, 0, 0, 80, 36, IDC_LBL_THEME, dpi);
            create_control(hwnd, L"COMBOBOX", L"",
                                        WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                                        0, 0, 0, 220, 130, IDC_THEME, dpi);
            create_control(hwnd, L"BUTTON", L"Choose color…", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 150, 38, IDC_BACKGROUND_COLOR, dpi);
            create_control(hwnd, L"STATIC", L"", SS_CENTER | SS_NOPREFIX,
                           WS_EX_CLIENTEDGE, 0, 0, 92, 38, IDC_BACKGROUND_COLOR_VALUE, dpi);
            create_control(hwnd, L"STATIC", L"Background opacity (0–100%):", SS_LEFT,
                           0, 0, 0, 220, 36, IDC_LBL_OPACITY, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                           WS_EX_CLIENTEDGE, 0, 0, 78, 38, IDC_BACKGROUND_OPACITY, dpi);
            create_control(hwnd, L"STATIC", L"Transparent margin (0–64 px):", SS_LEFT,
                           0, 0, 0, 230, 36, IDC_LBL_MARGIN, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL | ES_NUMBER,
                           WS_EX_CLIENTEDGE, 0, 0, 78, 38, IDC_BACKGROUND_MARGIN, dpi);
            create_control(hwnd, L"STATIC",
                           L"Transparent theme removes the panel. With a colored background you can choose color, opacity and margin without making icons translucent.",
                           SS_LEFT, 0, 0, 0, 600, 58, IDC_BACKGROUND_HELP, dpi);

            create_control(hwnd, L"BUTTON", L"Lock position/size",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 230, 42, IDC_LOCKED, dpi);
            create_control(hwnd, L"BUTTON", L"Start with Windows",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 190, 42, IDC_STARTUP, dpi);
            create_control(hwnd, L"STATIC", L"Launch animation:", SS_LEFT,
                           0, 0, 0, 130, 36, IDC_LBL_ANIMATION, dpi);
            create_control(hwnd, L"COMBOBOX", L"",
                                            WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST,
                                            0, 0, 0, 190, 170, IDC_ANIMATION, dpi);
            create_control(hwnd, L"BUTTON", L"Show touch edit button",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 260, 42, IDC_SHOW_EDIT_BUTTON, dpi);
            create_control(hwnd, L"BUTTON", L"Long press to edit",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 300, 42, IDC_LONG_PRESS_EDIT, dpi);
            create_control(hwnd, L"BUTTON", L"Tray icon",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 250, 42, IDC_SHOW_TRAY_ICON, dpi);
            create_control(hwnd, L"STATIC",
                           L"Touch options do not poll continuously; they activate only during touch or through Windows events.",
                           SS_LEFT, 0, 0, 0, 600, 42, IDC_TOUCH_HELP, dpi);
            create_control(hwnd, L"BUTTON", L"Play sound on launch",
                           WS_TABSTOP | BS_AUTOCHECKBOX,
                           0, 0, 0, 320, 42, IDC_SOUND_ENABLED, dpi);
            create_control(hwnd, L"STATIC", L"WAV file:", SS_LEFT,
                           0, 0, 0, 105, 36, IDC_LBL_SOUND_FILE, dpi);
            create_control(hwnd, L"EDIT", L"", WS_TABSTOP | ES_AUTOHSCROLL,
                           WS_EX_CLIENTEDGE, 0, 0, 300, 38, IDC_SOUND_FILE, dpi);
            create_control(hwnd, L"BUTTON", L"Browse…", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 126, 38, IDC_SOUND_BROWSE, dpi);
            create_control(hwnd, L"BUTTON", L"Test", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 86, 38, IDC_SOUND_TEST, dpi);
            create_control(hwnd, L"STATIC",
                           L"WAV uses Windows PlaySoundW and avoids loading an MP3 decoder or full media engine.",
                           SS_LEFT, 0, 0, 0, 600, 52, IDC_SOUND_HELP, dpi);

            create_control(hwnd, L"STATIC",
                           L"Each folder appears as a separate section. Select a row to rename, reorder or remove it.",
                           SS_LEFT, 0, 0, 0, 620, 42, IDC_FOLDER_HELP, dpi);
            create_control(hwnd, L"LISTBOX", L"",
                           WS_TABSTOP | WS_VSCROLL | LBS_NOTIFY | LBS_NOINTEGRALHEIGHT | LBS_HASSTRINGS,
                           WS_EX_CLIENTEDGE, 0, 0, 500, 260, IDC_FOLDER_LIST, dpi);
            create_control(hwnd, L"BUTTON", L"Add…", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 160, 44, IDC_ADD_FOLDER, dpi);
            create_control(hwnd, L"BUTTON", L"Remove", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 160, 44, IDC_REMOVE_FOLDER, dpi);
            create_control(hwnd, L"BUTTON", L"Rename", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 160, 44, IDC_RENAME_FOLDER, dpi);
            create_control(hwnd, L"BUTTON", L"Move Up", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 160, 44, IDC_MOVE_UP, dpi);
            create_control(hwnd, L"BUTTON", L"Move Down", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 160, 44, IDC_MOVE_DOWN, dpi);

            create_control(hwnd, L"BUTTON", L"Save", WS_TABSTOP | BS_DEFPUSHBUTTON,
                           0, 0, 0, 170, 48, IDOK, dpi);
            create_control(hwnd, L"BUTTON", L"Cancel", WS_TABSTOP | BS_PUSHBUTTON,
                           0, 0, 0, 170, 48, IDCANCEL, dpi);

            combo_add(hwnd, IDC_VIEW_MODE, L"Grid");
            combo_add(hwnd, IDC_VIEW_MODE, L"CoverFlow");

            combo_add(hwnd, IDC_ICON_SHAPE, L"Original");
            combo_add(hwnd, IDC_ICON_SHAPE, L"Rounded square");
            combo_add(hwnd, IDC_ICON_SHAPE, L"Circle");
            combo_add(hwnd, IDC_ICON_SHAPE, L"Hexagon");
            combo_add(hwnd, IDC_ICON_SHAPE, L"Diamond");

            combo_add(hwnd, IDC_ICON_COLOR_MODE, L"Original color");
            combo_add(hwnd, IDC_ICON_COLOR_MODE, L"Grayscale");
            combo_add(hwnd, IDC_ICON_COLOR_MODE, L"White monochrome");
            combo_add(hwnd, IDC_ICON_COLOR_MODE, L"Black monochrome");

            combo_add(hwnd, IDC_THEME, L"Colored background");
            combo_add(hwnd, IDC_THEME, L"Fully transparent");

            combo_add(hwnd, IDC_ANIMATION, L"No animation");
            combo_add(hwnd, IDC_ANIMATION, L"Pulse");
            combo_add(hwnd, IDC_ANIMATION, L"Bounce");
            combo_add(hwnd, IDC_ANIMATION, L"Wiggle");
            combo_add(hwnd, IDC_ANIMATION, L"Press");

            if (state) {
                state->activePage = SETTINGS_PAGE_ICONS;
                combo_set_selection(hwnd, IDC_VIEW_MODE, state->config.viewMode);
                set_checkbox(hwnd, IDC_XINPUT_ENABLED, state->config.xinputEnabled);
                set_checkbox(hwnd, IDC_COVERFLOW_CONTROLS, state->config.coverflowShowControls);
                set_checkbox(hwnd, IDC_COVERFLOW_EXPANDED, state->config.coverflowExpanded);
                set_edit_int(hwnd, IDC_ICON_SIZE, state->config.iconSize);
                set_edit_int(hwnd, IDC_COLUMNS, state->config.columns);
                set_edit_int(hwnd, IDC_GAP, state->config.gap);
                set_checkbox(hwnd, IDC_SHOW_TEXT, state->config.showText);
                set_checkbox(hwnd, IDC_SHOW_FOLDER_NAMES, state->config.showFolderNames);
                update_font_summary(hwnd, state);
                set_edit_int(hwnd, IDC_FONT_SIZE, state->config.fontSize);
                combo_set_selection(hwnd, IDC_ICON_SHAPE, state->config.iconShape);
                combo_set_selection(hwnd, IDC_ICON_COLOR_MODE, state->config.iconColorMode);
                set_checkbox(hwnd, IDC_ICON_SHADOW, state->config.iconShadow);
                combo_set_selection(hwnd, IDC_THEME, state->config.theme);
                update_color_summary(hwnd, state);
                set_edit_int(hwnd, IDC_BACKGROUND_OPACITY, state->config.backgroundOpacity);
                set_edit_int(hwnd, IDC_BACKGROUND_MARGIN, state->config.backgroundMargin);
                combo_set_selection(hwnd, IDC_ANIMATION, state->config.animation);
                set_checkbox(hwnd, IDC_SHOW_EDIT_BUTTON, state->config.showEditButton);
                set_checkbox(hwnd, IDC_LONG_PRESS_EDIT, state->config.longPressEdit);
                set_checkbox(hwnd, IDC_SHOW_TRAY_ICON, state->config.showTrayIcon);
                set_checkbox(hwnd, IDC_SOUND_ENABLED, state->config.soundEnabled);
                {
                    HWND soundEdit = get_child(hwnd, IDC_SOUND_FILE);
                    if (soundEdit) SetWindowTextW(soundEdit,
                                                  state->config.soundFile ? state->config.soundFile : L"");
                }
                set_checkbox(hwnd, IDC_LOCKED, state->config.locked);
                set_checkbox(hwnd, IDC_STARTUP, state->config.startWithWindows);
                refresh_folder_list(hwnd, state, 0);
                update_folder_buttons(hwnd, state);
                update_background_controls(hwnd);
                update_sound_controls(hwnd);
                settings_rebuild_fonts(hwnd, state);
                settings_apply_touch_metrics(hwnd, state);
                settings_set_page(hwnd, state, SETTINGS_PAGE_ICONS);
                layout_settings_controls(hwnd, state);
            }
            return 0;
        }

        case WM_SIZE:
            if (state) layout_settings_controls(hwnd, state);
            return 0;

        case WM_DPICHANGED:
            if (lParam) {
                RECT* suggested = (RECT*)lParam;
                SetWindowPos(hwnd, NULL, suggested->left, suggested->top,
                             suggested->right - suggested->left,
                             suggested->bottom - suggested->top,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
            if (state) {
                settings_rebuild_fonts(hwnd, state);
                settings_apply_touch_metrics(hwnd, state);
                settings_clamp_to_work_area(hwnd);
                layout_settings_controls(hwnd, state);
            }
            return 0;

        case WM_DISPLAYCHANGE:
            settings_clamp_to_work_area(hwnd);
            if (state) layout_settings_controls(hwnd, state);
            return 0;

        case WM_COMMAND: {
            INT control = LOWORD(wParam);
            INT notification = HIWORD(wParam);
            if (!state) break;
            if ((control == IDC_PAGE_ICONS || control == IDC_PAGE_TEXT_BACKGROUND ||
                 control == IDC_PAGE_BEHAVIOR || control == IDC_PAGE_FOLDERS) &&
                notification == BN_CLICKED) {
                INT page = control == IDC_PAGE_ICONS ? SETTINGS_PAGE_ICONS :
                           (control == IDC_PAGE_TEXT_BACKGROUND ? SETTINGS_PAGE_TEXT_BACKGROUND :
                            (control == IDC_PAGE_BEHAVIOR ? SETTINGS_PAGE_BEHAVIOR :
                             SETTINGS_PAGE_FOLDERS));
                settings_set_page(hwnd, state, page);
                layout_settings_controls(hwnd, state);
                return 0;
            }
            if (control == IDC_THEME && notification == CBN_SELCHANGE) {
                update_background_controls(hwnd);
                return 0;
            }
            if (control == IDC_SOUND_ENABLED && notification == BN_CLICKED) {
                update_sound_controls(hwnd);
                return 0;
            }
            if (control == IDC_SOUND_BROWSE && notification == BN_CLICKED) {
                WCHAR* current = get_edit_text_trimmed(hwnd, IDC_SOUND_FILE);
                WCHAR* selected = pick_wav_file(hwnd, current ? current : L"");
                mem_free(current);
                if (selected) {
                    HWND soundEdit = get_child(hwnd, IDC_SOUND_FILE);
                    if (soundEdit) SetWindowTextW(soundEdit, selected);
                    mem_free(selected);
                }
                return 0;
            }
            if (control == IDC_SOUND_TEST && notification == BN_CLICKED) {
                WCHAR* selected = get_edit_text_trimmed(hwnd, IDC_SOUND_FILE);
                if (selected) {
                    play_sound_path(selected, hwnd, TRUE);
                    mem_free(selected);
                }
                return 0;
            }
            if (control == IDC_FONT_BUTTON && notification == BN_CLICKED) {
                if (choose_font_value(hwnd, &state->config)) {
                    update_font_summary(hwnd, state);
                    set_edit_int(hwnd, IDC_FONT_SIZE, state->config.fontSize);
                }
                return 0;
            }
            if (control == IDC_BACKGROUND_COLOR && notification == BN_CLICKED) {
                if (choose_color_value(hwnd, &state->config.backgroundColor)) {
                    update_color_summary(hwnd, state);
                }
                return 0;
            }
            if (control == IDC_FOLDER_LIST && notification == LBN_SELCHANGE) {
                update_folder_buttons(hwnd, state);
                return 0;
            }
            if (control == IDC_FOLDER_LIST && notification == LBN_DBLCLK) {
                PostMessageW(hwnd, WM_COMMAND, MAKEWPARAM(IDC_RENAME_FOLDER, BN_CLICKED), 0);
                return 0;
            }
            if (control == IDC_ADD_FOLDER && notification == BN_CLICKED) {
                WCHAR* selected = pick_folder(hwnd);
                INT index;
                BOOL duplicate = FALSE;
                if (!selected) return 0;
                for (index = 0; index < state->config.folderCount; ++index) {
                    WCHAR* resolved = resolve_folder_path(state->config.folders[index].path);
                    if (resolved && wequal_i(resolved, selected)) duplicate = TRUE;
                    mem_free(resolved);
                    if (duplicate) break;
                }
                if (duplicate) {
                    MessageBoxW(hwnd, L"That folder is already included.", APP_NAME, MB_ICONINFORMATION);
                    mem_free(selected);
                    return 0;
                }
                if (state->config.folderCount >= MAX_FOLDERS) {
                    MessageBoxW(hwnd, L"The maximum of 32 folders has been reached.", APP_NAME, MB_ICONWARNING);
                    mem_free(selected);
                    return 0;
                }
                {
                    WCHAR* name = path_filename(selected);
                    if (!name || !name[0]) {
                        mem_free(name);
                        name = wdup(L"Folder");
                    }
                    if (!config_add_folder(&state->config, name, selected)) {
                        MessageBoxW(hwnd, L"The folder could not be added.", APP_NAME, MB_ICONERROR);
                    }
                    mem_free(name);
                }
                mem_free(selected);
                refresh_folder_list(hwnd, state, state->config.folderCount - 1);
                update_folder_buttons(hwnd, state);
                return 0;
            }
            if (control == IDC_REMOVE_FOLDER && notification == BN_CLICKED) {
                INT selection = folder_list_selection(hwnd);
                if (selection >= 0) {
                    config_remove_folder(&state->config, selection);
                    refresh_folder_list(hwnd, state, int_max(0, selection - 1));
                    update_folder_buttons(hwnd, state);
                }
                return 0;
            }
            if (control == IDC_RENAME_FOLDER && notification == BN_CLICKED) {
                INT selection = folder_list_selection(hwnd);
                if (selection >= 0) {
                    WCHAR* renamed = NULL;
                    if (show_rename_dialog(hwnd, state->config.folders[selection].name, &renamed) && renamed) {
                        mem_free(state->config.folders[selection].name);
                        state->config.folders[selection].name = renamed;
                        refresh_folder_list(hwnd, state, selection);
                        update_folder_buttons(hwnd, state);
                    }
                }
                return 0;
            }
            if (control == IDC_MOVE_UP && notification == BN_CLICKED) {
                INT selection = folder_list_selection(hwnd);
                if (selection > 0) {
                    config_swap_folders(&state->config, selection, selection - 1);
                    refresh_folder_list(hwnd, state, selection - 1);
                    update_folder_buttons(hwnd, state);
                }
                return 0;
            }
            if (control == IDC_MOVE_DOWN && notification == BN_CLICKED) {
                INT selection = folder_list_selection(hwnd);
                if (selection >= 0 && selection + 1 < state->config.folderCount) {
                    config_swap_folders(&state->config, selection, selection + 1);
                    refresh_folder_list(hwnd, state, selection + 1);
                    update_folder_buttons(hwnd, state);
                }
                return 0;
            }
            if (control == IDOK && notification == BN_CLICKED) {
                if (read_settings_controls(hwnd, state)) {
                    state->accepted = TRUE;
                    DestroyWindow(hwnd);
                }
                return 0;
            }
            if (control == IDCANCEL && notification == BN_CLICKED) {
                DestroyWindow(hwnd);
                return 0;
            }
            break;
        }

        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;

        case WM_NCDESTROY:
            if (state) settings_destroy_fonts(state);
            if (g_settingsWindow == hwnd) g_settingsWindow = NULL;
            g_settingsDone = TRUE;
            break;

        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static BOOL show_settings_dialog(void) {
    SettingsState state;
    MSG message;
    RECT ownerRect;
    RECT workArea;
    UINT dpi;
    INT desiredWidth;
    INT desiredHeight;
    INT workWidth;
    INT workHeight;
    INT edge;
    INT width;
    INT height;
    INT x;
    INT y;
    BOOL sawQuit = FALSE;
    INT quitCode = 0;
    if (!g_widget) return FALSE;
    update_config_from_window(g_widget);
    memset(&state, 0, sizeof(state));
    if (!config_clone(&state.config, &g_config)) {
        MessageBoxW(g_widget, L"Not enough memory to open Settings.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    dpi = GetDpiForWindow(g_widget);
    if (!dpi) dpi = 96;
    GetWindowRect(g_widget, &ownerRect);
    if (!get_monitor_work_area(g_widget, &workArea)) workArea = ownerRect;
    workWidth = int_max(1, workArea.right - workArea.left);
    workHeight = int_max(1, workArea.bottom - workArea.top);
    edge = scale_px(8, dpi);
    desiredWidth = scale_px(820, dpi);
    desiredHeight = scale_px(650, dpi);
    width = int_min(desiredWidth, int_max(1, workWidth - edge * 2));
    height = int_min(desiredHeight, int_max(1, workHeight - edge * 2));
    x = ownerRect.left + ((ownerRect.right - ownerRect.left) - width) / 2;
    y = ownerRect.top + ((ownerRect.bottom - ownerRect.top) - height) / 2;
    x = int_clamp(x, workArea.left + edge,
                  int_max(workArea.left + edge, workArea.right - edge - width));
    y = int_clamp(y, workArea.top + edge,
                  int_max(workArea.top + edge, workArea.bottom - edge - height));

    g_settingsState = &state;
    g_settingsDone = FALSE;
    EnableWindow(g_widget, FALSE);
    g_settingsWindow = CreateWindowExW(WS_EX_DLGMODALFRAME | WS_EX_CONTROLPARENT | WS_EX_TOOLWINDOW,
                                       SETTINGS_CLASS, L"Settings — Desktop Folder Widget",
                                       WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME |
                                       WS_MAXIMIZEBOX | WS_CLIPCHILDREN,
                                       x, y, width, height,
                                       g_controller, NULL, g_instance, &state);
    if (!g_settingsWindow) {
        EnableWindow(g_widget, TRUE);
        g_settingsState = NULL;
        config_free(&state.config);
        MessageBoxW(g_widget, L"Settings could not be opened.", APP_NAME, MB_ICONERROR);
        return FALSE;
    }
    settings_clamp_to_work_area(g_settingsWindow);
    ShowWindow(g_settingsWindow, SW_SHOW);
    UpdateWindow(g_settingsWindow);
    SetForegroundWindow(g_settingsWindow);
    while (!g_settingsDone) {
        INT result = GetMessageW(&message, NULL, 0, 0);
        if (result <= 0) {
            if (result == 0) {
                sawQuit = TRUE;
                quitCode = (INT)message.wParam;
            }
            break;
        }
        if (!g_settingsWindow || !IsDialogMessageW(g_settingsWindow, &message)) {
            TranslateMessage(&message);
            DispatchMessageW(&message);
        }
    }
    if (g_settingsWindow && IsWindow(g_settingsWindow)) DestroyWindow(g_settingsWindow);
    if (g_widget && IsWindow(g_widget)) {
        EnableWindow(g_widget, TRUE);
        SetForegroundWindow(g_widget);
    }
    g_settingsWindow = NULL;
    g_settingsState = NULL;
    if (state.accepted) {
        apply_configuration(&state.config, TRUE);
    }
    config_free(&state.config);
    if (!g_config.soundEnabled) release_sound_engine();
    if (sawQuit) PostQuitMessage(quitCode);
    return state.accepted;
}

static void show_widget_context_menu(HWND hwnd, POINT screenPoint) {
    HMENU menu = CreatePopupMenu();
    INT command;
    HWND widget = g_widget && IsWindow(g_widget) ? g_widget : hwnd;
    HWND menuOwner = g_controller && IsWindow(g_controller) ? g_controller : hwnd;
    LPCWSTR editLabel = g_hotkeyRegistered
                         ? L"Edit mode  (Ctrl+Shift+F12)"
                         : L"Edit mode";
    if (!menu) return;
    AppendMenuW(menu, MF_STRING, MENU_SETTINGS, L"Settings…");
    AppendMenuW(menu, MF_STRING | (g_editMode ? MF_CHECKED : 0),
                MENU_EDIT_MODE, editLabel);
    AppendMenuW(menu, MF_STRING, MENU_REFRESH, L"Refresh shortcuts");
    AppendMenuW(menu, MF_STRING | (g_config.viewMode == VIEW_COVERFLOW ? MF_CHECKED : 0),
                MENU_COVERFLOW, L"CoverFlow view");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING | (g_config.theme == THEME_TRANSPARENT ? MF_CHECKED : 0),
                MENU_TRANSPARENT_THEME, L"Transparent theme");
    AppendMenuW(menu, MF_STRING | (g_config.showText ? MF_CHECKED : 0), MENU_SHOW_TEXT, L"Show icon labels");
    AppendMenuW(menu, MF_STRING | (g_config.showFolderNames ? MF_CHECKED : 0),
                MENU_SHOW_FOLDER_NAMES, L"Show folder names");
    AppendMenuW(menu, MF_STRING | (g_config.showEditButton ? MF_CHECKED : 0),
                MENU_SHOW_EDIT_BUTTON, L"Show touch edit button");
    AppendMenuW(menu, MF_STRING | (g_config.longPressEdit ? MF_CHECKED : 0),
                MENU_LONG_PRESS_EDIT, L"Long press to edit");
    AppendMenuW(menu, MF_STRING | (g_config.showTrayIcon ? MF_CHECKED : 0),
                MENU_SHOW_TRAY_ICON, L"Tray icon");
    AppendMenuW(menu, MF_STRING | (g_config.locked ? MF_CHECKED : 0), MENU_LOCK, L"Lock position/size");
    AppendMenuW(menu, MF_STRING | (g_config.startWithWindows ? MF_CHECKED : 0), MENU_STARTUP, L"Start with Windows");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, MENU_EXIT, L"Exit");
    SetForegroundWindow(menuOwner);
    command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                             screenPoint.x, screenPoint.y, 0, menuOwner, NULL);
    DestroyMenu(menu);
    PostMessageW(menuOwner, WM_NULL, 0, 0);
    if (command == MENU_SETTINGS) {
        set_edit_mode(FALSE);
        show_settings_dialog();
    } else if (command == MENU_EDIT_MODE) {
        set_edit_mode(!g_editMode);
    } else if (command == MENU_REFRESH) {
        reload_items();
    } else if (command == MENU_COVERFLOW) {
        g_config.viewMode = g_config.viewMode == VIEW_COVERFLOW ? VIEW_GRID : VIEW_COVERFLOW;
        g_scrollY = 0;
        save_config();
        update_xinput_polling();
        if (widget) {
            apply_widget_theme(widget);
            reload_items();
        }
    } else if (command == MENU_TRANSPARENT_THEME) {
        g_config.theme = g_config.theme == THEME_TRANSPARENT ? THEME_CUSTOM : THEME_TRANSPARENT;
        save_config();
        if (widget) apply_widget_theme(widget);
    } else if (command == MENU_SHOW_TEXT) {
        g_config.showText = !g_config.showText;
        save_config();
        if (widget) {
            layout_items(widget);
            InvalidateRect(widget, NULL, FALSE);
        }
    } else if (command == MENU_SHOW_FOLDER_NAMES) {
        g_config.showFolderNames = !g_config.showFolderNames;
        save_config();
        if (widget) {
            layout_items(widget);
            InvalidateRect(widget, NULL, FALSE);
        }
    } else if (command == MENU_SHOW_EDIT_BUTTON) {
        g_config.showEditButton = !g_config.showEditButton;
        save_config();
        if (widget) InvalidateRect(widget, NULL, FALSE);
    } else if (command == MENU_LONG_PRESS_EDIT) {
        g_config.longPressEdit = !g_config.longPressEdit;
        save_config();
    } else if (command == MENU_SHOW_TRAY_ICON) {
        g_config.showTrayIcon = !g_config.showTrayIcon;
        save_config();
        update_tray_icon();
    } else if (command == MENU_LOCK) {
        g_config.locked = !g_config.locked;
        save_config();
        if (widget) InvalidateRect(widget, NULL, FALSE);
    } else if (command == MENU_STARTUP) {
        BOOL requested = !g_config.startWithWindows;
        if (set_start_with_windows(requested, TRUE)) {
            g_config.startWithWindows = requested;
            save_config();
        }
    } else if (command == MENU_EXIT) {
        if (g_controller) PostMessageW(g_controller, WM_CLOSE, 0, 0);
    }
}

static void show_coverflow_options_menu(HWND hwnd, POINT screenPoint) {
    HMENU menu = CreatePopupMenu();
    HWND owner = g_controller && IsWindow(g_controller) ? g_controller : hwnd;
    INT command;
    if (!menu) return;

    AppendMenuW(menu, MF_STRING | (g_config.coverflowShowControls ? MF_CHECKED : 0),
                MENU_CF_SHOW_CONTROLS, L"Show navigation controls");
    AppendMenuW(menu, MF_STRING | (g_config.coverflowExpanded ? MF_CHECKED : 0),
                MENU_CF_EXPANDED, L"Expanded 16:9 layout");
    AppendMenuW(menu, MF_STRING | (g_config.coverflowReflection ? MF_CHECKED : 0),
                MENU_CF_REFLECTION, L"Cover reflections");
    AppendMenuW(menu, MF_STRING | (g_config.coverflowSideLabels ? MF_CHECKED : 0),
                MENU_CF_SIDE_LABELS, L"Side application titles");
    AppendMenuW(menu, MF_STRING | (g_config.coverflowDeep ? MF_CHECKED : 0),
                MENU_CF_DEEP, L"Deep 3D perspective");
    AppendMenuW(menu, MF_STRING | (g_config.xinputEnabled ? MF_CHECKED : 0),
                MENU_CF_XINPUT, L"XInput navigation");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING | (g_config.coverflowAnimationSpeed == COVERFLOW_SPEED_FAST ? MF_CHECKED : 0),
                MENU_CF_SPEED_FAST, L"Animation speed: Fast");
    AppendMenuW(menu, MF_STRING | (g_config.coverflowAnimationSpeed == COVERFLOW_SPEED_NORMAL ? MF_CHECKED : 0),
                MENU_CF_SPEED_NORMAL, L"Animation speed: Smooth");
    AppendMenuW(menu, MF_STRING | (g_config.coverflowAnimationSpeed == COVERFLOW_SPEED_CINEMATIC ? MF_CHECKED : 0),
                MENU_CF_SPEED_CINEMATIC, L"Animation speed: Cinematic");
    AppendMenuW(menu, MF_SEPARATOR, 0, NULL);
    AppendMenuW(menu, MF_STRING, MENU_CF_RESET, L"Reset 3D options");

    SetForegroundWindow(owner);
    command = TrackPopupMenu(menu, TPM_RETURNCMD | TPM_RIGHTBUTTON,
                             screenPoint.x, screenPoint.y, 0, owner, NULL);
    DestroyMenu(menu);
    PostMessageW(owner, WM_NULL, 0, 0);

    if (command == MENU_CF_SHOW_CONTROLS) {
        g_config.coverflowShowControls = !g_config.coverflowShowControls;
    } else if (command == MENU_CF_EXPANDED) {
        g_config.coverflowExpanded = !g_config.coverflowExpanded;
    } else if (command == MENU_CF_REFLECTION) {
        g_config.coverflowReflection = !g_config.coverflowReflection;
    } else if (command == MENU_CF_SIDE_LABELS) {
        g_config.coverflowSideLabels = !g_config.coverflowSideLabels;
    } else if (command == MENU_CF_DEEP) {
        g_config.coverflowDeep = !g_config.coverflowDeep;
    } else if (command == MENU_CF_XINPUT) {
        g_config.xinputEnabled = !g_config.xinputEnabled;
        update_xinput_polling();
    } else if (command == MENU_CF_SPEED_FAST) {
        g_config.coverflowAnimationSpeed = COVERFLOW_SPEED_FAST;
    } else if (command == MENU_CF_SPEED_NORMAL) {
        g_config.coverflowAnimationSpeed = COVERFLOW_SPEED_NORMAL;
    } else if (command == MENU_CF_SPEED_CINEMATIC) {
        g_config.coverflowAnimationSpeed = COVERFLOW_SPEED_CINEMATIC;
    } else if (command == MENU_CF_RESET) {
        g_config.coverflowShowControls = TRUE;
        g_config.coverflowExpanded = FALSE;
        g_config.coverflowReflection = TRUE;
        g_config.coverflowSideLabels = TRUE;
        g_config.coverflowDeep = FALSE;
        g_config.coverflowAnimationSpeed = COVERFLOW_SPEED_NORMAL;
    } else {
        return;
    }

    save_config();
    if (g_widget && IsWindow(g_widget)) InvalidateRect(g_widget, NULL, FALSE);
}

static HWND create_background_window(HWND widget) {
    HWND parent;
    DWORD style;
    RECT windowRect;
    POINT topLeft;
    INT width;
    INT height;
    HWND background;
    if (!widget) return NULL;
    parent = GetParent(widget);
    GetWindowRect(widget, &windowRect);
    topLeft.x = windowRect.left;
    topLeft.y = windowRect.top;
    if (parent) ScreenToClient(parent, &topLeft);
    width = int_max(1, windowRect.right - windowRect.left);
    height = int_max(1, windowRect.bottom - windowRect.top);
    style = parent ? (WS_CHILD | WS_CLIPSIBLINGS) : WS_POPUP;
    background = CreateWindowExW(WS_EX_TOOLWINDOW | WS_EX_LAYERED |
                                 WS_EX_TRANSPARENT | WS_EX_NOACTIVATE,
                                 BACKGROUND_CLASS, L"",
                                 style,
                                 topLeft.x, topLeft.y, width, height,
                                 parent, NULL, g_instance, NULL);
    if (!background) return NULL;
    g_background = background;
    SetWindowPos(background, widget, topLeft.x, topLeft.y, width, height,
                 SWP_NOACTIVATE);
    update_background_window();
    return background;
}

static HWND create_widget_window(void) {
    DWORD exStyle = WS_EX_TOOLWINDOW | WS_EX_LAYERED;
    HWND hwnd = CreateWindowExW(exStyle,
                                WIDGET_CLASS, APP_NAME,
                                WS_POPUP,
                                g_config.x, g_config.y, g_config.width, g_config.height,
                                NULL, NULL, g_instance, NULL);
    if (!hwnd) return NULL;
    if (!attach_widget_to_desktop(hwnd)) {
        LONG_PTR style;
        SetParent(hwnd, NULL);
        style = GetWindowLongPtrW(hwnd, GWL_STYLE);
        style &= ~WS_CHILD;
        style |= WS_POPUP;
        SetWindowLongPtrW(hwnd, GWL_STYLE, style);
        SetWindowPos(hwnd, HWND_NOTOPMOST, g_config.x, g_config.y, g_config.width, g_config.height,
                     SWP_FRAMECHANGED | SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }
    ShowWindow(hwnd, SW_SHOWNOACTIVATE);
    UpdateWindow(hwnd);
    apply_widget_theme(hwnd);
    reload_items();
    sync_background_bounds(hwnd);
    if (g_editMode) create_edit_overlay_window(hwnd);
    return hwnd;
}

static LRESULT CALLBACK BackgroundProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint;
            RECT client;
            HBRUSH brush;
            HDC dc = BeginPaint(hwnd, &paint);
            GetClientRect(hwnd, &client);
            brush = CreateSolidBrush(g_config.backgroundColor);
            FillRect(dc, &client, brush);
            DeleteObject(brush);
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_SIZE:
            apply_background_region(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        case WM_NCHITTEST:
            return HTTRANSPARENT;
        case WM_NCDESTROY:
            if (g_background == hwnd) g_background = NULL;
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static LRESULT CALLBACK CoverFlowCaptureProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_ERASEBKGND:
            return 1;
        case WM_PAINT: {
            PAINTSTRUCT paint;
            RECT client;
            HBRUSH brush;
            HDC dc = BeginPaint(hwnd, &paint);
            GetClientRect(hwnd, &client);
            brush = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(dc, &client, brush);
            DeleteObject(brush);
            EndPaint(hwnd, &paint);
            return 0;
        }
        case WM_LBUTTONDOWN:
            if (g_config.viewMode != VIEW_COVERFLOW || g_editMode) return 0;
            GetCursorPos(&g_pointerStartScreen);
            g_pointerMoved = FALSE;
            g_longPressTriggered = FALSE;
            g_pointerAction = POINTER_COVERFLOW_TOUCH;
            SetCapture(hwnd);
            return 0;
        case WM_MOUSEMOVE:
            if (GetCapture() == hwnd && g_pointerAction == POINTER_COVERFLOW_TOUCH) {
                POINT cursor;
                INT threshold = scale_px(8, GetDpiForWindow(hwnd));
                GetCursorPos(&cursor);
                if (int_abs(cursor.x - g_pointerStartScreen.x) > threshold ||
                    int_abs(cursor.y - g_pointerStartScreen.y) > threshold) {
                    g_pointerMoved = TRUE;
                }
            }
            return 0;
        case WM_LBUTTONUP:
            if (GetCapture() == hwnd && g_pointerAction == POINTER_COVERFLOW_TOUCH) {
                POINT point;
                point.x = GET_X_LPARAM(lParam);
                point.y = GET_Y_LPARAM(lParam);
                ReleaseCapture();
                g_pointerAction = POINTER_NONE;
                complete_coverflow_touch(g_widget ? g_widget : hwnd, point);
            }
            return 0;
        case WM_CAPTURECHANGED:
            g_pointerAction = POINTER_NONE;
            return 0;
        case WM_CONTEXTMENU: {
            POINT point;
            point.x = GET_X_LPARAM(lParam);
            point.y = GET_Y_LPARAM(lParam);
            if (point.x == -1 && point.y == -1) GetCursorPos(&point);
            show_widget_context_menu(g_widget ? g_widget : hwnd, point);
            return 0;
        }
        case WM_NCDESTROY:
            if (g_coverflowCapture == hwnd) g_coverflowCapture = NULL;
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static LRESULT CALLBACK EditOverlayProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT: {
            PAINTSTRUCT paint;
            RECT client;
            HBRUSH brush;
            HDC dc = BeginPaint(hwnd, &paint);
            GetClientRect(hwnd, &client);
            brush = CreateSolidBrush(RGB(0, 0, 0));
            FillRect(dc, &client, brush);
            DeleteObject(brush);
            EndPaint(hwnd, &paint);
            return 0;
        }

        case WM_LBUTTONDOWN: {
            POINT clientPoint;
            if (!g_widget || !IsWindow(g_widget)) return 0;
            clientPoint.x = GET_X_LPARAM(lParam);
            clientPoint.y = GET_Y_LPARAM(lParam);
            GetCursorPos(&g_pointerStartScreen);
            g_pointerMoved = FALSE;
            if (point_in_edit_button(g_widget, clientPoint)) {
                g_pointerAction = POINTER_EDIT_BUTTON;
                SetCapture(hwnd);
                return 0;
            }
            update_config_from_window(g_widget);
            g_startX = g_config.x;
            g_startY = g_config.y;
            g_startWidth = g_config.width;
            g_startHeight = g_config.height;
            g_pointerAction = point_in_resize_grip(hwnd, clientPoint)
                              ? POINTER_RESIZE_WIDGET : POINTER_DRAG_WIDGET;
            SetCapture(hwnd);
            return 0;
        }

        case WM_MOUSEMOVE: {
            POINT cursor;
            INT dx;
            INT dy;
            INT moveThreshold;
            HWND parent;
            RECT parentClient;
            INT parentWidth;
            INT parentHeight;
            if (GetCapture() != hwnd || g_pointerAction == POINTER_NONE ||
                !g_widget || !IsWindow(g_widget)) return 0;
            GetCursorPos(&cursor);
            dx = cursor.x - g_pointerStartScreen.x;
            dy = cursor.y - g_pointerStartScreen.y;
            moveThreshold = scale_px(8, GetDpiForWindow(hwnd));
            if (int_abs(dx) > moveThreshold || int_abs(dy) > moveThreshold) {
                g_pointerMoved = TRUE;
            }
            if (g_pointerAction == POINTER_EDIT_BUTTON) return 0;
            parent = GetParent(g_widget);
            memset(&parentClient, 0, sizeof(parentClient));
            if (parent) GetClientRect(parent, &parentClient);
            parentWidth = parent ? parentClient.right - parentClient.left : GetSystemMetrics(SM_CXVIRTUALSCREEN);
            parentHeight = parent ? parentClient.bottom - parentClient.top : GetSystemMetrics(SM_CYVIRTUALSCREEN);
            if (g_pointerAction == POINTER_DRAG_WIDGET) {
                INT newX = g_startX + dx;
                INT newY = g_startY + dy;
                if (parentWidth > 0) newX = int_clamp(newX, 0, int_max(0, parentWidth - g_startWidth));
                if (parentHeight > 0) newY = int_clamp(newY, 0, int_max(0, parentHeight - g_startHeight));
                SetWindowPos(g_widget, HWND_TOP, newX, newY, g_startWidth, g_startHeight, SWP_NOACTIVATE);
            } else if (g_pointerAction == POINTER_RESIZE_WIDGET) {
                INT newWidth = int_max(MIN_WINDOW_WIDTH, g_startWidth + dx);
                INT newHeight = int_max(MIN_WINDOW_HEIGHT, g_startHeight + dy);
                if (parentWidth > 0) newWidth = int_min(newWidth, int_max(MIN_WINDOW_WIDTH, parentWidth - g_startX));
                if (parentHeight > 0) newHeight = int_min(newHeight, int_max(MIN_WINDOW_HEIGHT, parentHeight - g_startY));
                SetWindowPos(g_widget, HWND_TOP, g_startX, g_startY, newWidth, newHeight, SWP_NOACTIVATE);
            }
            sync_background_bounds(g_widget);
            sync_edit_overlay_bounds(g_widget);
            return 0;
        }

        case WM_LBUTTONUP: {
            POINT clientPoint;
            PointerAction completedAction = g_pointerAction;
            clientPoint.x = GET_X_LPARAM(lParam);
            clientPoint.y = GET_Y_LPARAM(lParam);
            if (GetCapture() == hwnd) ReleaseCapture();
            g_pointerAction = POINTER_NONE;
            if (completedAction == POINTER_EDIT_BUTTON && !g_pointerMoved &&
                g_widget && point_in_edit_button(g_widget, clientPoint)) {
                set_edit_mode(FALSE);
                return 0;
            }
            if ((completedAction == POINTER_DRAG_WIDGET || completedAction == POINTER_RESIZE_WIDGET) &&
                g_widget && IsWindow(g_widget)) {
                update_config_from_window(g_widget);
                save_config();
                sync_edit_overlay_bounds(g_widget);
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            g_pointerAction = POINTER_NONE;
            return 0;

        case WM_LBUTTONDBLCLK:
            set_edit_mode(FALSE);
            return 0;

        case WM_KEYDOWN:
            if (wParam == VK_ESCAPE) {
                set_edit_mode(FALSE);
                return 0;
            }
            break;

        case WM_SETCURSOR: {
            POINT cursor;
            GetCursorPos(&cursor);
            ScreenToClient(hwnd, &cursor);
            SetCursor(LoadCursorW(NULL,
                                  point_in_resize_grip(hwnd, cursor) ? IDC_SIZENWSE : IDC_SIZEALL));
            return TRUE;
        }

        case WM_CONTEXTMENU: {
            POINT point;
            if (suppress_context_menu_active()) return 0;
            point.x = GET_X_LPARAM(lParam);
            point.y = GET_Y_LPARAM(lParam);
            if (point.x == -1 && point.y == -1) GetCursorPos(&point);
            show_widget_context_menu(g_widget ? g_widget : hwnd, point);
            return 0;
        }

        case WM_NCDESTROY:
            if (g_editOverlay == hwnd) g_editOverlay = NULL;
            g_pointerAction = POINTER_NONE;
            return 0;

        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static LRESULT CALLBACK WidgetProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    switch (message) {
        case WM_CREATE:
            g_widget = hwnd;
            g_pressedItem = invalid_hit();
            recreate_fonts(hwnd);
            return 0;

        case WM_SIZE:
            sync_background_bounds(hwnd);
            sync_edit_overlay_bounds(hwnd);
            sync_coverflow_capture_bounds(hwnd);
            layout_items(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            if (g_background) InvalidateRect(g_background, NULL, FALSE);
            return 0;

        case WM_DPICHANGED:
            recreate_fonts(hwnd);
            layout_items(hwnd);
            sync_background_bounds(hwnd);
            sync_edit_overlay_bounds(hwnd);
            sync_coverflow_capture_bounds(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;

        case WM_ERASEBKGND:
            return 1;

        case WM_PAINT:
            paint_widget(hwnd);
            return 0;

        case WM_TIMER:
            if (wParam == TIMER_LONG_PRESS) {
                POINT cursor;
                HitResult currentHit;
                KillTimer(hwnd, TIMER_LONG_PRESS);
                if (g_config.longPressEdit &&
                    g_pointerAction == POINTER_COVERFLOW_TOUCH &&
                    !g_pointerMoved && GetCapture() == hwnd) {
                    g_longPressTriggered = TRUE;
                    g_suppressContextMenuUntil = GetTickCount() + 3000;
                    g_pointerAction = POINTER_NONE;
                    if (GetCapture() == hwnd) ReleaseCapture();
                    set_edit_mode(TRUE);
                    return 0;
                }
                if (!g_config.longPressEdit || g_pointerAction != POINTER_PRESS_ITEM ||
                    g_pointerMoved || GetCapture() != hwnd || !hit_valid(g_pressedItem)) {
                    return 0;
                }
                if (!GetCursorPos(&cursor)) return 0;
                ScreenToClient(hwnd, &cursor);
                currentHit = hit_test_item(cursor);
                if (!hit_equal(currentHit, g_pressedItem)) return 0;
                g_longPressTriggered = TRUE;
                g_suppressContextMenuUntil = GetTickCount() + 3000;
                g_pointerAction = POINTER_NONE;
                g_pressedItem = invalid_hit();
                if (GetCapture() == hwnd) ReleaseCapture();
                set_edit_mode(TRUE);
                return 0;
            }
            if (wParam == TIMER_COVERFLOW_ANIMATION) {
                (void)coverflow_current_animation_offset();
                InvalidateRect(hwnd, NULL, FALSE);
                if (!g_coverflowAnimating) KillTimer(hwnd, TIMER_COVERFLOW_ANIMATION);
                return 0;
            }
            if (wParam == TIMER_ICON_ANIMATION) {
                if (!g_animationActive) {
                    KillTimer(hwnd, TIMER_ICON_ANIMATION);
                    return 0;
                }
                {
                    RECT area;
                    BOOL hasArea = get_animation_area(hwnd, &area);
                    ++g_animationFrame;
                    if (g_animationFrame >= ANIMATION_FRAME_COUNT) {
                        stop_icon_animation();
                    }
                    InvalidateRect(hwnd, hasArea ? &area : NULL, FALSE);
                }
                return 0;
            }
            break;

        case WM_LBUTTONDOWN: {
            POINT clientPoint;
            clientPoint.x = GET_X_LPARAM(lParam);
            clientPoint.y = GET_Y_LPARAM(lParam);
            SetFocus(hwnd);
            GetCursorPos(&g_pointerStartScreen);
            g_pointerMoved = FALSE;
            g_longPressTriggered = FALSE;
            if (point_in_edit_button(hwnd, clientPoint)) {
                g_pointerAction = POINTER_EDIT_BUTTON;
                g_pressedItem = invalid_hit();
                SetCapture(hwnd);
                return 0;
            }
            if (g_config.viewMode == VIEW_COVERFLOW && !g_editMode) {
                g_pointerAction = POINTER_COVERFLOW_TOUCH;
                g_pressedItem = invalid_hit();
                SetCapture(hwnd);
                if (g_config.longPressEdit) {
                    SetTimer(hwnd, TIMER_LONG_PRESS, LONG_PRESS_EDIT_MS, NULL);
                }
                return 0;
            }
            update_config_from_window(hwnd);
            g_startX = g_config.x;
            g_startY = g_config.y;
            g_startWidth = g_config.width;
            g_startHeight = g_config.height;
            g_pressedItem = hit_test_item(clientPoint);
            if (hit_valid(g_pressedItem)) {
                g_pointerAction = POINTER_PRESS_ITEM;
                SetCapture(hwnd);
                if (g_config.longPressEdit) {
                    SetTimer(hwnd, TIMER_LONG_PRESS, LONG_PRESS_EDIT_MS, NULL);
                }
                return 0;
            }
            if (!g_config.locked) {
                g_pointerAction = point_in_resize_grip(hwnd, clientPoint)
                                  ? POINTER_RESIZE_WIDGET : POINTER_DRAG_WIDGET;
                SetCapture(hwnd);
            }
            return 0;
        }

        case WM_MOUSEMOVE: {
            POINT cursor;
            INT dx;
            INT dy;
            INT moveThreshold;
            HWND parent;
            RECT parentClient;
            INT parentWidth;
            INT parentHeight;
            if (GetCapture() != hwnd || g_pointerAction == POINTER_NONE) return 0;
            GetCursorPos(&cursor);
            dx = cursor.x - g_pointerStartScreen.x;
            dy = cursor.y - g_pointerStartScreen.y;
            moveThreshold = scale_px(8, GetDpiForWindow(hwnd));
            if (int_abs(dx) > moveThreshold || int_abs(dy) > moveThreshold) {
                g_pointerMoved = TRUE;
                KillTimer(hwnd, TIMER_LONG_PRESS);
            }
            if (g_pointerAction == POINTER_PRESS_ITEM ||
                g_pointerAction == POINTER_EDIT_BUTTON ||
                g_pointerAction == POINTER_COVERFLOW_TOUCH) return 0;
            parent = GetParent(hwnd);
            memset(&parentClient, 0, sizeof(parentClient));
            if (parent) GetClientRect(parent, &parentClient);
            parentWidth = parent ? parentClient.right - parentClient.left : GetSystemMetrics(SM_CXVIRTUALSCREEN);
            parentHeight = parent ? parentClient.bottom - parentClient.top : GetSystemMetrics(SM_CYVIRTUALSCREEN);
            if (g_pointerAction == POINTER_DRAG_WIDGET) {
                INT newX = g_startX + dx;
                INT newY = g_startY + dy;
                if (parentWidth > 0) newX = int_clamp(newX, 0, int_max(0, parentWidth - g_startWidth));
                if (parentHeight > 0) newY = int_clamp(newY, 0, int_max(0, parentHeight - g_startHeight));
                SetWindowPos(hwnd, HWND_TOP, newX, newY, g_startWidth, g_startHeight, SWP_NOACTIVATE);
                sync_background_bounds(hwnd);
                sync_edit_overlay_bounds(hwnd);
            } else if (g_pointerAction == POINTER_RESIZE_WIDGET) {
                INT newWidth = int_max(MIN_WINDOW_WIDTH, g_startWidth + dx);
                INT newHeight = int_max(MIN_WINDOW_HEIGHT, g_startHeight + dy);
                if (parentWidth > 0) newWidth = int_min(newWidth, int_max(MIN_WINDOW_WIDTH, parentWidth - g_startX));
                if (parentHeight > 0) newHeight = int_min(newHeight, int_max(MIN_WINDOW_HEIGHT, parentHeight - g_startY));
                SetWindowPos(hwnd, HWND_TOP, g_startX, g_startY, newWidth, newHeight, SWP_NOACTIVATE);
                sync_background_bounds(hwnd);
                sync_edit_overlay_bounds(hwnd);
            }
            return 0;
        }

        case WM_LBUTTONUP: {
            POINT clientPoint;
            PointerAction completedAction = g_pointerAction;
            HitResult completedItem = g_pressedItem;
            BOOL longPressTriggered = g_longPressTriggered;
            clientPoint.x = GET_X_LPARAM(lParam);
            clientPoint.y = GET_Y_LPARAM(lParam);
            KillTimer(hwnd, TIMER_LONG_PRESS);
            if (GetCapture() == hwnd) ReleaseCapture();
            g_pointerAction = POINTER_NONE;
            g_pressedItem = invalid_hit();
            g_longPressTriggered = FALSE;
            if (completedAction == POINTER_EDIT_BUTTON && !g_pointerMoved &&
                point_in_edit_button(hwnd, clientPoint)) {
                set_edit_mode(TRUE);
            } else if (completedAction == POINTER_COVERFLOW_TOUCH && !longPressTriggered) {
                complete_coverflow_touch(hwnd, clientPoint);
            } else if (completedAction == POINTER_PRESS_ITEM && !longPressTriggered && !g_pointerMoved &&
                hit_equal(hit_test_item(clientPoint), completedItem)) {
                launch_shortcut(completedItem);
            } else if (completedAction == POINTER_DRAG_WIDGET || completedAction == POINTER_RESIZE_WIDGET) {
                update_config_from_window(hwnd);
                save_config();
            }
            return 0;
        }

        case WM_CAPTURECHANGED:
            KillTimer(hwnd, TIMER_LONG_PRESS);
            g_pointerAction = POINTER_NONE;
            g_pressedItem = invalid_hit();
            g_longPressTriggered = FALSE;
            return 0;

        case WM_MOUSEWHEEL: {
            INT delta = GET_WHEEL_DELTA_WPARAM(wParam);
            INT steps = delta / 120;
            if (g_config.viewMode == VIEW_COVERFLOW && !g_editMode) {
                if (steps != 0) coverflow_move(-steps);
                return 0;
            }
            {
                INT scrollStep = int_max(40, g_config.iconSize / 2 + g_config.gap);
                g_scrollY -= steps * scrollStep;
            }
            clamp_scroll(hwnd);
            InvalidateRect(hwnd, NULL, FALSE);
            return 0;
        }

        case WM_SETCURSOR:
            if (!g_config.locked) {
                POINT cursor;
                GetCursorPos(&cursor);
                ScreenToClient(hwnd, &cursor);
                if (point_in_resize_grip(hwnd, cursor)) {
                    SetCursor(LoadCursorW(NULL, IDC_SIZENWSE));
                    return TRUE;
                }
            }
            break;

        case WM_CONTEXTMENU: {
            POINT point;
            if (suppress_context_menu_active()) return 0;
            point.x = GET_X_LPARAM(lParam);
            point.y = GET_Y_LPARAM(lParam);
            if (point.x == -1 && point.y == -1) GetCursorPos(&point);
            show_widget_context_menu(hwnd, point);
            return 0;
        }

        case WM_CLOSE:
            if (g_controller) PostMessageW(g_controller, WM_CLOSE, 0, 0);
            return 0;

        case WM_NCDESTROY:
            KillTimer(hwnd, TIMER_LONG_PRESS);
            KillTimer(hwnd, TIMER_COVERFLOW_ANIMATION);
            stop_icon_animation();
            release_coverflow_d3d();
            if (g_editOverlay && IsWindow(g_editOverlay)) DestroyWindow(g_editOverlay);
            if (g_coverflowCapture && IsWindow(g_coverflowCapture)) DestroyWindow(g_coverflowCapture);
            if (g_background && IsWindow(g_background)) DestroyWindow(g_background);
            destroy_sections();
            if (g_headerFont) { DeleteObject(g_headerFont); g_headerFont = NULL; }
            if (g_labelFont) { DeleteObject(g_labelFont); g_labelFont = NULL; }
            if (g_coverflowNameFont) { DeleteObject(g_coverflowNameFont); g_coverflowNameFont = NULL; }
            if (g_coverflowSideFont) { DeleteObject(g_coverflowSideFont); g_coverflowSideFont = NULL; }
            if (g_widget == hwnd) g_widget = NULL;
            g_desktopHost = NULL;
            if (!g_exiting && g_controller) SetTimer(g_controller, TIMER_REATTACH, 1200, NULL);
            break;

        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static LRESULT CALLBACK ControllerProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam) {
    if (g_taskbarCreatedMessage && message == g_taskbarCreatedMessage) {
        g_trayIconAdded = FALSE;
        update_tray_icon();
        SetTimer(hwnd, TIMER_REATTACH, 900, NULL);
        return 0;
    }
    switch (message) {
        case WM_CREATE:
            g_controller = hwnd;
            g_hotkeyRegistered = RegisterHotKey(hwnd, HOTKEY_EDIT_MODE,
                                                MOD_CONTROL | MOD_SHIFT | MOD_NOREPEAT,
                                                VK_F12);
            g_trayIconAdded = FALSE;
            update_tray_icon();
            update_xinput_polling();
            return 0;
        case WM_HOTKEY:
            if ((INT)wParam == HOTKEY_EDIT_MODE) {
                set_edit_mode(!g_editMode);
                return 0;
            }
            break;
        case WM_APP_TOGGLE_EDIT:
            set_edit_mode(!g_editMode);
            return 0;
        case WM_APP_TRAY:
            if ((UINT)wParam != TRAY_ICON_ID) return 0;
            if ((UINT)lParam == WM_LBUTTONUP) {
                set_edit_mode(!g_editMode);
                return 0;
            }
            if ((UINT)lParam == WM_RBUTTONUP || (UINT)lParam == WM_CONTEXTMENU) {
                POINT point;
                GetCursorPos(&point);
                show_widget_context_menu(g_widget && IsWindow(g_widget) ? g_widget : hwnd, point);
                return 0;
            }
            return 0;
        case WM_APP_FOLDER_CHANGED:
            KillTimer(hwnd, TIMER_RELOAD);
            SetTimer(hwnd, TIMER_RELOAD, 250, NULL);
            return 0;
        case WM_TIMER:
            if (wParam == TIMER_XINPUT) {
                process_xinput_state();
                return 0;
            }
            if (wParam == TIMER_RELOAD) {
                KillTimer(hwnd, TIMER_RELOAD);
                if (g_widget && IsWindow(g_widget)) reload_items();
                return 0;
            }
            if (wParam == TIMER_REATTACH) {
                HWND recreated;
                KillTimer(hwnd, TIMER_REATTACH);
                if (g_exiting) return 0;
                if (g_widget && IsWindow(g_widget)) DestroyWindow(g_widget);
                recreated = create_widget_window();
                KillTimer(hwnd, TIMER_REATTACH);
                if (!recreated) SetTimer(hwnd, TIMER_REATTACH, 3000, NULL);
                return 0;
            }
            break;
        case WM_CLOSE:
            DestroyWindow(hwnd);
            return 0;
        case WM_DESTROY:
            g_exiting = TRUE;
            remove_tray_icon();
            if (g_hotkeyRegistered) {
                UnregisterHotKey(hwnd, HOTKEY_EDIT_MODE);
                g_hotkeyRegistered = FALSE;
            }
            KillTimer(hwnd, TIMER_RELOAD);
            KillTimer(hwnd, TIMER_REATTACH);
            KillTimer(hwnd, TIMER_XINPUT);
            release_xinput_engine();
            if (g_widget && IsWindow(g_widget)) {
                update_config_from_window(g_widget);
                save_config();
            }
            stop_folder_watcher();
            if (g_settingsWindow && IsWindow(g_settingsWindow)) DestroyWindow(g_settingsWindow);
            if (g_renameWindow && IsWindow(g_renameWindow)) DestroyWindow(g_renameWindow);
            if (g_background && IsWindow(g_background)) DestroyWindow(g_background);
            if (g_widget && IsWindow(g_widget)) DestroyWindow(g_widget);
            g_controller = NULL;
            PostQuitMessage(0);
            return 0;
        default:
            break;
    }
    return DefWindowProcW(hwnd, message, wParam, lParam);
}

static BOOL register_window_classes(void) {
    WNDCLASSEXW windowClass;
    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = ControllerProc;
    windowClass.hInstance = g_instance;
    windowClass.lpszClassName = CONTROLLER_CLASS;
    if (!RegisterClassExW(&windowClass)) return FALSE;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_DBLCLKS;
    windowClass.lpfnWndProc = WidgetProc;
    windowClass.hInstance = g_instance;
    windowClass.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    windowClass.hIconSm = LoadIconW(NULL, IDI_APPLICATION);
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.lpszClassName = WIDGET_CLASS;
    if (!RegisterClassExW(&windowClass)) return FALSE;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = BackgroundProc;
    windowClass.hInstance = g_instance;
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.lpszClassName = BACKGROUND_CLASS;
    if (!RegisterClassExW(&windowClass)) return FALSE;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.style = CS_DBLCLKS;
    windowClass.lpfnWndProc = EditOverlayProc;
    windowClass.hInstance = g_instance;
    windowClass.hCursor = LoadCursorW(NULL, IDC_SIZEALL);
    windowClass.lpszClassName = EDIT_OVERLAY_CLASS;
    if (!RegisterClassExW(&windowClass)) return FALSE;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = CoverFlowCaptureProc;
    windowClass.hInstance = g_instance;
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.lpszClassName = COVERFLOW_CAPTURE_CLASS;
    if (!RegisterClassExW(&windowClass)) return FALSE;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = SettingsProc;
    windowClass.hInstance = g_instance;
    windowClass.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(ULONG_PTR)(COLOR_BTNFACE + 1);
    windowClass.lpszClassName = SETTINGS_CLASS;
    if (!RegisterClassExW(&windowClass)) return FALSE;

    memset(&windowClass, 0, sizeof(windowClass));
    windowClass.cbSize = sizeof(windowClass);
    windowClass.lpfnWndProc = RenameProc;
    windowClass.hInstance = g_instance;
    windowClass.hIcon = LoadIconW(NULL, IDI_APPLICATION);
    windowClass.hCursor = LoadCursorW(NULL, IDC_ARROW);
    windowClass.hbrBackground = (HBRUSH)(ULONG_PTR)(COLOR_BTNFACE + 1);
    windowClass.lpszClassName = RENAME_CLASS;
    return RegisterClassExW(&windowClass) != 0;
}

static BOOL initialize_paths(void) {
    WCHAR* buffer = (WCHAR*)mem_calloc(MAX_PATH_CHARS * sizeof(WCHAR));
    DWORD length;
    if (!buffer) return FALSE;
    length = GetModuleFileNameW(NULL, buffer, MAX_PATH_CHARS);
    if (!length || length >= MAX_PATH_CHARS) {
        mem_free(buffer);
        g_exePath = wdup(L"DesktopFolderWidget.exe");
        g_exeDir = wdup(L".");
    } else {
        g_exePath = wdup_n(buffer, length);
        g_exeDir = path_directory(g_exePath);
        mem_free(buffer);
    }
    if (!g_exePath || !g_exeDir) return FALSE;
    g_iniPath = path_combine(g_exeDir, L"config.ini");
    return g_iniPath != NULL;
}

static void cleanup_global_memory(void) {
    stop_folder_watcher();
    release_sound_engine();
    release_xinput_engine();
    destroy_sections();
    destroy_icon_scratch();
    config_free(&g_config);
    mem_free(g_exePath); g_exePath = NULL;
    mem_free(g_exeDir); g_exeDir = NULL;
    mem_free(g_iniPath); g_iniPath = NULL;
}

static INT app_main(HINSTANCE instance) {
    HRESULT comResult;
    MSG message;
    BOOL editSwitch = command_line_has_edit_switch();
    if (!g_relocationAnchor) return 1;
    g_startInEditMode = editSwitch;
    g_instance = instance;
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
    comResult = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (!initialize_paths()) {
        MessageBoxW(NULL, L"Application paths could not be prepared.", APP_NAME, MB_ICONERROR);
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 1;
    }
    g_singleInstance = CreateMutexW(NULL, TRUE, MUTEX_NAME);
    if (!g_singleInstance) {
        cleanup_global_memory();
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 1;
    }
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (editSwitch) {
            HWND existingController = FindWindowW(CONTROLLER_CLASS, APP_NAME);
            if (!existingController ||
                !PostMessageW(existingController, WM_APP_TOGGLE_EDIT, 0, 0)) {
                MessageBoxW(NULL,
                            L"The widget is starting, but edit mode could not be enabled yet. Try again.",
                            APP_NAME, MB_ICONINFORMATION);
            }
        } else {
            MessageBoxW(NULL, L"Desktop Folder Widget is already running.", APP_NAME, MB_ICONINFORMATION);
        }
        CloseHandle(g_singleInstance);
        g_singleInstance = NULL;
        cleanup_global_memory();
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 0;
    }
    load_config();
    g_editMode = g_startInEditMode;
    if (!register_window_classes()) {
        MessageBoxW(NULL, L"Application windows could not be registered.", APP_NAME, MB_ICONERROR);
        ReleaseMutex(g_singleInstance);
        CloseHandle(g_singleInstance);
        g_singleInstance = NULL;
        cleanup_global_memory();
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 1;
    }
    g_taskbarCreatedMessage = RegisterWindowMessageW(L"TaskbarCreated");
    g_controller = CreateWindowExW(0, CONTROLLER_CLASS, APP_NAME,
                                   WS_OVERLAPPED, 0, 0, 0, 0,
                                   NULL, NULL, g_instance, NULL);
    if (!g_controller) {
        MessageBoxW(NULL, L"Application controller could not be started.", APP_NAME, MB_ICONERROR);
        ReleaseMutex(g_singleInstance);
        CloseHandle(g_singleInstance);
        g_singleInstance = NULL;
        cleanup_global_memory();
        if (SUCCEEDED(comResult)) CoUninitialize();
        return 1;
    }
    if (!create_widget_window()) {
        MessageBoxW(NULL, L"The desktop widget could not be created.", APP_NAME, MB_ICONERROR);
        DestroyWindow(g_controller);
    } else {
        if (!set_start_with_windows(g_config.startWithWindows, FALSE) && g_config.startWithWindows) {
            g_config.startWithWindows = FALSE;
            save_config();
        }
        start_folder_watcher();
    }
    memset(&message, 0, sizeof(message));
    while (GetMessageW(&message, NULL, 0, 0) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    if (g_singleInstance) {
        ReleaseMutex(g_singleInstance);
        CloseHandle(g_singleInstance);
        g_singleInstance = NULL;
    }
    cleanup_global_memory();
    if (SUCCEEDED(comResult)) CoUninitialize();
    return (INT)message.wParam;
}

void wWinMainCRTStartup(void) {
    INT result = app_main((HINSTANCE)GetModuleHandleW(NULL));
    ExitProcess((UINT)result);
}
