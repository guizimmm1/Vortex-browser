/*
 * Vortex Xbox SDK Bridge - xtl.h compatibility header (DECLARATION ONLY)
 *
 * Provides types, macros and prototypes for the documented Xbox 360 / Win32
 * APIs that Vortex calls. It contains NO function bodies and NO kernel
 * implementation: every symbol here must be resolved at link time by the
 * licensed XEDK import libraries (xboxkrnl.lib, xapilib.lib, xam.lib, ...).
 *
 * Status: experimental, opt-in (compile_xbox.py --bridge-headers).
 * Struct layouts have NOT been verified against a licensed XEDK. Do not use
 * this header to replace XEDK headers in the final VelaBrowser.xex build until
 * the layouts are compared with the licensed SDK.
 */
#ifndef VORTEX_XBOX_SDK_XTL_H
#define VORTEX_XBOX_SDK_XTL_H

/* Pull the target CRT headers (licensed XDK string.h/stdlib.h) when present.
 * The compile probe without a CRT still parses this header. */
#include "xconfig.h"
#include "ppcintrinsics.h"

#if defined(__has_include)
#  if __has_include(<string.h>)
#    include <string.h>
#  endif
#  if __has_include(<stdlib.h>)
#    include <stdlib.h>
#  endif
#endif

#ifdef __cplusplus
extern "C" {
#endif

#ifdef _WIN32
#define VX_STDCALL __stdcall
#define VX_DECLSPEC_IMPORT __declspec(dllimport)
#define WINAPI __stdcall
#else
#define VX_STDCALL
#define VX_DECLSPEC_IMPORT
#define WINAPI
#endif

typedef int BOOL;
typedef unsigned char BYTE;
typedef unsigned short WORD;
typedef unsigned short USHORT;
typedef unsigned long DWORD;          /* 32-bit on Xbox 360 (LLP64-like model) */
typedef unsigned long ULONG;
typedef long LONG;
typedef long long LONG64;
typedef int INT;
typedef unsigned int UINT;
typedef long HRESULT;
typedef void VOID;
typedef void *PVOID;
typedef void *HANDLE;
typedef char CHAR;
typedef unsigned short WCHAR;
typedef CHAR *LPSTR;
typedef CHAR *PCHAR;
typedef CHAR *PSTR;
typedef unsigned char *PUCHAR;
typedef const CHAR *LPCSTR;
typedef WCHAR *LPWSTR;
typedef const WCHAR *LPCWSTR;
typedef PVOID LPVOID;
typedef DWORD *LPDWORD;
typedef unsigned long long ULONGLONG;
typedef long long LONGLONG;
typedef unsigned long SIZE_T;
typedef unsigned long ULONG_PTR;
typedef unsigned long DWORD_PTR;
typedef unsigned long uintptr_t;
#define MAXULONG_PTR ((ULONG_PTR)-1) /* XPhysicalAlloc: any physical address */

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
#ifndef NULL
#define NULL ((void *)0)
#endif
#ifndef INFINITE
#define INFINITE 0xFFFFFFFFUL
#endif
#define INVALID_HANDLE_VALUE ((HANDLE)(long)-1)
#define INVALID_SET_FILE_POINTER ((DWORD)-1)

#define S_OK ((HRESULT)0)
#define E_FAIL ((HRESULT)0x80004005L)
#define SUCCEEDED(hr) (((HRESULT)(hr)) >= 0)
#define FAILED(hr) (((HRESULT)(hr)) < 0)

#define NO_ERROR 0
#define ERROR_SUCCESS 0
#define ERROR_FILE_NOT_FOUND 2
#define ERROR_PATH_NOT_FOUND 3
#define ERROR_INSUFFICIENT_BUFFER 122
#define ERROR_ALREADY_EXISTS 183
#define ERROR_IO_PENDING 997
#define ERROR_CANCELLED 1223

#define GENERIC_READ 0x80000000UL
#define GENERIC_WRITE 0x40000000UL
#define FILE_SHARE_READ 1
#define FILE_SHARE_WRITE 2
#define CREATE_NEW 1
#define CREATE_ALWAYS 2
#define OPEN_EXISTING 3
#define OPEN_ALWAYS 4
#define TRUNCATE_EXISTING 5
#define FILE_ATTRIBUTE_READONLY 0x01
#define FILE_ATTRIBUTE_DIRECTORY 0x10
#define FILE_ATTRIBUTE_NORMAL 0x80
#define FILE_END 2
#define FILE_BEGIN 0
#define FILE_CURRENT 1
#define MEM_COMMIT 0x1000
#define MEM_RESERVE 0x2000
#define MEM_DECOMMIT 0x4000
#define MEM_RELEASE 0x8000
#define PAGE_NOACCESS 0x01
#define PAGE_READONLY 0x02
#define PAGE_READWRITE 0x04
#define PAGE_EXECUTE_READ 0x20
#define PAGE_EXECUTE_READWRITE 0x40
#define PAGE_EXECUTE_WRITECOPY 0x80
#define CREATE_SUSPENDED 0x00000004
#define WAIT_OBJECT_0 0x00000000UL
#define WAIT_TIMEOUT 0x00000102UL
#define TLS_OUT_OF_INDEXES ((DWORD)0xFFFFFFFF)
#define CP_UTF8 65001
#define MOVEFILE_REPLACE_EXISTING 0x1
#define MAX_PATH 260

/* MSVC / XDK CRT compatibility entry points used by Vortex sources. */
int VX_STDCALL _snprintf(char *, SIZE_T, const char *, ...);
int VX_STDCALL _vsnprintf(char *, SIZE_T, const char *, void *);
int VX_STDCALL _vscprintf(const char *, void *);
int VX_STDCALL sprintf_s(char *, SIZE_T, const char *, ...);
int VX_STDCALL _stricmp(const char *, const char *);
long long VX_STDCALL _strtoi64(const char *, char **, int);
unsigned long long VX_STDCALL _strtoui64(const char *, char **, int);
void *VX_STDCALL _aligned_malloc(SIZE_T, SIZE_T);
void VX_STDCALL _aligned_free(void *);
int VX_STDCALL _heapmin(void);

typedef struct _FILETIME { DWORD dwLowDateTime; DWORD dwHighDateTime; } FILETIME, *PFILETIME, *LPFILETIME;
typedef struct _SYSTEMTIME {
    WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds;
} SYSTEMTIME, *LPSYSTEMTIME;
typedef union _LARGE_INTEGER {
    struct { DWORD LowPart; LONG HighPart; } u;
    long long QuadPart;
} LARGE_INTEGER, *PLARGE_INTEGER;

/* Opaque synchronization object placeholder. Size is ABI-relevant and must be
 * checked against the licensed XDK before production use. */
typedef struct _RTL_CRITICAL_SECTION {
    PVOID DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    ULONG SpinCount;
} CRITICAL_SECTION, *PCRITICAL_SECTION, *LPCRITICAL_SECTION;

typedef struct _OVERLAPPED {
    ULONG Internal;
    ULONG InternalHigh;
    DWORD Offset;
    DWORD OffsetHigh;
    HANDLE hEvent;
} OVERLAPPED, *LPOVERLAPPED;

typedef struct _XOVERLAPPED {
    ULONG InternalLow;
    ULONG InternalHigh;
    DWORD Offset;
    DWORD OffsetHigh;
    HANDLE hEvent;
    DWORD InternalContext;
    DWORD dwExtendedError;
} XOVERLAPPED, *PXOVERLAPPED;

typedef struct _WIN32_FIND_DATAA {
    DWORD dwFileAttributes;
    FILETIME ftCreationTime;
    FILETIME ftLastAccessTime;
    FILETIME ftLastWriteTime;
    DWORD nFileSizeHigh;
    DWORD nFileSizeLow;
    CHAR cFileName[260];
    CHAR cAlternateFileName[14];
} WIN32_FIND_DATAA, *LPWIN32_FIND_DATAA;

typedef struct _MEMORYSTATUS {
    DWORD dwLength;
    DWORD dwMemoryLoad;
    SIZE_T dwTotalPhys;
    SIZE_T dwAvailPhys;
    SIZE_T dwTotalPageFile;
    SIZE_T dwAvailPageFile;
    SIZE_T dwTotalVirtual;
    SIZE_T dwAvailVirtual;
} MEMORYSTATUS, *LPMEMORYSTATUS;

typedef HANDLE HCRYPTPROV; /* not used by the bridge */
#ifndef VX_IN_ADDR_DEFINED
#define VX_IN_ADDR_DEFINED
struct in_addr { ULONG s_addr; };
#endif



#ifndef MAKEWORD
#define MAKEWORD(a, b) ((WORD)(((BYTE)((DWORD)(a) & 0xFF)) | ((WORD)((BYTE)((DWORD)(b) & 0xFF))) << 8))
#endif

#ifndef ZeroMemory
#define ZeroMemory(p, n) memset((p), 0, (n))
#endif
#ifndef SecureZeroMemory
#define SecureZeroMemory(p, n) memset((p), 0, (n))
#endif
#ifndef MemoryBarrier
#define MemoryBarrier() do { AcquireLockBarrier(); ReleaseLockBarrier(); } while (0)
#endif

/* ---- Debug ---- */
void VX_DECLSPEC_IMPORT VX_STDCALL OutputDebugStringA(LPCSTR);
void VX_DECLSPEC_IMPORT VX_STDCALL DebugBreak(void);

/* ---- Error ---- */
DWORD VX_DECLSPEC_IMPORT VX_STDCALL GetLastError(void);
void VX_DECLSPEC_IMPORT VX_STDCALL SetLastError(DWORD);

/* ---- Memory ---- */
PVOID VX_DECLSPEC_IMPORT VX_STDCALL VirtualAlloc(PVOID, DWORD, DWORD, DWORD);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL VirtualFree(PVOID, DWORD, DWORD);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL VirtualProtect(PVOID, DWORD, DWORD, DWORD *);
PVOID VX_DECLSPEC_IMPORT VX_STDCALL XPhysicalAlloc(DWORD, DWORD, DWORD, DWORD);
VOID VX_DECLSPEC_IMPORT VX_STDCALL XPhysicalFree(PVOID);
void VX_DECLSPEC_IMPORT VX_STDCALL GlobalMemoryStatus(MEMORYSTATUS *);

/* ---- Threads and synchronization ---- */
HANDLE VX_DECLSPEC_IMPORT VX_STDCALL CreateThread(void *, DWORD, DWORD (VX_STDCALL *)(PVOID), PVOID, DWORD, DWORD *);
HANDLE VX_DECLSPEC_IMPORT VX_STDCALL GetCurrentThread(void);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL GetCurrentThreadId(void);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL GetThreadTimes(HANDLE, FILETIME *, FILETIME *, FILETIME *, FILETIME *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL SuspendThread(HANDLE);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL ResumeThread(HANDLE);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL Sleep(DWORD);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL CloseHandle(HANDLE);
HANDLE VX_DECLSPEC_IMPORT VX_STDCALL CreateEventA(void *, BOOL, BOOL, LPCSTR);
#define CreateEvent CreateEventA
BOOL VX_DECLSPEC_IMPORT VX_STDCALL SetEvent(HANDLE);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL ResetEvent(HANDLE);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL WaitForSingleObject(HANDLE, DWORD);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL WaitForMultipleObjects(DWORD, const HANDLE *, BOOL, DWORD);
void VX_DECLSPEC_IMPORT VX_STDCALL InitializeCriticalSection(CRITICAL_SECTION *);
void VX_DECLSPEC_IMPORT VX_STDCALL EnterCriticalSection(CRITICAL_SECTION *);
void VX_DECLSPEC_IMPORT VX_STDCALL LeaveCriticalSection(CRITICAL_SECTION *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL TryEnterCriticalSection(CRITICAL_SECTION *);
void VX_DECLSPEC_IMPORT VX_STDCALL DeleteCriticalSection(CRITICAL_SECTION *);
void VX_DECLSPEC_IMPORT VX_STDCALL AcquireLockBarrier(void);
void VX_DECLSPEC_IMPORT VX_STDCALL ReleaseLockBarrier(void);
LONG VX_DECLSPEC_IMPORT VX_STDCALL InterlockedIncrement(volatile LONG *);
LONG VX_DECLSPEC_IMPORT VX_STDCALL InterlockedDecrement(volatile LONG *);
LONG VX_DECLSPEC_IMPORT VX_STDCALL InterlockedExchange(volatile LONG *, LONG);
LONG VX_DECLSPEC_IMPORT VX_STDCALL InterlockedExchangeAdd(volatile LONG *, LONG);
LONG VX_DECLSPEC_IMPORT VX_STDCALL InterlockedCompareExchange(volatile LONG *, LONG, LONG);
long long VX_DECLSPEC_IMPORT VX_STDCALL InterlockedExchange64(volatile long long *, long long);
long long VX_DECLSPEC_IMPORT VX_STDCALL InterlockedCompareExchange64(volatile long long *, long long, long long);
long long VX_DECLSPEC_IMPORT VX_STDCALL InterlockedExchangeAdd64(volatile long long *, long long);
long long VX_DECLSPEC_IMPORT VX_STDCALL InterlockedAnd64(volatile long long *, long long);
long long VX_DECLSPEC_IMPORT VX_STDCALL InterlockedOr64(volatile long long *, long long);
long long VX_DECLSPEC_IMPORT VX_STDCALL InterlockedXor64(volatile long long *, long long);
PVOID VX_DECLSPEC_IMPORT VX_STDCALL InterlockedCompareExchangePointer(PVOID volatile *, PVOID, PVOID);
PVOID VX_DECLSPEC_IMPORT VX_STDCALL InterlockedExchangePointer(PVOID volatile *, PVOID);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL XSetThreadProcessor(HANDLE, DWORD);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL TlsAlloc(void);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL TlsFree(DWORD);
LPVOID VX_DECLSPEC_IMPORT VX_STDCALL TlsGetValue(DWORD);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL TlsSetValue(DWORD, LPVOID);

/* ---- Time ---- */
DWORD VX_DECLSPEC_IMPORT VX_STDCALL GetTickCount(void);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL QueryPerformanceCounter(long long *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL QueryPerformanceFrequency(long long *);
void VX_DECLSPEC_IMPORT VX_STDCALL GetSystemTimeAsFileTime(FILETIME *);
void VX_DECLSPEC_IMPORT VX_STDCALL GetLocalTime(SYSTEMTIME *);
void VX_DECLSPEC_IMPORT VX_STDCALL GetSystemTime(SYSTEMTIME *);

/* ---- File system ---- */
HANDLE VX_DECLSPEC_IMPORT VX_STDCALL CreateFileA(LPCSTR, DWORD, DWORD, void *, DWORD, DWORD, HANDLE);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL ReadFile(HANDLE, PVOID, DWORD, DWORD *, void *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL WriteFile(HANDLE, const void *, DWORD, DWORD *, void *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL SetFilePointer(HANDLE, LONG, LONG *, DWORD);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL GetFileSize(HANDLE, DWORD *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL GetFileSizeEx(HANDLE, LONGLONG *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL SetEndOfFile(HANDLE);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL FlushFileBuffers(HANDLE);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL CreateDirectoryA(LPCSTR, void *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL DeleteFileA(LPCSTR);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL MoveFileA(LPCSTR, LPCSTR);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL MoveFileExA(LPCSTR, LPCSTR, DWORD);
#define MoveFileEx MoveFileExA
BOOL VX_DECLSPEC_IMPORT VX_STDCALL RemoveDirectoryA(LPCSTR);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL GetFileAttributesA(LPCSTR);
HANDLE VX_DECLSPEC_IMPORT VX_STDCALL FindFirstFileA(LPCSTR, WIN32_FIND_DATAA *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL FindNextFileA(HANDLE, WIN32_FIND_DATAA *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL FindClose(HANDLE);

/* ---- Locale / text / XUI / system ---- */
int VX_DECLSPEC_IMPORT VX_STDCALL MultiByteToWideChar(UINT, DWORD, LPCSTR, int, LPWSTR, int);
int VX_DECLSPEC_IMPORT VX_STDCALL WideCharToMultiByte(UINT, DWORD, LPCWSTR, int, LPSTR, int, LPCSTR, BOOL *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XGetLanguage(void);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XGetLocale(void);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XShowKeyboardUI(DWORD, DWORD, LPCWSTR, LPCWSTR, LPCWSTR, LPWSTR, DWORD, void *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL XGetOverlappedResult(void *, DWORD *, BOOL);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL XHasOverlappedIoCompleted(void *);
BOOL VX_DECLSPEC_IMPORT VX_STDCALL XCancelOverlapped(void *);
void VX_DECLSPEC_IMPORT VX_STDCALL XLaunchNewImage(LPCSTR, PVOID);

/* ---- XEX ---- */
BOOL VX_DECLSPEC_IMPORT VX_STDCALL XexCheckExecutablePrivilege(DWORD);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XexGetModuleHandle(LPCSTR, PVOID *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XexGetProcedureAddress(HANDLE, DWORD, PVOID *);


/* ---- XInput ---- */
#define XINPUT_GAMEPAD_DPAD_UP 0x0001
#define XINPUT_GAMEPAD_DPAD_DOWN 0x0002
#define XINPUT_GAMEPAD_DPAD_LEFT 0x0004
#define XINPUT_GAMEPAD_DPAD_RIGHT 0x0008
#define XINPUT_GAMEPAD_START 0x0010
#define XINPUT_GAMEPAD_BACK 0x0020
#define XINPUT_GAMEPAD_LEFT_THUMB 0x0040
#define XINPUT_GAMEPAD_RIGHT_THUMB 0x0080
#define XINPUT_GAMEPAD_LEFT_SHOULDER 0x0100
#define XINPUT_GAMEPAD_RIGHT_SHOULDER 0x0200
#define XINPUT_GAMEPAD_A 0x1000
#define XINPUT_GAMEPAD_B 0x2000
#define XINPUT_GAMEPAD_X 0x4000
#define XINPUT_GAMEPAD_Y 0x8000
#define XINPUT_FLAG_GAMEPAD 0x00000001
#define XINPUT_CAPS_VOICE_SUPPORTED 0x0004
typedef struct _XINPUT_GAMEPAD {
    WORD wButtons;
    BYTE bLeftTrigger;
    BYTE bRightTrigger;
    short sThumbLX;
    short sThumbLY;
    short sThumbRX;
    short sThumbRY;
} XINPUT_GAMEPAD;
typedef struct _XINPUT_STATE {
    DWORD dwPacketNumber;
    XINPUT_GAMEPAD Gamepad;
} XINPUT_STATE;
typedef struct _XINPUT_VIBRATION { WORD wLeftMotorSpeed; WORD wRightMotorSpeed; } XINPUT_VIBRATION;
typedef struct _XINPUT_CAPABILITIES {
    BYTE Type;
    BYTE SubType;
    WORD Flags;
    XINPUT_GAMEPAD Gamepad;
    XINPUT_VIBRATION Vibration;
} XINPUT_CAPABILITIES;
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XInputGetState(DWORD, XINPUT_STATE *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XInputSetState(DWORD, XINPUT_VIBRATION *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XInputGetCapabilities(DWORD, DWORD, XINPUT_CAPABILITIES *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XInputGetEnabled(void);

/* ---- XNet ---- */
#define XNET_STARTUP_BYPASS_SECURITY 1
typedef struct _XNetStartupParams {
    BYTE cfgSizeOfStruct;
    BYTE cfgFlags;
    BYTE cfgSockMaxDGramSockets;
    BYTE cfgSockMaxStreamSockets;
    BYTE cfgSockMaxDGramSocketsAllowed;
    BYTE cfgSockMaxStreamSocketsAllowed;
    BYTE cfgSockDefaultRecvBufsizeInK;
    BYTE cfgSockDefaultSendBufsizeInK;
    BYTE cfgSockDefaultRecvBufsizeInKCli;
    BYTE cfgSockDefaultSendBufsizeInKCli;
    BYTE pad[6];
} XNetStartupParams;
typedef struct _XNADDR {
    ULONG ina;
    ULONG inaOnline;
    WORD wPortOnline;
    BYTE abEnet[6];
    BYTE abOnline[20];
} XNADDR, *PXNADDR;
typedef struct _XNDNS {
    LONG iStatus;
    ULONG cina;
    struct in_addr aina[8];
} XNDNS, *PXNDNS;
typedef struct _XNKID { BYTE ab[8]; } XNKID;
typedef struct _XNKEY { BYTE ab[16]; } XNKEY;
typedef struct _XSESSION_INFO { XNKID sessionID; XNKEY keyExchangeKey; XNADDR hostAddress; } XSESSION_INFO;
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XNetStartup(XNetStartupParams *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XNetCleanup(void);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XNetGetEthernetLinkStatus(void);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XNetGetTitleXnAddr(XNADDR *);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XNetDnsLookup(LPCSTR, HANDLE, XNDNS **);
DWORD VX_DECLSPEC_IMPORT VX_STDCALL XNetDnsRelease(XNDNS *);
void VX_DECLSPEC_IMPORT VX_STDCALL XNetRandom(BYTE *, UINT);

#ifdef __cplusplus
}
#endif
#endif /* VORTEX_XBOX_SDK_XTL_H */
