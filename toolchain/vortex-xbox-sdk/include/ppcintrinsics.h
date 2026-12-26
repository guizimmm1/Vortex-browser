/* Vortex Xbox SDK Bridge - ppcintrinsics.h (DECLARATION ONLY).
 * PowerPC compiler intrinsics: compiler builtins, no implementation here. */
#ifndef VORTEX_XBOX_SDK_PPCINTRINSICS_H
#define VORTEX_XBOX_SDK_PPCINTRINSICS_H
#ifdef __cplusplus
extern "C" {
#endif
void __emit(unsigned int);
void __sync(void);
void __dcbst(int, void *);
void __dcbf(void *, void *);
void __isync(void);
void __lwsync(void);
#ifdef __cplusplus
}
#endif
#endif
