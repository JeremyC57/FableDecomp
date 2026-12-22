// NUISystem::CDraggable::IsDragged() -- whether the component is being dragged: WasDragged (+0x19C)
// Leaf: ?IsDragged@CDraggable@NUISystem@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055A330, 7 bytes, thiscall, plain `ret`.
// Identity: slot 150 of CDraggable's vftable 0x0124BA94 and, inherited, of CScrollBar's 0x0124B7E4: its only two references; the landed
//   CDraggable::UpdateMouseCursor 0x0055A7C0 calls the slot (+0x258) under this name.
// Name: Ego_r.pdb and FableWin.pdb. Was the shared stand-in ?Get@T@@QAEDXZ.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXI
#include "engine/NUISystem_CScrollBar.h"

bool NUISystem::CDraggable::IsDragged()
{
    return WasDragged;
}
