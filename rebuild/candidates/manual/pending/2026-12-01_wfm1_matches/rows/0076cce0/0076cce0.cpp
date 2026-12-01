// Leaf: ?IsEnemyOf@CTCEnemy@@ABE_NABVCThing@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CTCENEMY_ISENEMYOF_PASS30
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CREGION_PREGIONDEF
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCENEMY_QUERIES
#define FABLE_RETAIL_CTHING_SCRIPTSUPERVISION
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_REPORTCRIMES
#define FABLE_RETAIL_CCREATUREDEF_DIALOGUEVOICES
#define FABLE_RETAIL_CCREATUREDEF_SCREENINVENTORIES
#define FABLE_RETAIL_CCREATUREDEF_RESPAWNWAIT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_IF_INPUT
#define FABLE_RETAIL_STLP_FIND_INPUT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCREATUREDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING_PEEKTC_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTCEnemy.h"
#include "engine/CIsIntelligentPointerToThing.h"
#include "engine/CTCCreatureOpinionOfHero.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCScriptedControl.h"
#include "engine/CRegionDef.h"
#include "engine/CRegion.h"
#include "engine/CWorldMap.h"
#include "engine/CCreatureDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/NGlobalConsole.h"
#include "engine/NCreatureAI.h"
#include "engine/CFaction.h"
#include "engine/CDefinitionManager.h"
#include "stlport/fable_algorithm.h"

bool CTCEnemy::IsEnemyOf(const CThing& thing) const
{
    if (&thing == &GetParentThing())
        return false;
    if (std::find_if(AllyThings.begin(), AllyThings.end(),
                     CIsIntelligentPointerToThing(thing)) != AllyThings.end())
        return false;
    std::list<CIntelligentPointer<const CThing> >::const_iterator things_it =
        std::find(EnemyThings.begin(), EnemyThings.end(), &thing);
    if (things_it != EnemyThings.end())
        return true;
    if (GetParentThing().GetTypeFlags() & 8) {
        const CThingCreatureBase& creature =
            *GFDebugDynamicCast(&GetParentThing(), (const CThingCreatureBase*)0);
        const CTCCreatureOpinionOfHero* ptc_opinion = 0;
        GetParentThing().PeekTC(&ptc_opinion);
        const CTCVillageMember* ptc_village_member;
        if (thing.GetType() == 2) {
            const CTCScriptedControl* ptc_control;
            if (GetParentThing().PeekTC(&ptc_village_member)) {
                CTCVillage* ptc_village = ptc_village_member->GetPVillage();
                if (ptc_village) {
                    CDefPointer<const CRegionDef> region_def =
                        PeekWorldMap().GetRegion(PeekWorldMap().GetLoadedRegion()).GetPRegionDef();
                    if (region_def.Get() && region_def.Get()->UseCrimes) {
                        if (ptc_village->IsHeroEnemyBecauseOfCrime()) {
                            if (NGlobalConsole::GTargetingFugitiveMakeThingsEnemies)
                                return true;
                        } else if (!GetParentThing().IsUnderScriptSupervision()) {
                            CDefPointer<const CCreatureDef> pcreature_def(NULL_DEF);
                            GetParentThing().PeekBaseDef().GetSubDef(&pcreature_def);
                            if (pcreature_def.IsNull() || pcreature_def->CreatureGroup != 4)
                                return false;
                        }
                    }
                }
            }
            if (ptc_opinion && ptc_opinion->IsHeroOpinionEnemy() &&
                !(GetParentThing().PeekTC(&ptc_control) && ptc_control->IsActive()))
                return true;
            if (&thing == creature.GetPLastAttackedByCreature() &&
                (!ptc_opinion || ptc_opinion->IsHeroOpinionEnemy()))
                return true;
        }
    }
    if (PFaction) {
        const CTCEnemy* penemies_enemy_tc;
        // FableWin line 362 success-asserts this expression. Release still evaluates it.
        thing.PeekTC(&penemies_enemy_tc);
        if (penemies_enemy_tc->PFaction && PFaction->IsEnemyOfFaction(*penemies_enemy_tc->PFaction)) {
            if (GetParentThing().GetType() == 1)
                return !NCreatureAI::IsOverridingFactionEnemyOnTarget(
                    GFDebugPDynamicCast(&GetParentThing(), (const CThingAICreature*)0), &thing);
            return true;
        }
    }
    return false;
}
