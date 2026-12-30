// CAIBrain::Update(long distance, CBrainOutput& output) -- takes the update zone of the distance, runs the active state group on the frames that the zone gives it, changes to a better group when there is one, and hands out the answer of the brain when it is valid
// Leaf: ?Update@CAIBrain@@QAE_NJAAVCBrainOutput@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0088BCB0, 626 bytes, `ret 8`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: GetUpdateZone 0x0088B910, CThingAICreature::RequiresAutoPlacement 0x00833710, InitCreaturePosition 0x0088BBB0, CMainGameComponent::GetCurrentWorldFrame 0x004167C8, __aullrem 0x00BFEBB0, FindNextStateGroupToUse 0x0088B870,
//   CAIStateGroupBase::Terminate 0x008FCF40, ClearTerminateFlag 0x008FCF50 and CleanupMain 0x008FD050, CBrainOutput::operator= 0x0088C840, CCharString's copy constructor 0x0099EC30 and destructor 0x0099EAE0, RunSuspendableProcess (slot 1);
//   of the group OnActivate (slot 2), IsStillValid (slot 5) and IsTimingCritical (slot 7).
// Classes: the shared headers.
// Shape: the test for a due frame reads the 64-bit number of the creature before it asks for the frame; the copy of the group's name stands in a block of its own, so it shares a frame word with the flag above.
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
#define FABLE_RETAIL_CTHINGAICREATURE_ISAISUSPENDED
#define FABLE_RETAIL_CTHINGAICREATURE_REQUIRESAUTOPLACEMENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLDFRAME
#define FABLE_RETAIL_FLIGHT_PASS29
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_INITCREATUREPOSITION
#define FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL
#define FABLE_RETAIL_CAIBRAIN_UPDATE
#define FABLE_RETAIL_CAIBRAIN_UPDATE_ONE
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/campfire_types.h"
#include "engine/CDefString.h"
#include "engine/CDefPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

bool CAIBrain::Update(long distance, CBrainOutput& output)
{
    PCurrentUpdateZone = GetUpdateZone(distance);
    unsigned long updatePeriod = 1;
    unsigned long priorityPeriod = 1;
    bool outputCopied = false;
    OutputValid = false;
    StateGroupUpdated = false;
    if (PCurrentUpdateZone) {
        updatePeriod = PCurrentUpdateZone->UpdateFrequency;
        priorityPeriod = PCurrentUpdateZone->InterruptionFrequency;
    }
    if (!InitialisedCreaturePosition && Creature->RequiresAutoPlacement()) {
        InitCreaturePosition();
        InitialisedCreaturePosition = true;
    }
    if ((Creature->GetUniqueID() + (unsigned long)Component->GetCurrentWorldFrame()) % updatePeriod != 0) {
        if (!PActiveStateGroup || !PActiveStateGroup->IsTimingCritical())
            return false;
    }
    if (StateGroupList.begin() == StateGroupList.end())
        return false;
    bool stillRunnable = true;
    if (PActiveStateGroup && !PActiveStateGroup->IsStillValid()) {
        PActiveStateGroup->Terminate();
        stillRunnable = false;
    }
    if (PActiveStateGroup && !PActiveStateGroup->Terminated
        && (Creature->GetUniqueID() + (unsigned long)Component->GetCurrentWorldFrame()) % priorityPeriod == 0) {
        CAIStateGroupBase* next = FindNextStateGroupToUse(PActiveStateGroup->Priority);
        if (next)
            PPendingStateGroup = next;
    }
    if (stillRunnable && !PPendingStateGroup && (!PActiveStateGroup || PActiveStateGroup->Terminated))
        PPendingStateGroup = FindNextStateGroupToUse(-1);
    if (PPendingStateGroup) {
        if (UpdatingStateGroup) {
            if (PActiveStateGroup && !PActiveStateGroup->Terminated)
                PActiveStateGroup->Terminate();
        } else {
            if (PActiveStateGroup) {
                PActiveStateGroup->CleanupMain();
                if (OutputValid) {
                    outputCopied = OutputValid;
                    output = Output;
                }
                OutputValid = false;
            }
            PPendingStateGroup->ClearTerminateFlag();
            PLastStateGroup = PActiveStateGroup;
            PActiveStateGroup = PPendingStateGroup;
            PPendingStateGroup = 0;
            PActiveStateGroup->OnActivate();
            if (outputCopied)
                return true;
        }
    }
    if (!PActiveStateGroup || Creature->IsAISuspended())
        return false;
    {
    CCharString name(PActiveStateGroup->Name);
    RunSuspendableProcess();
    StateGroupUpdated = true;
    if (OutputValid) {
        output = Output;
        return true;
    }
    if (!UpdatingStateGroup && PActiveStateGroup->Terminated) {
        bool copied = false;
        PActiveStateGroup->CleanupMain();
        if (OutputValid) {
            copied = OutputValid;
            output = Output;
        }
        OutputValid = false;
        PLastStateGroup = PActiveStateGroup;
        PActiveStateGroup = 0;
        if (copied)
            return true;
    }
    }
    return false;
}
