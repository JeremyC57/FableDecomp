#ifndef FABLE_ENGINE_CAISTATEGROUP_SLEEPONFLOOR_H
#define FABLE_ENGINE_CAISTATEGROUP_SLEEPONFLOOR_H
// CAIStateGroup_SleepOnFloor : CAIStateGroupBase. Class table 0x0128CD8C (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Offsets: those of Fable.exe, which are Ego_r.pdb's; FableWin.pdb has every member 4 bytes later.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; FABLE_RETAIL_CINTELLIGENTPOINTER for the pointer member.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
class CThing;
class CCharString;
class CAIStateGroup_SleepOnFloor : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x00902C13
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FE534
    virtual void OnActivate();                                           // slot 2 0x00969A80
    virtual void OnReplace();                                            // slot 10 0x00969AE0
    virtual bool IsRunnable();                                           // slot 11 0x00969E70
    virtual void Update();                                               // slot 12 0x00969CB0
private:
    CIntelligentPointer<CThing> PSleepPoint;                             // +0x14
    bool Asleep;                                                         // +0x1c
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_SleepOnFloor) == 0x20);
#endif // FABLE_ENGINE_CAISTATEGROUP_SLEEPONFLOOR_H
