// CCreatureAction_SpiritAttack::CCreatureAction_SpiritAttack(CThingCreatureBase&) -- base CCreatureActionBase(creature, zeroed CSoundPair, 0, 0), own vtable (0x01275D74), two default CIntelligentPointer members at +0xa8 / +0xb0
// Leaf: ??0CCreatureAction_SpiritAttack@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008546C0, length 96 bytes.
// Identity: Ego_r.pdb 0x00843A30 + FableWin.pdb 0x0287A740 ??0CCreatureAction_SpiritAttack@@QAE@AAVCThingCreatureBase@@@Z (by reference; the only
//   non-copy ctor in both sets; NAME_FIXES_QUEUE PRIORITY def5, agent DEF). BEH4 run ctorref (2026-12-06): moved off the row-local model onto
//   engine/CCreatureAction_SpiritAttack.h (_TYPED + add-only opt-in _CTOR) and engine/CCreatureActionBase.h (add-only opt-in _SOUNDCTOR, the base
//   ctor 0x00693C70 ??0CCreatureActionBase@@QAE@AAVCThingCreatureBase@@ABVCSoundPair@@JJ@Z, Ego_r.pdb + FableWin.pdb, the landed row's Leaf).
// Callees: CCreatureActionBase::CCreatureActionBase(CThingCreatureBase&, const CSoundPair&, long, long) @ 0x00693C70,
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (twice; each followed by the CIntelligentPointer<CThing> vtable 0x01238C6C).
// Shape: the sound pair is zeroed by its inline constructor (register-zeroed stack stores; the two trailing zero arguments are
// pushed from the same register); the vtable store sits between the base call and the first member constructor.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_TYPED
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_PERFORMACTION
#define FABLE_RETAIL_CCREATUREACTION_SPIRITATTACK_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CSoundPair.h"
#include "engine/CCreatureAction_SpiritAttack.h"

CCreatureAction_SpiritAttack::CCreatureAction_SpiritAttack(CThingCreatureBase& creature)
    : CCreatureActionBase(creature, CSoundPair(), 0, 0)
{
}
