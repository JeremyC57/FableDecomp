// CTCInventoryExperience::AddAbilityToListPC(NUISystem::CComponent* screen, EHeroAbility ability, NUISystem::CList* list, bool dynamically) -- the PC experience-spending screen's ability entry
// Leaf: ?AddAbilityToListPC@CTCInventoryExperience@@AAEXPAVCComponent@NUISystem@@W4EHeroAbility@@PAVCList@3@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00571280, 3962 bytes, thiscall, `ret 0x10`. Identity: Ego_r.pdb
//   ?AddAbilityToListPC@CTCInventoryExperience@@AAEXPAVCComponent@NUISystem@@W4EHeroAbility@@PAVCList@3@_N@Z; the PC twin of
//   AddAbilityToList 0x00570332: PC_ templates, AddTextLine widths 303 / 333 (0x12F / 0x14D for 210 / 240), and the screen
//   registers the movie, the description and the tick container through AddPositionChild (slot 124, +0x1F0).
// Frame: as the console twin 0x00570332, the blank CWideString sits in its own block so the textBank reference shares its slot
//   with the blank line and showMorality and the first if-block temporaries share `cost`'s (frame 0xD8).
// CActionParam ??_G copies (DEF49, R48-3): the FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27 opt-in(s) define the derived dtor inline, as retail's
//   deleting destructors expand it (one CActionParam vftable store; 0x0041C88F / 0x0041C8C5 / 0x0047CE87 / 0x0047CEBD); this row's own code is unchanged.
#define FABLE_RETAIL_CACTIONPARAMSLONG_INLINE_DTOR_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
// CCountedPointer<CComponent> releases call ?ReleaseData 0x004291DE (its ??1 is the jmp COMDAT 0x00429C53; engine/CCountedPointer.h).
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCINVENTORYEXPERIENCE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCINVENTORYABILITIES
#define FABLE_RETAIL_CTCINVENTORYABILITIES_MAXLEVEL_FIRST
#define FABLE_RETAIL_CCOMPONENTCONTAINER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CACTION
#define FABLE_RETAIL_CACTIONPARAMSLONG
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CMOVIE
#define FABLE_RETAIL_CDATABANK
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CVECTORMAP_FORCEINLINE_FIND
#define FABLE_RETAIL_STLP_BITSET_TEST_DECL   // 0x00410DE0 as in Fable.exe
#define FABLE_RETAIL_CVECTORMAP_LOWERBOUND_SPEED_OWNER   // 0x0040F020 is speed code in Fable.exe
#include "rebuild_abi.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
#ifdef _MSC_VER
#pragma optimize("s", on)   // below CVectorMap.h: its speed-built LowerBound block ends with optimize("", on)
#endif
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCInventoryExperience.h"
#include "engine/CTCHeroStats.h"
#include "engine/CTCInventoryAbilities.h"
#include "engine/NUISystem_CComponentContainer.h"
#include "engine/C3DVector.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CList.h"
#include "engine/NUISystem_CViewport.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CClickable.h"
#include "engine/NUISystem_CActionParamSLONG.h"
#include "engine/CText.h"
#include "engine/CMovie.h"
#include "engine/C2DCoordI.h"
#include "engine/CRGBFloatColour.h"
#include "fable_game_text_bank.h"
#include "fable_game.h"
CWideString __fastcall GFIntToWideString(long value);                                // 0x00405F00
using namespace NUISystem;
void CTCInventoryExperience::AddAbilityToListPC(CComponent* screen, EHeroAbility ability, CList* list, bool dynamically)
{
    const NGameText::CDataBank& textBank = CMainGameComponent::Get()->GetTextBank();
    CTCHeroStats* heroStats;
    ParentThing->GetTC(&heroStats);
    CManager* manager = CManager::GetInstance();
    CWideString name = GetExperienceAbilityName(ability);
    CTCHeroExperience* heroExperience;
    ParentThing->GetTC(&heroExperience);
    CTCInventoryAbilities* abilities;
    ParentThing->GetTC(&abilities);
    long nextLevel = abilities->GetAbilityLevel(ability) + 2;
    if (abilities->GetAbilityLevel(ability) < abilities->GetAbilityMaximumLevel(ability)) {
        name += CWideString::CreateFromCharString(" +");
        name += GFIntToWideString(nextLevel);
    }
    CCountedPointer<CComponent> entry(manager->CreateMenuEntryComponent(name, 0.0f, 0.0f, "PC_MENU_ENTRY_BRANCH_TEMPLATE",
                                                                        0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
    CCountedPointer<CComponent> movie(manager->CreateComponent("PC_MOVIE", false));
    CMovie* moviePtr = static_cast<CMovie*>(movie.Get());
    CWideString movieName = GetExperienceAbilityMovieName(ability);
    moviePtr->SetMovie(movieName);
    entry->AddChild(movie);
    if (pViewport)
        pViewport->AddFakeChild(movie.Get());
    screen->AddPositionChild(movie.Get());
    CCountedPointer<CComponent> statDescription(manager->CreateComponent("PC_STAT_DESCRIPTION", false));
    entry->AddChild(statDescription);
    if (pTextViewport)
        pTextViewport->AddFakeChild(statDescription.Get());
    screen->AddPositionChild(statDescription.Get());
    CCountedPointer<CComponentContainer> container;
    container.SetStaticCast(statDescription);
    long descriptionLevel = abilities->GetAbilityLevel(ability);
    if (descriptionLevel < abilities->GetAbilityMaximumLevel(ability)) {
        CWideString space(L" ");
        long cost = abilities->GetExperienceCostToUpgradeAbility(ability, 1, true);
        CWideString text = GetExperienceAbilityName(ability) + space + textBank.GetTextBySymbol("TEXT_GUI_MENU_EXP_LEVEL") + space
                         + GFIntToWideString(nextLevel) + CWideString(L"\n");
        text += CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_EXPERIENCE_COST") + CWideString(L": ")
              + GFIntToWideString(cost);
        container->AddTextLine(text, GetExperienceAbilityColour(ability).GetRGBColour(), abilities->GetAbilityGraphicIndex(ability), 303);
        long modifier = cost - abilities->GetExperienceCostToUpgradeAbility(ability, 1, false);
        if (modifier != 0) {
            CWideString modifierText = GFIntToWideString(modifier);
            if (modifier > 0)
                modifierText = CWideString(L"+") + modifierText;
            modifierText = textBank.GetTextBySymbol("TEXT_GUI_MENU_ALIGNMENT_MODIFIER") + space + modifierText;
            heroStats->GetMoralityPercentage();
            container->AddTextLine(modifierText, CRGBColour(255, 255, 255, 255), "", 333);
        }
        {
            CWideString blank(L"");
            container->AddTextLine(blank, CRGBColour(0, 0, 0, 255), "", 333);
        }
    }
    container->AddTextLine(GetExperienceAbilityDescription(ability, nextLevel - 1), CRGBColour(255, 255, 255, 255), "", 333);
    float levelFraction = 0.0f;
    long possibleLevels = heroExperience->GetAbilityPossibleLevelUpAmount(ability, levelFraction);
    levelFraction += abilities->GetAbilityLevel(ability) + possibleLevels + 1;
    if (levelFraction < 0.0f)
        levelFraction = 0.0f;
    CRGBFloatColour moralityColour;
    float moralityFactor = abilities->GetAbilityMoralityCostFactor(ability);
    bool showMorality = true;
    if (moralityFactor < -DELTA_NOTIONAL_ZERO)
        moralityColour = CRGBFloatColour(1.0f, 0.0f, 0.0f, 0.4f);
    else if (moralityFactor > DELTA_NOTIONAL_ZERO)
        moralityColour = CRGBFloatColour(0.0f, 0.0f, 1.0f, 0.4f);
    else
        showMorality = false;
    CCountedPointer<CComponent> tickContainer(manager->CreateComponent("PC_EXPERIENCE_SPENDING_TICK_CONTAINER", false));
    CCountedPointer<CComponent> slider(manager->CreateTickSlider(GetExperienceAbilityName(ability), C2DCoordI(0, 0),
                                                                 abilities->GetAbilityLevel(ability) + 1,
                                                                 abilities->GetAbilityMaximumLevel(ability) + 1,
                                                                 GetExperienceAbilityColour(ability), levelFraction, 310.0f, false,
                                                                 showMorality, moralityColour, 50.0f));
    tickContainer->AddChild(slider);
    entry->AddChild(tickContainer);
    screen->AddPositionChild(tickContainer.Get());
    CCountedPointer<CAction> changeNumbers(new CAction);
    changeNumbers->ActionType = UI_ACTION_TYPE_CHANGE_NUMBER;
    changeNumbers->AddParam(ExpSliders[0]->FindChild("UI_LEVEL_SLIDER_NUMBER"), changeNumbers);
    changeNumbers->AddParam(new CActionParamSLONG(-1));
    changeNumbers->AddParam(ExpSliders[1]->FindChild("UI_LEVEL_SLIDER_NUMBER"), changeNumbers);
    changeNumbers->AddParam(new CActionParamSLONG(-1));
    changeNumbers->AddParam(ExpSliders[2]->FindChild("UI_LEVEL_SLIDER_NUMBER"), changeNumbers);
    changeNumbers->AddParam(new CActionParamSLONG(-1));
    changeNumbers->AddParam(ExpSliders[3]->FindChild("UI_LEVEL_SLIDER_NUMBER"), changeNumbers);
    changeNumbers->AddParam(new CActionParamSLONG(-1));
    entry->AddActionOnSelected(changeNumbers);
    entry->AddActionOnBack(changeNumbers);
    std::map<EHeroAbility, SExpSpendUndo>::iterator undo = UndoableAbilityBuys.find(ability);
    if (possibleLevels <= 0 && undo == UndoableAbilityBuys.end()) {
        CComponent* arrow = entry->FindChild("UI_SELECTION_ARROW_RIGHT");
        if (arrow) {
            CDeletion deletion;
            deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
            arrow->SetDeletion(deletion);
        }
        entry->MakeUnavailable();
    } else {
        CCountedPointer<CComponent> subComponent(manager->CreateComponent("PC_SUB_LIST", false));
        CCountedPointer<CList> subList;
        unsigned long offsets = 1;
        if (possibleLevels > 0 && undo != UndoableAbilityBuys.end())
            offsets = 2;
        subList.SetStaticCast(subComponent);
        subList->InitialiseOffsets(offsets);
        entry->AddChild(subComponent);
        if (possibleLevels > 0) {
            ++NumItems;
            CWideString buyText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_BUY");
            CCountedPointer<CComponent> buy(manager->CreateMenuEntryComponent(buyText, 0.0f, 1.0f, "PC_MENU_ENTRY_TEMPLATE",
                                                                              0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
            CCountedPointer<CComponent> buyButton;
            buyButton = buy;
            AddSoundAction(buy.Get(), "SND_TEXT_QST_TUTORIAL_GUI_EXPSPEND_BUY_WILL");
            CCountedPointer<CAction> buyAction(new CAction);
            buyAction->ActionType = UI_ACTION_TYPE_BUY_ABILITY;
            buyAction->AddParam(new CActionParamSLONG(ability));
            buyAction->AddParam(new CActionParamSLONG(GetTCInventoryAbilities()->GetExperienceCostToUpgradeAbility(ability, 1, true)));
            buyButton->AddAction(buyAction);
            subList->AddScrollingChildAndSetOffsets(buy);
            long cost = GetTCInventoryAbilities()->GetExperienceCostToUpgradeAbility(ability, 1, true);
            long willExperience = GetTCHeroExperience()->GetStatExperience(HERO_STAT_WILL);
            CCountedPointer<CAction> spend(new CAction);
            spend->ActionType = UI_ACTION_TYPE_CHANGE_NUMBER;
            if (willExperience > 0) {
                spend->AddParam(ExpSliders[3]->FindChild("UI_LEVEL_SLIDER_NUMBER"), spend);
                if (willExperience <= cost)
                    spend->AddParam(new CActionParamSLONG(willExperience));
                else
                    spend->AddParam(new CActionParamSLONG(cost));
            }
            cost -= willExperience;
            if (cost > 0) {
                spend->AddParam(ExpSliders[0]->FindChild("UI_LEVEL_SLIDER_NUMBER"), spend);
                spend->AddParam(new CActionParamSLONG(cost));
            }
            entry->AddActionOnSelected(spend);
        }
        if (undo != UndoableAbilityBuys.end()) {
            CWideString undoText = CMainGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_UNDO_LEVEL_UP");
            CCountedPointer<CComponent> undoEntry(manager->CreateMenuEntryComponent(undoText, 0.0f, 1.0f, "PC_MENU_ENTRY_TEMPLATE",
                                                                                    0.0f, "", 0.0f, "PC_BUTTON_BASTARD"));
            subList->AddScrollingChildAndSetOffsets(undoEntry);
            CCountedPointer<CAction> undoAction(new CAction);
            undoAction->ActionType = UI_ACTION_TYPE_UNDO_BUY_ABILITY;
            undoAction->AddParam(new CActionParamSLONG(ability));
            undoEntry->AddAction(undoAction);
        }
    }
    if (dynamically)
        list->AddScrollingChildDynamicallyAndSetOffsets(entry);
    else
        list->AddScrollingChildAndSetOffsets(entry);
}
