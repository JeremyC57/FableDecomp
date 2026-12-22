// Flags: /GS
// NUISystem::CFrontEndManager::DoPressStart() -- "press start": route to profile creation, straight into the only profile, or to the profile menu
// Retail 0x00599D5C, 227 bytes, plain `ret` (Ego_r.pdb ?DoPressStart@CFrontEndManager@NUISystem@@IAEXXZ).
// Body: profiles = GetProfileNames() (0x005955AB, into a local vector<CWideString>); no profiles ->
// GotoNewProfileScreen() (0x00595845). One profile whose save signature checks out (VerifySignatureCached
// 0x005957D9 on CTBaseSingleton<CUserProfileManager>::Get() (0x0040D2A0).GetProfileDir(profiles[0], false) (0x004082D0, a CWideString
// temporary destroyed only when built) -> LoadProfile(profiles[0]) (0x0059899A) and GotoNextScreen(m_mapScreens[0],
// true) (map::operator[] 0x0059B5D7, GotoNextScreen 0x00596763). Otherwise GotoProfileMenu() (0x00597B20) and the
// profile manager re-applies its values (UseNewProfileValues +0x0C = true, then 0x0040BC80). Every path ends by
// handing the frontend's last active joystick (CNewFrontendGameComponent::Get() 0x013B871C, +0x140) to
// CGameJoystickManager::Get() (0x0049BB90).SetMainPlayerJoystickDeviceNumber (0x0049BB30); ~vector<CWideString>
// (0x00412130) closes the function.
// Shape: frame-pointer size TU (`optimize("s")` + `("y",off)`, as the landed GotoProfileMenu); the single-profile
// test is a named bool, so the GetProfileDir temporary's construction flag sits in a frame word ([ebp-8], zeroed at
// entry) and the result in a frame byte ([ebp-1]); the screen key temporary reuses the dead string slot.
// Layout: m_mapScreens +0x54 as the landed CFrontEndManager rows; CUserProfileManager UseNewProfileValues +0x0C
// (Ego_r.pdb); CNewFrontendGameComponent LastActiveJoystickDeviceNumber at retail +0x140 (Ego_r.pdb +0x148).
// Leaf: ?DoPressStart@CFrontEndManager@NUISystem@@IAEXXZ
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
// NF75 (round 7, land1117fu q10944): the list pointer is CCountedPointer<NUISystem::CScrollableList> (engine/NUISystem_CScrollableList.h), not
//   CCountedPointer<CList>: Ego_d.pdb's ui_frontend_manager.obj (this TU) contributes CCountedPointer<NUISystem::CScrollableList>::ReleaseData /
//   ShareData / SetStaticCast<CComponent>, FableWin.pdb has both, and the byte-identical CList pair is 0x00429288 / 0x00429486 (retail has no
//   identical-code folding). So 0x0059A994 / 0x0059AA86 now bind the CScrollableList spellings: one name per address.
#define FABLE_RETAIL_CCHARSTRING_ENDSWITH
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_NOINLINE
#define FABLE_RETAIL_CFRONTENDMANAGER_GETPROFILENAMES_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_CFRONTENDMANAGER_SAVEDGAMES
#define FABLE_RETAIL_CFRONTENDMANAGER_BUILDCOMPONENTS
#define FABLE_RETAIL_CFRONTENDMANAGER_REFRESHAVAILABLEPROFILES
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVENAMES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CFRONTENDMANAGER_VIRTUALKEYBOARD
#define FABLE_RETAIL_CFRONTENDMANAGER_DOPRESSSTART
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETUSENEWPROFILEVALUES
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_GETLASTACTIVEJOYSTICKDEVICENUMBER
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CFrontEndManager.h"
#include "engine/NUISystem_CManager.h"
#include "engine/NUISystem_CDeletion.h"
#include "engine/NUISystem_CAction.h"
#include "engine/NUISystem_EActionType.h"
#include "engine/NUISystem_CActionParamString.h"
#include "engine/NUISystem_CScrollableList.h"
#include "engine/CUserProfileManager.h"

#include "engine/CGameJoystickManager.h"
#include "engine/CNewFrontendGameComponent.h"

namespace NUISystem {
void CFrontEndManager::DoPressStart()
{
    std::vector<CWideString> profiles;
    GetProfileNames(profiles);
    if (profiles.empty())
    {
        GotoNewProfileScreen();
    }
    else
    {
        bool loadDirectly = profiles.size() == 1
            && VerifySignatureCached(CUserProfileManager::Get().GetProfileDir(profiles[0], false));
        if (loadDirectly)
        {
            LoadProfile(profiles[0]);
            GotoNextScreen(m_mapScreens[static_cast<FRONTEND_SCREEN>(0)], true);
        }
        else
        {
            GotoProfileMenu();
            CUserProfileManager::Get().SetUseNewProfileValues(true);
            CUserProfileManager::Get().Apply();
        }
    }
    CGameJoystickManager::Get().SetMainPlayerJoystickDeviceNumber(CNewFrontendGameComponent::Get()->GetLastActiveJoystickDeviceNumber());
}
}
#pragma optimize("", on)
