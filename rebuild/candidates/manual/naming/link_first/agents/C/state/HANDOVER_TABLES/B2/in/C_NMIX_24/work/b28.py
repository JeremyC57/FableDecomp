exec(open('SCRATCH/lanes/CD2/x24/b26.py').read().split("C='#define")[0])
r='0088bcb0'
DD='''#define FABLE_RETAIL_CCHARSTRING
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
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_BRAINCALLS
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26
#define FABLE_RETAIL_CAIBRAIN_INITCREATUREPOSITION
#define FABLE_RETAIL_CAIBRAIN_FINDNEXTSTATEGROUPTOUSE_DECL
#define FABLE_RETAIL_CAIBRAIN_UPDATE
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CMainGameComponent.h"
#include "engine/CBrainUpdateZone.h"
#include "engine/campfire_types.h"
#include "engine/CDefPointer.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

// The frames that the period gives to this creature: the number of the thing is the phase.
FABLE_FORCEINLINE bool IsFrameDue(const CThingAICreature& creature, const CMainGameComponent& component, unsigned long period)
{
    unsigned __int64 id = creature.GetUniqueID();
    return (id + (unsigned long)component.GetCurrentWorldFrame()) % period == 0;
}

'''
cut(r,'#define FABLE_RETAIL_CCHARSTRING','bool CAIBrain::Update(',DD)
t=rd(r); t=t.replace('IsFrameDue(updatePeriod)','IsFrameDue(*Creature, *Component, updatePeriod)').replace('IsFrameDue(priorityPeriod)','IsFrameDue(*Creature, *Component, priorityPeriod)').replace('StateGroupsFirst == StateGroupsLast','StateGroupList.begin() == StateGroupList.end()').replace('Creature->AISuspended','Creature->IsAISuspended()').replace('    SuspendableProcess();','    RunSuspendableProcess();'); wr(r,t)
