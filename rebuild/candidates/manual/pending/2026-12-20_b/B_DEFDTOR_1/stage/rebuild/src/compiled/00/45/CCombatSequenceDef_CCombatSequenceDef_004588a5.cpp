// CCombatSequenceDef::CCombatSequenceDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CCombatSequenceDef vtable, then the members' constructors
// Leaf: ??0CCombatSequenceDef@@QAE@XZ
// Retail: Fable.exe @ 0x004588A5. Identity: the vtable it stores, 0x01234BBC, is RTTI .?AVCCombatSequenceDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CCombatSequenceDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: engine/CCombatSequenceDef.h (FABLE_RETAIL_CCOMBATSEQUENCEDEF): the Ego_r.pdb CCombatSequenceDef members at the retail offsets
//   (the retail CParentDefClassBase is 0x39 bytes and STLport containers are smaller than the Ego_r Dinkumware ones). HP13 (2026-11-29,
//   RHP12-2): was a row-local model of the same class text; the header carries it now.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "engine/CCombatSequenceDef.h"

#pragma optimize("s", on)    // the destructor copies emitted with the vftable are the size-optimised ones, as retail
CCombatSequenceDef::CCombatSequenceDef()
{
}
