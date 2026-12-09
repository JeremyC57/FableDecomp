// CSalOpenALVoice::Release() -- release the OpenAL voice: stop the AL source when it is playing or paused, detach its buffer (AL_BUFFER = 0), then, with the global context suspended (processed again only if it was running), delete the AL source name m_uiVoice
// Leaf: ?Release@CSalOpenALVoice@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C72620, 385 bytes, thiscall, `ret`. Slot 2 of the OpenAL voice vftables 0x012BEE40
//   (??_7CSalOpenALVoice), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice): its only references. It
//   overrides ?Release@CSalBaseVoice@@UAEXXZ 0x00C59710.
// Name: slot-position (SDK 2.10 fork; body differs). GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj defines
//   ?Release@CSalOpenALVoice@@UAEXXZ, the override at the Release slot of the SDK's ??_7CSalOpenALVoice (the fork's order puts
//   Release in slot 2, FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER), but its body is not retail's (232 v 385 bytes, 67 structural
//   differences). The name is the slot's (R-NFB26-1). No PDB set names it. Was the stand-in ?Stop@CAudioSource@@UAEXXZ on a
//   row-local voice class (NFB29 run release).
// Callees (all SDK header inlines of the platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0, expanded in line; engine/CSalOpenAL.h,
//   B's header, reached through engine/CSalOpenALVoice.h): GetSourceI (+0x68), SourceStop (+0x7C), SourceI (+0x5C), the private Suspend
//   (+0x1C) / Resume (+0x20) / IsSuspended (the existing `friend class CSalOpenALVoice;` line of FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API),
//   DeleteSources (+0x48); al entry points through ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 when m_bRouter (+0x104) is set,
//   else the GetProcAddress import on m_hModule (+4). The row-local stand-in platform binder CAudioContext / g_AudioContext is gone
//   (NFB34 run rel; it bound 0x00C4D740 as ?GetProcAddress@CAudioContext). One header opt-in is new:
//   FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE (the SDK inline body of SourceStop; retail's out-of-line copy is row 0x00C57640).
// Shape: the AL enums AL_SOURCE_STATE 0x1010, AL_PLAYING 0x1012, AL_PAUSED 0x1013, AL_BUFFER 0x1009. The previous Suspended flag
//   rides in bl across the delete (as in Create). The reference local `CSalOpenAL& context = g_OpenAL;` is what gives
//   retail's registers (kept from the landed row: with direct `g_OpenAL.` calls VC7.1 swaps esi / edi, 384 v 385 bytes).
// Model: engine/CSalOpenALVoice.h (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member; m_uiVoice +0x58).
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
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENAL_SOURCE_STOP
#define FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS
#define FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE
#define FABLE_RETAIL_CSALOPENAL_BUFFER_ERROR_API
#include "engine/CSalOpenALVoice.h"

enum { AL_BUFFER = 0x1009, AL_SOURCE_STATE = 0x1010, AL_PLAYING = 0x1012, AL_PAUSED = 0x1013 };

void CSalOpenALVoice::Release()
{
    int state;
    CSalOpenAL& context = g_OpenAL;
    context.GetSourceI(m_uiVoice, AL_SOURCE_STATE, &state);
    if (state == AL_PLAYING || state == AL_PAUSED)
        context.SourceStop(m_uiVoice);
    context.SourceI(m_uiVoice, AL_BUFFER, 0);
    bool wasSuspended = context.IsSuspended();
    context.Suspend();
    context.DeleteSources(1, &m_uiVoice);
    if (!wasSuspended)
        context.Resume();
}
