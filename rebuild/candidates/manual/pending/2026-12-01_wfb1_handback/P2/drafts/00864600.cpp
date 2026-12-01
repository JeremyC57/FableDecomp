// NCreatureAI::IsAwareOfThingMoreGenerous(const CThingAICreature* creature, const CThing* thing, bool check_line_of_sight) -- whether the
//   creature is aware of the thing by the looser rule: the shared awareness test with CTCPerceiveThing::IsAwareOfThing (the awareness timer
//   still running) as the perception predicate
// Leaf: ?IsAwareOfThingMoreGenerous@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00864600, 18 bytes, __fastcall (creature ecx, thing edx, the bool on the stack), `ret 4`:
//   `mov eax,[esp+4] ; push offset 0x00643B3B ; push eax ; call 0x00864250 ; ret 4` (ecx / edx pass straight through).
// Name: Ego_r.pdb 0x00834B10 + FableWin.pdb 0x02817D40 ?IsAwareOfThingMoreGenerous@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z; the
//   Ego_r order IsAwareOfThing 0x00834AF0 / IsAwareOfThingMoreGenerous 0x00834B10 / IsAwareOfPosition 0x00834B30 is the retail order
//   0x008645E0 / 0x00864600 / 0x00864620, and this is the wrapper that passes the other predicate (the landed twin 0x008645E0 passes
//   CanSeeOrSmellPerceivedThing 0x00661600). Callee: the anonymous-namespace IsAwareOfThingImplementation 0x00864250 (Ego_r.pdb
//   ?IsAwareOfThingImplementation@?A0x4b0ddf32@@YI_NPBVCThingAICreature@@PBVCThing@@_NP8CTCPerceiveThing@@BE_NXZ@Z; TU-local, so the
//   relocation names this TU's own `?A0x...` hash) with the member predicate ?IsAwareOfThing@CTCPerceiveThing@@QBE_NXZ 0x00643B3B
//   (Ego_r.pdb + FableWin.pdb; out of line in retail, bound by the landed 0x00864700).
// wfb1 (2026-12-01): was the stand-in fn_00864600 calling h_00864600 with the predicate's address typed as a number (purity grade
//   baked_address; catalog CMainGameComponent::BeginInputLoading, propagated). The predicate is now the member pointer, a relocation.
//   CTCPerceiveThing is the shared engine/CTCPerceiveThing.h class (FABLE_RETAIL_CTCPERCEIVETHING + _AWARENESS + _AWARE_CALLED: single base
//   CTCBase, so the member pointer stays 4 bytes; IsAwareOfThing declared, not expanded). engine/NCreatureAI.h does not declare this
//   function yet, so it is defined in its namespace here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARE_CALLED
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/NCreatureAI.h"
#include "engine/CTCPerceiveThing.h"
namespace {
bool __fastcall IsAwareOfThingImplementation(const CThingAICreature* creature, const CThing* thing, bool check_line_of_sight,
                                             bool (CTCPerceiveThing::*is_aware)() const);   // 0x00864250
}
namespace NCreatureAI {
bool FABLE_FASTCALL IsAwareOfThingMoreGenerous(const CThingAICreature* creature, const CThing* thing, bool check_line_of_sight)
{
    return IsAwareOfThingImplementation(creature, thing, check_line_of_sight, &CTCPerceiveThing::IsAwareOfThing);
}
}
