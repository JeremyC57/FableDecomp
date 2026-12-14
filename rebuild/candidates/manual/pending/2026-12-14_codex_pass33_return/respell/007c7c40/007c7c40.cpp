// Leaf: ?FrameUpdate@CTCTurncoat@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCSPECIALABILITIES_FULL
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCTURNCOAT
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCSpecialAbilities.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTurncoatDef.h"
#include "engine/CTCTurncoat.h"
#include "engine/ThingAlive.h"

void CTCTurncoat::FrameUpdate()
{
    if (!(TurncoatOverride && PDef->Turncoatable))
        return;
    CThingCreatureBase& parent = static_cast<CThingCreatureBase&>(GetParentThing());
    if (IS_THING_ALIVE(&parent) && (TurncoatOverride && PDef->Turncoatable && CurrentTurncoatedness >= CreatureTurncoatResistance))
    {
        if (--WillTurncoatTimer > 0)
            return;
        CurrentRecoveryTimer = 0;
        WillTurncoatTimer = TurncoatTimeLast;
        if (PDef->TurncoatDeactivateEffect)
            CTCSpecialAbilities::CreateParticleEffect(PDef->TurncoatDeactivateEffect, parent.GetPos());
        CurrentTurncoatedness = 0.0f;
        if (IS_THING_ALIVE(TurncoatedEffect))
            TurncoatedEffect->Kill(true);
        CTCSoundPlayer* ptc_sound_player;
        if (GetParentThing().GetTC(TCI_SOUND_PLAYER, &ptc_sound_player))
            ptc_sound_player->PlayAttachedCriteria("HERO_ABILITY_TURNCOAT_RELEASE", true, false, false, -1);
    }
    else
    {
        if (CurrentRecoveryTimer == 0)
        {
            CurrentTurncoatedness -= ResistanceRecoveryPerFrame;
            if (CurrentTurncoatedness < 0.0f)
                CurrentTurncoatedness = 0.0f;
        }
        else
            --CurrentRecoveryTimer;
        long cur_stage = TurncoatStageEffects.size();
        long max_stage = PDef->TurncoatStageEffects.size();
        float stage_proportion = CurrentTurncoatedness / CreatureTurncoatResistance;
        float interp = stage_proportion / (1.0f - 1.0f / max_stage);
        if (interp < 0.0f)
            interp = 0.0f;
        else if (interp > 1.0f)
            interp = 1.0f;
        long new_cur_stage = (long)(interp * max_stage);
        if (new_cur_stage > cur_stage)
        {
            for (long i = cur_stage; i < new_cur_stage; ++i)
            {
                CThing* fx = CTCSpecialAbilities::CreateParticleEffect(PDef->TurncoatStageEffects[i], parent.GetPos());
                if (IS_THING_ALIVE(fx))
                {
                    CTCDParticleEmitter* ptc_emitter;
                    fx->GetTC(TCI_PARTICLE_EMITTER, &ptc_emitter);
                    ptc_emitter->AttachToThing(parent, 8, "", 0, 0.0f);
                }
                TurncoatStageEffects.push_back(CIntelligentPointer<CThing>(fx));
            }
        }
        else if (new_cur_stage < cur_stage)
        {
            long num_effects_to_kill = cur_stage - new_cur_stage;
            for (long i = 0; i < num_effects_to_kill; ++i)
            {
                CIntelligentPointer<CThing>& fx = TurncoatStageEffects.back();
                if (IS_THING_ALIVE(fx.Get()))
                    fx->Kill(true);
                TurncoatStageEffects.pop_back();
            }
        }
    }
}
