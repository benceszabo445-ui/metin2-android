#pragma once

#ifndef __ANDROID__
  #error "This windows.h is only for Android!"
#endif

// Minimum stub for Windows types required by the engine.

#include <stdint.h>
#include <stddef.h>
#include <locale.h>
#include <clocale>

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

// Python 2 expects the POSIX locale API even when this compatibility header
// is included before the generated Android configuration header.
#ifndef ANDROID_LOCALE_COMPAT_H
#define ANDROID_LOCALE_COMPAT_H
#ifndef HAVE_LOCALE_H
#define HAVE_LOCALE_H 1
#endif
#ifndef HAVE_SETLOCALE
#define HAVE_SETLOCALE 1
#endif
#ifndef HAVE_LOCALECONV
#define HAVE_LOCALECONV 1
#endif
#ifndef HAVE_USELOCALE
#define HAVE_USELOCALE 1
#endif
typedef struct lconv lconv;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define WIN32_LEAN_AND_MEAN

#ifndef BOOL
// Windows type aliases required by Python 2 and the client headers.
typedef int BOOL;
#endif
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
#ifndef HINSTANCE
typedef void* HINSTANCE;
#endif
typedef long LRESULT;
typedef long HRESULT;
typedef unsigned long ULONG;
typedef size_t SIZE_T;
typedef char* PCHAR;
#ifndef LPCSTR
typedef const char* LPCSTR;
#endif
typedef const void* LPCVOID;
#ifndef CONST
#define CONST const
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

typedef struct _RECT {
  LONG left;
  LONG top;
  LONG right;
  LONG bottom;
} RECT, *PRECT;

typedef struct _POINT {
  LONG x;
  LONG y;
} POINT, *PPOINT;

typedef struct _SIZE {
  LONG cx;
  LONG cy;
} SIZE, *PSIZE;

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

typedef struct IDirect3DDevice8 *LPDIRECT3DDEVICE8;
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
