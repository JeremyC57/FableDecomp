#ifndef FABLE_ENGINE_CSIMBUILDINGDEF_RETAIL_ENTRY_H
#define FABLE_ENGINE_CSIMBUILDINGDEF_RETAIL_ENTRY_H
#ifdef FABLE_RETAIL_CSIMBUILDINGDEF
#include "engine/CParentDefClassBase.h"
// Original PDB base and three signed long fields; native 0090bc2d reads Property+3c.
class CSimBuildingDef : public CParentDefClassBase {
public:
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    static CDefClassBase* FABLE_FASTCALL Alloc();
    static CCharString FABLE_FASTCALL StatGetTypeName();
    long Property;
    long WorkSpaces;
    long LiveSpaces;
    virtual void Transfer(CPersistContext&);
#ifdef FABLE_RETAIL_CSIMBUILDINGDEF_IMPLICIT_MEMBERS
    // Opt-in (agent DEF5, 2026-12-06, row 0x00462995 CSimBuildingDef::Alloc): R1 (owner 2026-12-06), retail's special members. Ego_r.pdb and FableWin.pdb
    // type records mark all of CSimBuildingDef's special members compiler-generated (default ctor, copy ctor, virtual dtor, operator=), so retail's
    // class declares none: the implicit default ctor is what retail's Alloc inlines (base ctor call + vftable store) and what VC7.1 emits as
    // ??0CSimBuildingDef@@QAE@XZ (the retail out-of-line copy 0x004596EE, a landed row). The #else lines are the header's earlier declarations.
#else
    CSimBuildingDef();
    CSimBuildingDef(const CSimBuildingDef&);
    virtual ~CSimBuildingDef();
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CSimBuildingDef)==0x48);
FABLE_STATIC_ASSERT_AT(21, offsetof(CSimBuildingDef,Property)==0x3c);
#else
#include "engine/_quarantine/CSimBuildingDef.h"
#endif
#endif
