// NPlayerGui::CDrawStatUpdates::Update() -- when the hero is alive, compare its three stat-category experience totals and its spendable experience with the previous frame's values and, once initialised, post each positive change to the player GUI's stat-update bar; then remember the new values
// Grade: RELOCATION_MATCH. The const CVectorMap::LowerBound body (0x004365B0) is visible in the unit (engine/CVectorMap.h): VC7.1 then knows the key does not
//   escape and packs it into the hero/experience word [ebp-4], as retail does.
// Leaf: ?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0064A060, 334 bytes, thiscall, ebp frame (`leave`), plain `ret`.
// Identity (proven): Ego_r.pdb / FableWin.pdb ?Update@CDrawStatUpdates@NPlayerGui@@QAEXXZ (non-virtual void()); the body reads
//   CDrawStatUpdates::Initialised (+0x30) and PreviousStats (+0x34, vector<long>), Ego_r.pdb members 4 below the debug-STL donor,
//   and the same-TU neighbour 0x0064A1AE is the landed CDrawPerceivers::Update.
// Callees: CPlayerManager::GetMainPlayer 0x00449970, CPlayer::PeekPControlledCreature const 0x00487DD0,
//   IS_THING_ALIVE<const CThingPlayerCreature*> 0x0043DBF0, std::bitset<274>::test const 0x00410DE0 (out of line in this /Os TU),
//   CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0 (interface 0x68, CTCHeroExperience),
//   CTCHeroExperience::GetStatExperience(EHeroExperienceStatCategory) const 0x006D6510, CMultiStatBar::AddStatUpdate
//   (EStatUpdateType, long) 0x00647457 (CPlayerGui::PStatUpdates, retail +0x2F4).
// Names: 0x00647457 is Ego_r.pdb ?AddStatUpdate@CMultiStatBar@NPlayerGui@@QAEXW4EStatUpdateType@@J@Z -- the only (enum, long)
//   member of the class CPlayerGui::PStatUpdates points to, and its body searches a list of updates by type; probable.
// Label correction: catalogued as "CDrawStatUpdates::Update" without the NPlayerGui namespace.
// Layout: engine/NPlayerGui_CDrawStatUpdates.h, CPlayerGui.h and CTCHeroExperience.h; ExperiencePointsAvailableToSpend +0x14.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "engine/CVectorMap.h"      // first: the called LowerBound 0x004365B0 is compiled as its owner is (/O2), not with this file's size flags
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_EXPERIENCE_PASS23
#define FABLE_RETAIL_CPLAYERGUI_GETSTATUPDATES
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_ORIGINAL_REFERENCES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_CTOR
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#pragma optimize("s", on)
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/ThingAlive.h"
#include "engine/CRGBColour.h"
#include "engine/C2DVector.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
#include "engine/CPlayerGui.h"
#include "engine/CTCHeroExperience.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"

namespace NPlayerGui {
void CDrawStatUpdates::Update()
{
    const CThingPlayerCreature* hero = PlayerManager.GetMainPlayer().PeekPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        const CTCHeroExperience* experience;
        hero->PeekTC(TCI_HERO_EXPERIENCE, &experience);
        long value = experience->GetStatExperience(HERO_STAT_STRENGTH);
        if (Initialised) {
            long previous = PreviousStats[0];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_STRENGTH_EXP, change);
            }
        }
        PreviousStats[0] = value;
        value = experience->GetStatExperience(HERO_STAT_SKILL);
        if (Initialised) {
            long previous = PreviousStats[1];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_SKILL_EXP, change);
            }
        }
        PreviousStats[1] = value;
        value = experience->GetStatExperience(HERO_STAT_WILL);
        if (Initialised) {
            long previous = PreviousStats[2];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_WILL_EXP, change);
            }
        }
        PreviousStats[2] = value;
        value = experience->GetExperiencePointsAvailableToSpend();
        if (Initialised) {
            long previous = PreviousStats[3];
            if (previous != -1) {
                long change = value - previous;
                if (change > 0)
                    PlayerGui.GetStatUpdates().AddStatUpdate(STAT_UPDATE_GENERAL_EXP, change);
            }
        }
        PreviousStats[3] = value;
        Initialised = true;
    }
}
}   // namespace NPlayerGui

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
