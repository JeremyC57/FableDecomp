// CTCNymph::StartFlyingAround(long frames) -- unless already flying: look up the INLIMBO special effect, take the start position from the appearance's DUMMY_CENTRE dummy (or the thing's position), kill any old effect and spawn the limbo effect attached at DUMMY_CENTRE, then start the fade counter and hide the owner
// Leaf: ?StartFlyingAround@CTCNymph@@QAEXJ@Z
// Global: 0x01375550 is the protected static long CMainGameComponent::ConstantFPS, read through the inline static accessor GetConstantFPS().
// Retail: Fable.exe (TLC, VC7.1) @ 0x0080F5E0, 650 bytes, `ret 4`.
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its shared body visible and out of line (pick-any).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_HITSETTERS
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_DUMMYOBJECT
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_CREATE
#define FABLE_RETAIL_NYMPH_ATTACK_PASS27
#define FABLE_RETAIL_CTCNYMPH_PICKNEWTARGETPOS
#define FABLE_RETAIL_CTCNYMPH_FLOATAROUND
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CRightHandedSet.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCNymph.h"

void CTCNymph::StartFlyingAround(long frames)
{
    long effect = 0;
    if (FlyingAround)
        return;
    CDefPointer<const CSpecialEffectsDef> effects;
    effect = 0;
    ParentThing->PeekBaseDef().GetSubDef(&effects) && effects->GetEffectFromString("INLIMBO", effect);
    {
        CRightHandedSet orientation;
        if (!ParentThing->GetTCGraphicAppearance()->GetDummyObject("DUMMY_CENTRE", 0, 0, InitialPos, orientation, 1.0f))
            InitialPos = ParentThing->GetPos();
    }
    PointToFlyAround = InitialPos;
    EffectHeightOffset = InitialPos.Z - ParentThing->GetPos().Z;
    if (IS_THING_ALIVE(PEffect)) {
        PEffect->Kill(true);
        PEffect = 0;
    }
    PEffect = CTCDParticleEmitter::Create(effect, PointToFlyAround, true);
    if (IS_THING_ALIVE(PEffect)) {
        CTCDParticleEmitter* emitter = 0;
        PEffect->GetTC(&emitter);
        emitter->AttachToThing(*ParentThing, 0xa, "DUMMY_CENTRE", 0, 0.0f);
        FlyingAround = true;
        if (frames == -1)
            frames = (long)(CMainGameComponent::GetConstantFPS() * PDef->FadeOutTime);
        FadeCounter = TotalFadeTime = frames;
        CThingPhysical* physical = static_cast<CThingPhysical*>(ParentThing);
        physical->SetAsDamageable(false);
        physical->SetAsRespondToHits(false);
        if (FadeCounter == 0) {
            PickNewTargetPos();
            ParentThing->SetAsDrawable(false);
        }
    }
    HasBeenInLimbo = true;
}
