// Retail opt-in (Codex pass20): SDK CodeView and native00c3d470; PROCESS branch only, default preserved.
#ifndef FABLE_CCODASOURCE_H
#define FABLE_CCODASOURCE_H
#include "engine/CODA_PlatformTypes.h"
#include "engine/CCodaObject.h"
#include "engine/CCodaBufferQueue.h"
// Layout: native+0c caps,+10 status,+50 voice,+54 queue,+78 buffer;
// SDK release object agrees, debug adds only the base diagnostic word.
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
typedef void (FABLE_STDCALL *CDATACALLBACK)(void*, const _CBUFFERDESC*, int);
    typedef void (FABLE_STDCALL *CBUFFERCALLBACK)(void*, void*, const _CBUFFERDESC*, void**);
#endif
class CCoda3DSource;
#ifdef FABLE_RETAIL_CCODASOURCE_EAX
struct _GUID;
#endif
#if defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) || defined(FABLE_RETAIL_CCODACONTEXT_CREATE2D)
class CCoda2DSource;
#endif
class CCodaSource:public CCodaObject {
#ifdef FABLE_RETAIL_CCODASOURCE_SETNOTPLAYING
// Retail opt-in (CX1_CODASNP_1; default off, add-only): SDK 2.10 CODAApi.lib CodaSource.obj members of CCodaSource (no PDB set names
// GameCODA): SetBuffer ?SetBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@@Z (nodup, 170 bytes; retail 0x00C43E20), the private
// SetNotPlaying (nodup, 160; 0x00C436C0), CanPlayRemote (nodup, 61; 0x00C43530, also inlined by CanPlayBuffer) and CanPlayBuffer
// (nodup, 176; 0x00C43D30); access letters from the SDK symbols.
public:
 // SDK 2.10 inline accessors. IsMixing / IsVoiceOwned: CODAApiDbg.lib COMDATs ?IsMixing@CCodaSource@@QBE_NXZ / ?IsVoiceOwned@CCodaSource@@QBE_NXZ
 // (the status word masked with 0x200 / 0x20000 and converted to bool, `and ; neg ; sbb ; neg`). IsStereoFilter / IsFilter: CODAApi.lib
 // CodaSource.obj pick-any COMDATs ?IsStereoFilter@CCodaSource@@QBE_NXZ (9 bytes; the landed PASS29 text, which emits the same bytes)
 // and ?IsFilter@CCodaSource@@QBE_NXZ (29 bytes: the stereo bit, then the LP and EQ filter pointers of the parameter block).
 bool IsMixing() const { return (bool)(m_ffStatus & 0x200); }
 bool IsVoiceOwned() const { return (bool)(m_ffStatus & 0x20000); }
#ifndef FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
 bool IsStereoFilter() const { return (m_ffStatus & 0x10000) != 0; }
#endif
 bool IsFilter() const { return IsStereoFilter() || m_Params.pLPFilter != 0 || m_Params.pEQFilter != 0; }
 bool SetBuffer(CSalBuffer* pBuffer);
private:
 void SetNotPlaying();
 bool CanPlayRemote();
 bool CanPlayBuffer(CSalBuffer* pBuffer);
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_SALBASEVOICE_FRIEND
 // Retail opt-in (NFB24, row 0x00C596E0). Inferred: the native CSalBaseVoice::Create reads the private m_pEAXSource directly
 // (0x00C596F0 `mov eax,[eax+0F4h]` on the source pointer, no accessor call; the SDK 2.10 body has no such read and names no accessor);
 // friendship keeps the proven member access without inventing an accessor name (the CSalBuffer.h CSalOpenALVoice precedent).
 friend class CSalBaseVoice;
#endif
public:
#ifdef FABLE_RETAIL_CCODACONTEXT_CREATE3D
 CCodaSource();
#endif
#ifdef FABLE_RETAIL_CSALSW2D_CALCPARAMS_PASS29
 bool IsStereoFilter() const { return (m_ffStatus & 0x10000) != 0; }
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_INLINE_DTOR
 // Retail opt-in (CX1_CODASRC_1, row 0x00C3CF40): the GameCODA SDK 2.10 inline destructor (CODAApi.lib emits ??1CCodaSource@@UAE@XZ only
 // as pick-any COMDATs, selection 2, in CodaContext.obj / Coda2DSource.obj, and inlines it into ??_GCCodaSource in CodaSource.obj): it
 // calls Release (needs FABLE_RETAIL_PASS22_CCODA3D_CREATE) and the queue member's inline destructor runs after it (needs
 // FABLE_RETAIL_CCODABUFFERQUEUE_SDK). Native 0x00C3CF40 is the out-of-line copy. Add-only: the default branch keeps the declaration.
 virtual ~CCodaSource() { Release(); }
#else
 virtual ~CCodaSource();
#endif
#ifndef FABLE_RETAIL_CCODACONTEXT_PROCESS
 #ifndef FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
 #ifndef FABLE_RETAIL_PASS22_CCODA3D_CREATE
 virtual bool IsSource()const;
 #endif
 #if defined(FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE) || defined(FABLE_RETAIL_PASS22_CCODA3D_CREATE)
 CCoda3DSource* Get3D()const;
 #endif
 #else
 public:
 const CODASOURCE& GetParams()const{return m_Params;}
 bool IsLooping()const{return (m_ffStatus & 0x100)!=0;}
 CCoda3DSource* Get3D()const;
 CCoda2DSource* Get2D()const{return Is3D()?0:(CCoda2DSource*)this;}
 #endif
#else
 void Process(CREFTIME);
 bool IsPlaying()const{return (m_ffStatus&0x217)!=0;}
 CCoda3DSource* Get3D()const;
#endif
#if defined(FABLE_RETAIL_CCODACONTEXT_CREATE2D) && (!defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) || defined(FABLE_RETAIL_CCODACONTEXT_PROCESS))
 // Retail opt-in (Codex pass22): original const Get2D identity and native Is3D query.
 CCoda2DSource* Get2D()const;
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_INLINE_QUERIES
 // Retail opt-in (CX1_CODASRC_1, rows 0x00C3CFA0 / 0x00C3CFB0): the GameCODA SDK 2.10 in-class bodies (CODAApi.lib emits
 // ?Is3D@CCodaSource@@UBE_NXZ, 3 bytes, and ?IsCreated@CCodaSource@@UBE_NXZ, 8 bytes, only as pick-any COMDATs, selection 2, in
 // CodaSource.obj / CodaContext.obj / Coda2DSource.obj; byte-identical to retail). A unit that emits the vftable emits them. Add-only.
 virtual bool Is3D()const{return false;}
 virtual bool IsCreated()const{return (bool)(m_ffCaps!=(unsigned int)-1);}
#else
 virtual bool Is3D()const;
 virtual bool IsCreated()const;
#endif
 virtual bool Create(unsigned int);
#ifdef FABLE_RETAIL_PASS22_CCODA3D_CREATE
 virtual void Release();
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_EAX
 // Retail opt-in (w24C, rows 0x00C44090 / 0x00C44100; needs FABLE_RETAIL_PASS22_CCODA3D_CREATE for slots 0..4): the rest of the native
 // source vtable 0x012B5A88. Slot 5 is pure and returns the source's effective gain (2D 0x00C445B0 `fld [ecx+18h]`, 3D 0x00C412D0,
 // landed as GetEffectiveGain); slots 6 / 7 (0x00C43780 / 0x00C437A0) store the CODASOURCE pLPFilter / pEQFilter records
 // (+0x24 / +0x28); slot 8 is pure: the 2D / 3D source allocates the voice for a buffer (0x00C448A0 / 0x00C418C0) and returns the
 // error. Slot names are descriptive (no SDK symbol list on hand). EAXSet / EAXGet forward to CSalVoice::EAXSet / EAXGet (SDK
 // CodeView, voice slots 15 / 16), allocating the voice first when the source has none.
 virtual float GetEffectiveGain()const=0;
 virtual void SetLPFilter(const _CLPFILTER*);
 virtual void SetEQFilter(const _CEQFILTER*);
#ifdef FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
 // The same slot in the SDK's form: protected and with a const buffer (SDK Coda2DSource.obj / Coda3DSource.obj ?AllocateVoice@...@@MAE...PBVCSalBuffer@@...).
protected:
 virtual int AllocateVoice(const CSalBuffer* pBuffer,CSalVoice** ppVoice)=0;
public:
#else
 virtual int AllocateVoice(CSalBuffer*,CSalVoice**)=0;
#endif
 void EAXSet(const _GUID*,int,void*,int);
 void EAXGet(const _GUID*,int,void*,int);
#endif
#ifdef FABLE_RETAIL_CSALSW3D_CALCPARAMS
 // Retail opt-in (hand4c w24, row 0x00C54C10): SDK 2.10 CodeView public ?GetCaps@CCodaSource@@QBEIXZ; release reads +0x0c.
 unsigned int GetCaps()const{return m_ffCaps;}
#endif
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
    const CDATACALLBACK GetPreMixCallback() const { return m_pfnPreMixCallback; }
    const CBUFFERCALLBACK GetBufferCallback() const { return m_pfnBufferCallback; }
    unsigned int GetMaxBufferSize() const { return m_cbMaxBufferSize; }
#endif
#ifdef FABLE_RETAIL_CSALSW_UPDATE_PASS30
 CSalBuffer* GetBuffer() const { return m_pBuffer; }
#ifdef FABLE_RETAIL_CSALOPENALVOICE_SETBUFFER
 // Const overload called from SetBuffer in the GameCODA debug object.
 const CCodaBufferQueue& Queue() const { return m_Queue; }
#endif
 CCodaBufferQueue& Queue() { return m_Queue; }
 void QueueCallback();
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
 unsigned int GetSourcePlayCursor() const {return m_cbPlayCursor;}
#endif
 bool IsBufferSet()const{return m_pBuffer!=0 || (m_Queue.IsCreated() && !m_Queue.IsEmpty());}
 // Native Play returns its voice-acquisition error or zero; SDK2.10 changed this return to void.
 int Play(bool bLooping);
#ifdef FABLE_RETAIL_CCODASOURCE_SETPLAYCURSOR_ONE
    void SetPlayCursor(unsigned int cbPlayCursor);                       // opt-in (row 0x00C438F0): SDK 2.10 name, 0x00C438F0. Declaration only.
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_SETPITCH_ONE
 void SetPitch(float fPitch);                                          // opt-in (row 0x00C42FE0): SDK 2.10 CodaSource.obj, public. Declaration only.
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_QUEUE_API
 // Retail opt-in (CX1_CODASRCQ_1, rows 0x00C437C0 / 0x00C43810 / 0x00C43EC0 / 0x00C43F80): the GameCODA SDK 2.10 CodaSource.obj
 // public queue members ?FlushQueue@CCodaSource@@QAEXXZ, ?ReleaseQueue@CCodaSource@@QAEXXZ,
 // ?CreateQueue@CCodaSource@@QAE_NIP6GXPAXPBU_CQUEUEDESC@@I@ZI@Z and ?QueueBuffer@CCodaSource@@QAE_NPAVCSalBuffer@@_J@Z.
 // Add-only: the default branch declares none of them.
 void FlushQueue();
 void ReleaseQueue();
 bool CreateQueue(unsigned int nBuffers, void (FABLE_STDCALL *pfnCallback)(void*, const _CQUEUEDESC*, unsigned int), unsigned int nData);
 bool QueueBuffer(CSalBuffer* pBuffer, CREFTIME rtPlay);
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_FILTERS
 // Retail opt-in (CX1_CODAFILT_1, rows 0x00C43420 / 0x00C434A0): the GameCODA SDK 2.10 CodaSource.obj protected helpers
 // ?UpdateLPFilter@CCodaSource@@IAEXPAPAU_CLPFILTER@@PAU2@PBU2@@Z and ?UpdateEQFilter@CCodaSource@@IAEXPAPAU_CEQFILTER@@PAU2@PBU2@@Z
 // (set or clear an optional filter record, marking it dirty in m_Params.ffUpdate); SetLPFilter / SetEQFilter (FABLE_RETAIL_CCODASOURCE_EAX)
 // and the 2D source's stereo setters call them. Add-only.
protected:
 void UpdateLPFilter(_CLPFILTER** ppCurrent, _CLPFILTER* pStorage, const _CLPFILTER* pFilter);
 void UpdateEQFilter(_CEQFILTER** ppCurrent, _CEQFILTER* pStorage, const _CEQFILTER* pFilter);
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
 // Retail opt-in (row 0x00C43B30): the helper that slot 8 of the 2D and of the 3D source calls. GameCODA SDK 2.10 CodaSource.obj has it as
 // ?AllocateVoice@CCodaSource@@IAEPAVCSalVoice@@PBVCSalBuffer@@IABU_CVOICECAPS@@1@Z; the native fork returns the error and hands the voice over ppVoice.
protected:
 int AllocateVoice(const CSalBuffer* pBuffer, unsigned int ffSystem, const struct _CVOICECAPS& HWCaps, const struct _CVOICECAPS& SWCaps, CSalVoice** ppVoice);
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_CANPLAY
 // Retail opt-in (rows 0x00C43390 and 0x00C43910): two members of the native fork that the SDK does not have; descriptive names. CanPlay asks whether
 // the source has a voice or could get one for its buffer, CanAcquireVoice makes the tests of AllocateVoice 0x00C43B30 without taking a voice.
public:
 bool CanAcquireVoice(const CSalBuffer* pBuffer, unsigned int ffSystem, const struct _CVOICECAPS& HWCaps, const struct _CVOICECAPS& SWCaps);
 bool CanPlay();
#endif
#ifdef FABLE_RETAIL_CCODASOURCE_PLAYBACK
 // Retail opt-in (rows 0x00C42F50 to 0x00C43DE0): the setters and the play control of the source, GameCODA SDK 2.10 CodaSource.obj with the access letters of
 // its symbols. The native fork keeps the error as a number, so AllocateVoice() returns int (SDK: CSalVoice*), as its two other forms and Play do.
public:
 unsigned int GetPlayMode() const { return m_ffStatus & 0x7f; }
 unsigned int GetPlayStatus() const { return m_ffStatus & 0xffff; }
#ifndef FABLE_RETAIL_CCODACONTEXT_PROCESS
 void Process(CREFTIME);
 bool IsPlaying() const { return (m_ffStatus & 0x217) != 0; }
#endif
#if !defined(FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS) || defined(FABLE_RETAIL_CCODACONTEXT_PROCESS)
 const CODASOURCE& GetParams() const { return m_Params; }
#endif
 void SetGain(float fGain);
 void SetLevel(int iLevel);
 void SetLevelEnvelope(const _CLEVELENVELOPE* pLevelEnv);
 void SetMultiFuncEnvelope(const _CMULTIFUNCENVELOPE* pMultiFuncEnv);
 void SetPitchLFO(const _CPITCHLFO* pPitchLFO);
 void SetMultiFuncLFO(const _CMULTIFUNCLFO* pMultiFuncLFO);
 void SetPlayCallback(void (FABLE_STDCALL *pfnCallback)(void*, unsigned int, unsigned int), unsigned int nData);
 void SetBufferCallback(void (FABLE_STDCALL *pfnCallback)(void*, void*, const _CBUFFERDESC*, void**), unsigned int cbMaxBufferSize);
 void SetPreMixCallback(void (FABLE_STDCALL *pfnCallback)(void*, const _CBUFFERDESC*, int));
 void Stop(CREFTIME rtStop);
 void ReleaseEnvelopes(CREFTIME rtRelease);
private:
 void SetPlayMode(unsigned int ffPlayMode);
 int AllocateVoice();
#endif
protected:
 unsigned int m_ffCaps;
 unsigned int m_ffStatus;
 CODASOURCE m_Params;
 _CLPFILTER m_LPFilter;
 _CEQFILTER m_EQFilter;
 CSalVoice *m_pVoice;
private:
 CCodaBufferQueue m_Queue;
 CSalBuffer *m_pBuffer;
 _CLEVELENVELOPE m_LevelEnv;
 _CMULTIFUNCENVELOPE m_MultiFuncEnv;
 _CPITCHLFO m_PitchLFO;
 _CMULTIFUNCLFO m_MultiFuncLFO;
 void (FABLE_STDCALL *m_pfnQueueCallback)(void * ,const _CQUEUEDESC *,unsigned int );
 unsigned int m_QueueData;
 void (FABLE_STDCALL *m_pfnPlayCallback)(void * ,unsigned int ,unsigned int );
 unsigned int m_PlayCallbackData;
 void (FABLE_STDCALL *m_pfnBufferCallback)(void * ,void * ,const _CBUFFERDESC *,void * *);
 unsigned int m_cbMaxBufferSize;
 void (FABLE_STDCALL *m_pfnPreMixCallback)(void * ,const _CBUFFERDESC *,int );
 unsigned int m_cbPlayCursor;
 EAXSOURCE_tag *m_pEAXSource;
 CEAXBuffer *m_pEAXBuffer;
};
#endif
