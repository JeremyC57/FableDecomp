// CCreatureAction_WaspQueenDeath::Initialise() -- the animation FALL_TO_DEATH, the base class, then the effect DEATH of the creature definition, attached to the
//   helper TARGET_CURSOR_POINT
// Leaf: ?Initialise@CCreatureAction_WaspQueenDeath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C4CB0, 364 bytes.
// Name: Ego_r.pdb and FableWin.pdb.
// Slot 12 of the class table 0x012629BC.
// Callees: CCombatActionBase::SetCombatAnimation 0x008574D0 and Initialise 0x00857520, CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString 0x00669D30, CTCDParticleEmitter::Create 0x006E0880 and AttachToThing 0x006E0BE0.
// Class table in the object: CIntelligentPointer<CThing> 0x01238C6C, of the pointer value that an assignment makes.
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_TCDRIVER
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/ThingAlive.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCreatureAction_WaspQueenDeath.h"

void CCreatureAction_WaspQueenDeath::Initialise()
{
    SetCombatAnimation("FALL_TO_DEATH");
    CCombatActionBase::Initialise();
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect_id = 0;
    PCreature->GetPBaseDef()->GetSubDef(&effects);
    const CSpecialEffectsDef* effects_def = effects.Get();
    if (effects_def) {
        bool found = effects_def->GetEffectFromString("DEATH", effect_id);
        if (found) {
            CThing* effect = CTCDParticleEmitter::Create(effect_id, PCreature->GetPos(), false);
            if (IS_THING_ALIVE(effect)) {
                PEmitter = effect;
                CTCDParticleEmitter* emitter;
                if (effect->GetTCDriver(&emitter))
                    emitter->AttachToThing(*PCreature, 12, "TARGET_CURSOR_POINT", 0, 0.0f);
            }
        }
    }
}
