// Leaf: ?AddScreenMessage@CPlayerGui@@QAEXABVCWideString@@@Z
// Name: FableWin.pdb and Ego_d.pdb; the class records of Ego_r.pdb and FableWin.pdb have the function, public.
// CPlayerGui::AddScreenMessage(const CWideString& text) -- word-wrap a message into the visible screen area (left edge pushed in to the GUI def's message margin) with the def's message font, and queue it on the screen-message list with its display time (frames-per-second x the def's seconds) and reveal speed
// Naming wave 18: PDisplayManager is GPDisplayManager (?GPDisplayManager@@3PAVCDisplayManager@@A); ChatGPT pass 10 audit, raw Ego_r public.
// Names (NF223, 2026-11-22): the font comes from CFontManager::GetFont (engine/CFontManager.h; FableWin.pdb and Ego_r.pdb, 0x009E2C80); the temporary is engine/CCountedPointer.h.
//   Frames per second (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the inline static accessor GetConstantFPS().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00438AA0, length 528 bytes, `ret 4`.
// Callees: CDisplayManager::GetVVisibleTelevisionScreenArea 0x009BECE0 (GPDisplayManager 0x013B8390, hidden result),
// the lazily loaded "PLAYER_GUI_PC" def (CCharString 0x0099EBF0, CGameDefinitionManager::Get 0x0044C6B0, GetDef<T>
// 0x0043FF30, ~CCharString 0x0099EAE0; global 0x013B878C), GFAXToVX 0x009E1DA0 (__fastcall float, the float on the stack; actual-to-virtual X `K * x / width`, Ego_r / FableWin ?GFAXToVX@@YIMM@Z, the first of GFAXToVX / GFAYToVY / GFVXToAX / GFVYToAY = 0x009E1DA0 / 0x009E1DD0 / 0x009E1E10 / 0x009E1E40), the font bank's
// GetFont 0x009E2C80 (bank 0x013B838C, CCountedPointer by hidden pointer; count-block destroy +4 and operator delete
// 0x00BFE9BC), CWideString() 0x0099AED0 / (const CWideString&) 0x0099B720 / ~CWideString 0x0099B510,
// CPlayerGui::FormatStringForArea 0x00437D10 (static __fastcall), __ftol2 0x00BFEA70, NPlayerGui::CScreenMessage ctor
// 0x00438020, malloc 0x00BFEA0E (the MSVCR71.DLL import thunk; the inlined STLport list push_back allocates its node with malloc). Global: frames per second 0x01375550.
// Layout: retail CPlayerGui ScreenMessages (STLport list, node pointer) at +0x328; CScreenMessage is 0x10 bytes (Text,
// FramesToShowFor, NumberOfCharactersShowing, LinesInText) as the landed CScreenMessage::Update 0x00438770; the GUI
// def's message margin +0x8e0, font name +0x8f8, display seconds +0x908 and characters per frame +0x90c (members of Ego_r.pdb).
// Shape: the message is a temporary passed straight to the inline push_back (retail keeps the ctor's eax as the source);
// the insert reads the old tail into a local before linking; the font counted pointer is a temporary whose dtor does not
// clear its words; the margin clamp is `if (area.TLX < margin) area.TLX = margin;`.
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
NPlayerGui::CScreenMessage::CScreenMessage(const CWideString& text, long frames_to_show_for, long number_of_characters_showing)
    : Text(text), FramesToShowFor(frames_to_show_for), NumberOfCharactersShowing(number_of_characters_showing), LinesInText(1)
{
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
extern "C" void* __cdecl malloc(size_t); extern "C" int __cdecl strncmp(const char*, const char*, size_t); float g_controlFloat = 1.5f; long g_controlLong;
void CPlayerGui::AddScreenMessage(const CWideString& text)
{
    g_controlLong = strncmp("a", "b", 1);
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
