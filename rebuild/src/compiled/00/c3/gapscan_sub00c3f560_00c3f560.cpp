// CSalSwBaseVoice::GetPlatformBufferLoopStart -- retail: xor eax,eax; ret
// Leaf: ?GetPlatformBufferLoopStart@CSalSwBaseVoice@@MAEIXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F560, 3 bytes, thiscall. Vftable slot 20 of the four software voice vftables.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 CODAApi.lib Release SalSwBaseVoice.obj defines this symbol with byte-identical code); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?Get@T@@QAEHXZ (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSwBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

unsigned int CSalSwBaseVoice::GetPlatformBufferLoopStart()
{
    return 0;
}
