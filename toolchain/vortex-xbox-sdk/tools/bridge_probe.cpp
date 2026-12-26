/*
 * Vortex Xbox SDK Bridge - compile probe (test input, not a library).
 * Only checks that the declaration-only headers parse for the PPC32BE target
 * and that the documented entry points Vortex uses are declared. It contains
 * no implementation of any Xbox API.
 */
#include "vortex_xbox_sdk.h"
#include "winsockx.h"
#include "xconfig.h"
#include "ppcintrinsics.h"

extern "C" unsigned int vx_bridge_probe(void)
{
    D3DLOCKED_RECT locked = { 0, 0 };
    (void)locked;
    IDirect3D9 *d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (d3d) { d3d->Release(); }
    IXAudio2 *xa = 0;
    (void)XAudio2Create(&xa, 0, XAUDIO2_DEFAULT_PROCESSOR);
    (void)NuiInitialize(NUI_INITIALIZE_FLAG_USES_COLOR, NUI_INITIALIZE_DEFAULT_HARDWARE_THREAD);
    IXHV2Engine *xhv = 0;
    (void)XHV2CreateEngine(0, 0, &xhv);
    XNetStartupParams net = { 0 };
    (void)XNetStartup(&net);
    WSADATA wsa = { 0 };
    (void)WSAStartup(0x0202, &wsa);
    XINPUT_STATE pad = { 0 };
    (void)XInputGetState(0, &pad);
    (void)GetTickCount();
    return (unsigned int)sizeof(NUI_IMAGE_FRAME) + (unsigned int)sizeof(XNDNS) + (unsigned int)sizeof(D3DVERTEXELEMENT9);
}
