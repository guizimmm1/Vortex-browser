/* Vortex Xbox SDK Bridge - d3d9.h (DECLARATION ONLY, unverified ABI subset). */
#ifndef VORTEX_XBOX_SDK_D3D9_H
#define VORTEX_XBOX_SDK_D3D9_H
#include "xtl.h"

#ifdef __cplusplus
typedef struct IDirect3D9 IDirect3D9;
typedef struct IDirect3DDevice9 IDirect3DDevice9;
typedef struct IDirect3DVertexShader9 IDirect3DVertexShader9;
typedef struct IDirect3DPixelShader9 IDirect3DPixelShader9;
typedef struct IDirect3DVertexDeclaration9 IDirect3DVertexDeclaration9;
typedef struct IDirect3DTexture9 IDirect3DTexture9;
typedef struct IDirect3DIndexBuffer9 IDirect3DIndexBuffer9;
typedef struct IDirect3DVertexBuffer9 IDirect3DVertexBuffer9;

typedef enum _D3DFORMAT {
    D3DFMT_A8R8G8B8 = 6,
    D3DFMT_X8R8G8B8 = 7,
    D3DFMT_LIN_X8R8G8B8 = 0x7C000007,
    D3DFMT_LE_X8R8G8B8 = 0x7C000007,
    D3DFMT_A8 = 0x80,
    D3DFMT_LIN_L8 = 0x7C000001,
    D3DFMT_DXT1 = 0x31545844,
    D3DFMT_DXT3 = 0x33545844,
    D3DFMT_DXT5 = 0x35545844,
    D3DFMT_D24S8 = 75,
    D3DFMT_LIN_A8R8G8B8 = 0x7C000006
} D3DFORMAT;
typedef enum _D3DDEVTYPE { D3DDEVTYPE_HAL = 1 } D3DDEVTYPE;
typedef enum _D3DSWAPEFFECT { D3DSWAPEFFECT_DISCARD = 1 } D3DSWAPEFFECT;
typedef enum _D3DPRIMITIVETYPE { D3DPT_POINTLIST = 1, D3DPT_LINELIST = 2, D3DPT_LINESTRIP = 3, D3DPT_TRIANGLELIST = 4, D3DPT_TRIANGLESTRIP = 5, D3DPT_TRIANGLEFAN = 6 } D3DPRIMITIVETYPE;
typedef enum _D3DDECLTYPE {
    D3DDECLTYPE_FLOAT1 = 0, D3DDECLTYPE_FLOAT2 = 1, D3DDECLTYPE_FLOAT3 = 2, D3DDECLTYPE_FLOAT4 = 3,
    D3DDECLTYPE_D3DCOLOR = 4, D3DDECLTYPE_UBYTE4 = 5, D3DDECLTYPE_SHORT2 = 6, D3DDECLTYPE_SHORT4 = 7,
    D3DDECLTYPE_UBYTE4N = 8, D3DDECLTYPE_SHORT2N = 9, D3DDECLTYPE_SHORT4N = 10, D3DDECLTYPE_USHORT2N = 11,
    D3DDECLTYPE_USHORT4N = 12, D3DDECLTYPE_UDEC3 = 13, D3DDECLTYPE_DEC3N = 14, D3DDECLTYPE_FLOAT16_2 = 15,
    D3DDECLTYPE_FLOAT16_4 = 16, D3DDECLTYPE_UNUSED = 17
} D3DDECLTYPE;
typedef enum _D3DDECLMETHOD { D3DDECLMETHOD_DEFAULT = 0 } D3DDECLMETHOD;
typedef enum _D3DDECLUSAGE {
    D3DDECLUSAGE_POSITION = 0, D3DDECLUSAGE_BLENDWEIGHT = 1, D3DDECLUSAGE_BLENDINDICES = 2,
    D3DDECLUSAGE_NORMAL = 3, D3DDECLUSAGE_PSIZE = 4, D3DDECLUSAGE_TEXCOORD = 5, D3DDECLUSAGE_TANGENT = 6,
    D3DDECLUSAGE_BINORMAL = 7, D3DDECLUSAGE_TESSFACTOR = 8, D3DDECLUSAGE_POSITIONT = 9,
    D3DDECLUSAGE_COLOR = 10, D3DDECLUSAGE_FOG = 11, D3DDECLUSAGE_DEPTH = 12, D3DDECLUSAGE_SAMPLE = 13
} D3DDECLUSAGE;

typedef struct _D3DPRESENT_PARAMETERS {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    D3DFORMAT BackBufferFormat;
    UINT BackBufferCount;
    DWORD MultiSampleType;
    DWORD MultiSampleQuality;
    D3DSWAPEFFECT SwapEffect;
    void *hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    D3DFORMAT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT PresentationInterval;
    D3DFORMAT FrontBufferFormat;
} D3DPRESENT_PARAMETERS;
typedef struct _D3DDISPLAYMODE { UINT Width; UINT Height; UINT RefreshRate; D3DFORMAT Format; } D3DDISPLAYMODE;
typedef struct _D3DRECT { LONG x1, y1, x2, y2; } D3DRECT;
typedef struct _D3DVIEWPORT9 { DWORD X, Y, Width, Height; float MinZ, MaxZ; } D3DVIEWPORT9;
typedef struct _D3DLIGHT9 {
    DWORD Type; float Diffuse[4]; float Specular[4]; float Ambient[4];
    float Position[3]; float Direction[3]; float Range; float Falloff;
    float Attenuation0, Attenuation1, Attenuation2; float Theta; float Phi;
} D3DLIGHT9;
typedef struct _D3DMATERIAL9 {
    float Diffuse[4]; float Ambient[4]; float Specular[4]; float Emissive[4]; float Power;
} D3DMATERIAL9;
typedef struct _D3DVERTEXELEMENT9 { WORD Stream; WORD Offset; BYTE Type; BYTE Method; BYTE Usage; BYTE UsageIndex; } D3DVERTEXELEMENT9;
#define D3DDECL_END() { 0xFF, 0, D3DDECLTYPE_UNUSED, 0, 0, 0 }
typedef struct _D3DLOCKED_RECT { int Pitch; void *pBits; } D3DLOCKED_RECT;

#define D3D_SDK_VERSION 0x00000001
#define D3DADAPTER_DEFAULT 0
#define D3DCREATE_HARDWARE_VERTEXPROCESSING 0x40
#define D3DCLEAR_TARGET 1
#define D3DCLEAR_ZBUFFER 2
#define D3DCLEAR_STENCIL 4
#define D3DPRESENT_INTERVAL_DEFAULT 0
#define D3DPRESENT_INTERVAL_ONE 1
#define D3DCULL_NONE 1
#define D3DCULL_CW 2
#define D3DCULL_CCW 3
#define D3DFILL_SOLID 3
#define D3DBLEND_SRCALPHA 5
#define D3DBLEND_INVSRCALPHA 7
#define D3DBLEND_ONE 2
#define D3DBLEND_ZERO 1
#define D3DBLENDOP_ADD 1
#define D3DCMP_LESSEQUAL 7
#define D3DTADDRESS_CLAMP 3
#define D3DTADDRESS_WRAP 1
#define D3DFVF_XYZ 0x002
#define D3DFVF_DIFFUSE 0x040
#define D3DTEXF_LINEAR 3
#define D3DTEXF_POINT 1
#define D3DMIN16 1
#define D3DUSAGE_DYNAMIC 0x200
#define D3DUSAGE_RENDERTARGET 1
#define D3DUSAGE_WRITEONLY 0x08
#define D3DUSAGE_DEPTHSTENCIL 2
#define D3DLOCK_DISCARD 0x2000
#define D3DLOCK_READONLY 0x10
#define D3DPOOL_DEFAULT 0
#define D3DPOOL_MANAGED 1
#define D3DRS_ZENABLE 7
#define D3DRS_ZWRITEENABLE 14
#define D3DRS_ALPHABLENDENABLE 27
#define D3DRS_SRCBLEND 19
#define D3DRS_DESTBLEND 20
#define D3DRS_BLENDOP 171
#define D3DRS_CULLMODE 22
#define D3DRS_LIGHTING 137
#define D3DRS_MULTISAMPLEANTIALIAS 161
#define D3DTA_DIFFUSE 0
#define D3DTA_TEXTURE 2
#define D3DTA_TFACTOR 3
#define D3DTA_SPECULAR 4
#define D3DTOP_DISABLE 1
#define D3DTOP_SELECTARG1 2
#define D3DTOP_MODULATE 4
#define D3DTSS_COLOROP 1
#define D3DTSS_COLORARG1 2
#define D3DTSS_COLORARG2 3
#define D3DTSS_ALPHAOP 4
#define D3DTSS_ALPHAARG1 5
#define D3DTSS_ALPHAARG2 6
#define D3DTS_WORLD 256
#define D3DTS_VIEW 2
#define D3DTS_PROJECTION 3

/* COM interfaces: ONLY virtual declarations. No implementation is supplied. */
struct IDirect3D9 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL RegisterSoftwareDevice(void *) = 0;
    virtual UINT VX_STDCALL GetAdapterCount(void) = 0;
    virtual HRESULT VX_STDCALL GetAdapterIdentifier(UINT, DWORD, void *) = 0;
    virtual UINT VX_STDCALL GetAdapterModeCount(UINT, D3DFORMAT) = 0;
    virtual HRESULT VX_STDCALL EnumAdapterModes(UINT, D3DFORMAT, UINT, D3DDISPLAYMODE *) = 0;
    virtual HRESULT VX_STDCALL GetAdapterDisplayMode(UINT, D3DDISPLAYMODE *) = 0;
    virtual HRESULT VX_STDCALL CheckDeviceType(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, BOOL) = 0;
    virtual HRESULT VX_STDCALL CheckDeviceFormat(UINT, D3DDEVTYPE, D3DFORMAT, DWORD, DWORD, D3DFORMAT) = 0;
    virtual HRESULT VX_STDCALL CheckDeviceMultiSampleType(UINT, D3DDEVTYPE, D3DFORMAT, BOOL, DWORD, DWORD *) = 0;
    virtual HRESULT VX_STDCALL CheckDepthStencilMatch(UINT, D3DDEVTYPE, D3DFORMAT, D3DFORMAT, D3DFORMAT) = 0;
    virtual HRESULT VX_STDCALL GetDeviceCaps(UINT, D3DDEVTYPE, void *) = 0;
    virtual void *VX_STDCALL GetAdapterMonitor(UINT) = 0;
    virtual HRESULT VX_STDCALL CreateDevice(UINT, D3DDEVTYPE, void *, DWORD, D3DPRESENT_PARAMETERS *, IDirect3DDevice9 **) = 0;
};

struct IDirect3DDevice9 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL TestCooperativeLevel(void) = 0;
    virtual UINT VX_STDCALL GetAvailableTextureMem(void) = 0;
    virtual HRESULT VX_STDCALL EvictManagedResources(void) = 0;
    virtual HRESULT VX_STDCALL GetDirect3D(IDirect3D9 **) = 0;
    virtual HRESULT VX_STDCALL GetDeviceCaps(void *) = 0;
    virtual HRESULT VX_STDCALL GetDisplayMode(UINT, D3DDISPLAYMODE *) = 0;
    virtual HRESULT VX_STDCALL GetCreationParameters(void *) = 0;
    virtual HRESULT VX_STDCALL SetCursorProperties(UINT, UINT, void *) = 0;
    virtual void VX_STDCALL SetCursorPosition(int, int, DWORD) = 0;
    virtual BOOL VX_STDCALL ShowCursor(BOOL) = 0;
    virtual HRESULT VX_STDCALL CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *, void **) = 0;
    virtual HRESULT VX_STDCALL GetSwapChain(UINT, void **) = 0;
    virtual UINT VX_STDCALL GetNumberOfSwapChains(void) = 0;
    virtual HRESULT VX_STDCALL Reset(D3DPRESENT_PARAMETERS *) = 0;
    virtual HRESULT VX_STDCALL Present(const D3DRECT *, const D3DRECT *, void *, void *) = 0;
    virtual HRESULT VX_STDCALL GetBackBuffer(UINT, UINT, int, void **) = 0;
    virtual HRESULT VX_STDCALL GetRasterStatus(UINT, void *) = 0;
    virtual HRESULT VX_STDCALL SetDialogBoxMode(BOOL) = 0;
    virtual void VX_STDCALL SetGammaRamp(UINT, DWORD, const void *) = 0;
    virtual void VX_STDCALL GetGammaRamp(UINT, void *) = 0;
    virtual HRESULT VX_STDCALL CreateTexture(UINT, UINT, UINT, DWORD, D3DFORMAT, DWORD, IDirect3DTexture9 **, void **) = 0;
    virtual HRESULT VX_STDCALL CreateVolumeTexture(UINT, UINT, UINT, UINT, DWORD, D3DFORMAT, DWORD, void **, void **) = 0;
    virtual HRESULT VX_STDCALL CreateCubeTexture(UINT, UINT, DWORD, D3DFORMAT, DWORD, void **, void **) = 0;
    virtual HRESULT VX_STDCALL CreateVertexBuffer(UINT, DWORD, DWORD, D3DFORMAT, DWORD, IDirect3DVertexBuffer9 **, void **) = 0;
    virtual HRESULT VX_STDCALL CreateIndexBuffer(UINT, DWORD, D3DFORMAT, DWORD, IDirect3DIndexBuffer9 **, void **) = 0;
    virtual HRESULT VX_STDCALL CreateRenderTarget(UINT, UINT, D3DFORMAT, DWORD, DWORD, BOOL, void **, void **) = 0;
    virtual HRESULT VX_STDCALL CreateDepthStencilSurface(UINT, UINT, D3DFORMAT, DWORD, DWORD, BOOL, void **, void **) = 0;
    virtual HRESULT VX_STDCALL UpdateSurface(void *, const void *, void *, const void *) = 0;
    virtual HRESULT VX_STDCALL UpdateTexture(void *, void *) = 0;
    virtual HRESULT VX_STDCALL GetRenderTargetData(void *, void *) = 0;
    virtual HRESULT VX_STDCALL GetFrontBufferData(UINT, void *) = 0;
    virtual HRESULT VX_STDCALL StretchRect(void *, const D3DRECT *, void *, const D3DRECT *, DWORD) = 0;
    virtual HRESULT VX_STDCALL ColorFill(void *, const D3DRECT *, DWORD) = 0;
    virtual HRESULT VX_STDCALL CreateOffscreenPlainSurface(UINT, UINT, D3DFORMAT, DWORD, void **, void **) = 0;
    virtual HRESULT VX_STDCALL SetRenderTarget(DWORD, void *) = 0;
    virtual HRESULT VX_STDCALL GetRenderTarget(DWORD, void **) = 0;
    virtual HRESULT VX_STDCALL SetDepthStencilSurface(void *) = 0;
    virtual HRESULT VX_STDCALL GetDepthStencilSurface(void **) = 0;
    virtual HRESULT VX_STDCALL BeginScene(void) = 0;
    virtual HRESULT VX_STDCALL EndScene(void) = 0;
    virtual HRESULT VX_STDCALL Clear(DWORD, const D3DRECT *, DWORD, DWORD, float, DWORD) = 0;
    virtual HRESULT VX_STDCALL SetTransform(DWORD, const void *) = 0;
    virtual HRESULT VX_STDCALL GetTransform(DWORD, void *) = 0;
    virtual HRESULT VX_STDCALL MultiplyTransform(DWORD, const void *) = 0;
    virtual HRESULT VX_STDCALL SetViewport(const D3DVIEWPORT9 *) = 0;
    virtual HRESULT VX_STDCALL GetViewport(D3DVIEWPORT9 *) = 0;
    virtual HRESULT VX_STDCALL SetMaterial(const D3DMATERIAL9 *) = 0;
    virtual HRESULT VX_STDCALL GetMaterial(D3DMATERIAL9 *) = 0;
    virtual HRESULT VX_STDCALL SetLight(DWORD, const D3DLIGHT9 *) = 0;
    virtual HRESULT VX_STDCALL GetLight(DWORD, D3DLIGHT9 *) = 0;
    virtual HRESULT VX_STDCALL LightEnable(DWORD, BOOL) = 0;
    virtual HRESULT VX_STDCALL GetLightEnable(DWORD, BOOL *) = 0;
    virtual HRESULT VX_STDCALL SetClipPlane(DWORD, const float *) = 0;
    virtual HRESULT VX_STDCALL GetClipPlane(DWORD, float *) = 0;
    virtual HRESULT VX_STDCALL SetRenderState(DWORD, DWORD) = 0;
    virtual HRESULT VX_STDCALL GetRenderState(DWORD, DWORD *) = 0;
    virtual HRESULT VX_STDCALL CreateStateBlock(DWORD, void **) = 0;
    virtual HRESULT VX_STDCALL BeginStateBlock(void) = 0;
    virtual HRESULT VX_STDCALL EndStateBlock(void **) = 0;
    virtual HRESULT VX_STDCALL SetClipStatus(const void *) = 0;
    virtual HRESULT VX_STDCALL GetClipStatus(void *) = 0;
    virtual HRESULT VX_STDCALL GetTexture(DWORD, IDirect3DTexture9 **) = 0;
    virtual HRESULT VX_STDCALL SetTexture(DWORD, IDirect3DTexture9 *) = 0;
    virtual HRESULT VX_STDCALL GetTextureStageState(DWORD, DWORD, DWORD *) = 0;
    virtual HRESULT VX_STDCALL SetTextureStageState(DWORD, DWORD, DWORD) = 0;
    virtual HRESULT VX_STDCALL GetSamplerState(DWORD, DWORD, DWORD *) = 0;
    virtual HRESULT VX_STDCALL SetSamplerState(DWORD, DWORD, DWORD) = 0;
    virtual HRESULT VX_STDCALL ValidateDevice(DWORD *) = 0;
    virtual HRESULT VX_STDCALL SetPaletteEntries(UINT, const void *) = 0;
    virtual HRESULT VX_STDCALL GetPaletteEntries(UINT, void *) = 0;
    virtual HRESULT VX_STDCALL SetCurrentTexturePalette(UINT) = 0;
    virtual HRESULT VX_STDCALL GetCurrentTexturePalette(UINT *) = 0;
    virtual HRESULT VX_STDCALL SetScissorRect(const D3DRECT *) = 0;
    virtual HRESULT VX_STDCALL GetScissorRect(D3DRECT *) = 0;
    virtual HRESULT VX_STDCALL SetSoftwareVertexProcessing(BOOL) = 0;
    virtual BOOL VX_STDCALL GetSoftwareVertexProcessing(void) = 0;
    virtual HRESULT VX_STDCALL SetNPatchMode(float) = 0;
    virtual float VX_STDCALL GetNPatchMode(void) = 0;
    virtual HRESULT VX_STDCALL DrawPrimitive(D3DPRIMITIVETYPE, UINT, UINT) = 0;
    virtual HRESULT VX_STDCALL DrawIndexedPrimitive(D3DPRIMITIVETYPE, INT, UINT, UINT, UINT, UINT) = 0;
    virtual HRESULT VX_STDCALL DrawPrimitiveUP(D3DPRIMITIVETYPE, UINT, const void *, UINT) = 0;
    virtual HRESULT VX_STDCALL DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE, UINT, UINT, UINT, const void *, D3DFORMAT, const void *, UINT) = 0;
    virtual HRESULT VX_STDCALL ProcessVertices(UINT, UINT, UINT, IDirect3DVertexBuffer9 *, void *, DWORD) = 0;
    virtual HRESULT VX_STDCALL CreateVertexDeclaration(const D3DVERTEXELEMENT9 *, IDirect3DVertexDeclaration9 **) = 0;
    virtual HRESULT VX_STDCALL SetVertexDeclaration(IDirect3DVertexDeclaration9 *) = 0;
    virtual HRESULT VX_STDCALL GetVertexDeclaration(IDirect3DVertexDeclaration9 **) = 0;
    virtual HRESULT VX_STDCALL GetFVF(DWORD *) = 0;
    virtual HRESULT VX_STDCALL SetFVF(DWORD) = 0;
    virtual HRESULT VX_STDCALL CreateVertexShader(const DWORD *, IDirect3DVertexShader9 **) = 0;
    virtual HRESULT VX_STDCALL SetVertexShader(IDirect3DVertexShader9 *) = 0;
    virtual HRESULT VX_STDCALL GetVertexShader(IDirect3DVertexShader9 **) = 0;
    virtual HRESULT VX_STDCALL SetVertexShaderConstantF(UINT, const float *, UINT) = 0;
    virtual HRESULT VX_STDCALL GetVertexShaderConstantF(UINT, float *, UINT) = 0;
    virtual HRESULT VX_STDCALL SetVertexShaderConstantI(UINT, const int *, UINT) = 0;
    virtual HRESULT VX_STDCALL GetVertexShaderConstantI(UINT, int *, UINT) = 0;
    virtual HRESULT VX_STDCALL SetVertexShaderConstantB(UINT, const BOOL *, UINT) = 0;
    virtual HRESULT VX_STDCALL GetVertexShaderConstantB(UINT, BOOL *, UINT) = 0;
    virtual HRESULT VX_STDCALL SetStreamSource(UINT, IDirect3DVertexBuffer9 *, UINT, UINT) = 0;
    virtual HRESULT VX_STDCALL GetStreamSource(UINT, IDirect3DVertexBuffer9 **, UINT *, UINT *) = 0;
    virtual HRESULT VX_STDCALL SetStreamSourceFreq(UINT, UINT) = 0;
    virtual HRESULT VX_STDCALL GetStreamSourceFreq(UINT, UINT *) = 0;
    virtual HRESULT VX_STDCALL SetIndices(IDirect3DIndexBuffer9 *) = 0;
    virtual HRESULT VX_STDCALL GetIndices(IDirect3DIndexBuffer9 **) = 0;
    virtual HRESULT VX_STDCALL CreatePixelShader(const DWORD *, IDirect3DPixelShader9 **) = 0;
    virtual HRESULT VX_STDCALL SetPixelShader(IDirect3DPixelShader9 *) = 0;
    virtual HRESULT VX_STDCALL GetPixelShader(IDirect3DPixelShader9 **) = 0;
    virtual HRESULT VX_STDCALL SetPixelShaderConstantF(UINT, const float *, UINT) = 0;
    virtual HRESULT VX_STDCALL GetPixelShaderConstantF(UINT, float *, UINT) = 0;
    virtual HRESULT VX_STDCALL SetPixelShaderConstantI(UINT, const int *, UINT) = 0;
    virtual HRESULT VX_STDCALL GetPixelShaderConstantI(UINT, int *, UINT) = 0;
    virtual HRESULT VX_STDCALL SetPixelShaderConstantB(UINT, const BOOL *, UINT) = 0;
    virtual HRESULT VX_STDCALL GetPixelShaderConstantB(UINT, BOOL *, UINT) = 0;
    virtual HRESULT VX_STDCALL DrawRectPatch(UINT, const float *, const void *) = 0;
    virtual HRESULT VX_STDCALL DrawTriPatch(UINT, const float *, const void *) = 0;
    virtual HRESULT VX_STDCALL DeletePatch(UINT) = 0;
    virtual HRESULT VX_STDCALL CreateQuery(DWORD, void **) = 0;
};

struct IDirect3DTexture9 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL GetDevice(IDirect3DDevice9 **) = 0;
    virtual HRESULT VX_STDCALL SetPrivateData(const void *, const void *, DWORD, DWORD) = 0;
    virtual HRESULT VX_STDCALL GetPrivateData(const void *, void *, DWORD *) = 0;
    virtual HRESULT VX_STDCALL FreePrivateData(const void *) = 0;
    virtual DWORD VX_STDCALL SetPriority(DWORD) = 0;
    virtual DWORD VX_STDCALL GetPriority(void) = 0;
    virtual void VX_STDCALL PreLoad(void) = 0;
    virtual DWORD VX_STDCALL GetType(void) = 0;
    virtual DWORD VX_STDCALL SetLOD(DWORD) = 0;
    virtual DWORD VX_STDCALL GetLOD(void) = 0;
    virtual DWORD VX_STDCALL GetLevelCount(void) = 0;
    virtual HRESULT VX_STDCALL SetAutoGenFilterType(DWORD) = 0;
    virtual DWORD VX_STDCALL GetAutoGenFilterType(void) = 0;
    virtual void VX_STDCALL GenerateMipSubLevels(void) = 0;
    virtual HRESULT VX_STDCALL GetLevelDesc(UINT, void *) = 0;
    virtual HRESULT VX_STDCALL GetSurfaceLevel(UINT, void **) = 0;
    virtual HRESULT VX_STDCALL LockRect(UINT, D3DLOCKED_RECT *, const void *, DWORD) = 0;
    virtual HRESULT VX_STDCALL UnlockRect(UINT) = 0;
    virtual HRESULT VX_STDCALL AddDirtyRect(const D3DRECT *) = 0;
};

struct IDirect3DVertexShader9 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL GetDevice(IDirect3DDevice9 **) = 0;
    virtual HRESULT VX_STDCALL GetFunction(void *, UINT *) = 0;
};
struct IDirect3DPixelShader9 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL GetDevice(IDirect3DDevice9 **) = 0;
    virtual HRESULT VX_STDCALL GetFunction(void *, UINT *) = 0;
};
struct IDirect3DVertexDeclaration9 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL GetDevice(IDirect3DDevice9 **) = 0;
    virtual HRESULT VX_STDCALL GetDeclaration(D3DVERTEXELEMENT9 *, UINT *) = 0;
};
struct IDirect3DVertexBuffer9;
struct IDirect3DIndexBuffer9;

IDirect3D9 *VX_DECLSPEC_IMPORT VX_STDCALL Direct3DCreate9(UINT);
#else
typedef void IDirect3D9;
typedef void IDirect3DDevice9;
typedef void IDirect3DTexture9;
typedef void IDirect3DVertexShader9;
typedef void IDirect3DPixelShader9;
typedef void IDirect3DVertexDeclaration9;
IDirect3D9 *VX_DECLSPEC_IMPORT VX_STDCALL Direct3DCreate9(UINT);
#endif
#endif
