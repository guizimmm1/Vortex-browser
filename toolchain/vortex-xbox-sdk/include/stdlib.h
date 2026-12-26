/* Vortex Xbox SDK Bridge - stdlib.h compatibility header (DECLARATION ONLY)
 *
 * Declarations for the XDK CRT stdlib functions used by Vortex runtime files.
 * Contains NO function bodies and NO implementation: every symbol must be
 * resolved at link time by the licensed XDK CRT libraries.
 */
#ifndef VORTEX_XBOX_SDK_STDLIB_H
#define VORTEX_XBOX_SDK_STDLIB_H

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

void abort(void);
void *malloc(size_t size);
void free(void *ptr);

#ifdef __cplusplus
}
#endif

#endif /* VORTEX_XBOX_SDK_STDLIB_H */
