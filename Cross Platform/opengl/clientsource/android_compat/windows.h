#pragma once

#ifndef __ANDROID__
  #error "This windows.h is only for Android!"
#endif

// Minimum stub for Windows types required by the engine.

#include <stdint.h>
#include <stddef.h>
#if defined(__GNUC__) || defined(__clang__)
  /* The client has a userInterface/locale.h.  A normal <locale.h> include
   * therefore finds that project header before the C library header on
   * Linux.  Skip this compatibility header's include directory so the
   * compiler continues to the real system locale declarations. */
  #include_next <locale.h>
#else
  #include <locale.h>
#endif
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

#ifndef LC_COLLATE_MASK
#define LC_COLLATE_MASK  (1 << 0)
#endif
#ifndef LC_CTYPE_MASK
#define LC_CTYPE_MASK    (1 << 1)
#endif
#ifndef LC_MONETARY_MASK
#define LC_MONETARY_MASK (1 << 2)
#endif
#ifndef LC_NUMERIC_MASK
#define LC_NUMERIC_MASK  (1 << 3)
#endif
#ifndef LC_TIME_MASK
#define LC_TIME_MASK     (1 << 4)
#endif
#ifndef LC_MESSAGES_MASK
#define LC_MESSAGES_MASK (1 << 5)
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define WIN32_LEAN_AND_MEAN

#ifndef MAX_PATH
#define MAX_PATH 260
#endif
#ifndef _MAX_PATH
#define _MAX_PATH 260
#endif
#ifndef INVALID_HANDLE_VALUE
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
#endif

#define ZeroMemory(dst, size) memset((dst), 0, (size))
#define CopyMemory(dst, src, size) memcpy((dst), (src), (size))
#define FillMemory(dst, size, value) memset((dst), (value), (size))

typedef int BOOL;
typedef int32_t LONG;
typedef uint32_t DWORD;
typedef uint16_t WORD;
typedef uint8_t BYTE;
typedef int HANDLE;
typedef void* LPVOID;
typedef uint32_t UINT;
typedef int32_t INT;
typedef float FLOAT;
typedef void* HWND;
typedef void* HDC;
typedef void* HGLRC;
typedef void* HMODULE;
typedef void* HINSTANCE;
typedef long LRESULT;
typedef long HRESULT;
typedef unsigned long ULONG;
typedef size_t SIZE_T;
typedef char CHAR;
typedef char* PCHAR;
typedef char* LPSTR;
typedef const char* LPCSTR;
typedef const void* LPCVOID;
#ifndef FAR
#define FAR
#endif

/* COM/DirectShow forward declarations.  The Android client links against
 * OpenGL/OpenAL instead of DirectX, but shared headers still name these
 * interfaces; pointers to incomplete types are sufficient. */
typedef struct _GUID {
  uint32_t Data1;
  uint16_t Data2;
  uint16_t Data3;
  uint8_t Data4[8];
} GUID, *LPGUID;
typedef GUID CLSID;
typedef GUID IID;
typedef const GUID* REFGUID;
typedef const GUID* REFCLSID;
typedef const GUID* REFIID;

struct IGraphBuilder;
struct IBaseFilter;
struct ISampleGrabber;
struct IMediaControl;
struct IMediaEventEx;
struct IVideoWindow;
struct IBasicVideo;
struct IBasicAudio;
struct IMultiMediaStream;
struct IAMMultiMediaStream;
struct IDirectDraw;
struct IDirectDrawSurface;
struct IDirectDrawMediaStream;
typedef BYTE* LPBYTE;
typedef void* HBITMAP;
typedef wchar_t WCHAR;
#ifndef CONST
#define CONST const
#endif

/* Pointer-sized integer types.  Windows defines these through the
 * Windows SDK; on an LP64 Android target they must follow the data
 * model rather than the legacy 32-bit assumptions. */
#ifndef VOID
#define VOID void
#endif
typedef intptr_t INT_PTR;
typedef uintptr_t UINT_PTR;
typedef intptr_t LONG_PTR;
typedef uintptr_t WPARAM;
typedef intptr_t LPARAM;

/* GDI handles/aliases used by the engine.  Android has no GDI, but the
 * declarations still need the types so translation units compile. */
typedef void* HFONT;
typedef void* HICON;
#ifndef _TCHAR_DEFINED
#define _TCHAR_DEFINED
typedef char TCHAR;
#endif

#define TRUE 1
#define FALSE 0

#define S_OK 0
#define S_FALSE 1
#define E_FAIL -1
#define E_NOTIMPL -2
#define E_OUTOFMEMORY -3
#define E_INVALIDARG -4
#define E_POINTER -5
#define E_HANDLE -6
#define E_ABORT -7
#define E_ACCESSDENIED -8
#define E_PENDING -9

#define WINAPI
#define CALLBACK
#define __stdcall
#define STDMETHODCALLTYPE

/* SAL annotation placeholders used in public method signatures. */
#ifndef IN
#define IN
#endif
#ifndef OUT
#define OUT
#endif
#ifndef OPTIONAL
#define OPTIONAL
#endif

typedef struct _RECT {
  LONG left;
  LONG top;
  LONG right;
  LONG bottom;
} RECT, *PRECT;

typedef struct _POINT {
  LONG x;
  LONG y;
} POINT, *PPOINT, *LPPOINT;

typedef struct _SIZE {
  LONG cx;
  LONG cy;
} SIZE, *PSIZE;

/* DIB structures.  The engine only needs the declarations and layout so
 * that GDI-free image code compiles; no actual DIB is created on Android. */
typedef struct tagBITMAPINFOHEADER {
  DWORD biSize;
  LONG biWidth;
  LONG biHeight;
  WORD biPlanes;
  WORD biBitCount;
  DWORD biCompression;
  DWORD biSizeImage;
  LONG biXPelsPerMeter;
  LONG biYPelsPerMeter;
  DWORD biClrUsed;
  DWORD biClrImportant;
} BITMAPINFOHEADER, *PBITMAPINFOHEADER, *LPBITMAPINFOHEADER;

typedef struct tagRGBQUAD {
  BYTE rgbBlue;
  BYTE rgbGreen;
  BYTE rgbRed;
  BYTE rgbReserved;
} RGBQUAD;

typedef struct tagBITMAPINFO {
  BITMAPINFOHEADER bmiHeader;
  RGBQUAD bmiColors[1];
} BITMAPINFO, *PBITMAPINFO, *LPBITMAPINFO;

#ifndef BI_RGB
#define BI_RGB 0
#endif
#ifndef DIB_RGB_COLORS
#define DIB_RGB_COLORS 0
#endif

/* Minimal secure-CRT compatibility.  MSVC's *_s functions are not part of
 * the Android C library, so provide equivalent bounded copies. */
#ifndef _TRUNCATE
#define _TRUNCATE ((size_t)-1)
#endif
#ifndef _countof
#define _countof(a) (sizeof(a) / sizeof((a)[0]))
#endif

static inline int strncpy_s(char* dest, size_t destsz, const char* src, size_t count) {
  if (!dest || destsz == 0) {
    return 1;
  }
  size_t limit = (count == (size_t)-1) ? destsz - 1 : count;
  if (limit >= destsz) {
    limit = destsz - 1;
  }
  size_t i = 0;
  for (; i < limit && src && src[i] != '\0'; ++i) {
    dest[i] = src[i];
  }
  dest[i] = '\0';
  return 0;
}

static inline int strcpy_s(char* dest, size_t destsz, const char* src) {
  return strncpy_s(dest, destsz, src, (size_t)-1);
}

/* GDI font data structures and constants.  Only the members exercised
 * by the client are modelled; Android has no real font enumerator. */
#ifndef LF_FACESIZE
#define LF_FACESIZE 32
#endif
typedef struct tagLOGFONT {
  LONG lfHeight;
  LONG lfWidth;
  LONG lfEscapement;
  LONG lfOrientation;
  LONG lfWeight;
  BYTE lfItalic;
  BYTE lfUnderline;
  BYTE lfStrikeOut;
  BYTE lfCharSet;
  BYTE lfOutPrecision;
  BYTE lfClipPrecision;
  BYTE lfQuality;
  BYTE lfPitchAndFamily;
  TCHAR lfFaceName[LF_FACESIZE];
} LOGFONT, *PLOGFONT, *LPLOGFONT;

typedef struct tagTEXTMETRIC {
  LONG tmHeight;
  LONG tmAscent;
  LONG tmDescent;
  LONG tmInternalLeading;
  LONG tmExternalLeading;
  LONG tmAveCharWidth;
  LONG tmMaxCharWidth;
  LONG tmWeight;
  BYTE tmItalic;
  BYTE tmUnderlined;
  BYTE tmStruckOut;
  BYTE tmFirstChar;
  BYTE tmLastChar;
  BYTE tmDefaultChar;
  BYTE tmBreakChar;
  BYTE tmPitchAndFamily;
  BYTE tmCharSet;
} TEXTMETRIC, *PTEXTMETRIC, *LPTEXTMETRIC;

typedef int (CALLBACK *FONTENUMPROC)(const LOGFONT*, const TEXTMETRIC*, DWORD, LPARAM);
typedef LRESULT (CALLBACK *WNDPROC)(HWND, UINT, WPARAM, LPARAM);

/* Stock objects and window styles referenced by the portable window layer.
 * The actual window is created by the Android/JNI bootstrap, so these are
 * value-only compatibility constants. */
#ifndef BLACK_BRUSH
#define BLACK_BRUSH 4
#endif
#ifndef WS_OVERLAPPEDWINDOW
#define WS_OVERLAPPEDWINDOW 0x00CF0000
#endif
#ifndef WS_OVERLAPPED
#define WS_OVERLAPPED 0x00000000
#endif
#ifndef WS_POPUP
#define WS_POPUP 0x80000000
#endif
#ifndef WS_CAPTION
#define WS_CAPTION 0x00C00000
#endif
#ifndef WS_SYSMENU
#define WS_SYSMENU 0x00080000
#endif
#ifndef WS_MINIMIZEBOX
#define WS_MINIMIZEBOX 0x00020000
#endif
#ifndef HWND_TOP
#define HWND_TOP ((HWND)0)
#endif
#ifndef SWP_SHOWWINDOW
#define SWP_SHOWWINDOW 0x0040
#endif
#ifndef VK_Z
#define VK_Z 0x5A
#endif

/* Accessibility (sticky keys) and COM placeholders. */
#ifndef SPI_GETSTICKYKEYS
#define SPI_GETSTICKYKEYS 0x003A
#endif
#ifndef SPI_SETSTICKYKEYS
#define SPI_SETSTICKYKEYS 0x003B
#endif
#ifndef SKF_AVAILABLE
#define SKF_AVAILABLE 0x00000002
#endif
#ifndef SKF_HOTKEYACTIVE
#define SKF_HOTKEYACTIVE 0x00000004
#endif
typedef struct tagSTICKYKEYS {
  DWORD cbSize;
  DWORD dwFlags;
} STICKYKEYS, *PSTICKYKEYS, *LPSTICKYKEYS;

static inline void PostQuitMessage(int) {}
static inline short GetAsyncKeyState(int) { return 0; }
static inline BOOL GetCursorPos(POINT*) { return 0; }
static inline BOOL ScreenToClient(HWND, POINT*) { return 0; }
static inline BOOL SetWindowPos(HWND, HWND, int, int, int, int, UINT) { return 0; }
static inline BOOL SystemParametersInfo(UINT, UINT, void*, UINT) { return 0; }
static inline void Sleep(unsigned long ms) { usleep((useconds_t)(ms * 1000UL)); }
static inline HRESULT CoInitialize(void*) { return S_OK; }
static inline void CoUninitialize(void) {}
static inline BOOL DeleteFile(const char*) { return 0; }
static inline DWORD timeGetTime(void) { return 0; }
static inline DWORD GetLastError(void) { return 0; }
static inline void SetLastError(DWORD) {}
#ifndef MB_ICONSTOP
#define MB_ICONSTOP 0x00000010
#endif
static inline int MessageBox(HWND, const char*, const char*, UINT) { return 0; }

typedef struct tagMSG {
  HWND hwnd;
  UINT message;
  WPARAM wParam;
  LPARAM lParam;
  DWORD time;
  POINT pt;
} MSG, *PMSG, *LPMSG;

struct hostent;
typedef struct hostent HOSTENT, *PHOSTENT, *LPHOSTENT;

typedef struct timeval TIMEVAL, *PTIMEVAL;

/* Input Method Manager types.  Android uses its own soft keyboard; the
 * engine still declares the Windows IME surface so shared headers parse. */
typedef uint16_t LANGID;
typedef void* HIMC;
typedef void* HIMCC;
typedef void* HKL;
typedef wchar_t* LPWSTR;
typedef const wchar_t* LPCWSTR;
typedef int* PINT;
typedef unsigned int* PUINT;
#ifndef KL_NAMELENGTH
#define KL_NAMELENGTH 9
#endif
struct tagINPUTCONTEXT;
typedef struct tagINPUTCONTEXT INPUTCONTEXT;
typedef struct _OSVERSIONINFOA {
  DWORD dwOSVersionInfoSize;
  DWORD dwMajorVersion;
  DWORD dwMinorVersion;
  DWORD dwBuildNumber;
  DWORD dwPlatformId;
  char szCSDVersion[128];
} OSVERSIONINFOA, *POSVERSIONINFOA, *LPOSVERSIONINFOA;

#ifndef FW_NORMAL
#define FW_NORMAL 400
#endif
#ifndef OUT_DEFAULT_PRECIS
#define OUT_DEFAULT_PRECIS 0
#endif
#ifndef CLIP_DEFAULT_PRECIS
#define CLIP_DEFAULT_PRECIS 0
#endif
#ifndef ANTIALIASED_QUALITY
#define ANTIALIASED_QUALITY 4
#endif
#ifndef DEFAULT_PITCH
#define DEFAULT_PITCH 0
#endif

#ifndef ANSI_CHARSET
#define ANSI_CHARSET 0
#endif
#ifndef DEFAULT_CHARSET
#define DEFAULT_CHARSET 1
#endif
#ifndef SHIFTJIS_CHARSET
#define SHIFTJIS_CHARSET 128
#endif
#ifndef HANGUL_CHARSET
#define HANGUL_CHARSET 129
#endif
#ifndef GB2312_CHARSET
#define GB2312_CHARSET 134
#endif
#ifndef CHINESEBIG5_CHARSET
#define CHINESEBIG5_CHARSET 136
#endif
#ifndef GREEK_CHARSET
#define GREEK_CHARSET 161
#endif
#ifndef TURKISH_CHARSET
#define TURKISH_CHARSET 162
#endif
#ifndef VIETNAMESE_CHARSET
#define VIETNAMESE_CHARSET 163
#endif
#ifndef HEBREW_CHARSET
#define HEBREW_CHARSET 177
#endif
#ifndef ARABIC_CHARSET
#define ARABIC_CHARSET 178
#endif
#ifndef BALTIC_CHARSET
#define BALTIC_CHARSET 186
#endif
#ifndef THAI_CHARSET
#define THAI_CHARSET 222
#endif
#ifndef OEM_CHARSET
#define OEM_CHARSET 255
#endif

/* No GDI on Android: provide inert entry points so the portable font
 * fallback paths compile and degrade to the built-in face name. */
static inline HDC GetDC(HWND) { return NULL; }
static inline int ReleaseDC(HWND, HDC) { return 0; }
static inline int EnumFontFamiliesEx(HDC, const LOGFONT*, FONTENUMPROC, LPARAM, DWORD) { return 0; }
static inline HFONT CreateFontIndirect(const LOGFONT*) { return NULL; }

#ifndef _D3DXIMAGE_INFO_DEFINED
#define _D3DXIMAGE_INFO_DEFINED
typedef struct _D3DXIMAGE_INFO {
  UINT Width, Height, Depth, MipLevels;
  uint32_t Format, ResourceType, ImageFileFormat;
} D3DXIMAGE_INFO;
#endif

typedef struct _PALETTEENTRY {
  BYTE peRed, peGreen, peBlue, peFlags;
} PALETTEENTRY;

typedef struct _D3DADAPTER_IDENTIFIER8 {
  char Driver[512];
  char Description[512];
} D3DADAPTER_IDENTIFIER8;

typedef struct _D3DVIEWPORT8 {
  DWORD X, Y, Width, Height;
  float MinZ, MaxZ;
} D3DVIEWPORT8;

typedef uint32_t D3DFORMAT;
typedef uint32_t D3DPOOL;
typedef int D3DDEVTYPE;
typedef int D3DPRIMITIVETYPE;
typedef int D3DTEXTUREOP;
typedef int D3DRENDERSTATETYPE;
typedef int D3DTEXTURESTAGESTATETYPE;
typedef int D3DBLEND;
typedef int D3DCMPFUNC;
typedef int D3DCULL;
typedef int D3DLIGHTSTATETYPE;
typedef int D3DMATERIAL8;
typedef int D3DLIGHT8;
typedef int D3DCOLORVALUE;
typedef int D3DFILLMODE;
typedef int D3DMULTISAMPLE_TYPE;
typedef int D3DTRANSFORMSTATETYPE;
typedef int D3DBACKBUFFER_TYPE;


typedef struct _D3DDISPLAYMODE { UINT Width, Height, RefreshRate; D3DFORMAT Format; } D3DDISPLAYMODE;

typedef struct _D3DCAPS8 {
  DWORD DeviceType, AdapterOrdinal, DevCaps, Caps2;
  DWORD VertexProcessingCaps, PrimitiveMiscCaps, TextureAddressCaps;
  DWORD TextureCaps, MaxTextureWidth, MaxTextureHeight;
} D3DCAPS8;

typedef struct _D3DLOCKED_RECT { int Pitch; void* pBits; } D3DLOCKED_RECT;
typedef struct _D3DPRESENT_PARAMETERS {
  UINT BackBufferWidth, BackBufferHeight;
  int Windowed;
} D3DPRESENT_PARAMETERS;

typedef struct IDirect3D8 *LPDIRECT3D8;
typedef struct IDirect3DDevice8 *LPDIRECT3DDEVICE8;
typedef void* LPDIRECT3DBASETEXTURE8;
typedef struct IDirect3DTexture8 *LPDIRECT3DTEXTURE8;
typedef struct IDirect3DSurface8 *LPDIRECT3DSURFACE8;
typedef struct IDirect3DVertexBuffer8 *LPDIRECT3DVERTEXBUFFER8;
typedef struct IDirect3DIndexBuffer8 *LPDIRECT3DINDEXBUFFER8;

#ifndef CONST
#define CONST const
#endif
typedef void* LPDIRECT3DBaseTexture8;

#ifndef CreateDirectory
#define CreateDirectory(path, security) ((BOOL)0)
#endif

#ifdef __cplusplus
}
#endif
