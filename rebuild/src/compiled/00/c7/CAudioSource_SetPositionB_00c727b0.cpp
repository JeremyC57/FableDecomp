// CSalOpenALVoice::Stop(CREFTIME rtStop) -- a zero stop time clears the pending-stop bit 0x80 of m_ffParams, pauses the OpenAL source (alSourcePause on m_uiVoice) and returns true; any other time raises 0x80, is stored in m_rtStop and returns false
// Leaf: ?Stop@CSalOpenALVoice@@UAE_N_J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C727B0, 65 bytes (+ int3 padding), thiscall `ret 8`; slot 11 of the OpenAL voice vftables
//   0x012BEE40 (??_7CSalOpenALVoice, ctor 0x00C72600), 0x012B8CC8 (??_7CSalOpenAL3DVoice) and 0x012B8D48 (??_7CSalOpenAL2DVoice). The
//   software voice's override is ?Stop@CSalSwBaseVoice@@UAE_N_J@Z 0x00C5A210 (same shape, raising 0x100 instead of pausing).
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenALVoice.obj ?Stop@CSalOpenALVoice@@UAE_N_J@Z: the same instruction
//   sequence as retail (65 bytes both, 20 / 20 instructions, 0 structural differences, 1 layout-only difference; R-NFB23-1), at the
//   Stop slot of the SDK's ??_7CSalOpenALVoice. No PDB set names it. Was the stand-in ?SetPositionB@CAudioSource@@UAE_NKK@Z on a
//   row-local voice model (NFB29 run stop).
// Callee: ?SourcePause@CSalOpenAL@@QAEXI@Z 0x00C72560 on the global OpenAL platform object ?g_OpenAL@@3VCSalOpenAL@@A 0x0143BDB0 (respelt
//   from the stand-in ?SourcePause@CAudioContext@@QAEXK@Z in NFB30 run pause; the row-local platform model CAudioContext /
//   g_AudioContext of NFB29 run stop is gone).
// Model: engine/CSalOpenALVoice.h (existing opt-in FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES declares the member; m_uiVoice +0x58,
//   m_ffParams +0x2C, m_rtStop +0x18; B's FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31 gives GetOpenAL()), engine/CSalOpenAL.h (opt-in
//   FABLE_RETAIL_CSALOPENAL_SOURCE_PLAY_PAUSE declares SourcePause).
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
#define FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES
#define FABLE_RETAIL_CSALOPENALVOICE_CTOR
#define FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES
#include "engine/CSalOpenALVoice.h"

bool CSalOpenALVoice::Stop(CREFTIME rtStop)
{
    if (0 == rtStop) {
        m_ffParams &= ~0x80;
        GetOpenAL().SourcePause(m_uiVoice);
        return true;
    }
    else {
        m_ffParams |= 0x80;
        m_rtStop = rtStop;
        return false;
    }
}
