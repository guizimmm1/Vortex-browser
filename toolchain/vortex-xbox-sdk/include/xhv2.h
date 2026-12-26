/* Vortex Xbox SDK Bridge - xhv2.h (DECLARATION ONLY, unverified ABI subset). */
#ifndef VORTEX_XBOX_SDK_XHV2_H
#define VORTEX_XBOX_SDK_XHV2_H
#include "xtl.h"
#ifdef __cplusplus
typedef struct IXHV2Engine IXHV2Engine;
typedef enum _XHV_PROCESSING_MODE { XHV_VOICECHAT_MODE = 0, XHV_CHAT_MODE = 1 } XHV_PROCESSING_MODE;
typedef struct _XHV_INIT_PARAMS {
    DWORD dwMaxRemoteTalkers;
    DWORD dwMaxLocalTalkers;
    DWORD dwNumLocalTalkerEnabledModes;
    const XHV_PROCESSING_MODE *localTalkerEnabledModes;
    void *pXAudio2;
    void *pCommunicator;
    DWORD dwProcessingMode;
    DWORD dwFlags;
} XHV_INIT_PARAMS;
struct IXHV2Engine {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual HRESULT VX_STDCALL RegisterLocalTalker(DWORD) = 0;
    virtual HRESULT VX_STDCALL UnregisterLocalTalker(DWORD) = 0;
    virtual HRESULT VX_STDCALL StartLocalProcessingModes(DWORD, const XHV_PROCESSING_MODE *, DWORD) = 0;
    virtual HRESULT VX_STDCALL StopLocalProcessingModes(DWORD, const XHV_PROCESSING_MODE *, DWORD) = 0;
    virtual HRESULT VX_STDCALL GetLocalChatData(DWORD, BYTE *, DWORD *, DWORD *) = 0;
};
extern "C" HRESULT VX_DECLSPEC_IMPORT VX_STDCALL XHV2CreateEngine(const XHV_INIT_PARAMS *, void *, IXHV2Engine **);
#endif
#endif
