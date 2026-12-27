// NPlayerGui::CDrawStatUpdates::Update() -- compares the hero's experience with the values of the last call and gives each increase to the bar of stat updates
// Leaf: ?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064A060, 334 bytes, thiscall, plain `ret`.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Calls: CPlayer::PeekPControlledCreature 0x00487DD0, IS_THING_ALIVE<const CThingPlayerCreature*> 0x0043DBF0, bitset<274>::test 0x00410DE0,
//   CTCHeroExperience::GetStatExperience 0x006D6510, CMultiStatBar::AddStatUpdate 0x00647457.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_STLP_THING_BITSET_SPEED_OWNER_PASS26
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI_EXPERIENCE_PASS23
#define FABLE_RETAIL_CPLAYERGUI_GETSTATUPDATES
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#pragma optimize("ty", on)
#include "stlport/fable_thing_bitset.h"
#pragma optimize("", on)
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/ThingAlive.h"
#include "engine/EStatUpdateType.h"
#include "engine/EHeroExperienceStatCategory.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
#include "engine/CRGBColour.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
#include "engine/CTCHeroExperience.h"
#pragma optimize("y", off)
#pragma optimize("s", on)

namespace NPlayerGui {

void CDrawStatUpdates::Update()
{
    const CThingPlayerCreature* pcreature = GetPlayer().PeekPControlledCreature();
    if (IS_THING_ALIVE(pcreature)) {
        const CTCHeroExperience* ptc_experience;
        pcreature->PeekTC(&ptc_experience);
        long value = ptc_experience->GetStatExperience(HERO_STAT_STRENGTH);
        if (Initialised) {
            long previous = PreviousStats[STAT_UPDATE_STRENGTH_EXP];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_STRENGTH_EXP, change);
            }
        }
        PreviousStats[STAT_UPDATE_STRENGTH_EXP] = value;
        value = ptc_experience->GetStatExperience(HERO_STAT_SKILL);
        if (Initialised) {
            long previous = PreviousStats[STAT_UPDATE_SKILL_EXP];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_SKILL_EXP, change);
            }
        }
        PreviousStats[STAT_UPDATE_SKILL_EXP] = value;
        value = ptc_experience->GetStatExperience(HERO_STAT_WILL);
        if (Initialised) {
            long previous = PreviousStats[STAT_UPDATE_WILL_EXP];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_WILL_EXP, change);
            }
        }
        PreviousStats[STAT_UPDATE_WILL_EXP] = value;
        value = ptc_experience->GetExperiencePointsAvailableToSpend();
        if (Initialised) {
            long previous = PreviousStats[STAT_UPDATE_GENERAL_EXP];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_GENERAL_EXP, change);
            }
        }
        PreviousStats[STAT_UPDATE_GENERAL_EXP] = value;
        Initialised = true;
    }
}

}
