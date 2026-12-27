// CPlayerGui::PeekGuiDef() -- the player GUI definition; loaded by name on first use
// Leaf: ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ
// Name: Ego_r.pdb and FableWin.pdb, public static.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00438570.
// Callees: CCharString(const char*, long) 0x0099EBF0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDef<CPlayerGuiDef>(name, out)
//   0x0043FF30, ~CCharString 0x0099EAE0. Static: CPlayerGui::PGuiDef 0x013B878C.
// Unit: Ego_r.pdb and FableWin.pdb have PeekGuiDef in player_gui.obj as an ordinary function, and Fable.exe holds it expanded in the three functions below; so they stand in
//   one file with it, and their rows 0x00438770, 0x00438990 and 0x00438A20 are thin rows of this one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CPLAYERGUI_ABILITYBUTTONS_DRAW
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CSUBTITLERENDERER_DTOR
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_PLAYERGUI_FORMAT_STRING_PASS32
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CPlayerGuiDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NPlayerGui_CScreenMessage.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
#include "engine/CDisplayManager.h"
extern CDisplayManager* GPDisplayManager;                  // 0x013B8390
#include "engine/CFontBank.h"
#include "engine/CFontManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NPlayerGui_CStatBar.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

void CPlayerGui::UpdateTimer(const CInterpolationInfo::CInterpolationInfoSet& set, float opening_time, float closing_time, EPlayerGuiMode& mode, float& timer) const
{
    switch ((long)mode) {
    case 2:
        timer += set.GTPredictedTimeSinceLastRenderFrame / opening_time;
        break;
    case 3:
        timer -= set.GTPredictedTimeSinceLastRenderFrame / closing_time;
        break;
    }
    if (timer <= 0.0f) {
        mode = (EPlayerGuiMode)1;
        timer = 0.0f;
    } else if (timer >= 1.0f) {
        mode = (EPlayerGuiMode)0;
        timer = 1.0f;
    }
}

const CPlayerGuiDef& __fastcall CPlayerGui::PeekGuiDef()
{
    if (PGuiDef.IsNull())
        CGameDefinitionManager::Get().GetDef("PLAYER_GUI_PC", &PGuiDef);
    return *PGuiDef;
}

// 0x00438770
void NPlayerGui::CScreenMessage::Update()
{
    --FramesToShowFor;
    NumberOfCharactersShowing += CPlayerGui::PeekGuiDef().NumberOfCharactersScreenMessageAddsPerFrame;
    long length = Text.GetLength();
    if (NumberOfCharactersShowing < 0)
        NumberOfCharactersShowing = 0;
    else if (NumberOfCharactersShowing > length)
        NumberOfCharactersShowing = length;
}

// 0x00438990
void CPlayerGui::RenderUpdateGuiTimers(const CInterpolationInfo::CInterpolationInfoSet& set) const
{
    UpdateTimer(set, 0.5f, 0.5f, GuiMode, FadeInTimer);
    const CPlayerGuiDef& def = PeekGuiDef();
    float opening_time = def.SecondsForStatsBarsToAppear;
    float closing_time = def.SecondsForStatsBarsToDisappear;
    UpdateTimer(set, opening_time, closing_time, PMoney->GuiMode, PMoney->FadeInTimer);
    UpdateTimer(set, opening_time, closing_time, PRenown->GuiMode, PRenown->FadeInTimer);
    UpdateTimer(set, opening_time, closing_time, PMorality->GuiMode, PMorality->FadeInTimer);
    UpdateTimer(set, opening_time, closing_time, PExperience->GuiMode, PExperience->FadeInTimer);
    UpdateTimer(set, opening_time, closing_time, PCrime->GuiMode, PCrime->FadeInTimer);
    UpdateTimer(set, opening_time, closing_time, PStatUpdates->GuiMode, PStatUpdates->FadeInTimer);
    UpdateTimer(set, opening_time, closing_time, PAutoPickups->GuiMode, PAutoPickups->FadeInTimer);
    if (PDrawQuestInfo->GuiMode != 1) {
        UpdateTimer(set, def.QuestInfoSecondsToScroll, def.QuestInfoSecondsToScroll, PDrawQuestInfo->GuiMode, PDrawQuestInfo->FadeInTimer);
        if (PDrawQuestInfo->MiniMode) {
            EPlayerGuiMode mode = (EPlayerGuiMode)2;
            UpdateTimer(set, def.QuestInfoSecondsToScroll, def.QuestInfoSecondsToScroll, mode, PDrawQuestInfo->MiniModeTimer);
        }
    }
}

long CPlayerGui::GetAbilityButton(long index)
{
    if (index >= 0 && (unsigned long)index < PeekGuiDef().AbilityButtons.size())
        return AbilityButtons[index];
    return 0;
}

// 0x00438A20
void CPlayerGui::SetAbilityButton(long index, long button)
{
    if (index >= 0 && (unsigned long)index < PeekGuiDef().AbilityButtons.size())
        AbilityButtons[index] = button;
}

void CPlayerGui::AddScreenMessage(const CWideString& text)
{
    C2DBoxF area = GPDisplayManager->GetVVisibleTelevisionScreenArea();
    float margin = GFAXToVX(PeekGuiDef().ScreenMessageTextPos.X);
    if (area.TLX < margin)
        area.TLX = margin;
    CFontBank* font = PFontManager->GetFont(PeekGuiDef().ScreenMessageFont).Data;
    CWideString formatted;
    FormatStringForArea(area, *font, text, formatted);
    ScreenMessages.push_back(NPlayerGui::CScreenMessage(formatted, (long)(CMainGameComponent::GetConstantFPS() * PeekGuiDef().NumberOfSecondsScreenMessageStaysOnScreen), PeekGuiDef().NumberOfCharactersScreenMessageAddsPerFrame));
}

void CPlayerGui::InitialActivate()
{
    SubtitleRenderer.Clear(false);
    PDrawQuestInfo->Clear();
    PMoney->ValueInitialised = false;
    PRenown->ValueInitialised = false;
    PMorality->ValueInitialised = false;
    PExperience->ValueInitialised = false;
    PCrime->ValueInitialised = false;
    AbilityButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 1.0f);
    QuickAccessButtonsAlpha.resize(PeekGuiDef().AbilityButtons.size(), 1.0f);
    PDrawStatUpdates->SetAsInitialised(false);
    OldDrawGui = true;
}
