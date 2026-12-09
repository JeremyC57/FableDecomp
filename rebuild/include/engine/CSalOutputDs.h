#ifndef FABLE_CSALOUTPUTDS_H
#define FABLE_CSALOUTPUTDS_H
// GameCODA DirectSound software outputs: CSalOutputDs (retail vftable 0x012B8DF8) and CSalOutputDsReverb (0x012B8D98).
// Class, member and method names: GameCODA SDK 2.10 CODAApiDbg.lib Debug/SalOutputDs.obj / SalOutputDsReverb.obj CodeView and the
// Release objects' symbols (one source: the SDK; GameCODA is in no Fable PDB). Retail is an older fork of that library:
//  - CSalOutput has one more virtual, slot 4 (engine/CSalOutputKS.h declares it as the descriptive CreateReverbBuffer under
//    FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23), so this header needs that macro, as its siblings engine/CSalOutputMM.h and
//    engine/CSalOutputNull.h do. CSalOutputDsReverb overrides that slot (0x00C56D70); the SDK's CSalOutputDsReverb overrides CreateBuffer.
//  - Member order: retail has m_pDsBuffer first (+4), then m_pDs (+8), m_outputOffset (+0xC), m_outputBufferSize (+0x10),
//    m_outputFrameSize (+0x14); the SDK 2.10 CodeView has m_pDs +4, m_outputOffset +8, m_outputBufferSize +0xC, m_outputFrameSize +0x10,
//    m_pDsBuffer +0x14. Proven by the six bodies that are instruction-identical to the SDK's except for these displacements
//    (0x00C56F70 Create, 0x00C57010 Release, 0x00C57040 ReleaseBuffer, 0x00C57070 FrameIsReady, 0x00C570D0 FrameLock, 0x00C57110
//    FrameUnlock) and by the rows compiled on this header. Size 24 in both.
//  - GetMinBufferSamples is an in-class inline in the SDK (a COMDAT in both SDK objects); here it is declared only and row 0x00C56D50
//    defines it (retail has the one copy, slot 9 of both vftables).
// CSalOutput itself is declared in engine/CSalOutputKS.h, included unchanged.
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "rebuild_abi.h"
#include "engine/CSalOutputKS.h"
#include "engine/DSound3D.h"

// ---- Public Windows SDK declarations (dsound.h, DirectX 7 layout; objbase.h), no windows.h dependency ----
extern "C" {
 extern const GUID CLSID_DirectSound;          // 0x012AC6D4
 extern const GUID IID_IDirectSound;           // 0x012AC644
 extern const GUID IID_IDirectSound3DBuffer;   // 0x012AC5E4
 extern const GUID IID_IKsPropertySet;         // 0x012A9714
 __declspec(dllimport) long __stdcall CoInitializeEx(void* pvReserved, DWORD dwCoInit);                                       // IAT 0x0144063C
 __declspec(dllimport) long __stdcall CoCreateInstance(const GUID& rclsid, void* pUnkOuter, DWORD dwClsContext, const GUID& riid, void** ppv);   // IAT 0x01440640
 __declspec(dllimport) void __stdcall CoUninitialize();                                                                        // IAT 0x01440648
}
#define COINIT_MULTITHREADED        0x0
#define COINIT_APARTMENTTHREADED    0x2
#define CLSCTX_INPROC_SERVER        0x1
#define DSSCL_PRIORITY              0x00000002
#define DSBCAPS_LOCHARDWARE         0x00000004
#define DSBCAPS_CTRL3D              0x00000010
#define DSBCAPS_GLOBALFOCUS         0x00008000
#define DSBCAPS_GETCURRENTPOSITION2 0x00010000
#define DSBPLAY_LOOPING             0x00000001
#define DSBLOCK_ENTIREBUFFER        0x00000002
#define DS3DMODE_DISABLE            0x00000002
#define DS3D_IMMEDIATE              0x00000000
struct _DSCAPS; struct _DSBCAPS;
typedef struct _DSBUFFERDESC {                 // 0x14 bytes: the layout before DirectX 7 added guid3DAlgorithm (retail stores dwSize 0x14)
 DWORD dwSize, dwFlags, dwBufferBytes, dwReserved;
 WAVEFORMATEX* lpwfxFormat;
} DSBUFFERDESC;
struct IDirectSound; struct IDirectSoundBuffer;
struct IDirectSoundBuffer {                    // COM: __stdcall, `this` pushed
 virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
 virtual unsigned long __stdcall AddRef();
 virtual unsigned long __stdcall Release();
 virtual long __stdcall GetCaps(_DSBCAPS* pDSBufferCaps);
 virtual long __stdcall GetCurrentPosition(DWORD* pdwCurrentPlayCursor, DWORD* pdwCurrentWriteCursor);
 virtual long __stdcall GetFormat(WAVEFORMATEX* pwfxFormat, DWORD dwSizeAllocated, DWORD* pdwSizeWritten);
 virtual long __stdcall GetVolume(long* plVolume);
 virtual long __stdcall GetPan(long* plPan);
 virtual long __stdcall GetFrequency(DWORD* pdwFrequency);
 virtual long __stdcall GetStatus(DWORD* pdwStatus);
 virtual long __stdcall Initialize(IDirectSound* pDirectSound, const DSBUFFERDESC* pcDSBufferDesc);
 virtual long __stdcall Lock(DWORD dwOffset, DWORD dwBytes, void** ppvAudioPtr1, DWORD* pdwAudioBytes1, void** ppvAudioPtr2, DWORD* pdwAudioBytes2, DWORD dwFlags);
 virtual long __stdcall Play(DWORD dwReserved1, DWORD dwPriority, DWORD dwFlags);
 virtual long __stdcall SetCurrentPosition(DWORD dwNewPosition);
 virtual long __stdcall SetFormat(const WAVEFORMATEX* pcfxFormat);
 virtual long __stdcall SetVolume(long lVolume);
 virtual long __stdcall SetPan(long lPan);
 virtual long __stdcall SetFrequency(DWORD dwFrequency);
 virtual long __stdcall Stop();
 virtual long __stdcall Unlock(void* pvAudioPtr1, DWORD dwAudioBytes1, void* pvAudioPtr2, DWORD dwAudioBytes2);
 virtual long __stdcall Restore();
};
struct IDirectSound {                          // COM: __stdcall, `this` pushed
 virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
 virtual unsigned long __stdcall AddRef();
 virtual unsigned long __stdcall Release();
 virtual long __stdcall CreateSoundBuffer(const DSBUFFERDESC* pcDSBufferDesc, IDirectSoundBuffer** ppDSBuffer, void* pUnkOuter);
 virtual long __stdcall GetCaps(_DSCAPS* pDSCaps);
 virtual long __stdcall DuplicateSoundBuffer(IDirectSoundBuffer* pDSBufferOriginal, IDirectSoundBuffer** ppDSBufferDuplicate);
 virtual long __stdcall SetCooperativeLevel(HWND hwnd, DWORD dwLevel);
 virtual long __stdcall Compact();
 virtual long __stdcall GetSpeakerConfig(DWORD* pdwSpeakerConfig);
 virtual long __stdcall SetSpeakerConfig(DWORD dwSpeakerConfig);
 virtual long __stdcall Initialize(const GUID* pcGuidDevice);
};
struct IDirectSound3DBuffer {                  // COM: __stdcall, `this` pushed
 virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
 virtual unsigned long __stdcall AddRef();
 virtual unsigned long __stdcall Release();
 virtual long __stdcall GetAllParameters(DS3DBUFFER* pDs3dBuffer);
 virtual long __stdcall GetConeAngles(DWORD* pdwInsideConeAngle, DWORD* pdwOutsideConeAngle);
 virtual long __stdcall GetConeOrientation(D3DVECTOR* pvOrientation);
 virtual long __stdcall GetConeOutsideVolume(long* plConeOutsideVolume);
 virtual long __stdcall GetMaxDistance(D3DVALUE* pflMaxDistance);
 virtual long __stdcall GetMinDistance(D3DVALUE* pflMinDistance);
 virtual long __stdcall GetMode(DWORD* pdwMode);
 virtual long __stdcall GetPosition(D3DVECTOR* pvPosition);
 virtual long __stdcall GetVelocity(D3DVECTOR* pvVelocity);
 virtual long __stdcall SetAllParameters(const DS3DBUFFER* pcDs3dBuffer, DWORD dwApply);
 virtual long __stdcall SetConeAngles(DWORD dwInsideConeAngle, DWORD dwOutsideConeAngle, DWORD dwApply);
 virtual long __stdcall SetConeOrientation(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply);
 virtual long __stdcall SetConeOutsideVolume(long lConeOutsideVolume, DWORD dwApply);
 virtual long __stdcall SetMaxDistance(D3DVALUE flMaxDistance, DWORD dwApply);
 virtual long __stdcall SetMinDistance(D3DVALUE flMinDistance, DWORD dwApply);
 virtual long __stdcall SetMode(DWORD dwMode, DWORD dwApply);
 virtual long __stdcall SetPosition(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply);
 virtual long __stdcall SetVelocity(D3DVALUE x, D3DVALUE y, D3DVALUE z, DWORD dwApply);
};
struct IKsPropertySet {                        // COM: __stdcall, `this` pushed
 virtual long __stdcall QueryInterface(const GUID& riid, void** ppvObject);
 virtual unsigned long __stdcall AddRef();
 virtual unsigned long __stdcall Release();
 virtual long __stdcall Get(const GUID& rguidPropSet, unsigned long ulId, void* pInstanceData, unsigned long ulInstanceLength, void* pPropertyData, unsigned long ulDataLength, unsigned long* pulBytesReturned);
 virtual long __stdcall Set(const GUID& rguidPropSet, unsigned long ulId, void* pInstanceData, unsigned long ulInstanceLength, void* pPropertyData, unsigned long ulDataLength);
 virtual long __stdcall QuerySupport(const GUID& rguidPropSet, unsigned long ulId, unsigned long* pulTypeSupport);
};

// ---- GameCODA ----
class CSalOutputDs:public CSalOutput {
public:
 CSalOutputDs();
 virtual ~CSalOutputDs();
 virtual bool Create(const GUID*,HWND,bool);
 virtual void Release();
 virtual bool CreateBuffer(unsigned int,unsigned int);
 virtual void ReleaseBuffer();
 virtual bool FrameIsReady();
 virtual void* FrameLock();
 virtual void FrameUnlock(void*);
 virtual unsigned int GetMinBufferSamples()const;
protected:
 // Retail fork: three parameters (`ret 0Ch` at 0x00C57140; callers 0x00C57380 pass (channels, samples, false), 0x00C56D70 (1, samples, true))
 // and the buffer goes straight into m_pDsBuffer; the SDK 2.10 member is CreateDSBuffer(IDirectSoundBuffer*&, int, unsigned int, bool).
 // The channel count is compared unsigned in retail (`cmp edi,2 ; ja` at 0x00C571EA), so it is declared unsigned here (the SDK has int).
 bool CreateDSBuffer(unsigned int,unsigned int,bool);
 IDirectSoundBuffer* m_pDsBuffer;   // +0x04 (SDK 2.10: last member, +0x14)
 IDirectSound* m_pDs;               // +0x08
 unsigned int m_outputOffset;       // +0x0C
 unsigned int m_outputBufferSize;   // +0x10
 unsigned int m_outputFrameSize;    // +0x14
};
class CSalOutputDsReverb:public CSalOutputDs {
public:
 CSalOutputDsReverb();
 virtual ~CSalOutputDsReverb();
 // Retail-only override of CSalOutput slot 4 (descriptive slot name from engine/CSalOutputKS.h); the SDK 2.10 class overrides CreateBuffer.
 virtual bool CreateReverbBuffer(unsigned int);
};
FABLE_STATIC_ASSERT(sizeof(CSalOutputDs)==0x18);
FABLE_STATIC_ASSERT(sizeof(CSalOutputDsReverb)==0x18);
#endif
#endif
