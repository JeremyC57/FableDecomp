#ifndef FABLE_ENGINE_CABILITYDEF_H
#define FABLE_ENGINE_CABILITYDEF_H
// CAbilityDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x012328E4, 25 slots). Member from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, the same offset);
// functions from the class records of Ego_r.pdb and FableWin.pdb, which mark the default constructor compiler-generated (not declared here).
// Needs FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/EHeroAbility.h"
class CPersistContext;
class CAbilityDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x0044FF53
    virtual void Transfer(CPersistContext&);                  // slot 18 0x00452DF1
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004540D3
    virtual unsigned long GetSizeofClass();                   // slot 20 0x0044C627
#ifdef FABLE_RETAIL_CABILITYDEF_STATGETTYPENAME
    // Opt-in (row 0x00584B86, the key of CDefClassBase::GetSubDef<CAbilityDef>): FableWin.pdb and Ego_d.pdb ?StatGetTypeName@CAbilityDef@@SI?AVCCharString@@XZ
    // (public static), inline in retail: FableWin.pdb has it on line 13 of ability_def.hpp.
    static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CAbilityDef", -1); }
#endif
    EHeroAbility Ability;                                     // +0x28
};
FABLE_STATIC_ASSERT_AT(18, sizeof(CAbilityDef) == 0x2c);
#endif
