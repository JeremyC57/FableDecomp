// SExpSpendUndo::RevertExperiencePoints(CTCHeroExperience* experience) -- undoes the last recorded spend: gives the hero back the last spent general / strength / skill / will amounts, takes them off the running totals, pops the four undo lists and drops one level
// Leaf: ?RevertExperiencePoints@SExpSpendUndo@@QAEXPAVCTCHeroExperience@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0056F4BA, 221 bytes, __fastcall, `ret 4`; Ego_r.pdb ?RevertExperiencePoints@SExpSpendUndo@@QAEXPAVCTCHeroExperience@@@Z.
// Pragma: #pragma optimize("y", off) + ("s", on), placed after the includes (F519-3) -- frame-pointer size TU (unaligned entry, `push ebp ; mov ebp,esp`, the
//   last-node pointer spilled into the dead argument slot [ebp+8]), as the landed TU-mate 0x005724CD.
// Shape: back() is STLport's `iterator tmp = end(); return *(--tmp);` (FABLE_RETAIL_STLP_LIST), which fixes the last node before each
//   GetStatExperience call (the plain `_M_node->_M_prev->_M_data` form loads it after the call).
// Callees: CTCHeroExperience::ForceSpendableExperienceTo(long) 0x006D6470, GetStatExperience(EHeroExperienceStatCategory)
//   0x006D6510, ForceTrainableStatExperienceTo(EHeroExperienceStatCategory, long) 0x006D6830; STLport list<long>::pop_back
//   0x005791B5 (not inlined in the size TU).
// Names (wfr3 C07): moved off the row-local SExpSpendUndo / CLongList models onto engine/CTCInventoryExperience.h
//   (FABLE_RETAIL_SEXPSPENDUNDO_ONLY: Ego_r.pdb SExpSpendUndo with its four STLport list<long> members) and stlport/fable_containers.h
//   (pop_back declared only, as retail calls 0x005791B5: FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL), so the calls bind
//   ?pop_back@?$list@JV?$allocator@J@std@@@std@@QAEXXZ (was the stand-in ?pop_back@CLongList@@QAEXXZ).
// Layout: Ego_r.pdb SExpSpendUndo, 0x34 bytes in retail (4-byte STLport lists).
// Header (NF125 round 10): CTCHeroExperience is the shared engine/CTCHeroExperience.h retail model; GetExperiencePointsAvailableToSpend
//   is its inline getter (+0x14).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_EHEROTRAINABLESTATTYPE
#define FABLE_RETAIL_CTCHEROEXPERIENCE_FORCEEXPERIENCE
#define FABLE_RETAIL_SEXPSPENDUNDO_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ASSIGN_POPBACK_DECL
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCInventoryExperience.h"
// Pragmas after the includes (F519-3): the STLport iterator helpers the header defines keep the command-line code generation.
#pragma optimize("y", off)
#pragma optimize("s", on)

void SExpSpendUndo::RevertExperiencePoints(CTCHeroExperience* experience)
{
    experience->ForceSpendableExperienceTo(Generals.back() + experience->GetExperiencePointsAvailableToSpend());
    experience->ForceTrainableStatExperienceTo(HERO_STAT_STRENGTH, Strengths.back() + experience->GetStatExperience(HERO_STAT_STRENGTH));
    experience->ForceTrainableStatExperienceTo(HERO_STAT_SKILL, Skills.back() + experience->GetStatExperience(HERO_STAT_SKILL));
    experience->ForceTrainableStatExperienceTo(HERO_STAT_WILL, Wills.back() + experience->GetStatExperience(HERO_STAT_WILL));
    General -= Generals.back();
    Strength -= Strengths.back();
    Skill -= Skills.back();
    Will -= Wills.back();
    Generals.pop_back();
    Strengths.pop_back();
    Skills.pop_back();
    Wills.pop_back();
    --Levels;
}
