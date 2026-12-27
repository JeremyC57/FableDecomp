#ifndef FABLE_ENGINE_CSPECIALABILITIESFORCEPUSHDATADEF_H
#define FABLE_ENGINE_CSPECIALABILITIESFORCEPUSHDATADEF_H
// CSpecialAbilitiesForcePushDataDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x01232144, 25 slots). Member from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, the same offset);
// functions from the class records of Ego_r.pdb and FableWin.pdb, which mark the default constructor compiler-generated (not declared here).
// Needs FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CSpecialAbilitiesForcePushDataDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x0044F8A5
    virtual void Transfer(CPersistContext&);                  // slot 18 0x004525A3
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x00453AC7
    virtual unsigned long GetSizeofClass();                   // slot 20 0x0044C329
    float Damage;                                             // +0x28
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesForcePushDataDef) == 0x2c);
#endif
