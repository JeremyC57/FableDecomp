#ifndef FABLE_ENGINE_CAISTATEGROUP_STAYNEARSCHOOL_H
#define FABLE_ENGINE_CAISTATEGROUP_STAYNEARSCHOOL_H
// CAIStateGroup_StayNearSchool : CAIStateGroup_WorkBase<CAIStateGroupBase>. Class table 0x01289970 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CAIStateGroup_WorkBase.h"
class CCharString;
class CAIStateGroup_StayNearSchool : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x008FFE18
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FDAB5
    virtual bool IsRunnable();                                           // slot 11 0x009167F0
    virtual void Update();                                               // slot 12 0x00916910
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_StayNearSchool) == 0x14);
#endif // FABLE_ENGINE_CAISTATEGROUP_STAYNEARSCHOOL_H
