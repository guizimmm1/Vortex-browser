/* Vortex Xbox SDK Bridge - d3dx9.h (DECLARATION ONLY, unverified ABI subset). */
#ifndef VORTEX_XBOX_SDK_D3DX9_H
#define VORTEX_XBOX_SDK_D3DX9_H
#include "d3d9.h"

#ifdef __cplusplus
typedef struct ID3DXBuffer ID3DXBuffer;
struct ID3DXBuffer {
    virtual LPVOID VX_STDCALL GetBufferPointer(void) = 0;
    virtual DWORD VX_STDCALL GetBufferSize(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
};
extern "C" HRESULT VX_DECLSPEC_IMPORT VX_STDCALL D3DXCompileShader(
    LPCSTR pSrcData, UINT SrcDataLen, const void *pDefines, const void *pInclude,
    LPCSTR pFunctionName, LPCSTR pProfile, DWORD Flags, ID3DXBuffer **ppShader,
    ID3DXBuffer **ppErrorMsgs, ID3DXBuffer **ppConstantTable);
extern "C" HRESULT VX_DECLSPEC_IMPORT VX_STDCALL D3DXCreateTextureFromFileA(
    IDirect3DDevice9 *pDevice, LPCSTR pSrcFile, IDirect3DTexture9 **ppTexture);
#endif
#endif
