#ifndef FABLE_ENGINE_CSUMMONABLECREATUREDEF_H
#define FABLE_ENGINE_CSUMMONABLECREATUREDEF_H
// CSummonableCreatureDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0123C3A4, 25 slots). Members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv, the same offsets);
// functions from the class records of Ego_r.pdb and FableWin.pdb, which mark the default constructor compiler-generated (not declared here).
// Needs FABLE_RETAIL_CCHARSTRING, FABLE_RETAIL_CDEFSTRINGTABLE and FABLE_RETAIL_DEF_CLASS_BASE.
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CDefString.h"
class CPersistContext;
class CSummonableCreatureDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x004D885E
    virtual void Transfer(CPersistContext&);                  // slot 18 0x004DE891
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004E0CC0
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004D4C54
    float Rank;                                               // +0x28
    CDefString SummonedBrain;                                 // +0x2C
};
FABLE_STATIC_ASSERT(sizeof(CSummonableCreatureDef) == 0x30);
FABLE_STATIC_ASSERT(offsetof(CSummonableCreatureDef, SummonedBrain) == 0x2c);
#endif
