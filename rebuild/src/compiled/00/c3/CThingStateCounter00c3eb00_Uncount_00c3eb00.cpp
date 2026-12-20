// CSalPlatform::DecPlayingVoices(const CSalVoice* pVoice) -- one voice stopped playing: lower the hardware count (+0x1D0) for a hardware
//   voice, else the software 3D count (+0x1CC) for a 3D voice, else the software 2D count (+0x1C8)
// Leaf: ?DecPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3EB00, 84 bytes (+ int3 padding to 96), thiscall `ret 4`.
// Name: GameCODA SDK 2.10 CODAApi.lib SalPlatform.obj ?DecPlayingVoices@CSalPlatform@@QAEXPBVCSalVoice@@@Z (84 bytes): the same body;
//   the only differences are the two virtual slots (IsSoftware +0x10 / Is3D +0x14 in the retail CSalVoice slot order, +0x34 / +0x38 in
//   the SDK's). One source (the PDBs hold no GameCODA name), descriptive line. Its increment counterpart IncPlayingVoices is 0x00C3EAA0.
//   Was the made-up ?Uncount@CThingStateCounter_00c3eb00@@QAEXPAUCThing_Retail@@@Z (chunk label "CIsThingConscious::operator()").
// Model: engine/CSalPlatform.h CSalPlatform (playing-voice counters m_nSw2DVoicesPlaying +0x1C8, m_nSw3DVoicesPlaying +0x1CC,
//   m_nHwVoicesPlaying +0x1D0), engine/CSalVoice.h (retail slot order).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#include "engine/CCodaObject.h"
#include "engine/CSalVoice.h"
#include "engine/CSalPlatform.h"

void CSalPlatform::DecPlayingVoices(const CSalVoice* pVoice)
{
    if (!pVoice->IsSoftware())
        m_nHwVoicesPlaying--;
    else if (pVoice->Is3D())
        m_nSw3DVoicesPlaying--;
    else
        m_nSw2DVoicesPlaying--;
}
