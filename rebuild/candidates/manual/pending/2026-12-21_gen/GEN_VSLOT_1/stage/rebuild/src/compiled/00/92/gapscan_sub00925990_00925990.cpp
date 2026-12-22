// `anonymous namespace'::CCreatureAction_KrakenRoarLoop::IsUsingAnimationMovement() const -- returns false.
// Leaf: ?IsUsingAnimationMovement@CCreatureAction_KrakenRoarLoop@?A0x79861c79@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00925990, 3 bytes (xor al,al ; ret). Identity: slot 57 of the primary vftable 0x01291494 (RTTI .?AVCCreatureAction_KrakenRoarLoop@?A0x29922355@@).
// Name: FableWin.pdb ?IsUsingAnimationMovement@CCreatureAction_KrakenRoarLoop@?A0xe2035276@@UBE_NXZ, and the donor vftable of the class holds it at the same slot; the PDB-named landed rows of the related action
//   classes hold IsUsingAnimationMovement at slot 57. The namespace hash differs per build, so the Leaf line stops at ?A0x. Was the gap-scan stand-in ?Get@T@@QAE_NXZ.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_KRAKEN_ROAR
class CSoundPair;
class CAnimationEntry;
#include "engine/CCreatureAction_KrakenRoar.h"
namespace {
bool CCreatureAction_KrakenRoarLoop::IsUsingAnimationMovement() const
{
    return false;
}
}
