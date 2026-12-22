// LHNetworkLib::LSocket::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x008F9780, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GLSocket@LHNetworkLib@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008413D0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/LHHttp.obj, symbol 23); one PDB set is enough.
// Callees: ??1LSocket@LHNetworkLib@@QAE@XZ 0x008F9780, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_LSOCKET_DTOR
#include "engine/LSocket.h"

namespace {
void EmitLSocketDeletingDestructor(LHNetworkLib::LSocket* p)
{
    p->~LSocket();
}
}
