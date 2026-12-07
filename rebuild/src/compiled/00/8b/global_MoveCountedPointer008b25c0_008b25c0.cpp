// std::__copy<CCombatAction*, CCombatAction*, int>(first, last, result, random_access_iterator_tag, int*) -- assign [first, last) onto result (counted-pointer assignment per element); returns the end of the output
// Leaf: ??$__copy@PAVCCombatAction@@PAV1@H@std@@YIPAVCCombatAction@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008B25C0, 115 bytes, __fastcall (first ecx, last edx; result, the tag and the distance pointer on the stack).
// Name: the STLport 4.6 _algobase.h random-access __copy instance reached from vector<CCombatAction>::erase (clear() in the ctor 0x008B0AB0); the
//   existing binder line (witness 0x008B0AB0) already spells it. Plain std:: spelling (no PDB carries this instance).
// Port + respell (agent BEH45, 2026-12-07, run uSF): was the made-up free ?Move_CountedPointer_008b25c0@@YIPAUCCountedPointer@@PAU1@00USIteratorTag@@1@Z
//   over a row-local CCountedPointer; now the shared stlport/fable_containers.h body (FABLE_RETAIL_STLP_COPY_NOINLINE) over engine/CCombatAction.h
//   (CCombatAction's implicit operator= runs CCountedPointer's), emitted by explicit instantiation (uLC2's ctor object's pick-any copy is EQ).
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#include "stlport/fable_containers.h"
#include "engine/CCombatAction.h"

template CCombatAction* __fastcall std::__copy<CCombatAction*, CCombatAction*, int>(CCombatAction* first, CCombatAction* last, CCombatAction* result, const std::random_access_iterator_tag&, int*);
