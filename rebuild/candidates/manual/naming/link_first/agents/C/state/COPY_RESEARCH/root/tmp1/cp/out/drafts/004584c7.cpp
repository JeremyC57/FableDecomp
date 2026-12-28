// CAttackPatternDef::CAttackPatternDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CAttackPatternDef vtable, then the members' constructors
// Leaf: ??0CAttackPatternDef@@QAE@XZ
// Retail: Fable.exe @ 0x004584C7. Identity: the vtable it stores, 0x01234A1C, is RTTI .?AVCAttackPatternDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CAttackPatternDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CAttackPatternDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). The shared model is engine/CAttackPatternDef.h.
#ifdef _MSC_VER
#pragma optimize("s", on)   // size unit: its implicit destructor and deleting destructor are the size copies of Fable.exe
#endif
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CATTACKPATTERNDEF_CTOR
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#include "engine/CAttackPatternDef.h"

CAttackPatternDef::CAttackPatternDef()
{
}
