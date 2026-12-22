// CMinimapData::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00642A60, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCMinimapData@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043E390, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/player_gui.obj, symbol 933); one PDB set is enough.
// Callees: ??1CMinimapData@@QAE@XZ 0x00642A60, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_COPYFROMMEMORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_CMINIMAPDATA_DTOR_DECL
#include "engine/CMinimapData.h"

namespace {
void EmitCMinimapDataDeletingDestructor(CMinimapData* p)
{
    p->~CMinimapData();
}
}
