#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONREACTTOENEMY_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONREACTTOENEMY_H
// CAIStateGroup_MinionReactToEnemy : CAIStateGroupBase. Class table 0x0128B500 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Offsets: those of Fable.exe, which are Ego_r.pdb's; FableWin.pdb has every member 4 bytes later.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; FABLE_RETAIL_CINTELLIGENTPOINTER for the pointer member.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
class CThingCreatureBase;
class CCharString;
class CAIStateGroup_MinionReactToEnemy : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x0090210C
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FD4E7
    virtual bool IsRunnable();                                           // slot 11 0x00937F70
    virtual void Update();                                               // slot 12 0x00937DA0
private:
    CIntelligentPointer<CThingCreatureBase> PEnemy;                      // +0x14
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionReactToEnemy) == 0x1c);
#endif // FABLE_ENGINE_CAISTATEGROUP_MINIONREACTTOENEMY_H
