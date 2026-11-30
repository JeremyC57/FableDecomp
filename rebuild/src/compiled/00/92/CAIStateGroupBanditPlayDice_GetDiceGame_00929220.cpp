// CAIStateGroup_BanditPlayDice::GetDiceGame() -- the dice-game component of the creature's village, or null
// Leaf: ?GetDiceGame@CAIStateGroup_BanditPlayDice@@MAEPAVCTCDiceGame@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00929220, length 135 bytes (+ int3 padding), `ret`.
// Callees: CVectorMap::LowerBound @ 0x0040F020 (the inlined GetTC<CTCVillageMember> on the creature and GetTC<CTCDiceGame> on the village's
//   thing), CTCVillageMember::GetPVillage @ 0x007EE540 (twice).
// NF559 (2026-11-30, NF554-1 slot-named row, slot 14 of vftable 0x0128AD54): onto engine/CAIStateGroup_BanditPlayDice.h
//   (FABLE_RETAIL_CAISTATEGROUP_BANDITPLAYDICE + _VIRTUALS declare the protected virtual GetDiceGame, slot 14) with the macro set of the
//   landed sibling 0x00929020 (IsRunnable, which calls this slot); Ego_r.pdb / FableWin.pdb ?GetDiceGame@CAIStateGroup_BanditPlayDice@@MAEPAVCTCDiceGame@@XZ.
//   Second check (NF542-2): the Ego_r twin 0x0094C440 calls LowerBound, GetPVillage, GetPVillage, LowerBound (`ret`), FableWin's 0x02C66580
//   GetCreature, GetTC<CTCVillageMember>, GetPVillage x2, GetParentThing, GetTC<CTCDiceGame>. Was the row-local public non-virtual
//   ?GetDiceGame@CAIStateGroup_BanditPlayDice@@QAEPAVCTCDiceGame@@XZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCEXCLUSIVEUSE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLAYDICE
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLAYDICE_RUNNABLE
#define FABLE_RETAIL_CAISTATEGROUP_BANDITPLAYDICE_VIRTUALS
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIBrain.h"
#include "engine/CTCVillage.h"
#include "engine/CTCVillageMember.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_BanditPlayDice.h"

CTCDiceGame* CAIStateGroup_BanditPlayDice::GetDiceGame()
{
    CTCVillageMember* village_member;
    if (PBrain->Creature->GetTC(TCI_VILLAGE_MEMBER, &village_member)) {
        if (village_member->GetPVillage() != 0) {
            CTCDiceGame* game;
            if (village_member->GetPVillage()->GetParentThing().GetTC(TCI_DICE_GAME, &game))
                return game;
        }
    }
    return 0;
}
