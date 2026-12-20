// CUserProfileManager::GetAntialiasing() -- the profile's Antialiasing setting, or the pending new-profile copy while the options screen edits one
// Leaf: ?GetAntialiasing@CUserProfileManager@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00548670: `mov al,[ecx+0Ch] ; test al,al ; je L ; mov eax,[ecx+f4h] ; ret ; L: mov eax,[ecx+38h] ; ret`.
// Name evidence: FableWin.pdb 0x02276340 ?GetAntialiasing@CUserProfileManager@@QBEKXZ (one PDB). The field pair agrees with Ego_r.pdb
//   struct_layouts (UseNewProfileValues +0x0C, Antialiasing / AntialiasingNewProfile, retail offsets per the header block). Its landed callers
//   0x00548790 / 0x00548B50 (NUISystem::CTextSlider) already bind this spelling. Was the stand-in CEditControlCentre_PeekConnectedToTrackNode
//   (a made-up name from a byte-identical manifest label).
// Class: engine/CUserProfileManager.h opt-in FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS
#include "engine/CUserProfileManager.h"

unsigned long CUserProfileManager::GetAntialiasing() const
{
    if (UseNewProfileValues)
        return AntialiasingNewProfile;
    return Antialiasing;
}
