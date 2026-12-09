// CSalSwBaseVoice::MixReverbInput -- retail: ret 0Ch
// Leaf: ?MixReverbInput@CSalSwBaseVoice@@MAEXPAVCSalReverb@@AAVCSalSwBuffer@@I@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F580, 3 bytes, thiscall. Vftable slot 25 of 0x012B5C60 / 0x012B5CD0.
// Name: GameCODA 2.10 SDK spelling (SDK 2.10 declares it pure in CSalSwBaseVoice (SalPlatform.obj ??_7CSalSwBaseVoice slots 33/34 = __purecall, overridden by ?MixReverbInput@CSalSw2DVoice@@MAE... in the same slots); the native fork gives it this empty body); one source (descriptive_names basis one-source:gamecoda-sdk). No PDB set names it.
//   Was the stand-in ?Hook@T@@QAEXHHH@Z (NFB18 slotleaf, PRIORITY nfb6: a cut closed under one name, evidence/CUTS.tsv).
// Model: engine/CSalSwBaseVoice.h (shared header, existing opt-ins only).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::MixReverbInput(CSalReverb *,CSalSwBuffer &,unsigned int )
{
}
