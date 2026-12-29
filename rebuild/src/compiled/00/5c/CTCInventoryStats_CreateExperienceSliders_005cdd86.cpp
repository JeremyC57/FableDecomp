// CTCInventoryStats::CreateExperienceSliders(NUISystem::CComponent* parent, long spacing, bool current) -- builds the four experience level sliders (general / strength / skill / will) under parent and returns them
// Leaf: ?CreateExperienceSliders@CTCInventoryStats@@QAE?AV?$vector@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@PAVCComponent@NUISystem@@J_N@Z
// Naming wave 18: the interface-presence stand-in CPresenceBits is std::bitset<274> (STLport 4.6); its test is ?test@?$bitset@$0BBC@@std@@QBE_NI@Z (name-only).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Grade: RELOCATION_MATCH (sec1b 2026-10-30) -- one `long value` and one `long level` reused by all four sliders (value = the stat, level = current ? value : the original experience), as retail homes them in the dead parent slot / [ebp-4]; per-slider named values gave fresh slots. Earlier residue: frame-slot assignment only.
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
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE_INTERFACETYPE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_TRADE_COMPONENT_QUERY_PASS33
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CMANAGER_LEVELSLIDER
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CDATABANK
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER
#define FABLE_RETAIL_CVECTORMAP_CONST_LOWERBOUND_SPEED_OWNER_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCInventoryStats.h"
#include "engine/EHeroExperienceStatCategory.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/C2DCoordI.h"
#include "engine/CRGBColour.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CComponent.h"
#include "engine/NUISystem_CUIState.h"
#include "fable_game_text_bank.h"
#include "fable_game.h"
#pragma optimize("s", on)

std::vector<NUISystem::CComponent*> CTCInventoryStats::CreateExperienceSliders(NUISystem::CComponent* parent, long spacing, bool current)
{
    const NGameText::CDataBank& bank = CMainGameComponent::Get()->GetTextBank();
    std::vector<NUISystem::CComponent*> sliders;
    CTCInventoryExperience* experience;
    ParentThing->GetTC(&experience);
    NUISystem::CManager* frontEnd = NUISystem::CManager::GetInstance();
    CTCHeroExperience* hero;
    ParentThing->GetTC(&hero);
    CCountedPointer<NUISystem::CComponent> slider;
    long level;
    long value;
    value = hero->GetExperiencePointsAvailableToSpend();
    level = current ? value : experience->GetOriginalExperience(0);
    slider.Reset(frontEnd->CreateLevelSlider(bank.GetTextBySymbol("TEXT_GUI_STATS_EXPERIENCE_GENERAL"), C2DCoordI(0, 0), value,
                                             level, CRGBColour(0, 0xb4, 0, 0xff)));
    parent->AddChild(slider);
    sliders.push_back(slider.Get());
    value = hero->GetStatExperience(HERO_STAT_STRENGTH);
    level = current ? value : experience->GetOriginalExperience(1);
    slider.Reset(frontEnd->CreateLevelSlider(bank.GetTextBySymbol("TEXT_GUI_STATS_EXPERIENCE_STRENGTH"), C2DCoordI(0, spacing + 0x19), value,
                                             level, CRGBColour(0xb4, 0, 0, 0xff)));
    parent->AddChild(slider);
    sliders.push_back(slider.Get());
    value = hero->GetStatExperience(HERO_STAT_SKILL);
    level = current ? value : experience->GetOriginalExperience(2);
    slider.Reset(frontEnd->CreateLevelSlider(bank.GetTextBySymbol("TEXT_GUI_STATS_EXPERIENCE_SKILL"), C2DCoordI(0, (spacing + 0x19) * 2), value,
                                             level, CRGBColour(0xb4, 0xb4, 0, 0xff)));
    parent->AddChild(slider);
    sliders.push_back(slider.Get());
    value = hero->GetStatExperience(HERO_STAT_WILL);
    level = current ? value : experience->GetOriginalExperience(3);
    slider.Reset(frontEnd->CreateLevelSlider(bank.GetTextBySymbol("TEXT_GUI_STATS_EXPERIENCE_WILL"), C2DCoordI(0, (spacing + 0x19) * 3), value,
                                             level, CRGBColour(0, 0, 0xb4, 0xff)));
    parent->AddChild(slider);
    sliders.push_back(slider.Get());
    return sliders;
}
