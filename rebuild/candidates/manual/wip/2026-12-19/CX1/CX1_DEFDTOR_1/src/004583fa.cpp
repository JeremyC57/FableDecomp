// CSpecialAbilitiesCreatureTintDef::~CSpecialAbilitiesCreatureTintDef() -- the compiler-generated destructor: the members' destructors in reverse order (STLport vectors free their storage), then the out-of-line ~CParentDefClassBase
// Leaf: ??1CSpecialAbilitiesCreatureTintDef@@UAE@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004583FA. Identity: its only caller is the scalar deleting destructor 0x004583DE in slot 0 of vtable 0x0123494C,
//   RTTI .?AVCSpecialAbilitiesCreatureTintDef@@ : CParentDefClassBase (ghidra_out/rtti_bases.tsv); Ego_r.pdb / FableWin.pdb ??1CSpecialAbilitiesCreatureTintDef@@UAE@XZ.
// Compiler-generated (owner ruling 2026-12-19, EXTRA_RULES): the Ego_r.pdb and FableWin.pdb type records flag ~CSpecialAbilitiesCreatureTintDef compiler-generated
//   (LF_ONEMETHOD attr 0x107, compgenx; plan4_lane/p4a/vft1/pdb/meth.py), and the retail body stores no vftable of its own.
// Callees: free 0x00BFEA14 (the STLport malloc allocator), CParentDefClassBase::~CParentDefClassBase 0x00430300 (Ego_r.pdb / FableWin.pdb ??1CParentDefClassBase@@UAE@XZ), the shared
//   engine/CParentDefClassBase.h retail model.
// Layout: Ego_r.pdb CSpecialAbilitiesCreatureTintDef members, at the retail offsets (the retail CParentDefClassBase is 0x39 bytes and STLport containers
//   are smaller than the Ego_r Dinkumware ones). No engine header models CSpecialAbilitiesCreatureTintDef, so it is declared here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CParentDefClassBase.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CDefString.h"
class CPersistContext;

class CSpecialAbilitiesCreatureTintDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    CSpecialAbilitiesCreatureTintDef();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float FadeInTimeSecs;
    float FadeOutTimeSecs;
    std::vector<long> Color;
};

// Emission harness (not a retail function): the class declares no destructor (retail's stores no vtable); a qualified
// call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCSpecialAbilitiesCreatureTintDef(CSpecialAbilitiesCreatureTintDef* def)
{
    def->CSpecialAbilitiesCreatureTintDef::~CSpecialAbilitiesCreatureTintDef();
}
