// CAIStateGroup_VillageTaskTorch::Cleanup() -- if the group still holds its task, remove the creature from it through the village and clear PTask
// Leaf: ?Cleanup@CAIStateGroup_VillageTaskTorch@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093ea00, 140 bytes, thiscall, `ret`.
// Identity (proven): vtable 0x0128BA28 (RTTI .?AVCAIStateGroup_VillageTaskTorch@@) slot 9 (slot 9 is Cleanup, slot 10 OnReplace in these state groups' vtables); Ego_r.pdb ?Cleanup@CAIStateGroup_VillageTaskTorch@@UAEXXZ; Ego_r.pdb members PTCVillageMember (+0x14) and PTask (CIntelligentPointer<CVillageTaskTorch>, vtable 0x0128B088, +0x18).
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50, CTCVillageMember::GetPVillage() const 0x007EE540,
//   CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 / SetPItem 0x00A01B90 / ~CBaseIntelligentPointer 0x00A01C10,
//   CTCVillage::RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase>, const CThing&) 0x00659EFC (Ego_r.pdb).
// Body: the village fetched into a named local first (retail calls GetPVillage before building the arguments); the by-value task argument is built in its stack slot by CIntelligentPointer<CVillageTaskBase>'s converting constructor
//   (Ego_r.pdb ??$?0VCVillageTaskTorch@@@?$CIntelligentPointer@VCVillageTaskBase@@@@QAE@AAV?$CIntelligentPointer@VCVillageTaskTorch@@@@@Z, inline);
//   `PTask = 0` goes through a CIntelligentPointer<CVillageTaskTorch> temporary (constructor, operator=, destructor).
// Header debt: engine/CAIStateGroup_VillageTaskTorch.h / CAIStateGroupBase.h / CTCVillage.h are flat layouts; modelled locally.
// The pointer and task classes are the shared headers; Fable.exe holds the deleting destructors of both pointer types from size-optimised
// units (0x0065E3A3, 0x008FEA5D).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_OWNER_POINTEE CVillageTaskBase
#include "engine/CIntelligentPointer_SizeOwner.inl"
#define FABLE_SIZE_OWNER_POINTEE CVillageTaskTorch
#include "engine/CIntelligentPointer_SizeOwner.inl"
#include "engine/CVillageTaskTorch.h"
#include "engine/CThing.h"
class CThingAICreature : public CThing { };
class CTCVillage {
public:
    void RemoveThingFromTask(CIntelligentPointer<CVillageTaskBase> task, const CThing& thing);   // 0x00659EFC
};
class CTCVillageMember {
public:
    CTCVillage* GetPVillage() const;                       // 0x007EE540
};
class CAIBrain {
public:
    unsigned char     _pad00[0x18];
    CThingAICreature* Creature;                            // +0x18
    CThingAICreature& GetCreature() const { return *Creature; }   // Ego_r.pdb ?GetCreature@CAIBrain@@QBEAAVCThingAICreature@@XZ (inline here)
};
class CAIStateGroupBase {
public:
    virtual ~CAIStateGroupBase();
    CAIBrain*     PBrain;                                  // +0x04
    unsigned char _pad08[0x0C];
};
class CAIStateGroup_VillageTaskTorch : public CAIStateGroupBase {
public:
    CTCVillageMember*               PTCVillageMember;      // +0x14
    CIntelligentPointer<CVillageTaskTorch> PTask;                      // +0x18
    virtual void Cleanup();
};
void CAIStateGroup_VillageTaskTorch::Cleanup()
{
    if (PTask.GetPItem()) {
        CTCVillage* village = PTCVillageMember->GetPVillage();
        village->RemoveThingFromTask(PTask, PBrain->GetCreature());
        PTask = 0;
    }
}