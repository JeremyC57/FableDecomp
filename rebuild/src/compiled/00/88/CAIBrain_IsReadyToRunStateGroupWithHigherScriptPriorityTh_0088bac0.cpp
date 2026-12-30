// CAIBrain::IsReadyToRunStateGroupWithHigherScriptPriorityThan(long priority, long distance) -- takes the update zone of the distance; on a frame of this creature looks for the first state group with a higher script priority that can run, and makes it the active one if there is none
// Leaf: ?IsReadyToRunStateGroupWithHigherScriptPriorityThan@CAIBrain@@QAE_NJJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088BAC0, 155 bytes.
// Name: all three PDBs give the first parameter as EScriptAIPriority (QAE_NW4EScriptAIPriority@@J@Z); the caller 0x008326A0 still binds the form with long, both change together.
// Callees: CAIBrain::GetUpdateZone 0x0088B910, CMainGameComponent::GetCurrentWorldFrame 0x004167C8, __aullrem 0x00BFEBB0, CAIStateGroupBase::IsRunnableMain 0x008FCF10 and ClearTerminateFlag 0x008FCF50, the new group's OnActivate (slot 2).
// Classes: the shared headers. CAIBrain is written here: engine/CAIBrain.h can only declare the form of the PDBs, which the caller 0x008326A0 does not bind yet.
//   Layout: Component +0x14, Creature +0x18, StateGroupList +0x28 (pairs of 8 bytes), PActiveStateGroup +0x38, PCurrentUpdateZone +0xA0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/campfire_types.h"
#include "engine/CAIStateGroupBase.h"
class CAIBrain { public:
    virtual void v00(); virtual void RunSuspendableProcess();
    unsigned char           _pad04[0x10];
    CMainGameComponent*     Component;                   // +0x14
    CThingAICreature*       Creature;                    // +0x18
    unsigned char           _pad1c[0x0c];
    std::pair<long, CAIStateGroupBase*>* StateGroupsFirst;   // +0x28 of the CVectorMap StateGroupList
    std::pair<long, CAIStateGroupBase*>* StateGroupsLast;    // +0x2c
    unsigned char           _pad30[0x08];
    CAIStateGroupBase*      PActiveStateGroup;           // +0x38
    CAIStateGroupBase*      PLastStateGroup;             // +0x3c
    CAIStateGroupBase*      PPendingStateGroup;          // +0x40
    CBrainOutput            Output;                      // +0x44
    bool                    OutputValid;                 // +0x8c
    bool                    UpdatingStateGroup;          // +0x8d
    bool                    StateGroupUpdated;           // +0x8e
    bool                    InitialisedCreaturePosition; // +0x8f
    unsigned char           _pad90[0x10];
    const CBrainUpdateZone* PCurrentUpdateZone;          // +0xa0
    bool IsReadyToRunStateGroupWithHigherScriptPriorityThan(long priority, long distance);
private:
    const CBrainUpdateZone* GetUpdateZone(long distance) const;   // 0x0088B910
};

bool CAIBrain::IsReadyToRunStateGroupWithHigherScriptPriorityThan(long priority, long distance)
{
    const CBrainUpdateZone* updateZone = GetUpdateZone(distance);
    PCurrentUpdateZone = updateZone;
    unsigned long period = 1;
    if (updateZone)
        period = updateZone->InterruptionFrequency;
    unsigned __int64 id = Creature->GetUniqueID();
    if ((id + (unsigned long)Component->GetCurrentWorldFrame()) % period != 0)
        return false;
    for (std::pair<long, CAIStateGroupBase*>* it = StateGroupsFirst; it != StateGroupsLast; ++it) {
        CAIStateGroupBase* group = it->second;
        if (group->ScriptAIPriority > priority && group->IsRunnableMain()) {
            if (PActiveStateGroup == 0) {
                PActiveStateGroup = group;
                group->ClearTerminateFlag();
                PActiveStateGroup->OnActivate();
            }
            return true;
        }
    }
    return false;
}
