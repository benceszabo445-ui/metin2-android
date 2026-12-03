#pragma once

#ifndef __ANDROID__
  #error "This windows.h is only for Android!"
#endif

// Minimum stub for Windows types required by the engine.

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

#define WIN32_LEAN_AND_MEAN
#ifndef _WIN32
#define _WIN32
#endif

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
typedef const char* LPCSTR;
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

#ifndef METIN2_ANDROID_D3D_COMPAT_TYPES
#define METIN2_ANDROID_D3D_COMPAT_TYPES

typedef struct _D3DXIMAGE_INFO {
  UINT Width, Height, Depth, MipLevels;
  uint32_t Format, ResourceType, ImageFileFormat;
} D3DXIMAGE_INFO;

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
typedef uint32_t D3DCOLOR;
typedef int D3DPOOL;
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

typedef struct _D3DDISPLAYMODE {
  UINT Width, Height, RefreshRate;
  D3DFORMAT Format;
} D3DDISPLAYMODE;

typedef struct _D3DCAPS8 {
  DWORD DeviceType, AdapterOrdinal, DevCaps, Caps2;
  DWORD VertexProcessingCaps, PrimitiveMiscCaps, TextureAddressCaps;
  DWORD TextureCaps, MaxTextureWidth, MaxTextureHeight;
} D3DCAPS8;

typedef struct _D3DPRESENT_PARAMETERS {
  UINT BackBufferWidth, BackBufferHeight;
  int Windowed;
} D3DPRESENT_PARAMETERS;

typedef struct _D3DLOCKED_RECT {
  int Pitch;
  void* pBits;
} D3DLOCKED_RECT;

typedef struct IDirect3D8 IDirect3D8;
typedef struct IDirect3DDevice8 IDirect3DDevice8;
typedef struct IDirect3DTexture8 IDirect3DTexture8;
typedef struct IDirect3DBaseTexture8 IDirect3DBaseTexture8;
typedef struct IDirect3DSurface8 IDirect3DSurface8;
typedef struct IDirect3DVertexBuffer8 IDirect3DVertexBuffer8;
typedef struct IDirect3DIndexBuffer8 IDirect3DIndexBuffer8;
typedef IDirect3D8 *LPDIRECT3D8;
typedef IDirect3DDevice8 *LPDIRECT3DDEVICE8;
typedef IDirect3DTexture8 *LPDIRECT3DTEXTURE8;
typedef IDirect3DBaseTexture8 *LPDIRECT3DBaseTexture8;
typedef IDirect3DSurface8 *LPDIRECT3DSURFACE8;
typedef IDirect3DVertexBuffer8 *LPDIRECT3DVERTEXBUFFER8;
typedef IDirect3DIndexBuffer8 *LPDIRECT3DINDEXBUFFER8;

#define D3DX_DEFAULT ((UINT)-1)
#define D3DX_DEFAULT_NONPOW2 ((UINT)-2)
#define D3DFMT_UNKNOWN 0
#define D3DFMT_A8R8G8B8 21
#define D3DFMT_X8R8G8B8 22
#define D3DFMT_D16 80
#define D3DPOOL_MANAGED 1
#define D3DDEVCAPS_HWTRANSFORMANDLIGHT 0x00010000
#define D3DCAPS2_CANRENDERWINDOWED 0x00080000
#define D3DVTXPCAPS_DIRECTIONALLIGHTS 0x00000008
#define D3DVTXPCAPS_POSITIONALLIGHTS 0x00000010
#define D3DVTXPCAPS_TEXGEN 0x00000001
#define D3DPMISCCAPS_CLIPTLVERTS 0x00000004
#define D3DPTADDRESSCAPS_BORDER 0x00000008

#define D3DRS_ZENABLE 7
#define D3DRS_ZFUNC 23
#define D3DRS_ALPHABLENDENABLE 27
#define D3DRS_ZWRITEENABLE 14
#define D3DRS_ALPHATESTENABLE 15
#define D3DRS_ALPHAFUNC 25
#define D3DRS_SRCBLEND 19
#define D3DRS_DESTBLEND 20
#define D3DRS_CULLMODE 22

#define D3DBLEND_ZERO 1
#define D3DBLEND_ONE 2
#define D3DBLEND_SRCCOLOR 3
#define D3DBLEND_SRCALPHA 5
#define D3DBLEND_INVSRCALPHA 6
#define D3DBLEND_INVDESTCOLOR 10

#endif /* METIN2_ANDROID_D3D_COMPAT_TYPES */

#ifndef CreateDirectory
#define CreateDirectory(path, security) ((BOOL)0)
#endif

#ifdef __cplusplus
}
#endif
