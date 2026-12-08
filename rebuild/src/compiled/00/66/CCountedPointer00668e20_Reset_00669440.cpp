// CCountedPointer<CCreatureInteraction>::Reset(CCreatureInteraction* data) -- drop the current share (destroying the interaction on the last reference), then adopt data with a fresh count block
// Leaf: ?Reset@?$CCountedPointer@VCCreatureInteraction@@@@QAEXPAVCCreatureInteraction@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00669440, 103 bytes, thiscall, `ret 4`. Stores DeleteData 0x00668E20.
// Name (NFB9 2026-12-08, run dd2_ci; was the stand-in CCountedPointer_00668e20::Reset with a local count-block model): Ego_r.pdb 0x00545640 and
//   FableWin.pdb 0x01DA3F90 ?Reset@?$CCountedPointer@VCCreatureInteraction@@@@QAEXPAVCCreatureInteraction@@@Z. Its two retail calls are in
//   CThingCreatureBase::NewCreatureInteraction 0x00662970 (`Reset(new CCreatureInteraction(type, *this))`, both arms of the new-null test); the
//   body stores CCountedPointer<CCreatureInteraction>::DeleteData 0x00668E20 (Ego_r 0x00545440 + FableWin 0x01DA67E0) as the DeleteFunc.
// Shape: engine/CCountedPointer.h Reset (the 0x0069C3D0 / 0x009A7510 / 0x00AECCC0 recipe): ReleaseData expanded, Data = data, then the count block
//   for a non-null data re-reads Data through `this`; a failed new leaves Info 0. The DeleteData COMDAT this TU instantiates is 0x00668E20's body
//   (FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL: the destructor 0x008631A0 called out of line).
//   FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (Data zeroed before Info, the landed 0x006686C0 ReleaseData<CCreatureInteraction> form): the Reset bytes are the
//   same either way (the dead stores vanish), but the ReleaseData COMDAT this TU also emits is then EQ at 0x006686C0 (Info-first gives a new NEQ).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCREATUREINTERACTION_DTOR_DECL
#include "engine/CCreatureInteraction.h"
#include "engine/CCountedPointer.h"

template void CCountedPointer<CCreatureInteraction>::Reset(CCreatureInteraction*);
