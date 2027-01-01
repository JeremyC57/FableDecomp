// CUserProfileManager::GetDisplayModes() const -- the list of the display modes (member DisplayModes, +0x80)
// Leaf: ?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00406880, 7 bytes: `lea eax,[ecx+80h] ; ret`.
// Name: Ego_r.pdb and FableWin.pdb, user_profile_manager.cpp lines 3450-3452, directly after ConvertFloatToVideoOptionQuality, the order of Fable.exe. The only two
//   callers, 0x0058D741 and 0x005991E4, call it on CUserProfileManager::Get(). The row had the name CModeBlock::GetAnimFilter before: that function is virtual,
//   and no table of Fable.exe holds 0x00406880.
// Body: engine/CUserProfileManager_GetDisplayModes.h, shared with the four rows that have it in place.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_COLOURDEPTH
#define FABLE_RETAIL_CSTARTUPDEFINITIONMANAGER
#include "fable_string.h"
#include "engine/CMainGameComponent.h"
#include "fable_user_profile.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CStartupDefinitionManager.h"
#include "engine/CSystemManager.h"
#include "engine/Direct3D9Types.h"
#include "engine/CDisplayManager.h"
#include "engine/CNewFrontendGameComponent.h"
#include <stdlib.h>
#include "engine/CUserProfileManager_GetDisplayModes.h"

namespace {
// Fidelity: scaffolding, not retail: makes the compiler write the function above from its body in the header; internal to this TU, never called.
typedef const std::vector<CDisplayModeDesc>& (CUserProfileManager::*GetDisplayModesFunction)() const;
GetDisplayModesFunction ReferenceGetDisplayModes() { return &CUserProfileManager::GetDisplayModes; }
}
