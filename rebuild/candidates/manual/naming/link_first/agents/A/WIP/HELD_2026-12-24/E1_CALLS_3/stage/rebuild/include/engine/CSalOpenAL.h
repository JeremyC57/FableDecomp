#ifndef FABLE_CSAL_OPENAL_H
#define FABLE_CSAL_OPENAL_H
#include "engine/CodaEnvironment.h"
#include "engine/EAX40.h"
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#include "engine/CodaPCM.h"
#include "engine/KernelStreaming.h"
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_DEVICE_API
#include "rebuild_abi.h"
#include "engine/KernelStreaming.h"
#include "engine/CSalSysMixerCtrl.h"
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAX_ERRORS
// Opt-in (b1208 run 18, rows 0x00C71E10 / 0x00C71E90, CSalOpenALVoice::EAXSet / EAXGet; needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26):
// the OpenAL al.h error codes the voice EAX calls test (retail compares 0xA001 / 0xA003 / 0xA004) and the GameCODA result -3, named by
// retail's own CodaGetErrorString (0x00C3CBD0: -3 -> "C_ERR_INVALIDPARAM").
enum { AL_INVALID_NAME=0xA001, AL_INVALID_VALUE=0xA003, AL_INVALID_OPERATION=0xA004 };
enum { C_ERR_INVALIDPARAM=-3 };
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
extern const GUID SAL_EAX30_BufferProperties;
#endif
extern const GUID SAL_EAX30_ListenerProperties;
class CSalHw:public CCodaObjectBase {
public:virtual ~CSalHw();
#ifdef FABLE_RETAIL_CSALHW_VIRTUALS
// Retail opt-in (CX1_CODASALVTHDR_1 for CX1_CODASALVT_1; default off, add-only): the first five virtuals after the destructor, in GameCODA
// SDK 2.10 order (CODAApiDbg.lib CodeView field list of CSalHw: ~CSalHw, Create, Release, SetCaps, Create2DVoice, Create3DVoice, ...;
// CODAApi.lib SalOpenAL.obj ??_7CSalHw@@6B@ holds __purecall in slots 1-9). The signatures are those of the landed CSalOpenAL overrides
// (FABLE_RETAIL_CSALOPENAL_CREATE_VOICE, SalOpenAL.obj spellings). CSalPlatform calls them through m_pHw (+0x1D4): Release slot 2
// (0x00C3E633 `call [eax+8]`), Create2DVoice / Create3DVoice slots 4 / 5 (0x00C3EC10 / 0x00C3EC20 `jmp [eax+10h]` / `jmp [eax+14h]`).
// Slots 6-11 are not declared. Define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE with it (CSalOpenAL, whose g_OpenAL is declared below, must
// override the five, or it is abstract).
 virtual int Create(const struct _CRESOURCEDESC*, const struct CPLATFORMDESC*)=0;
 virtual void Release()=0;
 virtual void SetCaps()=0;
 virtual class CSalVoice* Create2DVoice()=0;
 virtual class CSalVoice* Create3DVoice()=0;
#ifdef FABLE_RETAIL_CSALHW_CREATE_REVERB
// Opt-in (NE3_CREATE_REVERB_1, row 0x00C3E640; add-only, default off; needs FABLE_RETAIL_CSALHW_VIRTUALS): slot 6, the override of which is
// ?CreateReverb@CSalOpenAL@@UAEPAVCSalBaseReverb@@XZ (SDK 2.10 CODAApi.lib SalOpenAL.obj; retail 0x00C55F00 in slot 6 of 0x012B8C18).
// CSalPlatform::CreateReverb calls it through m_pHw (0x00C3E665 `call [eax+18h]`). Define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS with it.
 virtual class CSalBaseReverb* CreateReverb()=0;
#endif
#ifdef FABLE_RETAIL_CSALHW_ALL_SLOTS
// Retail opt-in (GEN5 GEN_SDK_5; default off, add-only; needs FABLE_RETAIL_CSALHW_VIRTUALS, FABLE_RETAIL_CSALOPENAL_CREATE_VOICE and
// FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS): slots 6..11 in SDK 2.10 order. Retail table 0x012B8B50 holds
// __purecall in slots 1..9 and the empty ProcessStart 0x00C55800 / ProcessEnd 0x00C55810 in slots 10 / 11, as the SDK's ??_7CSalHw@@6B@.
#ifndef FABLE_RETAIL_CSALHW_CREATE_REVERB
 virtual class CSalBaseReverb* CreateReverb()=0;
#endif
 virtual void SetHeadroom(int headroom)=0;
 virtual int EAXSet(const GUID* guid, int property, void* value, int size)=0;
 virtual int EAXGet(const GUID* guid, int property, void* value, int size)=0;
 virtual void ProcessStart();
 virtual void ProcessEnd();
#endif
#endif
};
#ifdef FABLE_RETAIL_CSALOPENAL_DESTRUCTOR
inline CSalHw::~CSalHw(){}
#endif
// Layout: SDK CSalOpenAL members; native resolver and global object prove +e8/+f0.
// This retail library version has one extra pointer before those SDK slots.
// Entire 0x1b0 native object is preserved; unmodelled API pointers remain opaque.
class CSalOpenAL:public CSalHw {
public:
 virtual ~CSalOpenAL();
#ifdef FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
// Opt-in (NFB28 run oal23, rows 0x00C56CD0 / 0x00C56860; add-only, declarations only): the first five virtuals after the destructor, in
// the order of SDK 2.10 CODAApi.lib Release SalOpenAL.obj ??_7CSalOpenAL@@6B@ (slots 1..5: Create, Release, SetCaps, Create2DVoice,
// Create3DVoice). Retail vftable 0x012B8C18 holds 0x00C56CD0 in slot 4 and 0x00C56860 in slot 5. Slots 6..11 are not declared.
 virtual int Create(const struct _CRESOURCEDESC*, const struct CPLATFORMDESC*);
 virtual void Release();
 virtual void SetCaps();
 virtual class CSalVoice* Create2DVoice();
 virtual class CSalVoice* Create3DVoice();
#ifdef FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
// Opt-in (NFB32 run vs1, rows 0x00C55D70 / 0x00C55FE0 / 0x00C56020; add-only, declarations only, default off; needs
// FABLE_RETAIL_CSALOPENAL_CREATE_VOICE): the remaining six virtuals, in the order of SDK 2.10 CODAApi.lib Release SalOpenAL.obj
// ??_7CSalOpenAL@@6B@ (slots 6..11: CreateReverb, SetHeadroom, EAXSet, EAXGet, ProcessStart, ProcessEnd). Retail vftable 0x012B8C18
// holds 0x00C55F00 / 0x00C55D70 / 0x00C564F0 / 0x00C55F60 / 0x00C55FE0 / 0x00C56020 there. The gain SetHeadroom stores (+0xF8) is
// named below where FABLE_RETAIL_CSALOPENAL_ALC_QUERIES lays the device slot out (define both for row 0x00C55D70).
 virtual class CSalBaseReverb* CreateReverb();
 virtual void SetHeadroom(int headroom);
 virtual int EAXSet(const GUID* guid, int property, void* value, int size);
 virtual int EAXGet(const GUID* guid, int property, void* value, int size);
 virtual void ProcessStart();
 virtual void ProcessEnd();
#endif
#endif
 void* ALGetProcAddress(unsigned char*);
#ifdef FABLE_RETAIL_CSALOPENAL_LOAD_DLL
// Opt-in (GEN5 GEN_SDK_5; add-only, default off): SDK 2.10 CODAApi.lib SalOpenAL.obj ?IsLoaded@CSalOpenAL@@QBE_NXZ and ?LoadDLL@CSalOpenAL@@QAEX_N@Z.
// Retail's LoadDLL 0x00C565F0 returns bool (it sets al on every exit). UnloadDLL 0x00C56420 is retail only: it drops one reference and undoes LoadDLL
// when the count reaches zero (called by Release 0x00C56490 and by the buffer's Destroy 0x00C4D9B0); its name is descriptive.
 bool IsLoaded()const{return m_hModule!=0;}
 bool LoadDLL(bool force);
 void UnloadDLL();
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_DEVICE_API
// Opt-in (GEN5 GEN_SDK_5, the rows of SalOpenAL.obj that open and close the device and the definition of g_OpenAL 0x01224BC0; default off; not together
// with FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26): the whole object, 0x1B8 bytes. Method names, access and member names: SDK 2.10 (CODAApi.lib SalOpenAL.obj
// symbols; the CodeView type record of CODAApiDbg.lib, 0x1AC bytes). Retail has one more entry point (alGetEnumValue, +0xEC) and two more members at the
// end, so everything from +0xF0 on is four bytes later than in the SDK; the slots +0xE4 / +0xE8 follow retail's name strings (the SDK has them the
// other way round). The inline bodies are those of the landed out-of-line copies.
 CSalOpenAL();                                                 // 0x00C55CD0
 bool IsExtensionPresent(const char* name);                    // 0x00C561F0
 unsigned char* GetString(int param) {                         // 0x00C561A0
  if (!m_pGetString)
   m_pGetString = (unsigned char* (__cdecl*)(int))GetALProcAddress("alGetString");
  return m_pGetString(param);
 }
 void Listener3f(int param, float value1, float value2, float value3) {   // 0x00C560F0
  if (!m_pListener3f)
   m_pListener3f = (void (__cdecl*)(int, float, float, float))GetALProcAddress("alListener3f");
  m_pListener3f(param, value1, value2, value3);
 }
 void DistanceModel(int model) {                               // 0x00C56150
  if (!m_pDistanceModel)
   m_pDistanceModel = (void (__cdecl*)(int))GetALProcAddress("alDistanceModel");
  m_pDistanceModel(model);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
// Opt-in (NFB30 run pause, rows 0x00C72560 / 0x00C727B0; add-only, default off; needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 and
// FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31 for the two entry-point slots below): SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj
// public ?SourcePlay@CSalOpenAL@@QAEXI@Z and ?SourcePause@CSalOpenAL@@QAEXI@Z (75 bytes each, the same instruction sequences as retail
// 0x00C575F0 / 0x00C72560; inline in the SDK header, out of line in retail). Declarations only: the rows define them.
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCEPLAY_INLINE
// Opt-in (NFB30 run play, row 0x00C73050; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE): the SDK header's
// inline body of SourcePlay, for the TU that expands it in line (CSalOpenALVoice::Update expands it at two sites and calls the
// out-of-line copy 0x00C575F0 at the third). Without this macro SourcePlay is a declaration and row 0x00C575F0 defines it.
 void SourcePlay(unsigned int source) {
  if (!m_pSourcePlay)
   m_pSourcePlay = (void (__cdecl*)(unsigned int))GetALProcAddress("alSourcePlay");
  m_pSourcePlay(source);
 }
#else
 void SourcePlay(unsigned int source);
#endif
 void SourcePause(unsigned int source);
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
// Opt-in (NFB32 run stop, rows 0x00C57640 / 0x00C579C0; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES, in whose
// layout branch the entry-point slot +0x7C is named): SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj public
// ?SourceStop@CSalOpenAL@@QAEXI@Z (75 bytes, the same instruction sequence as retail 0x00C57640; inline in the SDK header, out of line in
// retail, called once from 0x00C579C0). Declaration only: row 0x00C57640 defines it.
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE
// Opt-in (NFB34 run rel, row 0x00C72620; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_SOURCE_STOP): the SDK header's inline
// body of SourceStop, for the TU that expands it in line (CSalOpenALVoice::Release does). Without this macro SourceStop is a
// declaration and row 0x00C57640 defines retail's out-of-line copy.
 void SourceStop(unsigned int source) {
  if (!m_pSourceStop)
   m_pSourceStop = (void (__cdecl*)(unsigned int))GetALProcAddress("alSourceStop");
  m_pSourceStop(source);
 }
#else
 void SourceStop(unsigned int source);
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
// Opt-in (NFB30 run play, rows 0x00C57D80 / 0x00C72800 / 0x00C73050; add-only, default off; needs
// FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE and is laid out only when FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31 is off): the SDK header
// inlines those callers expand in line, under their SDK 2.10 names (?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z, ?SourceRewind@CSalOpenAL@@QAEXI@Z,
// ?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z). Retail's out-of-line copies (0x00C575A0, 0x00C725B0, 0x00C576E0) are separate rows,
// still under stand-in selves.
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE
// Opt-in (NFB31 run ool3, rows 0x00C575A0 / 0x00C725B0 / 0x00C576E0; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES,
// which lays out the three entry-point slots): the three members as declarations instead of the SDK inline bodies below, for the rows
// that define retail's out-of-line copies (the SDK emits the same inlines as COMDATs in SalOpenALVoice.obj). The inline bodies below are
// unchanged and stay the default under FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES.
 void GetSourceI(unsigned int source, int param, int* value);
 void SourceRewind(unsigned int source);
 void SourceUnqueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers);
#else
 void GetSourceI(unsigned int source, int param, int* value) {
  if (!m_pGetSourceI)
   m_pGetSourceI = (void (__cdecl*)(unsigned int, int, int*))GetALProcAddress("alGetSourcei");
  m_pGetSourceI(source, param, value);
 }
 void SourceRewind(unsigned int source) {
  if (!m_pSourceRewind)
   m_pSourceRewind = (void (__cdecl*)(unsigned int))GetALProcAddress("alSourceRewind");
  m_pSourceRewind(source);
 }
 void SourceUnqueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers) {
  if (!m_pSourceUnqueueBuffers)
   m_pSourceUnqueueBuffers = (void (__cdecl*)(unsigned int, unsigned int, unsigned int*))GetALProcAddress("alSourceUnqueueBuffers");
  m_pSourceUnqueueBuffers(source, count, buffers);
 }
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
// Opt-in (NFB31 run src3, rows 0x00C57500 / 0x00C72510 / 0x00C88050; add-only, default off; needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
// and FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31, and is laid out only where FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31 is off:
// that macro and FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31 define SourceF / SourceFv inline, so do not define them together):
// SDK 2.10 CODAApi.lib Release public ?DeleteSources@CSalOpenAL@@QAEXIPAI@Z (SalOpenALVoice.obj), ?SourceF@CSalOpenAL@@QAEXIHM@Z
// (SalOpenAL2DVoice.obj) and ?SourceFv@CSalOpenAL@@QAEXIHPAM@Z (SalOpenAL3DVoice.obj), SDK header inlines whose out-of-line retail
// copies are 0x00C57500 / 0x00C72510 / 0x00C88050. Declarations only: the rows define them.
#ifdef FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE
// Opt-in (NFB32 run stop, row 0x00C579C0; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS): the SDK header's inline
// body of DeleteSources, for the TU that expands it in line (0x00C579C0 does). Without this macro DeleteSources is a
// declaration and row 0x00C57500 defines retail's out-of-line copy.
 void DeleteSources(unsigned int count, unsigned int* sources) {
  if (!m_pDeleteSources)
   m_pDeleteSources = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alDeleteSources");
  m_pDeleteSources(count, sources);
 }
#else
 void DeleteSources(unsigned int count, unsigned int* sources);
#endif
 void SourceF(unsigned int source, int param, float value);
 void SourceFv(unsigned int source, int param, float* values);
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_LISTENER_API
// Opt-in (NFB31 run lst3, rows 0x00C560F0 / 0x00C56150 / 0x00C561A0; add-only, default off; needs
// FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES, in whose layout branch the three entry-point slots are named): SDK 2.10 CODAApi.lib Release
// SalOpenAL.obj public ?Listener3f@CSalOpenAL@@QAEXHMMM@Z, ?DistanceModel@CSalOpenAL@@QAEXH@Z and ?GetString@CSalOpenAL@@QAEPAEH@Z,
// SDK header inlines whose out-of-line retail copies are 0x00C560F0 / 0x00C56150 / 0x00C561A0. Declarations only: the rows define them.
 void Listener3f(int param, float value1, float value2, float value3);
 void DistanceModel(int model);
 unsigned char* GetString(int param);
#endif
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#ifdef FABLE_RETAIL_CSALOPENAL_GETERROR_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4D960; add-only, default off): GetError as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenAL2DVoice.obj ?GetError@CSalOpenAL@@QAEHXZ). The inline is unchanged.
 int GetError();
#else
 int GetError() {
  if (!m_pGetError)
   m_pGetError = (int (__cdecl*)())GetALProcAddress("alGetError");
  return m_pGetError();
 }
#endif
 int EnumToCRESULT(int error) const {
  switch (error) {
  case AL_NO_ERROR: return C_OK;
  case AL_OUT_OF_MEMORY: return C_ERR_OUTOFMEMORY;
  default: return C_ERR_NORESOURCES;
  }
 }
#ifdef FABLE_RETAIL_CSALOPENAL_CHECKERROR_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4DBE0; add-only, default off): CheckError as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenALBuffer.obj ?CheckError@CSalOpenAL@@QAEHXZ). The inline is unchanged.
 int CheckError();
#else
 int CheckError() { return EnumToCRESULT(GetError()); }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_GENBUFFERS_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4D870; add-only, default off): GenBuffers as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenALBuffer.obj ?GenBuffers@CSalOpenAL@@QAEXIPAI@Z). The inline is unchanged.
 void GenBuffers(unsigned int count, unsigned int* buffers);
#else
 void GenBuffers(unsigned int count, unsigned int* buffers) {
  if (!m_pGenBuffers)
   m_pGenBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alGenBuffers");
  m_pGenBuffers(count,buffers);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_DELETEBUFFERS_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4D8C0; add-only, default off): DeleteBuffers as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenALBuffer.obj ?DeleteBuffers@CSalOpenAL@@QAEXIPAI@Z). The inline is unchanged.
 void DeleteBuffers(unsigned int count, unsigned int* buffers);
#else
 void DeleteBuffers(unsigned int count, unsigned int* buffers) {
  if (!m_pDeleteBuffers)
   m_pDeleteBuffers = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alDeleteBuffers");
  m_pDeleteBuffers(count,buffers);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFERDATA_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4D910; add-only, default off): BufferData as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenALBuffer.obj ?BufferData@CSalOpenAL@@QAEXIHPAXII@Z). The inline is unchanged.
 void BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency);
#else
 void BufferData(unsigned int buffer, int format, void* data, unsigned int size, unsigned int frequency) {
  if (!m_pBufferData)
   m_pBufferData = (void (__cdecl*)(unsigned int, int, void*, unsigned int, unsigned int))GetALProcAddress("alBufferData");
  m_pBufferData(buffer,format,data,size,frequency);
 }
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifdef FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
 void SourceF(unsigned int source, int param, float value) {
  if (!m_pSourceF)
   m_pSourceF = (void (__cdecl*)(unsigned int, int, float))GetALProcAddress("alSourcef");
  m_pSourceF(source, param, value);
 }
#endif
 unsigned int GetUpdateFlags() const { return m_ffUpdate; }
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCEI_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C57550; add-only, default off): SourceI as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenALVoice.obj ?SourceI@CSalOpenAL@@QAEXIHH@Z). The inline is unchanged.
 void SourceI(unsigned int source, int param, int value);
#else
 void SourceI(unsigned int source, int param, int value) {
  if (!m_pSourceI)
   m_pSourceI = (void (__cdecl*)(unsigned int, int, int))GetALProcAddress("alSourcei");
  m_pSourceI(source, param, value);
 }
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
 void SourceQueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers);
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
 float GetHeadroomGain() const { return m_fHeadroomGain; }
#ifdef FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_SOURCE_FIRST
// Opt-in (NFB36 run a3d, row 0x00C880A0; add-only, default off; needs FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31): the inline
// EAX3SetSource with retail's parameter order (source, property), the order of the out-of-line copy 0x00C73380 (SDK 2.10 SalOpenAL2DVoice.obj
// ?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z, the same instruction sequence) and of FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE above. The
// body is the same; a TU that expands the member emits its COMDAT, which then equals retail 0x00C73380. The line below #else is unchanged.
 int EAX3SetSource(unsigned int source, unsigned int property, void* value, unsigned int size) {
  return EAXSet(&SAL_EAX30_BufferProperties, property, source, value, size);
 }
#else
 int EAX3SetSource(unsigned int property, unsigned int source, void* value, unsigned int size) {
  return EAXSet(&SAL_EAX30_BufferProperties, property, source, value, size);
 }
#endif
 void SourceFv(unsigned int source, int param, float* values) {
  if (!m_pSourceFv) m_pSourceFv = (void (__cdecl*)(unsigned int,int,float*))GetALProcAddress("alSourcefv");
  m_pSourceFv(source,param,values);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAXSET_OUTOFLINE
// Opt-in (NFB31 run eaxa, row 0x00C558A0; add-only, default off): EAXSet as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (SDK 2.10 SalOpenAL.obj ?EAXSet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z). The inline is unchanged.
 int EAXSet(const GUID* guid,unsigned int property,unsigned int source,void* value,unsigned int size);
#else
 int EAXSet(const GUID* guid,unsigned int property,unsigned int source,void* value,unsigned int size){
  if(!m_pEAXSet)m_pEAXSet=(int(__cdecl*)(const GUID*,unsigned int,unsigned int,void*,unsigned int))ALGetProcAddress((unsigned char*)"EAXSet");
  return m_pEAXSet(guid,property,source,value,size);
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAXGET
 // Opt-in (b1208 run 18, row 0x00C71E90): the EAXGet twin of EAXSet (retail resolves "EAXGet" 0x012B8B88 into g_OpenAL+0xF4).
#ifdef FABLE_RETAIL_CSALOPENAL_EAXGET_OUTOFLINE
// Opt-in (NFB31 run eaxa, row 0x00C558F0; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_EAXGET for the slot): EAXGet as a
// declaration instead of the inline body below (SDK 2.10 SalOpenAL.obj ?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z). The inline is unchanged.
 int EAXGet(const GUID* guid,unsigned int property,unsigned int source,void* value,unsigned int size);
#else
 int EAXGet(const GUID* guid,unsigned int property,unsigned int source,void* value,unsigned int size){
  if(!m_pEAXGet)m_pEAXGet=(int(__cdecl*)(const GUID*,unsigned int,unsigned int,void*,unsigned int))ALGetProcAddress((unsigned char*)"EAXGet");
  return m_pEAXGet(guid,property,source,value,size);
 }
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE
// Opt-in (NFB31 run eaxa, row 0x00C73380; add-only, default off; not together with FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31,
// which defines the member inline): the declaration of SDK 2.10 SalOpenAL2DVoice.obj ?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z for the
// row that defines retail's out-of-line copy. The property set it passes is declared after the class under the same macro.
 int EAX3SetSource(unsigned int source, unsigned int property, void* value, unsigned int size);
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE
// Opt-in (NFB31 run eaxb, row 0x00C55940; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_EAXGET, whose inline EAXGet the row
// expands): the declaration of SDK 2.10 SalOpenAL.obj ?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z, the EAXGet twin of EAXSetGlobal.
 int EAXGetGlobal(const GUID* guid,unsigned int property,void* value,unsigned int size);
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS
// Opt-in (NFB32 run vs2, rows 0x00C564F0 / 0x00C55F60, the virtual EAXSet / EAXGet of slots 8 / 9; add-only, default off; needs
// FABLE_RETAIL_CSALOPENAL_EAX_ERRORS and FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 for the codes and EnumToCRESULT): the two SDK header
// inlines those rows expand. EAXErrorToCRESULT is SDK 2.10 SalOpenAL.obj public ?EAXErrorToCRESULT@CSalOpenAL@@QAEHH@Z (the switch B's
// rows 0x00C71E10 / 0x00C71E90 write out; retail also keeps an out-of-line copy at 0x00C55850, byte-identical to the SDK COMDAT, no
// row). EAXGetGlobal is the inline body of ?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z (out of line at 0x00C55940), defined here
// only with FABLE_RETAIL_CSALOPENAL_EAXGET (its slot) and without FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE.
#if defined(FABLE_RETAIL_CSALOPENAL_EAXGET) && !defined(FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE)
 int EAXGetGlobal(const GUID* guid,unsigned int property,void* value,unsigned int size){return EAXGet(guid,property,0,value,size);}
#endif
 int EAXErrorToCRESULT(int error) {
  switch (error) {
  case AL_NO_ERROR: return C_OK;
  case AL_INVALID_NAME:
  case AL_INVALID_VALUE: return C_ERR_INVALIDPARAM;
  case AL_INVALID_OPERATION: return C_ERR_INVALIDPARAM;
  default: return EnumToCRESULT(error);
  }
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAXSETGLOBAL_OUTOFLINE
// Opt-in (NFB31 run eaxb, row 0x00C56250; add-only, default off): EAXSetGlobal as a declaration instead of the inline body below, for
// the row that defines retail's out-of-line copy (SDK 2.10 SalOpenAL.obj ?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z).
 int EAXSetGlobal(const GUID* guid,unsigned int property,void* value,unsigned int size);
#else
 int EAXSetGlobal(const GUID* guid,unsigned int property,void* value,unsigned int size){return EAXSet(guid,property,0,value,size);}
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAX3SETGLOBAL_OUTOFLINE
// Opt-in (NFB31 run eaxb, row 0x00C56590; add-only, default off): EAX3SetGlobal as a declaration instead of the inline body below, for
// the row that defines retail's out-of-line copy (SDK 2.10 SalOpenAL.obj ?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z).
 int EAX3SetGlobal(unsigned int property,void* value,unsigned int size);
#else
 int EAX3SetGlobal(unsigned int property,void* value,unsigned int size){return EAXSetGlobal(&SAL_EAX30_ListenerProperties,property,value,size);}
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
// Opt-in (NFB33 run buf, rows 0x00C574B0 / 0x00C57730 / 0x00C57690 and the callers 0x00C57800 / 0x00C72930 / 0x00C4DC40; add-only, default
// off; needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26 and FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31): what the buffer / error unit needs
// beyond B's members. GenSources is SDK 2.10 SalOpenALVoice.obj public ?GenSources@CSalOpenAL@@QAEXIPAI@Z (retail 0x00C574B0; its slot
// +0x44 is laid out only with FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS). GetEnumValue (retail 0x00C57730, slot +0xEC, "alGetEnumValue") has
// no SDK member: the retail library added the wrapper and its slot; name and signature are descriptive, after the AL prototype as the
// SDK's wrappers are. The slot of SourceQueueBuffers (+0x8C, SDK m_pSourceQueueBuffers; the member is declared by
// FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31) is laid out here only with FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES and without
// FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31. Also under this macro, below: the reference count +0x1B4 and two friend lines.
#ifdef FABLE_RETAIL_CSALOPENAL_GENSOURCES_INLINE
// Opt-in (NFB33 run buf, row 0x00C72930; add-only, default off; needs FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API and FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS): the SDK header's
// inline body of GenSources, for the TU that expands it in line. Without this macro GenSources is a declaration and row 0x00C574B0
// defines retail's out-of-line copy.
 void GenSources(unsigned int count, unsigned int* sources) {
  if (!m_pGenSources)
   m_pGenSources = (void (__cdecl*)(unsigned int, unsigned int*))GetALProcAddress("alGenSources");
  m_pGenSources(count, sources);
 }
#else
 void GenSources(unsigned int count, unsigned int* sources);
#endif
 int GetEnumValue(unsigned char* name);
#endif
private:
#ifdef FABLE_RETAIL_CSALOPENAL_DEVICE_API
 bool CheckDLL();                                              // 0x00C55980
 bool OpenDevice(const char* name);                            // 0x00C55AA0
 bool CreateAndMakeContext();                                  // 0x00C55B00
 void DestroyContext();                                        // 0x00C559C0
 void CloseDevice();                                           // 0x00C56290
 void ClearFunctionPointers();                                 // 0x00C55C80
 void ClearALFunctionPointers(bool all);                       // 0x00C55B70
 bool FindDefaultAudioDevice(char* name);                      // 0x00C55DA0: the SDK's returns the name and takes a bool*, retail's fills the caller's buffer
 bool IsCreativeHW();                                          // 0x00C562F0
 void InitializeParameters();                                  // 0x00C568F0
 bool IsALCExtensionPresent(const char* name) {                // 0x00C55A10
  if (!m_pIsALCExtensionPresent) {
   m_pIsALCExtensionPresent = (unsigned char (__cdecl*)(void*, const char*))::GetProcAddress(m_hModule, "alcIsExtensionPresent");
   if (!m_pIsALCExtensionPresent)
    return false;
  }
  return m_pIsALCExtensionPresent(m_pDevice, name) == 1;
 }
 unsigned char* GetALCString(int param) {                      // 0x00C55A60
  if (!m_pGetALCString)
   m_pGetALCString = (unsigned char* (__cdecl*)(void*, int))::GetProcAddress(m_hModule, "alcGetString");
  return m_pGetALCString(m_pDevice, param);
 }
 void* GetALProcAddress(const char* name) {
  if (m_bRouter)
   return ALGetProcAddress((unsigned char*)name);
  else
   return (void*)::GetProcAddress(m_hModule, name);
 }
 // Entry points, resolved on first use. A slot that no row calls through is an untyped pointer.
 HMODULE m_hModule;                                                          // +0x04 OpenAL32.dll or wrap_oal.dll
 void* (__cdecl* m_pOpenDevice)(const char*);                                // +0x08 "alcOpenDevice"
 void* (__cdecl* m_pCreateContext)(void*, int*);                             // +0x0C "alcCreateContext"
 unsigned char (__cdecl* m_pMakeContextCurrent)(void*);                      // +0x10 "alcMakeContextCurrent"
 void (__cdecl* m_pCloseDevice)(void*);                                      // +0x14 "alcCloseDevice"
 void (__cdecl* m_pDestroyContext)(void*);                                   // +0x18 "alcDestroyContext"
 void (__cdecl* m_pSuspendContext)(void*);                                   // +0x1C "alcSuspendContext"
 void (__cdecl* m_pProcessContext)(void*);                                   // +0x20 "alcProcessContext"
 unsigned char (__cdecl* m_pIsALCExtensionPresent)(void*, const char*);      // +0x24 "alcIsExtensionPresent"
 unsigned char* (__cdecl* m_pGetALCString)(void*, int);                      // +0x28 "alcGetString"
 void* m_pGenBuffers;                                                        // +0x2C
 void* m_pDeleteBuffers;                                                     // +0x30
 void* m_pIsBuffer;                                                          // +0x34
 void* m_pBufferData;                                                        // +0x38
 void* m_pGetBufferF;                                                        // +0x3C
 void* m_pGetBufferI;                                                        // +0x40
 void* m_pGenSources;                                                        // +0x44
 void* m_pDeleteSources;                                                     // +0x48
 void* m_pIsSource;                                                          // +0x4C
 void* m_pSourceF;                                                           // +0x50
 void* m_pSourceFv;                                                          // +0x54
 void* m_pSource3f;                                                          // +0x58
 void* m_pSourceI;                                                           // +0x5C
 void* m_pGetSourceF;                                                        // +0x60
 void* m_pGetSourceFv;                                                       // +0x64
 void* m_pGetSourceI;                                                        // +0x68
 void* m_pSourcePlay;                                                        // +0x6C
 void* m_pSourcePlayV;                                                       // +0x70
 void* m_pSourcePause;                                                       // +0x74
 void* m_pSourcePauseV;                                                      // +0x78
 void* m_pSourceStop;                                                        // +0x7C
 void* m_pSourceStopV;                                                       // +0x80
 void* m_pSourceRewind;                                                      // +0x84
 void* m_pSourceRewindV;                                                     // +0x88
 void* m_pSourceQueueBuffers;                                                // +0x8C
 void* m_pSourceUnqueueBuffers;                                              // +0x90
 void* m_pListenerF;                                                         // +0x94
 void (__cdecl* m_pListener3f)(int, float, float, float);                    // +0x98
 void* m_pListenerFv;                                                        // +0x9C
 void* m_pListenerI;                                                         // +0xA0
 void* m_pEnable;                                                            // +0xA4
 void* m_pDisable;                                                           // +0xA8
 void* m_pIsEnabled;                                                         // +0xAC
 void* m_pGetBoolean;                                                        // +0xB0
 void* m_pGetDouble;                                                         // +0xB4
 void* m_pGetFloat;                                                          // +0xB8
 void* m_pGetInteger;                                                        // +0xBC
 void* m_pGetBooleanV;                                                       // +0xC0
 void* m_pGetDoubleV;                                                        // +0xC4
 void* m_pGetFloatV;                                                         // +0xC8
 void* m_pGetIntegerV;                                                       // +0xCC
 unsigned char* (__cdecl* m_pGetString)(int);                                // +0xD0
 void (__cdecl* m_pDistanceModel)(int);                                      // +0xD4
 void* m_pDopplerFactor;                                                     // +0xD8
 void* m_pDopplerVelocity;                                                   // +0xDC
 void* m_pGetError;                                                          // +0xE0
 unsigned char (__cdecl* m_pIsExtensionPresent)(unsigned char*);             // +0xE4
 void* (__cdecl* m_pGetProcAddress)(unsigned char*);                         // +0xE8
 void* m_pGetEnumValue;                                                      // +0xEC "alGetEnumValue", retail only, name descriptive
 int (__cdecl* m_pEAXSet)(const GUID*, unsigned int, unsigned int, void*, unsigned int);// +0xF0
 int (__cdecl* m_pEAXGet)(const GUID*, unsigned int, unsigned int, void*, unsigned int);// +0xF4
 float m_fHeadroomGain;                                                      // +0xF8
 void* m_pDevice;                                                            // +0xFC
 void* m_pContext;                                                           // +0x100
 bool m_bRouter;                                                             // +0x104 the library resolves its al names through alGetProcAddress
 unsigned int m_ffUpdate;                                                    // +0x108
 bool m_bTriedToLoad;                                                        // +0x10C
 CSalSysMixerCtrl m_SysMixer;                                                // +0x110
 const char* m_strDevice;                                                    // +0x1AC
 bool m_bSuspended;                                                          // +0x1B0 retail only, name descriptive
 int m_nRefCount;                                                            // +0x1B4 retail only, name descriptive
#else
#ifdef FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
 // Inferred: the retail buffer reaches the SDK-private Suspend and Resume bodies.
 // Friendship tests that access path while keeping the SDK private API private.
 friend class CSalOpenALBuffer;
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
// NFB33 run buf (RN-NFB32-5, the friend-line form): the retail callers that expand the private Suspend / Resume / IsSuspended in line.
// 0x00C72930 is CSalOpenALVoice::Create; 0x00C4DC40 is still landed under the stand-in class CAudioBuffer (its self is not this run's).
 friend class CSalOpenALVoice;
 friend class CAudioBuffer;
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_ALC_QUERIES
// Opt-in (NFB31 run alc2, rows 0x00C55A10 / 0x00C55A60; add-only, default off; needs FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26; the device
// slot is laid out only where FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31 and FABLE_RETAIL_CSALOPENAL_EAXGET are off): the
// SDK-private ?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z and ?GetALCString@CSalOpenAL@@AAEPAEH@Z (SDK 2.10 SalOpenAL.obj), their
// entry-point slots +0x24 / +0x28 and the device handle +0xFC they pass. Declarations only: the rows define them.
 bool IsALCExtensionPresent(const char* name);
 unsigned char* GetALCString(int param);
#endif
 void* GetALProcAddress(const char* function_name) {
  if (m_bRouter)
   return ALGetProcAddress((unsigned char*)function_name);
  else
   return (void*)::GetProcAddress(m_hModule, function_name);
 }
#ifdef FABLE_RETAIL_CSALOPENAL_SUSPEND_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4D790; add-only, default off): Suspend as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (the SDK-private ?Suspend@CSalOpenAL@@AAEXXZ of SDK 2.10 SalOpenAL.obj; retail's body has one more store, m_bSuspended). The inline is unchanged.
 void Suspend();
#else
 void Suspend() {
  if (!m_pSuspendContext)
   m_pSuspendContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule,"alcSuspendContext");
  m_pSuspendContext(m_pContext);
  m_bSuspended = true;
 }
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_RESUME_OUTOFLINE
// Opt-in (NFB33 run buf, row 0x00C4D7D0; add-only, default off): Resume as a declaration instead of the inline body below, for the row
// that defines retail's out-of-line copy (the SDK-private ?Resume@CSalOpenAL@@AAEXXZ of SDK 2.10 SalOpenAL.obj; retail's body has one more store, m_bSuspended). The inline is unchanged.
 void Resume();
#else
 void Resume() {
  if (!m_pProcessContext)
   m_pProcessContext = (void (__cdecl*)(void*))::GetProcAddress(m_hModule,"alcProcessContext");
  m_pProcessContext(m_pContext);
  m_bSuspended = false;
 }
#endif
 bool IsSuspended() const { return m_bSuspended; } // Descriptive: native 0x00C4D810.
 HMODULE m_hModule;
 unsigned char Opaque008[0x14];
 void (__cdecl* m_pSuspendContext)(void*);
 void (__cdecl* m_pProcessContext)(void*);
#ifdef FABLE_RETAIL_CSALOPENAL_ALC_QUERIES
 unsigned char (__cdecl* m_pIsALCExtensionPresent)(void*, const char*);   // +0x24 "alcIsExtensionPresent"
 unsigned char* (__cdecl* m_pGetALCString)(void*, int);                    // +0x28 "alcGetString"
#else
 unsigned char Opaque024[8];
#endif
 void (__cdecl* m_pGenBuffers)(unsigned int, unsigned int*);
 void (__cdecl* m_pDeleteBuffers)(unsigned int, unsigned int*);
 unsigned char Opaque034[4];
 void (__cdecl* m_pBufferData)(unsigned int, int, void*, unsigned int, unsigned int);
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#ifdef FABLE_RETAIL_CSALOPENALVOICE_PLAYQUEUE_PASS31
 unsigned char Opaque03c[0x14];
 void (__cdecl* m_pSourceF)(unsigned int, int, float);
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
 void (__cdecl* m_pSourceFv)(unsigned int, int, float*);
 unsigned char Opaque058[4];
#else
 unsigned char Opaque054[8];
#endif
#else
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
 unsigned char Opaque03c[8];
 void (__cdecl* m_pGenSources)(unsigned int, unsigned int*);      // +0x44 "alGenSources"
#else
 unsigned char Opaque03c[0x0c];
#endif
 void (__cdecl* m_pDeleteSources)(unsigned int, unsigned int*);   // +0x48 "alDeleteSources"
 unsigned char Opaque04c[4];
 void (__cdecl* m_pSourceF)(unsigned int, int, float);            // +0x50 "alSourcef"
 void (__cdecl* m_pSourceFv)(unsigned int, int, float*);          // +0x54 "alSourcefv"
 unsigned char Opaque058[4];
#else
 unsigned char Opaque03c[0x20];
#endif
#endif
 void (__cdecl* m_pSourceI)(unsigned int, int, int);
#ifdef FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
 unsigned char Opaque060[0x0c];
 void (__cdecl* m_pSourcePlay)(unsigned int);   // +0x6C "alSourcePlay"
 unsigned char Opaque070[4];
 void (__cdecl* m_pSourcePause)(unsigned int);  // +0x74 "alSourcePause"
 unsigned char Opaque078[0x14];
#else
 unsigned char Opaque060[0x2c];
#endif
 void (__cdecl* m_pSourceQueueBuffers)(unsigned int, unsigned int, unsigned int*);
 unsigned char Opaque090[0x50];
#else
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
 unsigned char Opaque060[8];
 void (__cdecl* m_pGetSourceI)(unsigned int, int, int*);   // +0x68 "alGetSourcei"
#else
 unsigned char Opaque060[0x0c];
#endif
 void (__cdecl* m_pSourcePlay)(unsigned int);   // +0x6C "alSourcePlay"
 unsigned char Opaque070[4];
 void (__cdecl* m_pSourcePause)(unsigned int);  // +0x74 "alSourcePause"
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#ifdef FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
 unsigned char Opaque078[4];
 void (__cdecl* m_pSourceStop)(unsigned int);   // +0x7C "alSourceStop"
 unsigned char Opaque080[4];
#else
 unsigned char Opaque078[0x0c];
#endif
 void (__cdecl* m_pSourceRewind)(unsigned int); // +0x84 "alSourceRewind"
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
 unsigned char Opaque088[4];
 void (__cdecl* m_pSourceQueueBuffers)(unsigned int, unsigned int, unsigned int*);     // +0x8C "alSourceQueueBuffers"
#else
 unsigned char Opaque088[8];
#endif
 void (__cdecl* m_pSourceUnqueueBuffers)(unsigned int, unsigned int, unsigned int*);   // +0x90 "alSourceUnqueueBuffers"
#ifdef FABLE_RETAIL_CSALOPENAL_LISTENER_API
 unsigned char Opaque094[4];
 void (__cdecl* m_pListener3f)(int, float, float, float);   // +0x98 "alListener3f"
 unsigned char Opaque09c[0x34];
 unsigned char* (__cdecl* m_pGetString)(int);                // +0xD0 "alGetString"
 void (__cdecl* m_pDistanceModel)(int);                      // +0xD4 "alDistanceModel"
 unsigned char Opaque0d8[8];
#else
 unsigned char Opaque094[0x4c];
#endif
#else
 unsigned char Opaque078[0x68];
#endif
#else
 unsigned char Opaque060[0x80];
#endif
#endif
#else
 unsigned char Opaque03c[0xa4];
#endif
 int (__cdecl* m_pGetError)();
 unsigned char Opaque0e4[4];
 void* (__cdecl* m_pGetProcAddress)(unsigned char*);
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
 int (__cdecl* m_pGetEnumValue)(unsigned char*);   // +0xEC "alGetEnumValue" (retail-only slot; descriptive name)
#else
 unsigned char Opaque0ec[4];
#endif
 int (__cdecl* m_pEAXSet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
#ifdef FABLE_RETAIL_CSALOPENAL_EAXGET
 int (__cdecl* m_pEAXGet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
#else
 unsigned char Opaque0f4[4];
#endif
 float m_fHeadroomGain;
 unsigned char Opaque0fc[4];
#else
#ifdef FABLE_RETAIL_CSALOPENAL_EAXGET
 int (__cdecl* m_pEAXGet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
 unsigned char Opaque0f8[8];
#else
#ifdef FABLE_RETAIL_CSALOPENAL_ALC_QUERIES
#ifdef FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
 unsigned char Opaque0f4[4];
 float m_fHeadroomGain;   // +0xF8: 2^-headroom (SetHeadroom); the name B's DIMENSION_PARAMS_PASS31 branch gives this slot
#else
 unsigned char Opaque0f4[8];
#endif
 void* m_pDevice;   // +0xFC: the alc device handle (the argument of alcIsExtensionPresent / alcGetString)
#else
 unsigned char Opaque0f4[0x0c];
#endif
#endif
#endif
 void* m_pContext;
 bool m_bRouter;
#ifdef FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
 unsigned char Opaque105[3];
 unsigned int m_ffUpdate;
 unsigned char Opaque10c[0xa4];
#else
 unsigned char Opaque105[0xab];
#endif
 bool m_bSuspended; // Descriptive: native Suspend and Resume write +0x1B0.
#ifdef FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
 unsigned char Opaque1b1[3];
 int m_nRefCount;   // +0x1B4 (retail-only; descriptive): counted up by the buffer's Create 0x00C4DC40
#endif
#else
 void* m_hModule;
 unsigned char Opaque008[0xe0];
 void* (__cdecl* m_pGetProcAddress)(unsigned char*);
 unsigned char Opaque0ec[4];
 int (__cdecl* m_pEAXSet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
#ifdef FABLE_RETAIL_CSALOPENAL_EAXGET
 int (__cdecl* m_pEAXGet)(const GUID*,unsigned int,unsigned int,void*,unsigned int);
 unsigned char Opaque0f8[0xb8];
#else
 unsigned char Opaque0f4[0xbc];
#endif
#endif
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_LOADDLL_DECL
public:
    bool LoadDLL(bool);
#endif
};
#ifdef FABLE_RETAIL_CSALOPENAL_DEVICE_API
FABLE_STATIC_ASSERT_AT(740, sizeof(CSalOpenAL)==0x1B8);
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_QUEUE_API_PASS31
inline void CSalOpenAL::SourceQueueBuffers(unsigned int source, unsigned int count, unsigned int* buffers) {
 if (!m_pSourceQueueBuffers)
  m_pSourceQueueBuffers=(void (__cdecl*)(unsigned int,unsigned int,unsigned int*))GetALProcAddress("alSourceQueueBuffers");
 m_pSourceQueueBuffers(source,count,buffers);
}
#endif
#ifdef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
inline void* CSalOpenAL::ALGetProcAddress(unsigned char* name)
{
    if (!m_pGetProcAddress) {
        m_pGetProcAddress = (void* (__cdecl*)(unsigned char*))::GetProcAddress(m_hModule, "alGetProcAddress");
        if (m_bRouter)
            m_pGetProcAddress = (void* (__cdecl*)(unsigned char*))m_pGetProcAddress((unsigned char*)"alGetProcAddress");
    }
    return m_pGetProcAddress(name);
}
#endif
#ifdef FABLE_RETAIL_CSALOPENAL_EAX3SETSOURCE_OUTOFLINE
#ifndef FABLE_RETAIL_CSALOPENALVOICE_DIMENSION_PARAMS_PASS31
extern const GUID SAL_EAX30_BufferProperties;
#endif
#endif
extern CSalOpenAL g_OpenAL;
#endif
