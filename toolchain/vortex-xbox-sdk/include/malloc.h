/* Vortex Xbox SDK Bridge - malloc.h compatibility header (DECLARATION ONLY)
 *
 * Declarations for the XDK CRT heap functions used by Vortex runtime files.
 * Contains NO function bodies and NO implementation: every symbol must be
 * resolved at link time by the licensed XDK CRT libraries.
 */
#ifndef VORTEX_XBOX_SDK_MALLOC_H
#define VORTEX_XBOX_SDK_MALLOC_H

/* size_t from the compiler builtin: this header is used with -nostdinc, where
 * <stddef.h> may not be on the include path. The _SIZE_T guard matches clang. */
#if !defined(_SIZE_T) && !defined(_SIZE_T_DEFINED) && !defined(__size_t_defined)
#define _SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* _heapmin is declared in xtl.h; vm_api.cpp includes xtl.h before malloc.h. */
void *malloc(size_t size);
void free(void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* VORTEX_XBOX_SDK_MALLOC_H */
