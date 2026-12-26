#ifndef FABLE_ENGINE_CAISTATEGROUP_SMALLBIRDWANDER_H
#define FABLE_ENGINE_CAISTATEGROUP_SMALLBIRDWANDER_H
// CAIStateGroup_SmallBirdWander : CAIStateGroup_FlyingThingBase. Class table 0x012895CC (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; a file that creates one, FABLE_RETAIL_CAISTATEGROUP_FLYINGTHINGBASE_CTOR.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CAIStateGroup_FlyingThingBase.h"
class CCharString;
class CAIStateGroup_SmallBirdWander : public CAIStateGroup_FlyingThingBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x008FF84E
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FD816
    virtual void Update();                                               // slot 12 0x00913EB0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_SmallBirdWander) == 0x24);
#endif // FABLE_ENGINE_CAISTATEGROUP_SMALLBIRDWANDER_H
