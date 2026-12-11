// CTCDummyVillager::FrameUpdate() -- schedule a missing villager and pick a concealed respawn location.
// FableWin 0257A980, Ego_r 00737FF0 and Ego_d tc_dummy_villager.obj.
// Leaf: ?FrameUpdate@CTCDummyVillager@@UAEXXZ
// Retail: 0x0072FB70, 1278 bytes, thiscall.
#define FABLE_RETAIL_DUMMY_VILLAGER_CREATURE_ALIVE_PASS32
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGBASEDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_DUMMY_VILLAGER_FILTER_BASE_PASS32
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQUARED_LOCAL
#define FABLE_RETAIL_DUMMY_VILLAGER_CTOR_OUT_PASS32
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_assert.h"
#define FABLE_RETAIL_CTCVILLAGE_PEEKMARKERS_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_WORLDSEED
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
// Original nested smart-pointer dead test is independently visible at 007304C0.
#define FABLE_RETAIL_COOKING_POT_MEAL_PASS29
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_RESPAWN_PASS24
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CAIGAMECAMERABASE
#define FABLE_RETAIL_GFRANDOM_OUTOFLINE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG
#define FABLE_RETAIL_CTHINGFILTER_ISNOTBEINGEXCLUSIVELYUSED_PASS24
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingMarker.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCDummyVillager.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CAIGameCameraBase.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCreatureDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/GFRandom.h"
#include "engine/ThingAlive.h"
#include "engine/CThingFilter_IsNotBeingExclusivelyUsed.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCPhysicsBase.h"

#ifndef FABLE_DUMMY_VILLAGER_HEADER_ONLY
void CTCDummyVillager::FrameUpdate()
{
    if (IS_THING_DEAD(Creature) && CanBeRecreated()) {
        if (DayToBeRecreated == 0x7fffffff && FrameToBeRecreated == 0x7fffffff) {
            CDefPointer<const CThingBaseDef> pdef;
            if (!GetDefinitionManager().GetDef(DefType, &pdef)) {
                FABLE_RETAIL_ASSERT_ARM(false);
            }
            CDefPointer<const CCreatureDef> creature_def;
            if (pdef->GetSubDef(&creature_def)) {
                if (creature_def->RespawnWaitInDaysMin == 0 && creature_def->RespawnWaitInDaysMax == 0) {
                    DayToBeRecreated = GetWorld().GetGameTimeManager().GetDayCount();
                    FrameToBeRecreated = GetWorld().GetFrame() + creature_def->RespawnWaitInFramesMin +
                        GFRandom(creature_def->RespawnWaitInFramesMax - creature_def->RespawnWaitInFramesMin, GetPWorldSeed());
                } else {
                    DayToBeRecreated = GetWorld().GetGameTimeManager().GetDayCount() + creature_def->RespawnWaitInDaysMin +
                        GFRandom(creature_def->RespawnWaitInDaysMax - creature_def->RespawnWaitInDaysMin, GetPWorldSeed());
                    FrameToBeRecreated = 0x7fffffff;
                }
            }
        }
        bool recreate;
        if (FrameToBeRecreated != 0x7fffffff)
            recreate = GetWorld().GetFrame() >= FrameToBeRecreated;
        else
            recreate = GetWorld().GetGameTimeManager().GetDayCount() >= DayToBeRecreated;
        if (recreate) {
            CTCVillageMember* village_member = 0;
            if (GetParentThing().GetTC(&village_member) && village_member->GetPVillage()) {
                C3DVector spawn_pos;
                bool found_spawn_pos = false;
                CThingPlayerCreature* phero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
                long def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("GAZE_OUT_OF_BUILDING_MARKER");
                const std::list<CIntelligentPointer<CThingMarker> >& village_markers = village_member->GetPVillage()->PeekVillageMarkers();
                std::vector<CThingMarker*> shuffled_markers;
                for (std::list<CIntelligentPointer<CThingMarker> >::const_iterator i = village_markers.begin(); i != village_markers.end(); ++i)
                    shuffled_markers.push_back(i->Get());
                std::random_shuffle(shuffled_markers.begin(), shuffled_markers.end());
                for (bool test_line_of_sight = false; !found_spawn_pos && test_line_of_sight != true; test_line_of_sight = true) {
                    for (std::vector<CThingMarker*>::iterator i = shuffled_markers.begin(); i != shuffled_markers.end(); ++i) {
                        if (!IS_THING_ALIVE(*i) || (*i)->GetDefGlobalIndex() != static_cast<unsigned long>(def_index) ||
                            !CThingFilter_IsNotBeingExclusivelyUsed()(**i))
                            continue;
                        if (GetWorld().GetGameCamera()->IsPosInViewingFrustrum((*i)->GetPos())) {
                            if (!test_line_of_sight || GetWorld().GetGameCamera()->IsLineOfSightToPos((*i)->GetPos()) == true)
                                continue;
                        }
                        if (found_spawn_pos && !((spawn_pos - phero->GetPos()).GetMagnitude() > ((*i)->GetPos() - phero->GetPos()).GetMagnitude()))
                            continue;
                        found_spawn_pos = true;
                        spawn_pos = (*i)->GetPos();
                        if (test_line_of_sight)
                            break;
                    }
                }
                if (!found_spawn_pos && village_member) {
                    CTCVillage* ptc_village = village_member->GetPVillage();
                    if (ptc_village) {
                        spawn_pos = ptc_village->GetParentThing().GetPos();
                        found_spawn_pos = true;
                    }
                }
                if (found_spawn_pos) {
                    if (village_member) {
                        CTCVillage* ptc_village = village_member->GetPVillage();
                        if (ptc_village) {
                            CreateVillager(*ptc_village, spawn_pos, true);
                            if (IS_THING_ALIVE(Creature)) {
                                C3DVector facing_dir = phero->GetPos() - Creature->GetPos();
                                facing_dir.AccurateNormalise();
                                Creature->GetPhysicsTC()->ResetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), facing_dir));
                            }
                        }
                    }
                } else { FABLE_RETAIL_ASSERT_ARM(false); }
            } else { FABLE_RETAIL_ASSERT_ARM(false); }
        }
    }
}
#endif
