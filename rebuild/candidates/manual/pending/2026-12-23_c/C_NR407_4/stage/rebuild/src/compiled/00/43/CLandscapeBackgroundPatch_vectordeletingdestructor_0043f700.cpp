// CMiniMapDisplay::CMarkerInfo::`scalar deleting destructor'(unsigned int flags) -- the implicit destructor (the pointer PThing at +0), then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCMarkerInfo@CMiniMapDisplay@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043F700, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable); compiler-generated. No call, jump or
//   reference reaches it: a pick-any copy that the linker kept.
// Name: compiler-made, in no PDB; the class follows from place and layout. The function stands in the tail of player_gui.obj (0x0043E390 ??_GCMinimapData of the same object before it).
//   Three deleting destructors follow each other there: 0x0043F700 (pointer at +0), 0x0043F720 (CWideString at +0x24), 0x0043F750 (CWideString at +0x10), and so do
//   the three destructors 0x0043E0A0, 0x0043E0B0, 0x0043E0C0. FableWin.pdb has in player_gui.obj, symbols 893 to 895, ~CMiniMapDisplay::CMarkerInfo,
//   ~CEnginePrimitive2DText and ~NPlayerGui::CStatBar::CChangeText, in this order; Ego_r.pdb gives CMarkerInfo PThing +0 and CEnginePrimitive2DText Text +0x24.
//   The public of the destructor is ??1CMarkerInfo@CMiniMapDisplay@@QAE@XZ.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10, operator delete 0x00BFE9BC.
// Was the generated stand-in ?ScalarDeletingDestructor_0043f700@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#include "engine/CMiniMapDisplay.h"

namespace {
void EmitCMarkerInfoDeletingDestructor(CMiniMapDisplay::CMarkerInfo* p)
{
    p->~CMarkerInfo();
}
}
