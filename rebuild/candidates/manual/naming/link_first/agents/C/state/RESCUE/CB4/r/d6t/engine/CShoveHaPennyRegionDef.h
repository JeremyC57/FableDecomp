#ifndef FABLE_ENGINE_CSHOVEHAPENNYREGIONDEF_H
#define FABLE_ENGINE_CSHOVEHAPENNYREGIONDEF_H
// CShoveHaPennyRegionDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x0124383C): one region of the shove ha'penny board. Members and functions
// from the class record of Ego_r.pdb and FableWin.pdb; sizeof 0x30 (GetSizeofClass 0x004EAFA3). Both records mark the constructors, the destructor and
// the assignment as compiler-generated, so the class declares none.
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CShoveHaPennyRegionDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x007D0070
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x004EAFC9
    virtual unsigned long GetSizeofClass();                   // slot 20 0x004EAFA3
    float Start;                                              // +0x28
    float Score;                                              // +0x2c
};
FABLE_STATIC_ASSERT(sizeof(CShoveHaPennyRegionDef) == 0x30);
#endif
