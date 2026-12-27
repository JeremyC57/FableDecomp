#ifndef FABLE_ENGINE_CAISTATEGROUP_MINIONHAWKINGFROMSTALL_H
#define FABLE_ENGINE_CAISTATEGROUP_MINIONHAWKINGFROMSTALL_H
// CAIStateGroup_MinionHawkingFromStall: RTTI .?AVCAIStateGroup_MinionHawkingFromStall@@ : CAIStateGroup_WorkBase<CAIStateGroupBase> : CAIStateGroupBase
// (class table 0x0128BF48, 14 slots; own: 0 the deleting destructor 0x0090027F, 5, 10, 11, 12 below). Ego_r.pdb: NextHawkFrame (long) +0x14,
// Customer (CIntelligentPointer<CThingCreatureBase>) +0x18, sizeof 0x20 (struct_layouts_egor.tsv). Names, access and signatures: Ego_r.pdb and
// FableWin.pdb. Needs the retail CAIStateGroupBase (FABLE_RETAIL_CAISTATEGROUPBASE + _MEMBERS) and the retail CIntelligentPointer.
#include "engine/CAIStateGroup_WorkBase.h"
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;
class CAIStateGroup_MinionHawkingFromStall : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
public:
    CAIStateGroup_MinionHawkingFromStall();                              // 0x00900241
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                    // 0x00900269
    virtual bool IsStillValid() const;                                   // slot 5  0x0094BDF0
    virtual void OnReplace();                                            // slot 10 0x0094BAD0
    virtual bool IsRunnable();                                           // slot 11 0x0094BCA0
    virtual void Update();                                               // slot 12 0x0094BB20
private:
    long NextHawkFrame;                                                  // +0x14
    CIntelligentPointer<CThingCreatureBase> Customer;                    // +0x18
};
FABLE_STATIC_ASSERT_AT(28, sizeof(CAIStateGroup_MinionHawkingFromStall) == 0x20);
#endif
