/* Vortex Xbox SDK Bridge - winsockx.h (DECLARATION ONLY, unverified ABI subset). */
#ifndef VORTEX_XBOX_SDK_WINSOCKX_H
#define VORTEX_XBOX_SDK_WINSOCKX_H
#include "xtl.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef ULONG_PTR SOCKET;
#define INVALID_SOCKET ((SOCKET)~0)
#define SOCKET_ERROR (-1)
#define AF_INET 2
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define IPPROTO_TCP 6
#define IPPROTO_UDP 17
#define SOL_SOCKET 0xFFFF
#define SO_DEBUG 0x0001
#define SO_ACCEPTCONN 0x0002
#define SO_REUSEADDR 0x0004
#define SO_KEEPALIVE 0x0008
#define SO_DONTROUTE 0x0010
#define SO_BROADCAST 0x0020
#define SO_LINGER 0x0080
#define SO_OOBINLINE 0x0100
#define SO_SNDBUF 0x1001
#define SO_RCVBUF 0x1002
#define SO_SNDTIMEO 0x1005
#define SO_RCVTIMEO 0x1006
#define SO_ERROR 0x1007
#define SO_INSECURE 0x5801
#define TCP_NODELAY 0x0001
#define FIONBIO 0x8004667E
#define INADDR_NONE 0xFFFFFFFFUL
#define FD_SETSIZE 64
#define WSAEWOULDBLOCK 10035
#define WSAEINPROGRESS 10036
#define WSAEALREADY 10037
#define WSAENOTSOCK 10038
#define WSAECONNRESET 10054
#define WSAENOTCONN 10057
#define WSAETIMEDOUT 10060
#define WSAECONNREFUSED 10061
#define WSAEHOSTUNREACH 10065
#define WSAENETUNREACH 10051
#define WSAHOST_NOT_FOUND 11001
#define WSAEINTR 10004
#define WSAEINVAL 10022
#define WSAEISCONN 10056
#define WSAEBADF 10009
#define WSAEMSGSIZE 10040
#define WSAEMFILE 10024
#define WSAECANCELLED 10003
typedef unsigned short u_short;
typedef unsigned long u_long;
struct sockaddr { unsigned short sa_family; char sa_data[14]; };
struct sockaddr_in { short sin_family; unsigned short sin_port; struct in_addr sin_addr; char sin_zero[8]; };
struct timeval { long tv_sec; long tv_usec; };
typedef struct fd_set { unsigned int fd_count; SOCKET fd_array[FD_SETSIZE]; } fd_set;
typedef struct WSADATA { WORD wVersion; WORD wHighVersion; char szDescription[257]; char szSystemStatus[129]; unsigned short iMaxSockets; unsigned short iMaxUdpDg; char *lpVendorInfo; } WSADATA;
#define FD_ZERO(s) ((s)->fd_count = 0)
#define FD_SET(fd, s) do { if ((s)->fd_count < FD_SETSIZE) (s)->fd_array[(s)->fd_count++] = (fd); } while (0)
#define FD_ISSET(fd, s) (__extension__ ({ unsigned __vx_i; int __vx_r = 0; for (__vx_i = 0; __vx_i < (s)->fd_count; ++__vx_i) { if ((s)->fd_array[__vx_i] == (fd)) { __vx_r = 1; break; } } __vx_r; }))
#define FD_CLR(fd, s) (__extension__ ({ unsigned __vx_i; for (__vx_i = 0; __vx_i < (s)->fd_count; ++__vx_i) { if ((s)->fd_array[__vx_i] == (SOCKET)(fd)) { (s)->fd_array[__vx_i] = (s)->fd_array[--(s)->fd_count]; break; } } }))
unsigned short VX_DECLSPEC_IMPORT VX_STDCALL htons(unsigned short);
unsigned short VX_DECLSPEC_IMPORT VX_STDCALL ntohs(unsigned short);
unsigned long VX_DECLSPEC_IMPORT VX_STDCALL inet_addr(const char *);
int VX_DECLSPEC_IMPORT VX_STDCALL WSAStartup(WORD, WSADATA *);
int VX_DECLSPEC_IMPORT VX_STDCALL WSACleanup(void);
int VX_DECLSPEC_IMPORT VX_STDCALL WSAGetLastError(void);
void VX_DECLSPEC_IMPORT VX_STDCALL WSASetLastError(int);
SOCKET VX_DECLSPEC_IMPORT VX_STDCALL socket(int, int, int);
int VX_DECLSPEC_IMPORT VX_STDCALL closesocket(SOCKET);
int VX_DECLSPEC_IMPORT VX_STDCALL connect(SOCKET, const struct sockaddr *, int);
int VX_DECLSPEC_IMPORT VX_STDCALL bind(SOCKET, const struct sockaddr *, int);
int VX_DECLSPEC_IMPORT VX_STDCALL send(SOCKET, const char *, int, int);
int VX_DECLSPEC_IMPORT VX_STDCALL recv(SOCKET, char *, int, int);
int VX_DECLSPEC_IMPORT VX_STDCALL sendto(SOCKET, const char *, int, int, const struct sockaddr *, int);
int VX_DECLSPEC_IMPORT VX_STDCALL recvfrom(SOCKET, char *, int, int, struct sockaddr *, int *);
int VX_DECLSPEC_IMPORT VX_STDCALL shutdown(SOCKET, int);
int VX_DECLSPEC_IMPORT VX_STDCALL setsockopt(SOCKET, int, int, const char *, int);
int VX_DECLSPEC_IMPORT VX_STDCALL getsockopt(SOCKET, int, int, char *, int *);
int VX_DECLSPEC_IMPORT VX_STDCALL getsockname(SOCKET, struct sockaddr *, int *);
int VX_DECLSPEC_IMPORT VX_STDCALL getpeername(SOCKET, struct sockaddr *, int *);
int VX_DECLSPEC_IMPORT VX_STDCALL ioctlsocket(SOCKET, long, unsigned long *);
int VX_DECLSPEC_IMPORT VX_STDCALL select(int, fd_set *, fd_set *, fd_set *, const struct timeval *);
#ifdef __cplusplus
}
#endif
#endif
