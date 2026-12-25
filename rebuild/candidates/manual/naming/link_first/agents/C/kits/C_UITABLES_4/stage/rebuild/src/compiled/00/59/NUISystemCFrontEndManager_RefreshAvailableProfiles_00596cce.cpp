// NUISystem::CFrontEndManager::RefreshAvailableProfiles() -- rebuild the profile menu's list: a "new profile" button and one button per saved profile; returns the profile count
// Retail 0x00596CCE, 824 bytes, plain `ret` (Ego_r.pdb ?RefreshAvailableProfiles@CFrontEndManager@NUISystem@@IAEJXZ).
// Body: profiles = GetProfileNames() (0x005955AB, local vector<CWideString>, dtor 0x00412130); on the profile menu screen
// (m_mapScreens[7], map::operator[] 0x0059B5D7) the old "UI_FRONTEND_LIST_FOR_PROFILES" child (FindChild, slot 3, by-value
// CCharString) gets SActionParamPair{1} through SetActionParameter (slot 62; pair ctor 0x0042BED4, copy 0x0042CD84, list
// dtor 0x0042ABCA); a fresh list of that definition is created (CManager::GetInstance 0x0041E5F2 -> CreateComponent
// 0x0041DB1D), viewed as a CScrollableList (CCountedPointer ShareData 0x0059AA86, ReleaseData 0x0059A994) and added to the menu (AddChild,
// slot 59). A "new profile" button (text CWideString::CreateFromCharString("TEXT_GUI_MENU_NEW_PROFILE") 0x0099B6A0, the
// PDB's static __fastcall widening of the tag itself -- not the JustGetTheFrikkingText2 0x0057AD4C text lookup;
// CreateFrontEndButtonComponent 0x00596A68 with "UI_FRONTEND_BUTTON_FOR_PROFILES_LIST" at y 0)
// carries a CAction of type 0x125 (operator new 0x00BFEA1A, CAction 0x0042BE50, CCountedPointer<CAction> 0x0042AA29 / dtor
// 0x00429160) as its action and left-click action (slots 66 / 71) and is added to the list (AddChildDynamically, slot
// 60). Each profile then gets a button at y = 50 + 30 * i whose action is 0x124 when the profile's save passes the
// signature check (VerifySignatureCached 0x005957D9 of CTBaseSingleton<CUserProfileManager>::Get() 0x0040D2A0
// .GetProfileDir(name, false) 0x004082D0) and 0xDB otherwise, with the profile name as a CActionParamString parameter
// (0x0054DAE0; UIActionParams push_back 0x0042B646). Finally the menu's slot 43 re-initialises it.
// Literals: 0x01252428, 0x0125240C, 0x012523E4, "" 0x0122D70E; 30.0f 0x01248018.
// Opt: size TU with a frame pointer (`optimize("s")` + `("y",off)`), as the landed CFrontEndManager rows.
// Shape: GetProfileNames 0x005955AB is in the same object in retail and called out of line: its body stands above in the
//   unit's source, with the STLport push_back / _M_insert_overflow /
//   erase(first, last) bodies it calls visible but kept out of line. VC7.1 then knows the local vector's address does not escape, so the profile loop is strength-reduced onto an element pointer and a down
//   counter and the frame is retail's 0x64 (NF66's declaration-only port: DIFFER 838v824, frame 0x5C). Local names from Ego_d.pdb;
//   `fPosition` is declared before `count` for retail's store order.
// Leaf: ?RefreshAvailableProfiles@CFrontEndManager@NUISystem@@IAEJXZ
// Flags: /O2 /Oy /W3 /GS
// NF73 (2026-11-17): protected per Ego_r.pdb / FableWin.pdb (IAEJXZ; the landed row was public QAEJXZ, its callers 0x00597B20 /
//   0x0059A238 go to NAME_FIXES.tsv); the local models replaced by the shared headers (NF51 / NF66 drafts).
// Name fix (agentNF 2026-11-10): 0x004291DE is CCountedPointer<NUISystem::CComponent>::ReleaseData (the destructor is the 5-byte
//   `jmp` COMDAT 0x00429C53; Ego_r.pdb ??1 is 5 bytes; likewise 0x00429160 = ReleaseData<CAction>, dtor jmp 0x00429B72).
// The 8-byte "SActionParamPair" passed to slot 62 is
//   the NUISystem::CDeletion {Method, AssociatedParents} of SetDeletion (ctors 0x0042BED4 / 0x0042CD84, FableWin.pdb).
// Names (NF75): the list pointer is CCountedPointer<NUISystem::CScrollableList>, not CCountedPointer<CList>: Ego_d.pdb's ui_frontend_manager.obj contributes its
//   ReleaseData / ShareData / SetStaticCast<CComponent>, FableWin.pdb has both; the byte-identical CList pair is 0x00429288 / 0x00429486.
// Unit: ui_frontend_manager.obj (Ego_r.pdb and FableWin.pdb both list GetProfileNames 0x005955AB and its four callers there). This file holds the five in retail's
//   order (0x005955AB, 0x00596CCE, 0x00597006, 0x00599D5C, 0x00599E3F); the other four files include it (Option S), so the callers see the body, as in retail, and no
//   header carries a second copy of it.
// Opt: the two Refresh functions and Update have a frame pointer (`("y", off)`); GetProfileNames and DoPressStart match without that pragma.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_ENDSWITH
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_SCANNEXTFILE
#define FABLE_RETAIL_CAFILE_SPLITPATH_WIDE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CFRONTENDMANAGER_DESTRUCTOR
#define FABLE_RETAIL_CFRONTENDMANAGER_SAVEDGAMES
#define FABLE_RETAIL_CFRONTENDMANAGER_BUILDCOMPONENTS
#define FABLE_RETAIL_CFRONTENDMANAGER_REFRESHAVAILABLEPROFILES
#define FABLE_RETAIL_CFRONTENDMANAGER_VIRTUALKEYBOARD
#define FABLE_RETAIL_CFRONTENDMANAGER_DOPRESSSTART
#define FABLE_RETAIL_CMANAGER
#define FABLE_RETAIL_CDELETION
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVENAMES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_GETPROFILEDIR
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETUSENEWPROFILEVALUES
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_NOINLINE
#define FABLE_RETAIL_CGAMEJOYSTICKMANAGER_MAINPLAYERJOYSTICK
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_GETLASTACTIVEJOYSTICKDEVICENUMBER
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_CFRONTENDMANAGER_UPDATE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CVIRTUALKEYBOARD
#define FABLE_RETAIL_CVIRTUALKEYBOARD_INLINE_STATE
#define FABLE_RETAIL_CTBASESINGLETON_ISALLOCATED
#define FABLE_RETAIL_CTBASESINGLETON_GET_DECL
#define FABLE_RETAIL_CNEWFRONTENDGAMECOMPONENT_STARTGAME
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "engine/CAFile.h"
#include "fable_resource_directories.h"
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
#include <wchar.h>
#include "stlport/fable_deque.h"
#include "engine/NUISystem_CUIMiscThingsDef.h"
#include "engine/CDefPointer.h"
#include "engine/CRGBColour.h"
#include "engine/CVirtualKeyboard.h"
#include "engine/CTBaseSingleton.h"
#include "engine/CFileInstaller.h"
#include "engine/GFGetTime.h"
#pragma optimize("s", on)

// Fidelity: scaffolding, not retail. vector<CWideString>'s members have the homes 0x00412130 0x00412330 0x00412450 0x004128A0, their helpers 0x0040DD60 and
// 0x0040E290: speed code, while this unit is size code. A template member takes the setting that holds at the end of its unit, so the shared bodies would give
// other bytes than the homes. These are the same bodies, compiled at their own point with the homes' setting; every copy equals its home.
#pragma optimize("", on)
namespace std {
template<> inline void _Destroy(CWideString* p) { p->CWideString::~CWideString(); }   // named, so that no unused deleting destructor comes with it
template<> inline CWideString* __fastcall __copy(CWideString* first,CWideString* last,CWideString* result,const random_access_iterator_tag&,int*)
{
    for(int n=last-first;n>0;--n) { *result=*first;++first;++result; }
    return result;
}
template<> inline CWideString* __fastcall __uninitialized_copy(CWideString* first,CWideString* last,CWideString* result,const __false_type&)
{
    CWideString* cur=result;
    for(;first!=last;++first,++cur)
        _Construct(&*cur,*first);
    return cur;
}
template<> inline vector<CWideString>::~vector() { _Destroy(this->_M_start,this->_M_finish); }
template<> inline void vector<CWideString>::_M_insert_overflow(iterator position,const CWideString& x,const __false_type&,size_type fillLength,bool atEnd)
{
    const size_type oldSize=size();const size_type len=oldSize+(max)(oldSize,fillLength);
    CWideString* newStart=this->_M_end_of_storage.allocate(len);
    CWideString* newFinish=__uninitialized_copy(this->_M_start,position,newStart,__false_type());
    if(fillLength==1) {_Construct(newFinish,x);++newFinish;}
    else newFinish=__uninitialized_fill_n(newFinish,fillLength,x,__false_type());
    if(!atEnd) newFinish=__uninitialized_copy(position,this->_M_finish,newFinish,__false_type());
    _M_clear();_M_set(newStart,newFinish,newStart+len);
}
template<> __declspec(noinline) inline void vector<CWideString>::push_back(const CWideString& x)
{
    if(this->_M_finish!=this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish,x);
        ++this->_M_finish;
    } else _M_insert_overflow(this->_M_finish,x,__false_type(),1,true);
}
template<> __declspec(noinline) inline vector<CWideString>::iterator vector<CWideString>::erase(iterator first,iterator last)
{
    iterator result=__copy_ptrs(last,this->_M_finish,first,__false_type());
    _Destroy(result,this->_M_finish);this->_M_finish=result;return first;
}
}
#pragma optimize("s", on)
namespace NUISystem {
void CFrontEndManager::GetProfileNames(std::vector<CWideString>& vProfileNames)
{
    vProfileNames.clear();
    CWideString dir_search_path = NResourceDirectoryNames::GetSaveDir() + L"*";
    CAFile::CFileScanInfo scan_info;
    wchar_t pathname[262];
    bool found_one = CAFile::StartFileScan(dir_search_path, scan_info, pathname);
    while (found_one) {
        CWideString search_path(pathname);
        bool dots;
        {
            CCharString dot(".");
            dots = search_path.ToCharString().EndsWith(dot);
        }
        if (!dots && !CAFile::IsPathFile(dir_search_path)) {
            search_path += L"\\";
            CWideString search_directory_name;
            CAFile::SplitPath(search_path, 0, &search_directory_name, 0, 0);
            CWideString profile_search_path = CWideString(search_path) + L"*.bin";
            CAFile::CFileScanInfo profile_scan_info;
            wchar_t profile_pathname[262];
            bool found_one_profile = CAFile::StartFileScan(profile_search_path, profile_scan_info, profile_pathname);
            while (found_one_profile) {
                CWideString profileName;
                {
                    CWideString entry(pathname);
                    CAFile::SplitPath(entry, 0, 0, &profileName, 0);
                }
                vProfileNames.push_back(profileName);
                found_one_profile = CAFile::ScanNextFile(profile_search_path, profile_scan_info, profile_pathname);
            }
        }
        found_one = CAFile::ScanNextFile(dir_search_path, scan_info, pathname);
    }
}
#pragma optimize("y", off)
long CFrontEndManager::RefreshAvailableProfiles()
{
    std::vector<CWideString> vProfileNames;
    GetProfileNames(vProfileNames);
    CManager* pManager = CManager::GetInstance();
    CComponent* pProfileScreen = m_mapScreens[FRONTEND_SCREEN_PROFILES_MENU];
    CComponent* plist = pProfileScreen->FindChild("UI_FRONTEND_LIST_FOR_PROFILES");
    if (plist) {
        CDeletion deletion;
        deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
        plist->SetDeletion(deletion);
    }
    CCountedPointer<CComponent> pProfilesList(pManager->CreateComponent("UI_FRONTEND_LIST_FOR_PROFILES", false));
    CCountedPointer<CScrollableList> pProfileListReal;
    pProfileListReal.SetStaticCast(pProfilesList);
    pProfileScreen->AddChild(pProfilesList);

    CWideString newProfileText = CWideString::CreateFromCharString("TEXT_GUI_MENU_NEW_PROFILE");
    CCountedPointer<CComponent> pNewProfile(
        CreateFrontEndButtonComponent(newProfileText, 0.0f, "UI_FRONTEND_BUTTON_FOR_PROFILES_LIST", "", true));
    CCountedPointer<CAction> pActionCreateNewProfile(new CAction);
    pActionCreateNewProfile->ActionType = UI_ACTION_TYPE_NEW_PROFILE;
    pNewProfile->AddAction(pActionCreateNewProfile);
    pNewProfile->AddActionOnLeftClicked(pActionCreateNewProfile);
    pProfileListReal->AddChildDynamically(pNewProfile);

    float fPosition = 50.0f;
    long count = vProfileNames.size();
    for (long i = 0; i != count; ++i) {
        CCountedPointer<CComponent> pProfile(
            CreateFrontEndButtonComponent(vProfileNames[i], fPosition, "UI_FRONTEND_BUTTON_FOR_PROFILES_LIST", "", false));
        CCountedPointer<CAction> pActionSavedGame(new CAction);
        bool valid = VerifySignatureCached(CUserProfileManager::Get().GetProfileDir(vProfileNames[i], false));
        pActionSavedGame->ActionType = valid ? UI_ACTION_TYPE_GO_TO_MAIN_MENU_FROM_PROFILE_LIST : UI_ACTION_TYPE_NEXT_SCREEN_INVALID_PROFILE;
        pActionSavedGame->UIActionParams.push_back(new CActionParamString(vProfileNames[i]));
        pProfile->AddAction(pActionSavedGame);
        pProfile->AddActionOnLeftClicked(pActionSavedGame);
        pProfileListReal->AddChildDynamically(pProfile);
        fPosition += 30.0f;
    }
    pProfileScreen->Initialise();
    return count;
}
long CFrontEndManager::RefreshAvailableProfilesForDelete()
{
    std::vector<CWideString> names;
    GetProfileNames(names);
    CManager* manager = CManager::GetInstance();
    CComponent* screen = m_mapScreens[FRONTEND_SCREEN_PROFILES_FOR_DELETE_PC];
    CComponent* oldList = screen->FindChild("UI_FRONTEND_LIST_FOR_PROFILES_FOR_DELETE");
    if (oldList) {
        CDeletion deletion;
        deletion.Method = CDeletion::UI_DELETE_THIS_INSTANCE;
        oldList->SetDeletion(deletion);
    }
    CCountedPointer<CComponent> listComponent(manager->CreateComponent("UI_FRONTEND_LIST_FOR_PROFILES_FOR_DELETE", false));
    CCountedPointer<CScrollableList> list;
    list.SetStaticCast(listComponent);
    screen->AddChild(listComponent);
    float y = 0.0f;
    const unsigned long count = names.size();
    for (unsigned long i = 0; i < count; ++i) {
        CCountedPointer<CComponent> button(CreateFrontEndButtonComponent(names[i], y, "UI_FRONTEND_BUTTON_FOR_PROFILES_LIST", "", false));
        CCountedPointer<CAction> action(new CAction);
        CActionParam* param = new CActionParamString(names[i]);
        action->ActionType = UI_ACTION_TYPE_GO_TO_DELETE_PROFILE_SCREEN;
        action->UIActionParams.push_back(param);
        button->AddAction(action);
        button->AddActionOnLeftClicked(action);
        list->AddChildDynamically(button);
        y += 30.0f;
    }
    screen->Initialise();
    return count;
}
#pragma optimize("y", on)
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
#pragma optimize("y", off)
void CFrontEndManager::Update(float fTime)
{
    double cur_time = GFGetTime();
    double time_elapsed = cur_time - InstallationPauseStartTime;
    double time_for_installation = 2.0;
    std::map<FRONTEND_SCREEN, CComponent*>::iterator iter;
    if (time_elapsed >= time_for_installation && InstallationPaused && CTBaseSingleton<CFileInstaller>::IsAllocated()) {
        CTBaseSingleton<CFileInstaller>::Get().Unpause();
        InstallationPaused = false;
    }
    if (GoToKeyboard && m_stackScreens.top()) {
        if (m_stackScreens.top()->ChangedState() || !m_stackScreens.top()->GetColour().A) {
            GoToKeyboard = false;
            LaunchVirtualKeyboard();
            if (m_stackScreens.top() == m_mapScreens[FRONTEND_SCREEN_PROFILE_ALREADY_EXISTS_MENU])
                m_stackScreens.pop();
        }
    }
    if (m_pVirtualKeyboard && m_pVirtualKeyboard->IsDone()) {
        if (!m_pVirtualKeyboard->WasCanceled()) {
            CWideString previousProfile(CUserProfileManager::Get().GetProfileName());
            CWideString strProfile = m_pVirtualKeyboard->GetProfileName();
            std::vector<CWideString> profile_names;
            GetProfileNames(profile_names);
            std::vector<CWideString>::iterator it;
            for (it = profile_names.begin(); it != profile_names.end(); ++it)
                if (_wcsicmp((*it).GetAsCharArray(), strProfile.GetAsCharArray()) == 0)
                    break;
            if (it != profile_names.end()) {
                CloseVirtualKeyboard(false);
                LoadProfile(previousProfile);
                GotoNextScreen(m_mapScreens[FRONTEND_SCREEN_PROFILE_ALREADY_EXISTS_MENU], false);
                CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundForward, 1);
            } else {
                bool profileCreated = CreateNewProfile(strProfile);
                CloseVirtualKeyboard(false);
                if (profileCreated)
                    GotoNextScreen(m_mapScreens[FRONTEND_SCREEN_MAIN_MENU], true);
                else {
                    LoadProfile(previousProfile);
                    GotoNextScreen(m_mapScreens[FRONTEND_SCREEN_PROFILE_ERROR_PC], false);
                }
            }
        } else {
            CManager::GetInstance()->PlaySoundW(CManager::GetInstance()->GetMiscThingsDef()->SoundBack, 1);
            CloseVirtualKeyboard(true);
        }
    }
    for (iter = m_mapScreens.begin(); iter != m_mapScreens.end(); ++iter)
        if ((*iter).second)
            (*iter).second->Update(fTime);
    if (PScreenToDeactivate && (PScreenToDeactivate->ChangedState() || !PScreenToDeactivate->GetColour().A)) {
        PScreenToActivate->ChangeState(5);
        CManager::GetInstance()->AddObserver(PScreenToActivate);
        PScreenToActivate->ObserveAllEvents();
        PScreenToDeactivate = 0;
        PScreenToActivate = 0;
    }
    if (PScreenToDeactivateForStartGame && (PScreenToDeactivateForStartGame->ChangedState() || !PScreenToDeactivateForStartGame->GetColour().A)
        && m_bStartNewGame) {
        PScreenToDeactivateForStartGame = 0;
        if (InstallationPaused && CTBaseSingleton<CFileInstaller>::IsAllocated()) {
            CTBaseSingleton<CFileInstaller>::Get().Unpause();
            InstallationPaused = false;
            FinalInstallationNeverPause = true;
        }
        PGameComponent->StartGame();
    }
    if (PScreenToDeactivateForLoadGame && (PScreenToDeactivateForLoadGame->ChangedState() || !PScreenToDeactivateForLoadGame->GetColour().A)) {
        PScreenToDeactivateForLoadGame = 0;
        if (InstallationPaused && CTBaseSingleton<CFileInstaller>::IsAllocated()) {
            CTBaseSingleton<CFileInstaller>::Get().Unpause();
            InstallationPaused = false;
            FinalInstallationNeverPause = true;
        }
        PGameComponent->LoadGame(GameToLoad);
    }
}
#pragma optimize("y", on)
}
