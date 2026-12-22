// `anonymous namespace'::CCreatureAction_SummonerChargeSuccess::IsToFaceTargetAtStart() const -- returns true.
// Leaf: ?IsToFaceTargetAtStart@CCreatureAction_SummonerChargeSuccess@?A0x810b5dae@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00970410, 3 bytes (mov al,1 ; ret). Identity: slot 74 of the primary vftable 0x0129733C (RTTI .?AVCCreatureAction_SummonerChargeSuccess@?A0xe09fd86b@@).
// Name: FableWin.pdb ?IsToFaceTargetAtStart@CCreatureAction_SummonerChargeSuccess@?A0x0ef6cb01@@UBE_NXZ, and the donor vftable of the class holds it at the same slot; the PDB-named landed rows of the related action
//   classes hold IsToFaceTargetAtStart at slot 74. The namespace hash differs per build, so the Leaf line stops at ?A0x. Was the gap-scan stand-in ?Get@T@@QAE_NXZ.
// Model: the shared engine/CAIStateGroup_SummonerCharge.h; this row defines one member.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_SUMMONERCHARGE_ACTIONS
#include "engine/CAIStateGroup_SummonerCharge.h"
namespace {
bool CCreatureAction_SummonerChargeSuccess::IsToFaceTargetAtStart() const
{
    return true;
}
}
