// CCombatSequenceDef::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: ~CCombatSequenceDef 0x004588E2, then operator delete when bit 0 of the flags is set
// Leaf: ??_GCCombatSequenceDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004588C6, 28 bytes, thiscall, `ret 4`
// Identity: slot 0 of vtable 0x01234BBC (RTTI .?AVCCombatSequenceDef@@). Form of the landed 0x00456851.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "engine/CCombatSequenceDef.h"
#pragma optimize("s", on)   // size-optimised TU, as the landed row had it
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// The implicit copy constructor is used because the default constructor is a landed strong row.
CCombatSequenceDef* EmitCCombatSequenceDefVftable(void* place, const CCombatSequenceDef* p)
{
    return new (place) CCombatSequenceDef(*p);
}
