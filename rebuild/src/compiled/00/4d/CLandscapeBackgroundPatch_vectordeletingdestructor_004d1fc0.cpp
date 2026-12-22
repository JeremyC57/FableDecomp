// CSubtitledMessage::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x004D1DB0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCSubtitledMessage@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D1FC0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/subtitled_message.obj, symbol 483); one PDB set is enough. No other deleting destructor calls
//   that destructor.
// Callees: ??1CSubtitledMessage@@QAE@XZ 0x004D1DB0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_PASS29
#define FABLE_RETAIL_CSUBTITLEDMESSAGE_CTOR_DTOR
#include "fable_string.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CSubtitledMessage.h"

namespace {
void EmitCSubtitledMessageDeletingDestructor(CSubtitledMessage* p)
{
    p->~CSubtitledMessage();
}
}
