// LHNetworkLib::LHHttp2::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x008410D0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GLHHttp2@LHNetworkLib@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00565530, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_hero_online_scoreboard.obj, symbol 692); one PDB set is enough. No other deleting destructor
//   calls that destructor.
// Callees: ??1LHHttp2@LHNetworkLib@@QAE@XZ 0x008410D0, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_DTOR
#include "engine/LHHttp2.h"

namespace {
void EmitLHHttp2DeletingDestructor(LHNetworkLib::LHHttp2* p)
{
    p->~LHHttp2();
}
}
