/* Vortex Xbox SDK Bridge - string.h compatibility header (DECLARATION ONLY)
 *
 * Declarations for the XDK CRT string functions used by Vortex runtime files.
 * Contains NO function bodies and NO implementation: every symbol must be
 * resolved at link time by the licensed XDK CRT libraries.
 */
#ifndef VORTEX_XBOX_SDK_STRING_H
#define VORTEX_XBOX_SDK_STRING_H

/* size_t from the compiler builtin: this header is used with -nostdinc, where
 * <stddef.h> may not be on the include path. The _SIZE_T guard matches clang. */
#if !defined(_SIZE_T) && !defined(_SIZE_T_DEFINED) && !defined(__size_t_defined)
#define _SIZE_T
typedef __SIZE_TYPE__ size_t;
#endif

#ifdef __cplusplus
extern "C" {
#endif

size_t strlen(const char *s);
int strcmp(const char *s1, const char *s2);
void *memcpy(void *dst, const void *src, size_t n);
void *memset(void *dst, int value, size_t n);

#ifdef __cplusplus
}
#endif

#endif /* VORTEX_XBOX_SDK_STRING_H */
