// std::__destroy_aux<CCombatAction*>(CCombatAction* first, CCombatAction* last, const __false_type&) -- destroy every CCombatAction in [first, last): each releases its counted pointer
// Leaf: ??$__destroy_aux@PAVCCombatAction@@@std@@YIXPAVCCombatAction@@0ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B3010, 76 bytes, __fastcall (first ecx, last edx, the tag by reference on the stack, `ret 4`).
// Name: the STLport 4.6 _construct.h instance the CCombatSequenceBase TU calls out of line (~CCombatSequenceBase 0x008B0A60, ??_G 0x008B3430,
//   the ctor 0x008B0AB0); the existing binder line (witness 0x008B3430) already spells it. Plain std:: spelling (no PDB carries this instance).
// Port + respell (agent BEH45, 2026-12-07, run uSF): was the made-up free ?DestroyRange_CountedPointer_008b3010@@YIXPAUCCountedPointer@@0UCRetailAllocator@@@Z
//   over a row-local CCountedPointer; now the shared stlport/fable_containers.h body (FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL, the macro the
//   run uLC rows use) over engine/CCombatAction.h, emitted by explicit instantiation (the uLC objects' pick-any copies are EQ).
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"

template void __fastcall std::__destroy_aux<CCombatAction*>(CCombatAction* first, CCombatAction* last, const std::__false_type&);
