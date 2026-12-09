// CSalOpenAL::SetCaps() -- slot 3 of the OpenAL platform: fill the platform-fixed fields of the global capability record g_SalCaps (hardware 2D and 3D voice formats 3, output configuration 0, two speakers, speaker mask 0, one hardware reverb)
// Leaf: ?SetCaps@CSalOpenAL@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56060, 48 bytes, thiscall, plain `ret` (`this` is not read). No call site; its one absolute
//   reference is slot 3 of vftable 0x012B8C18.
// Name: one-source, GameCODA SDK 2.10 CODAApi.lib Release SalOpenAL.obj ?SetCaps@CSalOpenAL@@UAEXXZ: the same instruction sequence as
//   retail over the row length (48 bytes both, 9 / 9 instructions, 0 structural and 0 layout differences), and all six SDK relocations
//   go to ?g_SalCaps@@3U_CCAPS@@A at the displacements retail uses from 0x0139C988 (+0x0C, +0x24, +0x78, +0x7C, +0x80, +0x94), the
//   address landed rows already bind as g_SalCaps (witness 0x00C3DB80). The slot position agrees: slot 3 of the SDK ??_7CSalOpenAL@@6B@.
//   No PDB set names it. Was the stand-in ?SetDefaultSpeakerConfig@CAudioContext@@UAEXXZ writing six address-named globals (NFB32 run caps).
// Shape: one `mov eax,3` for the two 3s, one `xor eax,eax` for the two zeros, immediates for 2 and 1.
// Model: engine/CSalOpenAL.h (B's header; opt-in FABLE_RETAIL_CSALOPENAL_CREATE_VOICE of NFB28 declares the virtual), reached through
//   engine/CSalOpenALVoice.h (RN-NFB30-1); the record is engine/CodaCaps.h's _CCAPS.
#define FABLE_RETAIL_CSALOPENALVOICE_ENVELOPE_PASS29
#define FABLE_RETAIL_CSALOPENALVOICE_CALCPARAMS_PASS31
#define FABLE_RETAIL_CODA_OPENAL_BUFFER_PASS26
#define FABLE_RETAIL_CCODACONTEXT_PROCESS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#include "engine/CSalOpenALVoice.h"

void CSalOpenAL::SetCaps()
{
    g_SalCaps.HW2DVoice.ffFormats = 3;
    g_SalCaps.HW3DVoice.ffFormats = 3;
    g_SalCaps.ffOutputConfig = 0;
    g_SalCaps.nSpeakers = 2;
    g_SalCaps.ffSpeakers = 0;
    g_SalCaps.nHWReverbs = 1;
}
