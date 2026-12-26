#ifndef FABLE_ENGINE_CAISTATEGROUP_BOASTINGCROWDMEMBER_H
#define FABLE_ENGINE_CAISTATEGROUP_BOASTINGCROWDMEMBER_H
// CAIStateGroup_BoastingCrowdMember : CAIStateGroupBase. Class table 0x0128C948 (Fable.exe). Base, names, access and members: Ego_r.pdb and FableWin.pdb.
// Offsets: those of Fable.exe, which are Ego_r.pdb's; FableWin.pdb has every member 4 bytes later.
// Both PDBs mark the default constructor and the destructor as compiler-generated, so the class declares neither.
// Needs FABLE_RETAIL_CAISTATEGROUPBASE and FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS; FABLE_RETAIL_CINTELLIGENTPOINTER for the pointer member.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CAIStateGroupBase.h"
class CThing;
class CCharString;
class CAIStateGroup_BoastingCrowdMember : public CAIStateGroupBase {
public:
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x00902AA0
    static CCharString FABLE_FASTCALL GetName();                         // 0x008FE35B
protected:
    virtual bool IsStillValid() const;                                   // slot 5 0x0095E870
    virtual void OnReplace();                                            // slot 10 0x0095EBF0
    virtual bool IsRunnable();                                           // slot 11 0x0095E790
    virtual void Update();                                               // slot 12 0x0095E900
private:
    CIntelligentPointer<CThing> PCrowdThing;                             // +0x14
};
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_BoastingCrowdMember) == 0x1c);
#endif // FABLE_ENGINE_CAISTATEGROUP_BOASTINGCROWDMEMBER_H
