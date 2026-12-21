// NUISystem::CDraggable::IsClickable() const -- a draggable is always clickable: returns true
// Leaf: ?IsClickable@CDraggable@NUISystem@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0055A370, 3 bytes (mov al,1; ret); reached only through the vftables.
// Identity (LF21, LF21_ISCLICK_1): slot 132 (IsClickable, CClickable's virtual) of both retail vftables holds 0x0055A370:
//   CDraggable 0x0124BA94 and CScrollBar 0x0124B7E4 (RTTI COLs checked), so it is CDraggable's override and CScrollBar inherits it.
//   Spelling from FableWin.pdb ?IsClickable@CDraggable@NUISystem@@UBE_NXZ (one PDB, used as proven).
// Header: engine/NUISystem_CScrollBar.h additive opt-in FABLE_RETAIL_CDRAGGABLE_ISCLICKABLE declares the override (other includers keep
//   CClickable's slot-132 entry unchanged).
// Was the stand-in ?Get@T@@QAE_NXZ (gapscan_sub0055a370, group-1 collision).
#define FABLE_RETAIL_CDRAGGABLE_ISCLICKABLE
#include "engine/NUISystem_CScrollBar.h"
namespace NUISystem {
bool CDraggable::IsClickable() const { return true; }
}
