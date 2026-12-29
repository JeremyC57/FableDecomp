// CSpecialAbilitiesDrainLifeDef::~CSpecialAbilitiesDrainLifeDef() -- the compiler-generated destructor: the members' destructors in reverse order (STLport vectors free their storage), then the out-of-line ~CParentDefClassBase 0x00430300 as the tail jump; no vtable store
// Leaf: ??1CSpecialAbilitiesDrainLifeDef@@UAE@XZ
// Retail: Fable.exe @ 0x00457936. Identity: its only caller is the scalar deleting destructor in slot 0 of vtable 0x01234404,
//   RTTI .?AVCSpecialAbilitiesDrainLifeDef@@ : CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??1CSpecialAbilitiesDrainLifeDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CSpecialAbilitiesDrainLifeDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). The class is engine/CSpecialAbilitiesDrainLifeDef.h (FABLE_RETAIL_CDRAINLIFEDEF_PASS22).
// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
#pragma optimize("s",on)
#define FABLE_RETAIL_DEF_CLASS_BASE
class CPersistContext;

#define FABLE_RETAIL_CDRAINLIFEDEF_PASS22
#include "engine/CSpecialAbilitiesDrainLifeDef.h"

// Fidelity: scaffolding, not retail: never called.
namespace {
void DestroyDirectly(CSpecialAbilitiesDrainLifeDef* def)
{
    def->CSpecialAbilitiesDrainLifeDef::~CSpecialAbilitiesDrainLifeDef();
}
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
