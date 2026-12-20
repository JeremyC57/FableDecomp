// CSpecialAbilitiesTurncoatSpellDef::~CSpecialAbilitiesTurncoatSpellDef() -- the compiler-generated destructor: the members' destructors in reverse order (STLport vectors free their storage), then the out-of-line ~CParentDefClassBase
// Leaf: ??1CSpecialAbilitiesTurncoatSpellDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00457AE4. Identity: its only caller is the scalar deleting destructor 0x00457AC8 in slot 0 of vtable 0x0123453C,
//   RTTI .?AVCSpecialAbilitiesTurncoatSpellDef@@ : CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??1CSpecialAbilitiesTurncoatSpellDef@@UAE@XZ.
// Compiler-generated (owner ruling 2026-12-19, EXTRA_RULES): the Ego_r.pdb and FableWin.pdb type records flag ~CSpecialAbilitiesTurncoatSpellDef compiler-generated
//   (LF_ONEMETHOD attr 0x107, compgenx; plan4_lane/p4a/vft1/pdb/meth.py), and the retail body stores no vftable of its own.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CSpecialAbilitiesTurncoatSpellDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). The class is the shared engine/CSpecialAbilitiesTurncoatSpellDef.h model.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CSpecialAbilitiesTurncoatSpellDef.h"

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCSpecialAbilitiesTurncoatSpellDef(CSpecialAbilitiesTurncoatSpellDef* def)
{
    def->CSpecialAbilitiesTurncoatSpellDef::~CSpecialAbilitiesTurncoatSpellDef();
}
