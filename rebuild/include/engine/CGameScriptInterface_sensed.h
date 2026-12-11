#ifndef FABLE_ENGINE_CGAMESCRIPTINTERFACE_SENSED_H
#define FABLE_ENGINE_CGAMESCRIPTINTERFACE_SENSED_H
// Shared caller-visible definition. Ego_d and FableWin place the private sensory
// helper and its five wrappers in game_script_interface_actions.obj.
// The original helper has a complete retail owner at 0089C910.
#include "engine/CGameScriptInterface.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/GFCos.h"

inline bool CGameScriptInterface::CanThingBe_Sensed_ByOtherThing(const CScriptThing& thing, const CScriptThing& other_thing, long sense) const
{
    if (!thing.IsAlive() || !other_thing.IsAlive())
        return false;
    CThing* p_see_er = other_thing.GetPThing();
    CThing* p_see_ee = thing.GetPThing();
    CTCPerceiveThing* tc_perception;
    if (p_see_er->GetTC(TCI_PERCEIVE_THING, &tc_perception)) {
        const CThing* p_perceived_thing = tc_perception->GetPerceivedThing();
        if (p_perceived_thing && p_perceived_thing == p_see_ee) {
            switch (sense) {
            case 1:
                return tc_perception->IsThingLineOfSight();
            case 2:
                return tc_perception->IsThingExtendedLineOfSight();
            case 3:
                return tc_perception->IsThingSmelt();
            case 4:
                return tc_perception->IsThingHeard();
            case 5:
                return tc_perception->IsAwareOfThing();
            }
        } else {
            switch (sense) {
            case 5: {
                float sense_radius = std::max(tc_perception->GetSmellRadius(), tc_perception->GetSoundRadius());
                C3DVector from_see_er_to_see_ee=p_see_ee->GetPos() - p_see_er->GetPos();
                if (from_see_er_to_see_ee.GetSquaredMagnitude() <= sense_radius * sense_radius)
                    return true;
            }
            case 2: {
                float sight_radius = tc_perception->GetExtendedSightRadius();
                C3DVector from_see_er_to_see_ee = p_see_ee->GetPos() - p_see_er->GetPos();
                if (from_see_er_to_see_ee.GetSquaredMagnitude() <= sight_radius * sight_radius) {
                    from_see_er_to_see_ee.Normalise();
                    const CTCPhysicsBase* ptc_physics = p_see_er->GetPhysicsTC();
                    return ptc_physics->GetFacingVector().Dot(from_see_er_to_see_ee) > GFCos(tc_perception->GetFOV());
                }
                return false;
            }
            case 1: {
                float sight_radius = tc_perception->GetSightRadius();
                C3DVector from_see_er_to_see_ee = p_see_ee->GetPos() - p_see_er->GetPos();
                if (from_see_er_to_see_ee.GetSquaredMagnitude() <= sight_radius * sight_radius) {
                    from_see_er_to_see_ee.Normalise();
                    const CTCPhysicsBase* ptc_physics = p_see_er->GetPhysicsTC();
                    return ptc_physics->GetFacingVector().Dot(from_see_er_to_see_ee) > GFCos(tc_perception->GetFOV());
                }
                return false;
            }
            case 3: {
                float smell_radius = tc_perception->GetSmellRadius();
                C3DVector from_see_er_to_see_ee=p_see_ee->GetPos() - p_see_er->GetPos();
                return from_see_er_to_see_ee.GetSquaredMagnitude() <= smell_radius * smell_radius;
            }
            case 4: {
                float hearing_radius = tc_perception->GetSoundRadius();
                C3DVector from_see_er_to_see_ee=p_see_ee->GetPos() - p_see_er->GetPos();
                return from_see_er_to_see_ee.GetSquaredMagnitude() <= hearing_radius * hearing_radius;
            }
            }
        }
    }
    return false;
}
#endif
