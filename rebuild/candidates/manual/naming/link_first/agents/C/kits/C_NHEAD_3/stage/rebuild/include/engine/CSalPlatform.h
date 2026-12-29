#ifndef FABLE_CSALPLATFORM_H
#define FABLE_CSALPLATFORM_H
#ifdef FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG
#include "engine/CodaProcessingTypes.h"
#endif
#include "engine/CCodaContext.h"
#include "engine/CodaProcessingTypes.h"
#include "engine/CODA_PlatformTypes.h"
#ifdef FABLE_RETAIL_CSALPLATFORM_SETHEADROOM   // the inline member uses both classes
#include "engine/CSalOpenAL.h"
#include "engine/CSalMixer.h"
#endif
// Original Windows SDK union and API; no windows.h dependency.
union _LARGE_INTEGER {struct {unsigned long LowPart;long HighPart;}u;CREFTIME QuadPart;};
#ifdef _MSC_VER
extern "C" __declspec(dllimport) int FABLE_STDCALL QueryPerformanceCounter(_LARGE_INTEGER*);
#else
extern "C" int FABLE_STDCALL QueryPerformanceCounter(_LARGE_INTEGER*);
#endif
#ifdef FABLE_RETAIL_PASS22_CCODA3D_CREATE
class CCodaSource;class CSalVoice;
#endif
#ifdef FABLE_RETAIL_CSALCONTEXT_VOICES
class CCodaSource;class CSalVoice;
#endif
#ifdef FABLE_RETAIL_CSALCONTEXT_VTABLE
class CCodaSource;class CSalVoice;class CSalBuffer;
#endif
#ifdef FABLE_RETAIL_CSALCONTEXT_ALLOCATE
// Retail opt-in (CX1_CODASALVTHDR_1 for CX1_CODAALLOC_1; default off, declarations only): the SDK 2.10 voice type of CSalContext::AllocateVoice
// (CODAApiDbg.lib CodeView enum SAL_VOICETYPE: HW2DVOICE 0, HW3DVOICE 1, SW2DVOICE 2, SW3DVOICE 3).
class CCodaSource;class CSalVoice;
enum SAL_VOICETYPE {HW2DVOICE,HW3DVOICE,SW2DVOICE,SW3DVOICE};
#endif
class CSalContext:public CCodaObjectBase {
#ifdef FABLE_RETAIL_CSALCONTEXT_VTABLE
// Retail opt-in (CX1_CODASALVTHDR_1 for CX1_CODASALVT_1; default off): the CSalContext vftable of the native GameCODA fork, retail 0x012B5B80
// (8 slots, no RTTI; stored by the constructor 0x00C4D000 and the destructor 0x00C3E2A0). Names, access letters and inline/out-of-line
// form from GameCODA SDK 2.10 CODAApi.lib (SalContext.obj / SalPlatform.obj symbols and COMDAT selections; CODAApiDbg.lib CodeView order):
//   slot 0 ??_GCSalContext@@UAEPAXI@Z 0x00C3E380 around ??1CSalContext@@UAE@XZ 0x00C3E2A0 (pick-any in the SDK: inline, body Release());
//   slot 1 ?ReleaseBufferStream@CSalContext@@UAEXPAVCSalBuffer@@@Z 0x00C3E320 (pick-any, empty, `ret 4`);
//   slot 2 ?AllocateHw2DStreamVoice@CSalContext@@UAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z 0x00C3E330: NOT in SDK 2.10 (fork slot; made-up
//     name, EXTRA_RULES "CSalContext slot 2 name"): a tail call `jmp 0x00C4D440` (= SDK ?AllocateHw2DVoice@CSalContext@@QAEH... 110
//     bytes), called only from the remote-streaming branch of CCodaSource::AllocateVoice 0x00C43B30;
//   slot 3 ?Release@CSalContext@@MAEXXZ 0x00C4D1F0 (nodup: out of line);
//   slots 4-7 ?CreateHw2DVoice / CreateHw3DVoice / CreateSw2DVoice / CreateSw3DVoice@CSalContext@@MAEPAVCSalVoice@@XZ 0x00C3E340..0x00C3E370
//     (pick-any, `xor eax,eax ; ret`);
//   ??0CSalContext@@IAE@XZ 0x00C4D000 (nodup: out of line).
// SDK 2.10 has 7 slots (no slot 2); the fork's slot 2 sits between ReleaseBufferStream and Release.
public:
 virtual ~CSalContext(){Release();}
 virtual void ReleaseBufferStream(CSalBuffer*){}
 virtual int AllocateHw2DStreamVoice(const CCodaSource* pSource,CSalVoice** ppVoice){return AllocateHw2DVoice(pSource,ppVoice);}
 int AllocateHw2DVoice(const CCodaSource* pSource,CSalVoice** ppVoice);
#ifdef FABLE_RETAIL_CSALCONTEXT_ALLOCATE
 // FABLE_RETAIL_CSALCONTEXT_ALLOCATE (with this block): the other three public allocators and the private worker, SDK 2.10 CODAApi.lib
 // SalContext.obj ?AllocateHw3DVoice / ?AllocateSw2DVoice / ?AllocateSw3DVoice@CSalContext@@QAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z (retail
 // 0x00C4D4B0 / 0x00C4D520 / 0x00C4D5F0) and ?AllocateVoice@CSalContext@@AAEHPBVCCodaSource@@AAVCCodaObjectList@@AAH2W4SAL_VOICETYPE@@PAPAVCSalVoice@@@Z
 // (0x00C4D240). AllocateSw3DVoice is already declared by FABLE_RETAIL_PASS22_CCODA3D_CREATE.
 int AllocateHw3DVoice(const CCodaSource* pSource,CSalVoice** ppVoice);
 int AllocateSw2DVoice(const CCodaSource* pSource,CSalVoice** ppVoice);
#ifndef FABLE_RETAIL_PASS22_CCODA3D_CREATE
 int AllocateSw3DVoice(const CCodaSource* pSource,CSalVoice** ppVoice);
#endif
private:
 int AllocateVoice(const CCodaSource* pSource,CCodaObjectList& voices,int& nPreallocated,int& nVoices,SAL_VOICETYPE type,CSalVoice** ppVoice);
#endif
protected:
 CSalContext();
 virtual void Release();
 virtual CSalVoice* CreateHw2DVoice(){return 0;}
 virtual CSalVoice* CreateHw3DVoice(){return 0;}
 virtual CSalVoice* CreateSw2DVoice(){return 0;}
 virtual CSalVoice* CreateSw3DVoice(){return 0;}
private:
#endif
#ifdef FABLE_RETAIL_CSALCONTEXT_VOICES
// Retail opt-in (CX1_CODAVOICE_1): SDK 2.10 ?ReleaseVoice@CSalContext@@QAEXPAVCSalVoice@@@Z (SalContext.obj; native fork 0x00C4D070).
public: void ReleaseVoice(CSalVoice* pVoice);
#endif
#ifdef FABLE_RETAIL_PASS22_CCODA3D_CREATE
public: int AllocateSw3DVoice(const CCodaSource*,CSalVoice**);
#endif
#ifdef FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
public: static int Create(const CRESOURCEDESC*,const CPLATFORMDESC*,CSalPlatform**);
#endif
#ifdef FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
public: unsigned int GetUpdate()const{return m_ffUpdate;}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
protected:
#else
private:
#endif
 CCodaObjectList m_Hw2DVoices;
 CCodaObjectList m_Hw3DVoices;
 CCodaObjectList m_Sw2DVoices;
 CCodaObjectList m_Sw3DVoices;
 unsigned int m_ffUpdate;
};
#ifdef FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
class CSalReverb;
extern int CODA_Error;
#endif
class CSalMixer;class CSalSw2DVoice;class CSalSw3DVoice;class CSalBaseReverb;class CSalOutput;class CSalOutputConfig;class CSalHw;struct _CBUFFERDESC;
// Layout: original complete SDK472-byte platform; native timerStart400 exactly.
class CSalPlatform:public CSalContext {
public:
#ifdef FABLE_RETAIL_CSALCONTEXT_VTABLE
// Retail opt-in (CX1_CODASALVTHDR_1, with the CSalContext block above): the CSalPlatform vftable of the native fork, retail 0x012B5BC0 (8 slots,
// no RTTI; stored by the constructor 0x00C3E520 and the destructor 0x00C3F380): slot 0 ??_GCSalPlatform@@UAEPAXI@Z 0x00C3F360 around
// ??1CSalPlatform@@UAE@XZ 0x00C3F380 (no out-of-line COMDAT in CODAApi.lib: the SDK inlines it into its pick-any ??_G; the native ??_G
// calls it), slots 1-2 inherited (0x00C3E320 / 0x00C3E330), slot 3 ?Release@CSalPlatform@@UAEXXZ 0x00C3E580, slots 4-7
// ?CreateHw2DVoice / CreateHw3DVoice / CreateSw2DVoice / CreateSw3DVoice@CSalPlatform@@MAEPAVCSalVoice@@XZ 0x00C3EC10 / 0x00C3EC20 /
// 0x00C3F970 / 0x00C3EBB0 (all nodup in SalPlatform.obj: out of line). ??0CSalPlatform@@QAE@XZ 0x00C3E520 (nodup).
 CSalPlatform();
 virtual ~CSalPlatform(){Release();}
 virtual void Release();
protected:
 virtual CSalVoice* CreateHw2DVoice();
 virtual CSalVoice* CreateHw3DVoice();
 virtual CSalVoice* CreateSw2DVoice();
 virtual CSalVoice* CreateSw3DVoice();
public:
#endif
#ifdef FABLE_RETAIL_CSALCONTEXT_VOICES
 // Retail opt-in (CX1_CODAVOICE_1): SDK 2.10 ?DecPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z (SalPlatform.obj; 0x00C3EB00).
 void DecPlayingVoices(const CSalVoice* pVoice);
#ifdef FABLE_RETAIL_CSALPLATFORM_INCPLAYINGVOICES
 // Retail opt-in (rows 0x00C3EAA0 and 0x00C43570): SDK 2.10 ?IncPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z (CodaSource.obj calls it).
 void IncPlayingVoices(const CSalVoice* pVoice);
#endif
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_GETOUTPUTCONFIG
 // Retail opt-in (rows 0x00C3EA60, 0x00C3EA80; default off): SDK 2.10 ?GetOutputConfig@CSalPlatform@@QAE?AW4COUTPUTCONFIG@@XZ and
 // ?GetSpeakerSeparation@CSalPlatform@@QBEHXZ (SalPlatform.obj).
 COUTPUTCONFIG GetOutputConfig();
 int GetSpeakerSeparation() const;
#endif
#ifdef FABLE_RETAIL_CODA_OUTPUT_CONFIG
 int SetOutputConfig(COUTPUTCONFIG config, int speakerSeparation);
#endif
 bool ReadyToProcess();
#ifdef FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
 // Retail opt-in (rows 0x00C3E730, 0x00C3EBA0; default off): SDK 2.10 ?ReleaseReverb@ and ?HasEAXHardwareSupport@CSalPlatform@@.
 void ReleaseReverb(CSalReverb* pReverb);
 bool HasEAXHardwareSupport() const;
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_REVERB
 // Nested opt-in (NE3_CREATE_REVERB_1, rows 0x00C3E640, 0x00C40750; default off): SDK 2.10 CODAApi.lib SalPlatform.obj
 // ?CreateReverb@CSalPlatform@@QAEHPAPAVCSalReverb@@@Z, the counterpart of ReleaseReverb.
 int CreateReverb(CSalReverb** ppReverb);
#endif
#endif
 void ProcessXtc();
 int ProcessOutput();
#ifdef FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
 // Retail opt-in (GEN_SDK_3, rows 0x00C336F0 and 0x00C4D340; default off): SDK 2.10 ?SetHeadroom@CSalPlatform@@QAEXH@Z (SalContext.obj and
 // ApiGlobal.obj, pick-any: inline in the SDK header; retail has no copy of its own). Retail tests the output stream (+0x180), the SDK the mixer.
 void SetHeadroom(int headroom){if(m_pHw)m_pHw->SetHeadroom(headroom);if(m_pOutputStream)m_pMixer->SetHeadroom(headroom);}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE
 // Retail opt-in (GEN_SDK_3, rows 0x00C3FD20 and 0x00C3EC30; default off, declarations only; needs FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23):
 // SDK 2.10 ?Create@CSalPlatform@@QAEHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@@Z and ?CreateHw@ (private; an int in the SDK, a bool in this fork, as CreateSw).
 int Create(const CRESOURCEDESC*,const CPLATFORMDESC*);
private:
 bool CreateHw(const CRESOURCEDESC*,const CPLATFORMDESC*);
public:
#endif
 CREFTIME GetReferenceTime(){_LARGE_INTEGER time;QueryPerformanceCounter(&time);return time.QuadPart-timerStart.QuadPart;}
#ifdef FABLE_RETAIL_CSALSW3D_CALCPARAMS
 // Retail opt-in (hand4c w24, row 0x00C54C10): SDK 2.10 CodeView public ?GetReverb@CSalPlatform@@QBEPAVCSalBaseReverb@@XZ (+0x17c).
 CSalBaseReverb* GetReverb()const{return m_pReverb;}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS
 // Opt-in (row 0x00C6E8F0, B13A): the SDK inline public accessor ?GetSWOutputChannels@CSalPlatform@@QBEIXZ (GameCODA 2.10 CODAApiDbg.lib
 // Debug/SalRenderDisable.obj CodeView and its out-of-line debug COMDAT); retail reads m_nSWOutputChannels (+0x1BC) through g_pSal inline
 // (0x00C6E937 `mov ecx,[0x0143BC2C] ; mov eax,[ecx+1BCh]`). Declaration with inline body only: no layout change.
 unsigned int GetSWOutputChannels()const{return m_nSWOutputChannels;}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCONFIG
 // Opt-in (kit C_NMIX_1, rows 0x00C708A0 and 0x00C71270): SDK 2.10 inline ?GetSWOutputConfig@CSalPlatform@@QBEIXZ (CODAApi.lib SalRenderHrtfMMX.obj,
 // pick-any). Fable.exe reads m_SWOutputConfig +0x1B8 in line there (0x00C708C2) and has no copy of its own.
 unsigned int GetSWOutputConfig()const{return m_SWOutputConfig;}
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_GETMIXER
 // Retail opt-in (row 0x00C547A0; default off): SDK 2.10 inline ?GetMixer@CSalPlatform@@QBEPAVCSalMixer@@XZ (SalSwReverb.obj, pick-any). Retail reads
 // +0x58 inline there and has no copy of its own.
 CSalMixer* GetMixer()const{return m_pMixer;}
#endif
private:
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
 // SDK private CreateSwVoices; native00c3f800/caller00c3fca9 proves bool in this fork.
 bool CreateSwVoices();
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
 // SDK CreateSw has an int result in the newer library; this native fork returns bool.
 bool CreateSw(const CRESOURCEDESC*,const CPLATFORMDESC*);
 bool SetSWOutputConfig();
 // Descriptive native-only split helpers; exact original names unavailable.
 bool CreateSwDirectSound(const CPLATFORMDESC*);
#ifdef FABLE_RETAIL_CSALPLATFORM_CREATE_SW_OPENAL   // 0x00C3EE10 builds CSalOutputOpenAL, no DirectSound output (rows 0x00C3EE10, 0x00C3F9D0; descriptive)
 bool CreateSwOpenAL(const CPLATFORMDESC*);
#else
 bool CreateSwBufferedDirectSound(const CPLATFORMDESC*);
#endif
#endif
#ifdef FABLE_RETAIL_CSALPLATFORM_SW_OUTPUT_FALLBACK
#ifndef FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
 bool SetSWOutputConfig();                                     // 0x00C3F710, SDK 2.10 ?SetSWOutputConfig@CSalPlatform@@AAE_NXZ
#endif
 // Opt-in (rows 0x00C3F110, 0x00C3F280, 0x00C3F710): the two helpers of SetSWOutputConfig() in the older fork; the SDK has neither. Descriptive names.
 bool SetSWOutputConfig(COUTPUTCONFIG config);                 // 0x00C3F110
 COUTPUTCONFIG GetFallbackOutputConfig(COUTPUTCONFIG config);  // 0x00C3F280
#endif
 CSalMixer *m_pMixer;
 CSalXTC m_xtcFront;
 CSalXTC m_xtcRear;
 CSalSw2DVoice *m_Sw2DVoiceMem;
 CSalSw3DVoice *m_Sw3DVoiceMem;
 CSalBaseReverb *m_pReverb;
 CSalOutput *m_pOutputStream;
 CSalOutput *m_pReverbOutputStream;
 CSalOutputConfig *m_pOutputConfig;
 _LARGE_INTEGER timerStart;
 _LARGE_INTEGER timerPerfStart;
 float fTimerTicksPerMs;
 void (FABLE_STDCALL *m_pfnSwMixOutputCallback)(const _CBUFFERDESC *,int );
 void (FABLE_STDCALL *m_pfnSwMixPreLimiterCallback)(const _CBUFFERDESC *,int );
 CREFTIME m_rtFrameTime;
 COUTPUTCONFIG m_SWOutputConfig;
 unsigned int m_nSWOutputChannels;
 COUTPUTCONFIG m_OutputConfig;
 bool m_bXtcProcessing;
 unsigned int m_nSw2DVoicesPlaying;
 unsigned int m_nSw3DVoicesPlaying;
 unsigned int m_nHwVoicesPlaying;
#ifdef FABLE_RETAIL_CSALBUFFER_USE_PORT30
 // Native CSalBuffer::Use tests the platform hardware pointer. The SDK symbol is private.
 // Inferred: friendship allows the native direct use without changing the proven method access.
 friend class CSalBuffer;
 bool IsHwCreated() const { return m_pHw != 0; }
#endif
 CSalHw *m_pHw;
};
#ifdef FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
extern CSalPlatform* g_pSal;
#endif
#endif
