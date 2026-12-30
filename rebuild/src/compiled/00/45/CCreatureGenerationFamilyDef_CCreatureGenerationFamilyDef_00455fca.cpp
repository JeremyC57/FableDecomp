// CCreatureGenerationFamilyDef::CCreatureGenerationFamilyDef() -- the def constructor: the out-of-line CParentDefClassBase() 0x00430370, the CCreatureGenerationFamilyDef vtable, then the members' constructors
// Leaf: ??0CCreatureGenerationFamilyDef@@QAE@XZ
// Retail: Fable.exe @ 0x00455FCA. Identity: the vtable it stores, 0x0123390C, is RTTI .?AVCCreatureGenerationFamilyDef@@ : CParentDefClassBase
//   (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??0CCreatureGenerationFamilyDef@@QAE@XZ.
// Callees: CParentDefClassBase::CParentDefClassBase 0x00430370 (Ego_r.pdb / FableWin.pdb ??0CParentDefClassBase@@QAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CCreatureGenerationFamilyDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones); the class is engine/CCreatureGenerationFamilyDef.h.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREGENERATIONFAMILYDEF_DEF_OVERRIDES
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureGenerationFamilyDef.h"

// The definition unit is built for size: the vtable's deleting destructor 0x00455FF4 is `pop ecx` after operator delete (this constructor is the
//   same in both modes). The pragma stands after the headers, so that their inline functions keep the command-line mode.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
CCreatureGenerationFamilyDef::CCreatureGenerationFamilyDef()
{
}
