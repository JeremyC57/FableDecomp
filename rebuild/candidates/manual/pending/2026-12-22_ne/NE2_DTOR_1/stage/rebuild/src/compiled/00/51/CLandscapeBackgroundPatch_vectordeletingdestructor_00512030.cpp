// CLevelLoader::CObject::CLevelFiles::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x0050F980, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCLevelFiles@CObject@CLevelLoader@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00512030, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/world_map.obj, symbol 2711); one PDB set is enough. No other deleting destructor calls that
//   destructor. ~CLevelFiles 0x0050F980 is the element destructor of vector<CLevelLoader::CObject::CLevelFiles>; its row follows the
//   world_map.obj run, where FableWin has the name.
// Callees: ??1CLevelFiles@CObject@CLevelLoader@@QAE@XZ 0x0050F980, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CLEVELLOADER
#include "engine/CLevelLoader.h"

namespace {
void EmitCLevelFilesDeletingDestructor(CLevelLoader::CObject::CLevelFiles* p)
{
    p->~CLevelFiles();
}
}
