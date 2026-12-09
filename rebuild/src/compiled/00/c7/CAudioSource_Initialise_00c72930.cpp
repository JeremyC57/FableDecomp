// CSalOpenALVoice::Create(const CCodaSource* pcSource) -- the OpenAL voice set-up: run CSalBaseVoice::Create, then clear the AL error state and, with the global context suspended (restored only if it was running), generate this voice's AL source name into m_uiVoice; returns the platform's translated AL error
// Leaf: ?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C72930, 259 bytes, thiscall, `ret 4`. Slot 1 of the OpenAL voice vftables 0x012BEE40
//   (??_7CSalOpenALVoice), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice), overriding
//   ?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z 0x00C596E0.
// Name: slot-position (SDK 2.10 fork; body differs). GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj defines
//   ?Create@CSalOpenALVoice@@UAEHPBVCCodaSource@@@Z, the override at the Create slot of the SDK's ??_7CSalOpenALVoice, but its body
//   is not retail's (154 v 259 bytes, 41 structural differences: retail suspends the context around alGenSources and resolves the
//   entry points in line). The name is the slot's (R-NFB26-1). No PDB set names it. Was the stand-in
//   ?Initialise@CAudioSource@@UAEJPAVCAudioObject@@@Z on a row-local voice class (NFB29 run create).
// Callees: ?Create@CSalBaseVoice@@UAEHPBVCCodaSource@@@Z 0x00C596E0 (direct call); on the platform object
//   ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0: ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 / the GetProcAddress import for
//   "alGetError", "alcSuspendContext", "alGenSources", "alcProcessContext", the resolved cdecl entry points, and the out-of-line
//   ?CheckError@CSalOpenAL@@QAEHXZ 0x00C4DBE0. The row-local stand-in platform model CAudioContext / g_AudioContext is gone (NFB33 run
//   buf).
// Shape: the platform's header inlines GetError (result dropped), Suspend, GenSources and Resume expanded in line; the previous
//   suspended flag (IsSuspended) lives in bl across the calls.
// Model: engine/CSalOpenALVoice.h (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member; m_uiVoice +0x58);
//   engine/CSalOpenAL.h (B's header) with the opt-ins of NFB33 run buf: FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API (GenSources, its
//   slot, and the friend line that lets this class use the platform's private Suspend / Resume / IsSuspended, RN-NFB32-5) and
//   FABLE_RETAIL_CSALOPENAL_GENSOURCES_INLINE (the inline body).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_QUEUE_CORE_PASS31
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#define FABLE_RETAIL_CSALOPENAL_GENSOURCES_INLINE
#include "engine/CSalOpenALVoice.h"

int CSalOpenALVoice::Create(const CCodaSource* pcSource)
{
    int result = CSalBaseVoice::Create(pcSource);
    if (result < 0)
        return result;
    g_OpenAL.GetError();
    bool wasSuspended = g_OpenAL.IsSuspended();
    g_OpenAL.Suspend();
    g_OpenAL.GenSources(1, &m_uiVoice);
    if (!wasSuspended)
        g_OpenAL.Resume();
    return g_OpenAL.CheckError();
}
