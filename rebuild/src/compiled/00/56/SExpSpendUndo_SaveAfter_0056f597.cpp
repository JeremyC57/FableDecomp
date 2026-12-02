// SExpSpendUndo::SaveAfter(CTCHeroExperience* experience) -- after a spend: turns the saved amounts into the amounts spent (before minus the hero's current values), pushes each onto its undo list and adds it to the running totals
// Leaf: ?SaveAfter@SExpSpendUndo@@QAEXPAVCTCHeroExperience@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056F597, 126 bytes, __fastcall, `ret 4`; Ego_r.pdb ?SaveAfter@SExpSpendUndo@@QAEXPAVCTCHeroExperience@@@Z.
// Pragma: #pragma optimize("s", on), placed after the includes (F519-3) -- size TU (unaligned entry), the CTCInventoryExperience module.
// Callees: CTCHeroExperience::GetStatExperience(EHeroExperienceStatCategory) 0x006D6510 (categories 0..2); STLport
//   list<long>::push_back(const long&) 0x0042B687 (not inlined in the size TU; it inserts before the header, i.e. at the end) on
//   Generals, Strengths, Skills, Wills.
// Names (wfr3 C07): moved off the row-local SExpSpendUndo / CLongList models onto engine/CTCInventoryExperience.h
//   (FABLE_RETAIL_SEXPSPENDUNDO_ONLY: Ego_r.pdb SExpSpendUndo with its four STLport list<long> members) and stlport/fable_containers.h
//   (push_back out of line, as retail calls 0x0042B687: FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE, the landed 0x0064A3A1 form), so the
//   calls bind ?push_back@?$list@JV?$allocator@J@std@@@std@@QAEXABJ@Z (was the stand-in ?push_back@CLongList@@QAEXABJ@Z).
// Layout: Ego_r.pdb SExpSpendUndo, 0x34 bytes in retail (4-byte STLport lists).
// Header (NF125 round 10): CTCHeroExperience is the shared engine/CTCHeroExperience.h retail model; GetExperiencePointsAvailableToSpend
//   is its inline getter (+0x14).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_NOINLINE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCInventoryExperience.h"
#pragma optimize("s", on)

void SExpSpendUndo::SaveAfter(CTCHeroExperience* experience)
{
    aGeneral -= experience->GetExperiencePointsAvailableToSpend();
    aStrength -= experience->GetStatExperience(HERO_STAT_STRENGTH);
    aSkill -= experience->GetStatExperience(HERO_STAT_SKILL);
    aWill -= experience->GetStatExperience(HERO_STAT_WILL);
    Generals.push_back(aGeneral);
    Strengths.push_back(aStrength);
    Skills.push_back(aSkill);
    Wills.push_back(aWill);
    General += aGeneral;
    Strength += aStrength;
    Skill += aSkill;
    Will += aWill;
}
