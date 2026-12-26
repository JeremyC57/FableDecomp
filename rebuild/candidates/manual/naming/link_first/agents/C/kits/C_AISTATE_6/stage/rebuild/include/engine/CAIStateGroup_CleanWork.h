#ifndef FABLE_ENGINE_CAISTATEGROUP_CLEANWORK_H
#define FABLE_ENGINE_CAISTATEGROUP_CLEANWORK_H
// CAIStateGroup_CleanWork : CAIStateGroup_Clean. Class table 0x01289AEC (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; a file that creates one, FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CAIStateGroup_Clean.h"
class CThingBuilding;
class CCharString;
class CAIStateGroup_CleanWork : public CAIStateGroup_Clean {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x008FFF34
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FDB6A
protected:
    virtual bool IsRunnable();                                           // slot 11 0x009174F0
    virtual CThingBuilding* GetBuilding();                               // slot 14 0x00917DB0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_CleanWork) == 0x28);
#endif // FABLE_ENGINE_CAISTATEGROUP_CLEANWORK_H
