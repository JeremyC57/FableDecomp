#ifndef FABLE_ENGINE_CTELEPORTERDEF_H
#define FABLE_ENGINE_CTELEPORTERDEF_H
// CTeleporterDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0123D834, 25 slots). Members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, the same offsets);
// functions from the class records of Ego_r.pdb and FableWin.pdb, which mark the default constructor compiler-generated (not declared here).
// Needs FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CTeleporterDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004D9152
    virtual void Transfer(CPersistContext&);                  // slot 18 0x004DEF0F
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E1315
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004D5CCF
    float Radius;                                             // +0x28
    long ActiveEffect;                                        // +0x2C
    bool ActiveByProximity;                                   // +0x30
};
FABLE_STATIC_ASSERT(sizeof(CTeleporterDef) == 0x34);
FABLE_STATIC_ASSERT(offsetof(CTeleporterDef, ActiveByProximity) == 0x30);
#endif
