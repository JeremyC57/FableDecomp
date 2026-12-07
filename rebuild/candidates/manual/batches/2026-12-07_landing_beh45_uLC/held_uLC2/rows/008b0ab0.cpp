// CCombatSequenceBase::CCombatSequenceBase(CThingCreatureBase& creature, CThingCreatureBase& target) -- store the creature and target, clear the action vector and reset the sequence state
// Leaf: ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B0AB0, 96 bytes, thiscall, `ret 8`.
// Identity (proven): Ego_r.pdb 0x008EC040 + FableWin.pdb ??0CCombatSequenceBase@@QAE@AAVCThingCreatureBase@@0@Z (public; the class's only
//   constructor); it stores vtable 0x01278FEC (RTTI .?AVCCombatSequenceBase@@, slot 0 the ??_G 0x008B3430) and the two references at
//   +0x1C / +0x20.
// Callees: std::__copy<CCombatAction*, CCombatAction*, int> 0x008B25C0 and std::__destroy_aux<CCombatAction*> 0x008B3010 -- the inlined
//   STLport vector::clear() -> erase(begin(), end()) -> __copy_ptrs + _Destroy.
// Model (agent BEH45, 2026-12-07, run uLC): the shared engine/CCombatSequenceBase.h (NEW opt-in FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR: the
//   constructor declaration) with its std::vector<CCombatAction> (stlport/fable_containers.h) and engine/CCombatAction.h, was a row-local
//   class with a hand-written STLport vector. FABLE_RETAIL_STLP_COPY_NOINLINE / FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL keep the two
//   helpers out of line with their bodies visible, so VC7.1 homes the empty tag temporaries in the dead `creature` argument slot as retail
//   does (GOTCHAS 24l). The destructor 0x008B0A60 is defined here too (the retail TU's), so the emitted ??_G expands it as retail 0x008B3430
//   does (pick-any EQ).
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_VIRTUALS
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE_CTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"
#include "engine/CCombatSequenceBase.h"

CCombatSequenceBase::CCombatSequenceBase(CThingCreatureBase& creature, CThingCreatureBase& target)
    : Creature(creature), Target(target)
{
    CombatActions.clear();
    NoAvailableActions = 0;
    CurrentActionIndex = 0;
    Running = false;
    CreateCalled = false;
}

CCombatSequenceBase::~CCombatSequenceBase()
{
}
