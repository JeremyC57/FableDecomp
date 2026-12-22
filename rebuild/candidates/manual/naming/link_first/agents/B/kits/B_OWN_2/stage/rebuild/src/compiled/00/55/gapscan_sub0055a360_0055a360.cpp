// NUISystem::CDraggable::SetSnapBackIfDroppedNowhere(bool) -- stores the flag SnapBackIfDroppedNowhere (+0x1A8)
// Leaf: ?SetSnapBackIfDroppedNowhere@CDraggable@NUISystem@@UAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055A360, 13 bytes, thiscall, `ret 4`.
// Identity: slot 152 of CDraggable's vftable 0x0124BA94 and, inherited, of CScrollBar's 0x0124B7E4: its only two references.
// Name: Ego_r.pdb and FableWin.pdb. Was the shared stand-in ?Set@T@@QAEXD@Z.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXI
#include "engine/NUISystem_CScrollBar.h"

void NUISystem::CDraggable::SetSnapBackIfDroppedNowhere(bool snap_back)
{
    SnapBackIfDroppedNowhere = snap_back;
}
