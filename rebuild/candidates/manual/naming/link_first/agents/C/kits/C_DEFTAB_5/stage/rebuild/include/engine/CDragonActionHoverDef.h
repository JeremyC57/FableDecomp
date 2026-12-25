#ifndef FABLE_ENGINE_CDRAGONACTIONHOVERDEF_H
#define FABLE_ENGINE_CDRAGONACTIONHOVERDEF_H
// CDragonActionHoverDef : CSubDefClassBase (RTTI of Fable.exe, class table 0x01232814): the hover action of a dragon. Member and functions from the class
// record of Ego_r.pdb and FableWin.pdb; sizeof 0x2C (GetSizeofClass 0x0044C5FB).
// Needs FABLE_RETAIL_DEF_CLASS_BASE (engine/CSubDefClassBase.h).
#include "rebuild_abi.h"
#include "engine/CSubDefClassBase.h"
class CPersistContext;
class CDragonActionHoverDef : public CSubDefClassBase {
public:
    virtual void Transfer(CPersistContext&);                  // slot 18 0x00452CCD
    virtual void Copy(const CDefClassBase*);                  // slot 19 0x0045406A
    virtual unsigned long GetSizeofClass();                   // slot 20 0x0044C5FB
    static CDefClassBase* FABLE_FASTCALL Alloc();             // 0x0044FEC7
    float WindSpeed;                                          // +0x28
};
FABLE_STATIC_ASSERT(sizeof(CDragonActionHoverDef) == 0x2c);
#endif
