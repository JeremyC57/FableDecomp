// CCombatTypeDef::~CCombatTypeDef() -- the compiler-generated destructor: the members' destructors in reverse order (STLport vectors free their storage), then the out-of-line ~CParentDefClassBase 0x00430300 as the tail jump; no vtable store
// Leaf: ??1CCombatTypeDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00455DFF. Identity: its only caller is the scalar deleting destructor in slot 0 of vtable 0x01233744,
//   RTTI .?AVCCombatTypeDef@@ : CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??1CCombatTypeDef@@UAE@XZ.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: the shared engine/CCombatTypeDef.h (Ego_r.pdb members at the retail offsets).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "stlport/fable_vector_ccharstring_dtor.h"   // ~vector<CCharString> 0x00414EA0 is SPEED code: called, no copy here
#include "engine/ECombatCreatureType.h"
#include "engine/ECombatStrikeRecoilStyle.h"
class CPersistContext;

#define FABLE_RETAIL_CCOMBATTYPEDEF
#include "engine/CCombatTypeDef.h"

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCCombatTypeDef(CCombatTypeDef* def)
{
    def->CCombatTypeDef::~CCombatTypeDef();
}
