// CUserProfileManager::GetScreenAspectRatio() -- the profile's ScreenAspectRatio setting, or the pending new-profile copy while the options screen edits one
// Leaf: ?GetScreenAspectRatio@CUserProfileManager@@QBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005486F0: `mov al,[ecx+0Ch] ; test al,al ; je L ; mov eax,[ecx+128h] ; ret ; L: mov eax,[ecx+74h] ; ret`.
// Name evidence: FableWin.pdb 0x02276450 ?GetScreenAspectRatio@CUserProfileManager@@QBEKXZ (one PDB). The field pair agrees with Ego_r.pdb
//   struct_layouts (UseNewProfileValues +0x0C, ScreenAspectRatio / ScreenAspectRatioNewProfile, retail offsets per the header block). Its landed callers
//   0x00548790 / 0x00548B50 (NUISystem::CTextSlider) already bind this spelling. Was the stand-in CEditControlCentre_PeekConnectedToTrackNode
//   (a made-up name from a byte-identical manifest label).
// Class: engine/CUserProfileManager.h opt-in FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS.
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS
#include "engine/CUserProfileManager.h"

unsigned long CUserProfileManager::GetScreenAspectRatio() const
{
    if (UseNewProfileValues)
        return ScreenAspectRatioNewProfile;
    return ScreenAspectRatio;
}
