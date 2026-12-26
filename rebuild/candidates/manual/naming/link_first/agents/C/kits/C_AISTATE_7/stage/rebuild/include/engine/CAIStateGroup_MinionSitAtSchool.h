#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONSITATSCHOOL_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONSITATSCHOOL_H
// CAIStateGroup_MinionSitAtSchool : CAIStateGroup_MinionSitOnSeatBase. Class table 0x0128B674 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS, FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27, FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL and _REAL_POWNER.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CAIStateGroup_MinionSitOnSeatBase.h"
class CThing;
namespace NCreatureMode { class CModeSitBase; }
class CCharString;
class CAIStateGroup_MinionSitAtSchool : public CAIStateGroup_MinionSitOnSeatBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x009021A4
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FD5A8
protected:
    virtual bool InitCreaturePosition();                                 // slot 3 0x0090FC50
    virtual bool IsRunnable();                                           // slot 11 0x0090FD20
    virtual void Update();                                               // slot 12 0x0090FDB0
    virtual bool IsStateGroupStillValid() const;                         // slot 14 0x0090FCD0
    virtual NCreatureMode::CModeSitBase* AllocChairSittingMode() const;  // slot 15 0x0090F7D0
    virtual bool GetPOwnerObject(CThing** owner);                        // slot 16 0x0090F7A0
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionSitAtSchool) == 0x3c);
#endif // FABLE_ENGINE_CAISTATEGROUP_MINIONSITATSCHOOL_H
