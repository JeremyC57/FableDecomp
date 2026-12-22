// Leaf: ?Open@CTCChest@@QAEXXZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CCHESTDEF_STATGETTYPENAME
#define FABLE_RETAIL_CTCCHEST_MEMBERS
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCDRIVERBASE
#define FABLE_RETAIL_CTHING_LEVELPERSISTENCE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CChestDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCChest.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"

void CTCChest::Open()
{
    if (ChestOpen)
        return;
    CWideString unused;
    CDefPointer<const CChestDef> def;
    if (ParentThing->PeekBaseDef().GetSubDef(&def)) {
        ChestOpen = true;
        ChestOpener.Open();
        ParentThing->SetForceFrameUpdate(true);
        if (def->PersistOnOpening) {
            ParentThing->SetAsLevelPersistent(true);
            ParentThing->SetAsGameStatePersisted(true);
        }
        if (def->OpenParticleEffect > 0) {
            POpenParticle = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(def->OpenParticleEffect, ParentThing->GetPos(), false));
            if (IS_THING_ALIVE(POpenParticle)) {
                CTCDParticleEmitter* emitter = 0;
                POpenParticle->GetTCDriver(&emitter);
                emitter->AttachToThing(*ParentThing, 1, "", 0, 0.0f);
                emitter->SetAlwaysUpdate(true);
                emitter->SetEmitterOrientation(ParentThing->GetPhysicsTC()->GetRHSet());
            }
        }
        SetPushableByHero(false);
    }
}
