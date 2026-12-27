#ifndef FABLE_ENGINE_CAISTATEGROUP_CREATUREGOUNDERGROUND_H
#define FABLE_ENGINE_CAISTATEGROUP_CREATUREGOUNDERGROUND_H
// CAIStateGroup_CreatureGoUnderground : CAIStateGroupBase. Class table 0x0128A5D8 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CAIStateGroupBase.h"
class CCharString;
class CAIStateGroup_CreatureGoUnderground : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x00900FFA
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FE2F9
protected:
    virtual bool IsRunnable();                                           // slot 11 0x00920710
    virtual void Update();                                               // slot 12 0x00920730
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_CreatureGoUnderground) == 0x14);
#endif // FABLE_ENGINE_CAISTATEGROUP_CREATUREGOUNDERGROUND_H
