// CAnimateThing::IsInterruptable() const -- true when the queue says that the animation is over, or when it was marked interruptable
// Leaf: ?IsInterruptable@CAnimateThing@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00661720, length 32 bytes. No code or data references this copy.
// Name: one PDB, FableWin.pdb 0x01D9FC00 (thing_creature_base.obj proc 285, animate_thing.hpp line 281). FableWin.exe has the same function
//   there: it calls IsAnimationFinished, then tests bit 0 of the byte behind the animation sets (+0xE4 there, +0x94 in Fable.exe). The row had
//   the descriptive name IsFinished, and the catalog's older label was CTCWife::IsInLoveWithHero (that body is 0x006CF900).
// Callees: CAnimateThing::IsAnimationFinished() const 0x0070C0E0 (?IsAnimationFinished@CAnimateThing@@ABE_NXZ, Ego_r.pdb and FableWin.pdb).
// Form: inline, the body stands in engine/CAnimateThing.h; CThingCreatureBase::UpdateAnimation 0x00665860 expands it. The address below brings
//   out this copy.
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CANIMATETHING_ISANIMATIONFINISHED
#define FABLE_RETAIL_CANIMATETHING_ISMAINANIMFINISHED_ONE
#include "engine/CAnimateThing.h"

extern bool (CAnimateThing::* const CAnimateThing_IsInterruptable)() const = &CAnimateThing::IsInterruptable;
