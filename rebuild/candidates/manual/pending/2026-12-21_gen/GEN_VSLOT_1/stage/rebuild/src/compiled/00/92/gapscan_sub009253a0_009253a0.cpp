// `anonymous namespace'::CCreatureAction_KrakenRiseUp::IsToFaceTargetAtStart() const -- returns true.
// Leaf: ?IsToFaceTargetAtStart@CCreatureAction_KrakenRiseUp@?A0x711a2f13@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009253A0, 3 bytes (mov al,1 ; ret). Identity: slot 74 of the primary vftable 0x01290594 (RTTI .?AVCCreatureAction_KrakenRiseUp@?A0x29922355@@).
// Name: FableWin.pdb ?IsToFaceTargetAtStart@CCreatureAction_KrakenRiseUp@?A0xe2035276@@UBE_NXZ, and the donor vftable of the class holds it at the same slot; the PDB-named landed rows of the related action
//   classes hold IsToFaceTargetAtStart at slot 74. The namespace hash differs per build, so the Leaf line stops at ?A0x. Was the gap-scan stand-in ?Get@T@@QAE_NXZ.
// Model: the shared engine/CCreatureAction_KrakenRoar.h; this row defines one member.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_KRAKEN_ATTACK_ACTIONS
class CSoundPair;
class CAnimationEntry;
#include "engine/CCreatureAction_KrakenRoar.h"
namespace {
bool CCreatureAction_KrakenRiseUp::IsToFaceTargetAtStart() const
{
    return true;
}
}
