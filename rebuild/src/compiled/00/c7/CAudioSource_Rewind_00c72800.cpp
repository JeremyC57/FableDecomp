// CSalOpenALVoice::SetPlayCursor(unsigned int nCursor) -- only cursor 0 is supported: read the source state (alGetSourcei AL_SOURCE_STATE), rewind the OpenAL source (alSourceRewind) and start it again when it had been playing (AL_PLAYING)
// Leaf: ?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C72800, 179 bytes, thiscall `ret 4`. The state local lives in the dead argument slot. Slot 14 of the
//   OpenAL voice vftables 0x012BEE40 (??_7CSalOpenALVoice), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?SetPlayCursor@CSalOpenALVoice@@UAEXI@Z: the same instruction
//   sequence as retail (179 bytes both, 58 / 58 instructions, 0 structural differences, 3 layout-only differences; R-NFB23-1), at the
//   SetPlayCursor slot of the SDK's ??_7CSalOpenALVoice. No PDB set names it. Was the stand-in ?Rewind@CAudioSource@@UAEXJ@Z on a
//   row-local voice model (NFB29 run spc).
// Shape: the reference local `CSalOpenAL& context = GetOpenAL();` gives retail's this-in-edi / m_uiVoice-in-esi colouring (the landed
//   row's reference-local shape, kept).
// Callees: on the global OpenAL platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0, through engine/CSalOpenAL.h: the header inlines
//   GetSourceI ("alGetSourcei" into +0x68) and SourceRewind ("alSourceRewind" into +0x84), resolved through
//   ?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z 0x00C4D740 or the GetProcAddress import, then ?SourcePlay@CSalOpenAL@@QAEXI@Z 0x00C575F0
//   (respelt from the stand-in ?SourcePlay@CAudioContext@@QAEXK@Z in NFB30 run play). The row-local stand-in platform model
//   CAudioContext / g_AudioContext of NFB29 run spc is gone.
// Model: engine/CSalOpenALVoice.h (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member; m_uiVoice +0x58;
//   B's FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31 gives GetOpenAL()), engine/CSalOpenAL.h (opt-ins
//   FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE and FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES).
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
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE
#define FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"

void CSalOpenALVoice::SetPlayCursor(unsigned int nCursor)
{
    if (nCursor)
        return;
    CSalOpenAL& context = GetOpenAL();
    int state;
    context.GetSourceI(m_uiVoice, 0x1010 /* AL_SOURCE_STATE */, &state);
    context.SourceRewind(m_uiVoice);
    if (state == 0x1012 /* AL_PLAYING */)
        context.SourcePlay(m_uiVoice);
}
