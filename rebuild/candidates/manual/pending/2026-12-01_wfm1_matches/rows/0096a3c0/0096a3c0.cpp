// Leaf: ?GetValidJumpPosition@CAIStateGroup_WhisperPotionCombat@@IAE_NAAVC3DVector@@@Z
// Flags: /Gr
#define FABLE_RETAIL_NSTEALTH_EDANGERSTATUS
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D_SQUARED_SUM
#define FABLE_RETAIL_WHISPER_POTION_COMBAT_PASS29
#define FABLE_RETAIL_CAISTATEGROUP_WHISPERPOTIONCOMBAT_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#define FABLE_RETAIL_CTCBOSS_GETGENERICCOUNTER
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE2D
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_UNPAREN
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#define FABLE_RETAIL_CAIBRAIN
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS
#define FABLE_RETAIL_STLP_FIND_IF_RANDOM_ACCESS_BODY
#define FABLE_RETAIL_CVECTORFILTER_ISWITHINHEIGHTRANGE_PASS30
#define FABLE_RETAIL_WHISPER_JUMP_FILTERS_PASS30
#define FABLE_RETAIL_C3DVECTOR_SQUARED2D_ONE_EXPRESSION_PASS23
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCCREATURENAVIGATION
#define FABLE_RETAIL_CTCCREATURENAVIGATION_NAVIGABLE
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#include "fable_compiler.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CAIStateGroup_WhisperPotionCombat.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CTCCreatureNavigation.h"
#include "engine/NCreatureHiding.h"
#include "engine/CVectorFilter_FurtherFromPointThan.h"
#include "engine/CVectorFilter_IsWithinHeightRange.h"
#include "stlport/fable_algorithm.h"
#include "engine/GFRandom.h"

// FableWin.pdb S_LDATA32, FableWin 04422F30.
static const float JUMP_BACK_DISTANCE = 9.5f;

bool CAIStateGroup_WhisperPotionCombat::GetValidJumpPosition(C3DVector& jump_pos)
{
    bool found = false;
    if (IS_THING_ALIVE(PTargetThing)) {
        std::vector<C3DVector> validPositions;
        NCreatureHiding::GetValidPositions(validPositions, GetWorld().GetWorldMap(),
            GetWorld().PeekThingSearchTools(), PTargetThing->GetPos(), JUMP_BACK_DISTANCE + 1.0, false, 0);
        if (validPositions.empty()) {
            return false;
        } else {
            validPositions.erase(std::remove_if(validPositions.begin(), validPositions.end(),
                std::not1(CVectorFilter_FurtherFromPointThan(PTargetThing->GetPos(), JUMP_BACK_DISTANCE))), validPositions.end());
            validPositions.erase(std::remove_if(validPositions.begin(), validPositions.end(),
                std::not1(CVectorFilter_IsWithinHeightRange(PTargetThing->GetPos().Z, 1.5f))), validPositions.end());
            long num_traps = TrapThings.size();
            for (long n = 0; n < num_traps; ++n) {
                if (IS_THING_ALIVE(TrapThings[n])) {
                    validPositions.erase(std::remove_if(validPositions.begin(), validPositions.end(),
                        std::not1(CVectorFilter_FurtherFromPointThan(TrapThings[n]->GetPos(), 3.0f))), validPositions.end());
                }
            }
            CTCCreatureNavigation* ptc_nav;
            GetCreature().GetTC(&ptc_nav);
            while (!found && validPositions.size() > 0) {
                long random_index = GFRandom(validPositions.size(), GetWorld().GetWorldSeed());
                if (ptc_nav->IsAbleToNavigateFromPosToPos(GetCreature().GetPos(), validPositions[random_index], 0.0f)) {
                    jump_pos = validPositions[random_index];
                    found = true;
                } else {
                    validPositions.erase(validPositions.begin() + random_index);
                }
            }
        }
    }
    return found;
}
