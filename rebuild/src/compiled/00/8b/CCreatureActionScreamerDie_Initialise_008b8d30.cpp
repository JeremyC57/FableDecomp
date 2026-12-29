// CCreatureAction_ScreamerDie::Initialise() -- clear the creature's interface-9 component flag, animation ST_DIE; create the creature's SCREAMER_DEATH special effect at its position, keep it in PDieEffect and attach it to the creature's DUMMY_CENTRE through its particle emitter; then the base Initialise (the sub-def is released last)
// Leaf: ?Initialise@CCreatureAction_ScreamerDie@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008B8D30, 501 bytes (512 with padding), virtual Initialise.
// Callees: as CCreatureAction_BanditKingStuckGetHit::Initialise (0x008C87A0): CCharString ctor/dtor 0x0099EBF0/0x0099EAE0,
//   SetCombatAnimation 0x008574D0, GetPItem 0x00A01B50, CBaseIntelligentPointer() 0x00A01B10 / SetPItem 0x00A01B90 /
//   ~CBaseIntelligentPointer 0x00A01C10, GetSubDef<CSpecialEffectsDef> 0x00669580, CSpecialEffectsDef::GetEffectFromString 0x00669D30,
//   CThing::GetPos 0x004C73D0, Create 0x006E0880 (__fastcall), LowerBound 0x0040F020 (GetInterface 9 and 0x4B),
//   CTCDParticleEmitter::AttachToThing 0x006E0BE0, CCombatActionBase::Initialise 0x00857520.
#define FABLE_RETAIL_CTCTARGETED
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
#include "engine/CCreatureAction_ScreamerDie.h"
#include "engine/CTCTargeted.h"

void CCreatureAction_ScreamerDie::Initialise()
{
    CTCTargeted* ptc_targeted;
    if (PCreature->GetTC(&ptc_targeted))
        ptc_targeted->SetTargetable(false);
    SetCombatAnimation("ST_DIE");
    CDefPointer<const CSpecialEffectsDef> effects;
    bool found;
    {
        long effect_id = 0;
        found = PCreature->PeekBaseDef().GetSubDef(&effects) && effects->GetEffectFromString("SCREAMER_DEATH", effect_id);
        if (found)
            PDieEffect = CTCDParticleEmitter::Create(effect_id, PCreature->GetPos(), false);
    }
    if (found) {
        if (IS_THING_ALIVE(PDieEffect)) {
            CTCDParticleEmitter* emitter = 0;
            PDieEffect->GetTC(&emitter);
            emitter->AttachToThing(*PCreature, 10, "DUMMY_CENTRE", 0, 0);
        }
    }
    CCombatActionBase::Initialise();
}
