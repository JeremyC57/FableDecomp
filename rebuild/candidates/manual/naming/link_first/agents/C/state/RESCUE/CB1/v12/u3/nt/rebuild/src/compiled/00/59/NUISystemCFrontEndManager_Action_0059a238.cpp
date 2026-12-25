// NUISystem::CFrontEndManager::Action(CCountedPointer<CAction>&) -- the front-end action dispatcher Retail 0x0059A238, 1486 bytes, `ret 4` (slot 8 of
//   the vtable 0x012521A8). Every action first stamps InstallationPauseStartTime (GFGetTime 0x009E1BC0) and, unless already paused / never to pause,
//   pauses a running file installer (CTBaseSingleton<CFileInstaller> instance 0x013CA818, Get 0x00404440, Pause 0x009C31E0). Then the action type picks: a
//   screen to go forward to (map::operator[] 0x0059B5D7 + GotoNextScreen 0x00596763); start a new game (0x0F: unpause the installer 0x009C3250 for good,
//   game component slot 4, m_bCreateGame); the profile menu (0x10, 0x00597B20); remember the save to load (0x11: top of the screen stack 0x0059B039 to
//   state 0, GameToLoad = the string parameter, CWideString::operator= 0x0099B7D0); saved games (0x42: 0x00598463 / NumberSaveGames, else start a new game
//   and save the profile 0x0040A740); back (0x56, GotoPreviousScreen 0x00597BF2); delete the chosen profile (0xD6: CUserProfileManager 0x0040D2A0
//   DeleteProfile 0x00407040, RefreshAvailableProfiles 0x00596CCE, then GotoSpecificPreviousScreen 0x0059686D or the title screen + ResetAttractModeTimer
//   0x0042DBEE); the delete confirmation title "TEXT_GUI_MENU_DELETE_PROFILE" + " " + name (0xD7; GetTextBySymbol 0x009C95E0, operator+ 0x0099BF30 /
//   0x0099BE70, slot 144); the invalid-save message (0xDC, ConstructString 0x009C7980); press start (0xE5, 0x00599D5C); new profile vs delete list (0xFA,
//   0x00597006); load the chosen profile (0x124, 0x0059899A); a fresh profile (0x125, 0x00409B70 + 0x00595845); the virtual keyboard (0x126 Confirm
//   0x00851920, 0x127 Cancel 0x00851860); the frontend's slot 4 (0x128); scoreboard options (0x138, 0x005963DB).
// Leaf: ?Action@CFrontEndManager@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
// Layout (retail CFrontEndManager, Ego_r.pdb minus the debug-only members): PGameComponent +0x1C, m_stackScreens +0x20, m_mapScreens +0x54,
//   m_pVirtualKeyboard +0x60, m_bStartNewGame +0x64, PScreenToDeactivate +0x98, PScreenToDeactivateForStartGame/LoadGame +0xA4/+0xA8, GameToLoad +0xAC,
//   ProfileToDelete +0xB0, NumberSaveGames +0xBC, InstallationPauseStartTime +0xD0, InstallationPaused +0xD8, FinalInstallationNeverPause +0xD9;
//   CUserProfileManager ProfileName +0x08 / UseNewProfileValues +0x0C; CNewFrontendGameComponent m_bCreateGame +0x29, m_pTextBank +0x60 (Ego_r.pdb 41 /
//   96); CActionParamString Value +0x08.
// Shape: frame-pointer size TU (`optimize("s")` + `("y",off)`, as the other CFrontEndManager rows). The case holding the merged "go forward" tail is the
//   first in the switch (0x13A); CWideString::operator== is the forced-inline PData test + Compare_Unsigned16Array (0x0040F0A0, bool); the game component
//   of 0x0F is a local; the 0xD7 parameter is a CActionParamString* (its &Value is a spilled CSE, as retail).
#pragma optimize("y", off)
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CSUBTITLERENDERER_WIDESTRING_EQ_DECL_PASS28
#define FABLE_RETAIL_CWIDESTRING_FORCEINLINE_EQ
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_CFRONTENDMANAGER_SAVEDGAMES
#define FABLE_RETAIL_CFRONTENDMANAGER_BUILDCOMPONENTS
#define FABLE_RETAIL_CFRONTENDMANAGER_REFRESHAVAILABLEPROFILES
#define FABLE_RETAIL_CFRONTENDMANAGER_UPDATE
#define FABLE_RETAIL_CFRONTENDMANAGER_VIRTUALKEYBOARD
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILENAME_MEMBER
#define FABLE_RETAIL_PROFILE_SAVE_PASS33
#define FABLE_RETAIL_CUSERPROFILEMANAGER_PROFILEACTIONS
#define FABLE_RETAIL_CFRONTENDMANAGER_ACTION
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#define FABLE_RETAIL_CVIRTUALKEYBOARD
#define FABLE_RETAIL_CVIRTUALKEYBOARD_INLINE_STATE
#define FABLE_RETAIL_CTBASESINGLETON_ISALLOCATED
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_STARTGAME
#define FABLE_RETAIL_CFRONTENDMANAGER_DOPRESSSTART
#define FABLE_RETAIL_CFRONTENDMANAGER_GOTOPREVIOUSSCREEN
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_RESETATTRACTMODETIMER
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_SETQUIT
#define FABLE_RETAIL_NGAMETEXT_CONSTRUCTSTRING
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "stlport/fable_deque.h"
#include "fable_string.h"
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"
#include "engine/CUserProfileManager.h"
#include "engine/CVirtualKeyboard.h"
#include "engine/CTBaseSingleton.h"
#include "engine/CFileInstaller.h"
#include "engine/CNewFrontendGameComponent.h"
#include "engine/GFGetTime.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/NUISystem_CText.h"
namespace NUISystem {
void CFrontEndManager::Action(CCountedPointer<CAction>& action)
{
    InstallationPauseStartTime = GFGetTime();
    if (!InstallationPaused && !FinalInstallationNeverPause && CTBaseSingleton<CFileInstaller>::IsAllocated())
    {
        CTBaseSingleton<CFileInstaller>::Get().Pause();
        InstallationPaused = true;
    }
    switch ((long)action->ActionType)
    {
    case 0x13a:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x1a], false);
        break;
    case 0x09:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)1], false);
        break;
    case 0x0b:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)3], false);
        break;
    case 0x0c:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)4], false);
        break;
    case 0x0d:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)5], false);
        break;
    case 0x0e:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)6], false);
        break;
    case 0x0f:
        if (InstallationPaused && CTBaseSingleton<CFileInstaller>::IsAllocated())
        {
            CTBaseSingleton<CFileInstaller>::Get().Unpause();
            InstallationPaused = false;
            FinalInstallationNeverPause = true;
        }
    {
        CNewFrontendGameComponent* game = PGameComponent;
        game->StartGame();
    }
        break;
    case 0x10:
        GotoProfileMenu();
        break;
    case 0x11:
        if (!action->UIActionParams.empty())
        {
            CActionParamString* parameter = (CActionParamString*)action->UIActionParams.back();
            PScreenToDeactivateForLoadGame = m_stackScreens.top();
            PScreenToDeactivateForLoadGame->ChangeState(0);
            GameToLoad = parameter->Value;
        }
        break;
    case 0x42:
        if (RefreshAvailableSavedGamesForProfile() != 0 || NumberSaveGames > 0)
        {
            GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)8], false);
        }
        else
        {
            m_bStartNewGame = true;
            CUserProfileManager::Get().Save();
            PScreenToDeactivateForStartGame = m_stackScreens.top();
            PScreenToDeactivateForStartGame->ChangeState(0);
        }
        break;
    case 0x43:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)9], false);
        break;
    case 0x56:
        GotoPreviousScreen(false);
        break;
    case 0xd6:
    {
        bool deletingCurrent = false;
        if (!CUserProfileManager::Get().UseNewProfileValues
            && CUserProfileManager::Get().ProfileName == ProfileToDelete)
            deletingCurrent = true;
        CUserProfileManager::Get().DeleteProfile(ProfileToDelete);
        long count = RefreshAvailableProfiles();
        if (!deletingCurrent && count != 0)
        {
            GotoSpecificPreviousScreen(m_mapScreens[(FRONTEND_SCREEN)7]);
        }
        else
        {
            GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x14], true);
            CNewFrontendGameComponent::Get()->ResetAttractModeTimer();
            if (count > 0)
            {
                CComponent* screenToDeactivate = PScreenToDeactivate;
                GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)7], false);
                PScreenToDeactivate = screenToDeactivate;
            }
        }
        break;
    }
    case 0xd7:
        if (!action->UIActionParams.empty())
        {
            CActionParamString* parameter = (CActionParamString*)action->UIActionParams.back();
            ProfileToDelete = parameter->Value;
            CComponent* title = m_mapScreens[(FRONTEND_SCREEN)0x0a]->FindChild("UI_TEXT_DELETE_PROFILE_MENU_TITLE");
            if (title)
            {
                CWideString text = CNewFrontendGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_DELETE_PROFILE");
                ((CText*)title)->SetValue(text + L" " + parameter->Value, true, true);
            }
            GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x0a], false);
        }
        break;
    case 0xdb:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x0f], false);
        break;
    case 0xdc:
        if (!action->UIActionParams.empty())
        {
            CComponent* message = m_mapScreens[(FRONTEND_SCREEN)0x10]->FindChild("UI_INVALID_SAVE_TEXT");
            CActionParamString* parameter = (CActionParamString*)action->UIActionParams.front();
            if (message && parameter)
            {
                CWideString text = CNewFrontendGameComponent::Get()->GetTextBank().GetTextBySymbol("TEXT_GUI_MENU_INVALID_SAVE");
                NGameText::ConstructString(text, parameter->Value);
                ((CText*)message)->SetValue(text, true, true);
            }
        }
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x10], false);
        break;
    case 0xe5:
        DoPressStart();
        break;
    case 0xfa:
        if (RefreshAvailableProfilesForDelete())
            GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x15], false);
        else
            GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x0c], false);
        break;
    case 0x11b:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x16], false);
        break;
    case 0x124:
        if (!action->UIActionParams.empty())
            LoadProfile(((CActionParamString*)action->UIActionParams.back())->Value);
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0], true);
        break;
    case 0x125:
        CUserProfileManager::Get().SetDefaultValuesForNewProfile();
        GotoNewProfileScreen();
        break;
    case 0x126:
        if (m_pVirtualKeyboard)
            m_pVirtualKeyboard->Confirm();
        break;
    case 0x127:
        if (m_pVirtualKeyboard)
            m_pVirtualKeyboard->Cancel();
        break;
    case 0x128:
        CNewFrontendGameComponent::Get()->SetQuit();
        break;
    case 0x129:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x18], false);
        break;
    case 0x138:
        SetScoreboardOptionsFromProfile();
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x19], false);
        break;
    case 0x141:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x1c], false);
        break;
    case 0xbd1:
        GotoNextScreen(m_mapScreens[(FRONTEND_SCREEN)0x14], false);
        break;
    }
}

}

#pragma optimize("y", on)   // the TU's template members (map::operator[] 0x0059B5D7, insert 0x0059B559) are compiled with the frame pointer omitted
