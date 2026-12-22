// Leaf: ?OnActivate@CModeScorpionKingTailPlunge@NCreatureMode@@UAEXXZ
#define FABLE_RETAIL_CTCTARGETED
#define FABLE_RETAIL_CTHINGPHYSICAL_HITSETTERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CSPECIALEFFECTSDEF
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCTargeted.h"
#include "engine/CDefPointer.h"
#include "engine/CScorpionKingBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CRightHandedSet.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCDParticleEmitter.h"

namespace NCreatureMode {
#pragma pack(push, 1)
class CModeScorpionKingTailPlunge : public CModeStandBase {
public:
    virtual void OnActivate();
private:
    long                                    RecoveryCount;           // +0x68
    long                                    DustEffectCounter;       // +0x6c
    long                                    SpikeTime;               // +0x70
    long                                    SpikeDecisionTime;       // +0x74
    CAnimFilterOfGroup                      Filter;                  // +0x78
    CThingCreatureBase*                     PCreature;               // +0x84
    bool                                    bRecovering;             // +0x88
    C3DVector                               TargetPos;               // +0x89
    C3DVector                               TailPos;                 // +0x95
    CIntelligentPointer<CThingCreatureBase> PTarget;                 // +0xa1
    CIntelligentPointer<CThing>             PTailEmitter;            // +0xa9
    CIntelligentPointer<CThing>             PDustTrailEmitter;       // +0xb1
};
#pragma pack(pop)

void CModeScorpionKingTailPlunge::OnActivate()
{
    CDefPointer<const CScorpionKingBattleDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    RecoveryCount = (long)(CMainGameComponent::GetConstantFPS() * def->TailPlungeTime);
    SpikeTime = (long)(RecoveryCount - CMainGameComponent::GetConstantFPS() * def->SpikeTime);
    SpikeDecisionTime = (long)(RecoveryCount - CMainGameComponent::GetConstantFPS() * def->SpikeDecisionTime);
    CModeBase::OnActivate();
    C3DVector pos = GetParentThing().GetPos();
    CRightHandedSet axes;
    PCreature->GetTCGraphicAppearance()->GetDummyObject("EMITTER_TAIL", 0, 0, pos, axes, 1.0f);
    pos.Z = GetParentThing().GetPos().Z;
    TailPos = pos;
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    GetParentThing().PeekBaseDef().GetSubDef(&effects);
    if (!effects.IsNull()) {
        if (effects->GetEffectFromString("TAIL_STRIKE_IDLE", effect)) {
            CThing* emitter = CTCDParticleEmitter::Create(effect, pos, false);
            if (IS_THING_ALIVE(emitter))
                PTailEmitter = CIntelligentPointer<CThing>(emitter);
        }
        if (effects->GetEffectFromString("TAIL_STRIKE_TRAVEL", effect)) {
            CThing* emitter = CTCDParticleEmitter::Create(effect, pos, false);
            if (IS_THING_ALIVE(emitter)) {
                CTCDParticleEmitter* particle_emitter;
                if (emitter->GetTC(TCI_PARTICLE_EMITTER, &particle_emitter))
                    particle_emitter->AttachToThing(*emitter, 10, "", 0, 0.0f);
                PDustTrailEmitter = CIntelligentPointer<CThing>(emitter);
            }
        }
    }
}
}
