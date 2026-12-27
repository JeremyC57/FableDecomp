// Leaf: ??0CScreenMessage@NPlayerGui@@QAE@ABVCWideString@@JJ@Z
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb, public.
// CScreenMessage::CScreenMessage(const CWideString& text, long framesToShowFor, long numberOfCharactersShowing) -- copy the message text and timings, then count its lines (one plus every newline before the last character)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438020, length 126 bytes (+2 int3 padding).
// PDB layout (16 bytes): CWideString Text +0x00, FramesToShowFor +0x04, NumberOfCharactersShowing +0x08,
// LinesInText +0x0C.
// Callees: CWideString::CWideString(const CWideString&) @ 0x0099B720, CWideString::ToCharString() const
// @ 0x0099B2C0 (CCharString through a hidden pointer), ~CCharString @ 0x0099EAE0, CWideString::GetLength
// @ 0x0099B220 (called on the wide string). "" = 0x0129AAF4.
// Shape: the newline scan reads the narrow characters through a pointer taken from a temporary converted copy
// that dies at the end of its full expression (retail keeps the stale pointer in ebp; VC puts the temporary in
// the dead `text` argument slot); GetLength is called again every pass and inside the test.
// Class: engine/NPlayerGui_CScreenMessage.h (Ego_r.pdb and FableWin.pdb: namespace NPlayerGui).
// Unit: written in the file of CPlayerGui::PeekGuiDef (0x00438570); both PDBs have the two functions in player_gui.obj.
// CPlayerGui::PeekGuiDef() -- the player GUI definition; loaded by name on first use
// Leaf: ?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ
// Name: Ego_r.pdb and FableWin.pdb, public static.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00438570.
// Callees: CCharString(const char*, long) 0x0099EBF0, CGameDefinitionManager::Get 0x0044C6B0, CDefinitionManager::GetDef<CPlayerGuiDef>(name, out)
//   0x0043FF30, ~CCharString 0x0099EAE0. Static: CPlayerGui::PGuiDef 0x013B878C.
// Unit: player_gui.obj in both PDBs. PeekGuiDef and UpdateTimer are ordinary functions there, and Fable.exe holds PeekGuiDef expanded in the functions
//   around it; so the functions of the object that are written in shared classes stand here in one file, in address order. The rows 0x00437500, 0x00438020,
//   0x004381B0, 0x00438770, 0x004387F0, 0x00438990, 0x00438A20, 0x00438AA0, 0x0043A080 and 0x0043A380 include this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDRAWABILITYBUTTONS_WEAPONABILITIES_PASS27
#define FABLE_RETAIL_CPLAYERGUI_ABILITYBUTTONS_DRAW
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_PEEKGUIDEF
#define FABLE_RETAIL_PLAYER_GUI_UNIT
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CPLAYERGUIDEF_CLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING_STARTSWITH
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPLAYERGUI_CTOR
#define FABLE_RETAIL_CPLAYERGUI_UPDATEMONEY
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_PASS23
#define FABLE_RETAIL_STLP_QUEUE
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_PLAYERGUI_FORMAT_STRING_PASS32
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_CDRAWQUESTINFO_HP28_GUIMODE
#include "engine/CPlayerGuiDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/NPlayerGui_CScreenMessage.h"
#include "engine/NPlayerGui_CScriptScreenText.h"
#include "engine/CPlayer.h"
#include "engine/CPlayerManager.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CWorld.h"
#include "engine/NPlayerGui_CDrawAutoPickups.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#include "engine/NPlayerGui_CDrawDamage.h"
#include "engine/NPlayerGui_CDrawGuildSeal.h"
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"
#include "engine/NPlayerGui_CDrawMeleeActionButtonEffects.h"
#include "engine/NPlayerGui_CDrawStatUpdates.h"
#include "engine/CDisplayManager.h"
extern CDisplayManager* GPDisplayManager;                  // 0x013B8390
#include "engine/CFontBank.h"
#include "engine/CFontManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/NPlayerGui_CCrimeStatBar.h"
#include "engine/NPlayerGui_CMultiStatBar.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

// 0x00437500
void CPlayerGui::UpdateTimer(const CInterpolationInfo::CInterpolationInfoSet& set, float opening_time, float closing_time, EPlayerGuiMode& mode, float& timer) const
{
    switch (mode) {
    case PLAYER_GUI_OPENING:
        timer += set.GTPredictedTimeSinceLastRenderFrame / opening_time;
        break;
    case PLAYER_GUI_CLOSING:
        timer -= set.GTPredictedTimeSinceLastRenderFrame / closing_time;
        break;
    }
    if (timer <= 0.0f) {
        mode = PLAYER_GUI_CLOSED;
        timer = 0.0f;
    } else if (timer >= 1.0f) {
        mode = PLAYER_GUI_OPEN;
        timer = 1.0f;
    }
}

// 0x00438020
extern "C" void* __cdecl malloc(size_t); extern "C" int __cdecl strncmp(const char*, const char*, size_t); float g_controlFloat = 1.5f; long g_controlLong;
NPlayerGui::CScreenMessage::CScreenMessage(const CWideString& text, long frames_to_show_for, long number_of_characters_showing)
    : Text(text), FramesToShowFor(frames_to_show_for), NumberOfCharactersShowing(number_of_characters_showing), LinesInText(1)
{
    g_controlLong = (long)g_controlFloat;
    const char* chars = text.ToCharString().GetAsCharArray();
    for (long i = 0; i < text.GetLength(); ++i) {
        if (chars[i] == '\n' && i < text.GetLength() - 1)
            ++LinesInText;
    }
}

// 0x004381B0
bool NPlayerGui::CScreenMessage::IsHardCoded() const
{
    CCharString marker("(HC)");
    return Text.ToCharString().StartsWith(marker);
}

// 0x00438570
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

// 0x004387F0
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
    if (PDrawQuestInfo->GuiMode != PLAYER_GUI_CLOSED) {
        UpdateTimer(set, def.QuestInfoSecondsToScroll, def.QuestInfoSecondsToScroll, PDrawQuestInfo->GuiMode, PDrawQuestInfo->FadeInTimer);
        if (PDrawQuestInfo->MiniMode) {
            EPlayerGuiMode mode = PLAYER_GUI_OPENING;
            UpdateTimer(set, def.QuestInfoSecondsToScroll, def.QuestInfoSecondsToScroll, mode, PDrawQuestInfo->MiniModeTimer);
        }
    }
}

// 0x00438990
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

// 0x00438AA0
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

// 0x0043A080
void CPlayerGui::Update(bool paused)
{
    if (DrawGui != OldDrawGui) {
        if (DrawGui && GuiMode == PLAYER_GUI_CLOSED) {
            if (!ForcedClosed)
                GuiMode = PLAYER_GUI_OPENING;
        } else if (!DrawGui && (GuiMode == PLAYER_GUI_OPEN || GuiMode == PLAYER_GUI_OPENING)) {
            GuiMode = PLAYER_GUI_CLOSED;
            FadeInTimer = 0.0f;
            ClearGui();
        }
        OldDrawGui = DrawGui;
    }
    PHeroInfoScreensManager->Update();
    SubtitleRenderer.Update(paused);
    if (!paused) {
        UpdateMoney();
        UpdateRenown();
        UpdateMorality();
        UpdateCrime();
        CThing* hero = PlayerManager->GetMainPlayer().GetPPlayerCharacter();
        if (hero && !hero->IsDead())
            PDrawQuestInfo->Update();
        PDrawMeleeActionButtonEffects->Update();
        PDrawPerceivers->Update();
        PDrawDamage->Update();
        PDrawStatUpdates->Update();
        PDrawAutoPickups->Update();
        PDrawGuildSeal->Update();
        PDrawQuickAccessIcons->Update();
    }
    for (std::list<NPlayerGui::CScriptScreenText>::iterator text = ScriptScreenText.begin(); text != ScriptScreenText.end();) {
        if (text->FrameAdded < CWorld::GetFrame() - 1)
            text = ScriptScreenText.erase(text);
        else
            ++text;
    }
    long lines = 0;
    for (std::list<NPlayerGui::CScreenMessage>::iterator message = ScreenMessages.begin(); message != ScreenMessages.end();) {
        NPlayerGui::CScreenMessage& screen_message = *message;
        screen_message.Update();
        if (screen_message.IsStillShowingText()) {
            lines += screen_message.GetNumberOfLines();
            if (lines >= PeekGuiDef().MaximumNumberOfScreenMessages)
                break;
            ++message;
        } else {
            message = ScreenMessages.erase(message);
        }
    }
}

// 0x0043A380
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
