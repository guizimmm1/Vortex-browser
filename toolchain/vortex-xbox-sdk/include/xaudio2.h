/* Vortex Xbox SDK Bridge - xaudio2.h (DECLARATION ONLY, unverified ABI subset). */
#ifndef VORTEX_XBOX_SDK_XAUDIO2_H
#define VORTEX_XBOX_SDK_XAUDIO2_H
#include "xtl.h"
#ifdef __cplusplus
typedef struct IXAudio2 IXAudio2;
typedef struct IXAudio2MasteringVoice IXAudio2MasteringVoice;
typedef struct IXAudio2SourceVoice IXAudio2SourceVoice;
typedef struct XAUDIO2_VOICE_DETAILS { UINT CreationFlags; UINT InputChannels; UINT InputSampleRate; } XAUDIO2_VOICE_DETAILS;
typedef struct XAUDIO2_VOICE_STATE { void *pCurrentBufferContext; UINT BuffersQueued; unsigned long long SamplesPlayed; } XAUDIO2_VOICE_STATE;
typedef struct XAUDIO2_BUFFER {
    UINT Flags; UINT AudioBytes; const BYTE *pAudioData;
    UINT PlayBegin; UINT PlayLength; UINT LoopBegin; UINT LoopLength; UINT LoopCount;
    void *pContext;
} XAUDIO2_BUFFER;
typedef struct XAUDIO2_VOICE_SENDS { UINT OutputCount; void *pOutputVoices; } XAUDIO2_VOICE_SENDS;
typedef struct XAUDIO2_EFFECT_CHAIN { UINT EffectCount; void *pEffectDescriptors; } XAUDIO2_EFFECT_CHAIN;
typedef struct WAVEFORMATEX_UNUSED { WORD wFormatTag; WORD nChannels; DWORD nSamplesPerSec; DWORD nAvgBytesPerSec; WORD nBlockAlign; WORD wBitsPerSample; WORD cbSize; } WAVEFORMATEX;
typedef struct XAUDIO2_DEVICE_DETAILS_UNUSED { WCHAR DeviceName[256]; WCHAR DeviceNameBase[256]; DWORD DeviceID; void *pDisplayName; } XAUDIO2_DEVICE_DETAILS;
#define XAUDIO2_DEFAULT_PROCESSOR 0x00000000
#ifndef WAVE_FORMAT_PCM
#define WAVE_FORMAT_PCM 1
#endif

/* COM interfaces: ONLY virtual declarations. No implementation is supplied. */
struct IXAudio2MasteringVoice {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual void VX_STDCALL GetVoiceDetails(XAUDIO2_VOICE_DETAILS *) = 0;
    virtual HRESULT VX_STDCALL SetOutputVoices(const XAUDIO2_VOICE_SENDS *) = 0;
    virtual HRESULT VX_STDCALL SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual HRESULT VX_STDCALL EnableEffect(UINT, UINT, DWORD) = 0;
    virtual HRESULT VX_STDCALL DisableEffect(UINT, UINT) = 0;
    virtual void VX_STDCALL GetEffectState(UINT, BOOL *) = 0;
    virtual HRESULT VX_STDCALL SetEffectParameters(UINT, const void *, DWORD, UINT, DWORD) = 0;
    virtual HRESULT VX_STDCALL GetEffectParameters(UINT, void *, DWORD) = 0;
    virtual HRESULT VX_STDCALL SetVolume(float Volume) = 0;
    virtual void VX_STDCALL GetVolume(float *) = 0;
    virtual HRESULT VX_STDCALL SetChannelVolumes(UINT, const float *, UINT) = 0;
    virtual void VX_STDCALL GetChannelVolumes(UINT, float *) = 0;
    virtual HRESULT VX_STDCALL SetOutputMatrix(UINT, UINT, UINT, const float *, UINT) = 0;
    virtual void VX_STDCALL GetOutputMatrix(UINT, UINT, UINT, float *) = 0;
    virtual void VX_STDCALL DestroyVoice(void) = 0;
};
struct IXAudio2SourceVoice {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual void VX_STDCALL GetVoiceDetails(XAUDIO2_VOICE_DETAILS *) = 0;
    virtual HRESULT VX_STDCALL SetOutputVoices(const XAUDIO2_VOICE_SENDS *) = 0;
    virtual HRESULT VX_STDCALL SetEffectChain(const XAUDIO2_EFFECT_CHAIN *) = 0;
    virtual HRESULT VX_STDCALL EnableEffect(UINT, UINT, DWORD) = 0;
    virtual HRESULT VX_STDCALL DisableEffect(UINT, UINT) = 0;
    virtual void VX_STDCALL GetEffectState(UINT, BOOL *) = 0;
    virtual HRESULT VX_STDCALL SetEffectParameters(UINT, const void *, DWORD, UINT, DWORD) = 0;
    virtual HRESULT VX_STDCALL GetEffectParameters(UINT, void *, DWORD) = 0;
    virtual HRESULT VX_STDCALL SetVolume(float Volume) = 0;
    virtual void VX_STDCALL GetVolume(float *) = 0;
    virtual HRESULT VX_STDCALL SetChannelVolumes(UINT, const float *, UINT) = 0;
    virtual void VX_STDCALL GetChannelVolumes(UINT, float *) = 0;
    virtual HRESULT VX_STDCALL SetOutputMatrix(UINT, UINT, UINT, const float *, UINT) = 0;
    virtual void VX_STDCALL GetOutputMatrix(UINT, UINT, UINT, float *) = 0;
    virtual void VX_STDCALL DestroyVoice(void) = 0;
    virtual HRESULT VX_STDCALL Start(UINT Flags = 0, DWORD OperationSet = 0) = 0;
    virtual HRESULT VX_STDCALL Stop(UINT Flags = 0, DWORD OperationSet = 0) = 0;
    virtual HRESULT VX_STDCALL SubmitSourceBuffer(const XAUDIO2_BUFFER *) = 0;
    virtual HRESULT VX_STDCALL FlushSourceBuffers(void) = 0;
    virtual HRESULT VX_STDCALL Discontinuity(void) = 0;
    virtual HRESULT VX_STDCALL ExitLoop(UINT) = 0;
    virtual void VX_STDCALL GetState(XAUDIO2_VOICE_STATE *, DWORD Flags = 0) = 0;
    virtual HRESULT VX_STDCALL SetFrequencyRatio(float Ratio, UINT OperationSet = 0) = 0;
    virtual void VX_STDCALL GetFrequencyRatio(float *) = 0;
    virtual HRESULT VX_STDCALL SetSourceSampleRate(UINT) = 0;
};
struct IXAudio2 {
    virtual HRESULT VX_STDCALL QueryInterface(const void *, void **) = 0;
    virtual ULONG VX_STDCALL AddRef(void) = 0;
    virtual ULONG VX_STDCALL Release(void) = 0;
    virtual UINT VX_STDCALL GetDeviceCount(void) = 0;
    virtual HRESULT VX_STDCALL GetDeviceDetails(UINT, XAUDIO2_DEVICE_DETAILS *) = 0;
    virtual HRESULT VX_STDCALL Initialize(UINT, DWORD) = 0;
    virtual HRESULT VX_STDCALL RegisterForCallbacks(void *) = 0;
    virtual void VX_STDCALL UnregisterForCallbacks(void *) = 0;
    virtual HRESULT VX_STDCALL CreateSourceVoice(IXAudio2SourceVoice **ppSourceVoice, const WAVEFORMATEX *pSourceFormat, UINT Flags = 0, float MaxFrequencyRatio = 2.0f, void *pCallback = 0, const XAUDIO2_VOICE_SENDS *pSendList = 0, const XAUDIO2_EFFECT_CHAIN *pEffectChain = 0) = 0;
    virtual HRESULT VX_STDCALL CreateSubmixVoice(void **ppSubmixVoice, UINT InputChannels, UINT InputSampleRate, UINT Flags = 0, UINT ProcessingStage = 0, const XAUDIO2_VOICE_SENDS *pSendList = 0, const XAUDIO2_EFFECT_CHAIN *pEffectChain = 0) = 0;
    virtual HRESULT VX_STDCALL CreateMasteringVoice(IXAudio2MasteringVoice **ppMasteringVoice, UINT InputChannels = 0, UINT InputSampleRate = 0, UINT Flags = 0, UINT DeviceIndex = 0, const void *pEffectChain = 0) = 0;
    virtual HRESULT VX_STDCALL StartEngine(void) = 0;
    virtual void VX_STDCALL StopEngine(void) = 0;
    virtual HRESULT VX_STDCALL CommitChanges(DWORD) = 0;
    virtual HRESULT VX_STDCALL GetPerformanceData(void *) = 0;
    virtual void VX_STDCALL SetDebugConfiguration(const void *, void *) = 0;
};
extern "C" HRESULT VX_DECLSPEC_IMPORT VX_STDCALL XAudio2Create(IXAudio2 **ppXAudio2, UINT Flags, UINT XAudio2Processor);
#endif
#endif
