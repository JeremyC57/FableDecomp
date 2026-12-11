// Leaf: ?IsRunnable@CAIStateGroup_MinionFaceHero@@UAE_NXZ
// Retail: 0x00935580, 617 bytes, virtual thiscall.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKPLAYERMANAGER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_DEFAULT_SQUARE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCPERCEIVETHING_AWAREOFTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_GFWORLD3DDISTANCE_SMALLER_DECL
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "fable_string.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CMainGameComponent.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_MinionFaceHero.h"

#include "engine/CAIBrain.h"
#include "engine/ThingAlive.h"
#include "engine/GFWorldDistance.h"

bool CAIStateGroup_MinionFaceHero::IsRunnable()
{
    const CThingPlayerCreature* phero = PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
    if (IS_THING_ALIVE(phero)) {
        const CTCPerceiveThing* tc_perception = 0;
        GetCreature().PeekTC(&tc_perception);
        bool face_hero = false;
        if (tc_perception && tc_perception->IsPlayerLineOfSight())
            face_hero = true;
        if (face_hero &&
            (FrameLastLookedAtHero == 0 || CWorld::GetFrame() - FrameLastLookedAtHero > CMainGameComponent::GetConstantFPS() * 35) &&
            GFWorld3DDistanceSmallerThan(GetCreature().GetPos(), phero->GetPos(), 2.2f)) {
            C3DVector vec_to_face_me = GetCreature().PeekPos() - phero->PeekPos();
            vec_to_face_me.Z = 0.0f;
            vec_to_face_me.Normalise();
            C3DVector hero_facing_vec = phero->GetPhysicsTC()->GetFacingVector();
            hero_facing_vec.Z = 0.0f;
            hero_facing_vec.Normalise();
            if (vec_to_face_me.Dot(hero_facing_vec) > 0.4f) {
                Hero = phero;
                return true;
            }
        }
    }
    return false;
}
