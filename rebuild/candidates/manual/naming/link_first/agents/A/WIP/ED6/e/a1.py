import sys; sys.path.insert(0,'.')
from hd import new; from ed import ed
S='w/06'
new(S,'00406880','''// CUserProfileManager::GetDisplayModes() const: the list of display modes, by reference
// Leaf: ?GetDisplayModes@CUserProfileManager@@QBEABV?$vector@VCDisplayModeDesc@@V?$allocator@VCDisplayModeDesc@@@std@@@std@@XZ
#define FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_DISPLAYMODES
#include "engine/CUserProfileManager.h"
const std::vector<CDisplayModeDesc>& CUserProfileManager::GetDisplayModes() const
{
    return DisplayModes;
}
''')
new(S,'00407360','''// CUserProfileManager::GetSaveSlotFileName(long) const: the file name of a save slot, by reference
// Leaf: ?GetSaveSlotFileName@CUserProfileManager@@QBEABVCWideString@@J@Z
#define FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SAVELIST
#include "engine/CUserProfileManager.h"
const CWideString& CUserProfileManager::GetSaveSlotFileName(long slot) const
{
    return SaveGameNames[slot];
}
''')
new(S,'00408360','''// CUserProfileManager::SetDefaultValuesGameplay(): the gameplay options back to their defaults, then ApplyValues 0x00407370 (tail call)
// Leaf: ?SetDefaultValuesGameplay@CUserProfileManager@@QAEXXZ
#define FABLE_RETAIL_CUSERPROFILEMANAGER_OPTIONVALUES
#define FABLE_RETAIL_CUSERPROFILEMANAGER_SETTERS
#include "engine/CUserProfileManager.h"
void CUserProfileManager::SetDefaultValuesGameplay()
{
    SubtitlingEnabled = true;
    VibrationEnabled = true;
    CameraXYInverted = false;
    CameraYZInverted = false;
    CameraFPBowXYInverted = false;
    CameraFPBowYZInverted = false;
    CameraPCBowXYInverted = false;
    CameraPCBowYZInverted = false;
    CameraPCViewHeroXYInverted = false;
    CameraPCViewHeroYZInverted = false;
    TutorialSystemEnabled = true;
    GuildMasterEnabled = true;
    HUDTooltipEnabled = true;
    ShowingBuddyNames = false;
    HUDAlpha = 1.0f;
    ShowTargetingStatus = true;
    CameraResetting = true;
    CameraSensitivity = 0.5f;
    ApplyValues();
}
''')
new(S,'0049d9b0','''// CWorld::GetSampleBank() const: the sample bank of the main game component
// Leaf: ?GetSampleBank@CWorld@@QBEAAVCASoundBank@@XZ
#define FABLE_RETAIL_CWORLD_GETSAMPLEBANK
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SAMPLEBANK_WORLDSEED
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
CASoundBank& CWorld::GetSampleBank() const
{
    return Component->GetSampleBank();
}
''')
ed(S,'0049d4b0',('''#include <stddef.h>

class CWideString { public:
    void* PStringData;       // +0x00
    ~CWideString();          // 0x0099B510
    const wchar_t* GetText();   // 0x004071C0 (text accessor on the temporary)
};

// Returns the save-game directory name by value; __stdcall (the hidden result pointer is
// callee-cleaned: no `add esp,4` after the call).
extern CWideString __stdcall GFGetSaveGameDirectoryName();     // 0x0040D2A0
''','''#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_SAVEGAMESTATE
#define FABLE_RETAIL_CWORLD_SAVEDISKSPACE
#define FABLE_RETAIL_CAFILE_ISROOMFORFILE
#define FABLE_RETAIL_CUSERPROFILEMANAGER_DIRECTORYNAME
#include "fable_string.h"
#include "engine/CAFile.h"
#include "engine/CUserProfileManager.h"
#include "engine/CWorld.h"
'''),('''struct CWorld_Methods {
    bool IsDiskSpaceForSaveGame();
};

''',''),('class CAFile { public: static bool __fastcall IsRoomForFile(long, CWideString const&); };\n',''),('bool CWorld_Methods::IsDiskSpaceForSaveGame()','bool CWorld::IsDiskSpaceForSaveGame() const'),
('*reinterpret_cast<CWideString const*>(GFGetSaveGameDirectoryName().GetText())','CUserProfileManager::Get().GetDirectoryNameFromProfileName()'),
('''// Lane feedback: the directory is an unnamed temporary (`mov ecx,eax` straight from the by-value return) and
// the getter is __stdcall; a named local re-derives the address and a __cdecl call adds
// `add esp,4`. RELOCATION_MATCH.
''','// The directory is an unnamed temporary: a named local re-derives its address.\n'),
('''// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00999AB0 ?IsRoomForFile@CAFile@@SI_NJABVCWideString@@@Z (was ?IsRoomForFile@@YI_NJPBG@Z)
''',''),('// CWorld::IsDiskSpaceForSaveGame()\n','// CWorld::IsDiskSpaceForSaveGame() const\n// Leaf: ?IsDiskSpaceForSaveGame@CWorld@@QBE_NXZ\n'),
('0x0040D2A0, __fastcall, landed','0x0040D2A0, __fastcall'))
