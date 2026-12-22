// `anonymous namespace'::CCreatureAction_KrakenLowAttackOutOf::IsUsingAnimationMovement() const -- returns false.
// Leaf: ?IsUsingAnimationMovement@CCreatureAction_KrakenLowAttackOutOf@?A0xed2aa56f@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009256E0, 3 bytes (xor al,al ; ret). Identity: slot 57 of the primary vftable 0x01290DBC (RTTI .?AVCCreatureAction_KrakenLowAttackOutOf@?A0x29922355@@).
// Name: FableWin.pdb ?IsUsingAnimationMovement@CCreatureAction_KrakenLowAttackOutOf@?A0xe2035276@@UBE_NXZ, and the donor vftable of the class holds it at the same slot; the PDB-named landed rows of the related action
//   classes hold IsUsingAnimationMovement at slot 57. The namespace hash differs per build, so the Leaf line stops at ?A0x. Was the gap-scan stand-in ?Get@T@@QAE_NXZ.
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
bool CCreatureAction_KrakenLowAttackOutOf::IsUsingAnimationMovement() const
{
    return false;
}
}
