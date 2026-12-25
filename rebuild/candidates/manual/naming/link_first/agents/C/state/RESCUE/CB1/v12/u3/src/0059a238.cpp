// Leaf: ?Action@CFrontEndManager@NUISystem@@UAEXAAV?$CCountedPointer@VCAction@NUISystem@@@@@Z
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
