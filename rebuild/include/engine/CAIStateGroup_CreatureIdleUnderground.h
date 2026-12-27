#ifndef FABLE_ENGINE_CAISTATEGROUP_CREATUREIDLEUNDERGROUND_H
#define FABLE_ENGINE_CAISTATEGROUP_CREATUREIDLEUNDERGROUND_H
// CAIStateGroup_CreatureIdleUnderground : CAIStateGroupBase. Class table 0x0128A634 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CAIStateGroupBase.h"
class CCharString;
class CAIStateGroup_CreatureIdleUnderground : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x0090103A
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FE31E
    virtual void OnActivate();                                           // slot 2 0x009208E0
    virtual void OnReplace();                                            // slot 10 0x00920960
protected:
    virtual void Update();                                               // slot 12 0x00920770
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_CreatureIdleUnderground) == 0x14);
#endif // FABLE_ENGINE_CAISTATEGROUP_CREATUREIDLEUNDERGROUND_H
