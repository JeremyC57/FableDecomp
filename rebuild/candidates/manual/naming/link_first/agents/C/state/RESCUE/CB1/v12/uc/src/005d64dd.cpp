// CTCInventoryStats::AddHeroAbility(NUISystem::CComponent* parent, EHeroAbility ability, float& yPos) -- add one hero ability row to the stats screen: a tick slider named after the ability, showing its current level, its possible level-up and its maximum, coloured by the ability; a slider for an ability the hero lacks is dimmed; the next row goes 30 pixels lower
// Leaf: ?AddHeroAbility@CTCInventoryStats@@QAEXPAVCComponent@NUISystem@@W4EHeroAbility@@AAM@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005D64DD, 477 bytes, `ret 0Ch`. Frame-pointer size TU: optimize("y",off) + ("s",on)
//   (packed odd address, `push imm ; pop edi`, `leave`), as the landed CTCInventoryStats::InitialiseMannequin 0x005CD767.
// Identity (proven): Ego_r.pdb / FableWin.pdb ?AddHeroAbility@CTCInventoryStats@@QAEXPAVCComponent@NUISystem@@W4EHeroAbility@@AAM@Z;
//   Ego_r donor order ~CTCInventoryStats / AddHeroAbility / SetCreatureAsKilled matches retail 0x005D64DD / 0x005D66BA; three
//   stack arguments (`ret 0Ch`): the parent component (virtual AddChild), the ability (pushed to every ability getter) and the
//   float row position by reference (read for the slider's Y, then += 30).
// Callees: std::bitset<274>::test 0x00410DE0 (out of line in this TU), CVectorMap<ETCInterfaceType,CTCBase*,..>::LowerBound
//   0x0040F020 (non-const) / 0x004365B0 (const), CTCInventoryExperience::GetExperienceAbilityName 0x0056F2BD and
//   GetExperienceAbilityColour 0x0056EDD2, NUISystem::CManager::GetInstance 0x0041E5F2, CTCInventoryAbilities::GetAbilityLevel
//   0x005EDE93 (called twice, the first result unused) and GetAbilityMaximumLevel 0x005EDEA3, CTCHeroExperience::
//   GetAbilityPossibleLevelUpAmount 0x006D7B80, __ftol2 0x00BFEA70, NUISystem::CManager::CreateTickSlider 0x00427216,
//   CCountedPointer<NUISystem::CComponent>::Reset 0x00429C6F and ~CCountedPointer 0x004291DE, the component's virtual
//   GetStates (slot 82, +0x148) and STLport map<unsigned long, NUISystem::CUIState>::operator[] 0x0042D5B1, the parent's
//   virtual AddChild (slot 59, +0xEC), ~CWideString 0x0099B510.
// Interface types (vtable slot 21 GetInterfaceType): CTCInventoryExperience 0x16, CTCHeroExperience 0x68,
//   CTCInventoryAbilities 0x6F. Float pool: 303.0f 0x01255310, 73.0f 0x01255314, 30.0f 0x01248018 (read from .rdata).
// Layout: CTCBase::ParentThing +0x04 (engine/CTCBase.h); CThing UsingComponents +0x20, Components +0x44 (retail);
//   NUISystem::CUIState::Colour +0x18 (alpha byte +0x1B).
// Shape: the three TC lookups are the inline CThing::GetTC / PeekTC templates (the key temporary shares the out pointer's
//   frame word; the abilities lookup is const, hence the const LowerBound); the CCountedPointer local is zeroed at its
//   declaration and filled by Reset; for the missing-ability dimming the slider component is read into a block local, which
//   schedules the state key's zero store after the vtable load as retail does (through `slider->` it lands before the push).
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes): FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA (engine/CCountedPointer.h).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCINVENTORYBASE
#define FABLE_RETAIL_CTCINVENTORYSTATS
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/C2DCoordI.h"
#include "engine/CRGBFloatColour.h"
#include "engine/EHeroAbility.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIState.h"
#pragma optimize("s", on)

void CTCInventoryStats::AddHeroAbility(NUISystem::CComponent* parent, EHeroAbility ability, float& yPos)
{
    CTCInventoryExperience* experience;
    ParentThing->GetTC(TCI_INVENTORY_EXPERIENCE, &experience);
    CWideString name = experience->GetExperienceAbilityName(ability);
    CTCHeroExperience* heroExperience;
    ParentThing->GetTC(TCI_HERO_EXPERIENCE, &heroExperience);
    NUISystem::CManager* manager = NUISystem::CManager::GetInstance();
    const CTCInventoryAbilities* abilities;
    ParentThing->PeekTC(TCI_HERO_ABILITIES, &abilities);
    CCountedPointer<NUISystem::CComponent> slider;
    abilities->GetAbilityLevel(ability);
    long level = abilities->GetAbilityLevel(ability);
    float possible = 0.0f;
    long amount = heroExperience->GetAbilityPossibleLevelUpAmount(ability, possible);
    possible += (float)(amount + level + 1);
    slider.Reset(manager->CreateTickSlider(name, C2DCoordI(0, (long)yPos), level + 1,
                                           abilities->GetAbilityMaximumLevel(ability) + 1,
                                           experience->GetExperienceAbilityColour(ability), possible, 303.0f,
                                           false, false, CRGBFloatColour(0.0f, 0.0f, 0.0f, 1.0f), 73.0f));
    if (level == -1) {
        NUISystem::CComponent* component = slider.Get();
        component->GetStates()[0].Colour.A = 100;
    }
    parent->AddChild(slider);
    yPos += 30.0f;
}
