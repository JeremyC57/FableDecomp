// CIDrawEnvironmentParams::CThemeChannel::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x006B5B80, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCThemeChannel@CIDrawEnvironmentParams@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B5D50, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/environment.obj, symbol 420); one PDB set is enough.
// Callees: ??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ 0x006B5B80, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CIDRAWENVIRONMENTPARAMS_SCREENEFFECTS
#include "engine/CIDrawEnvironment.h"

namespace {
void EmitCThemeChannelDeletingDestructor(CIDrawEnvironmentParams::CThemeChannel* p)
{
    p->~CThemeChannel();
}
}
