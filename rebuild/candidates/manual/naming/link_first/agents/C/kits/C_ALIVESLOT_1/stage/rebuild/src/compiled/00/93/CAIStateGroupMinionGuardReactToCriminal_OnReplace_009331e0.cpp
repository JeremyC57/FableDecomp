// CAIStateGroup_MinionGuardReactToCriminal::OnReplace() -- another state group takes over: when the village waits for the answer of the hero that is this creature, it forgets the hero
// Leaf: ?OnReplace@CAIStateGroup_MinionGuardReactToCriminal@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009331E0, length 102 bytes, slot 10 of the class table 0x0128B230. FableWin.pdb: ai_state_group_minion_guard_react_to_criminal.cpp, lines 244-257.
// Callees: CVectorMap::LowerBound 0x0040F020 of the component map (interface 0x23, TCI_VILLAGE_MEMBER), CTCVillageMember::GetPVillage 0x007EE540, CBaseIntelligentPointer::GetPItem
//   0x00A01B50 (GuardWarningHero, +0xDC of the village), CTCVillage::SetGuardWarningHero 0x00933280, which is written in the class (tc_village.hpp, line 246): this object holds a copy
//   of it, and the row 0x00933280 is built from this file.
#define FABLE_RETAIL_GUARD_CRIMINAL_UPDATE_PASS29
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32   // the scalar deleting destructor of CIntelligentPointer<CThingAICreature>, 0x004D6931, is built for size
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOCRIMINAL_VIRTUAL_MODEL
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCVILLAGE_SETGUARDWARNINGHERO_BODY
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroup_MinionGuardReactToCriminal.h"
#include "engine/CAIBrain.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"

void CAIStateGroup_MinionGuardReactToCriminal::OnReplace()
{
    CTCVillageMember* member;
    if (GetCreature().GetTC(&member)) {
        CTCVillage* village = member->GetPVillage();
        if (village) {
            if (village->GetGuardWarningHero() == &GetCreature())
                village->SetGuardWarningHero(0);
        }
    }
}
