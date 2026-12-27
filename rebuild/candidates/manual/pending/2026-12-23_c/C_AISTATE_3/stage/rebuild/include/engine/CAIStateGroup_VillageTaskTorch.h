#ifndef FABLE_ENGINE_CAISTATEGROUP_VILLAGETASKTORCH_H
#define FABLE_ENGINE_CAISTATEGROUP_VILLAGETASKTORCH_H
#include "engine/CAIStateGroupBase.h"
class CTCVillageMember; class CVillageTaskTorch;
extern const CCharString ACTION_POINT_01;
class CAIStateGroup_VillageTaskTorch:public CAIStateGroupBase {
public:
 virtual void Initialise(CAIBrain & p0, CThingAICreature & p1, long p2, EScriptAIPriority p3, const CCharString & p4);
 virtual void Update();
 virtual bool IsRunnable();
 virtual void Cleanup();
 static CAIStateGroupBase * FABLE_FASTCALL Alloc();
 static CCharString FABLE_FASTCALL GetName();
private:
 CTCVillageMember * PTCVillageMember;
 CIntelligentPointer<CVillageTaskTorch> PTask;
public:
#ifndef FABLE_RETAIL_CAISTATEGROUP_VILLAGETASKTORCH_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x008FF9F2), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
 CAIStateGroup_VillageTaskTorch(const CAIStateGroup_VillageTaskTorch & p0);
 CAIStateGroup_VillageTaskTorch();
 virtual ~CAIStateGroup_VillageTaskTorch();
 CAIStateGroup_VillageTaskTorch & operator=(const CAIStateGroup_VillageTaskTorch & p0);
#endif
};
FABLE_STATIC_ASSERT_AT(23, sizeof(CAIStateGroup_VillageTaskTorch)==32);
#endif
