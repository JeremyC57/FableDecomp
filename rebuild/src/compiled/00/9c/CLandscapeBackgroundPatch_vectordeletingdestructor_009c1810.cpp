// CVsyncCallbackTimer::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x009F7330, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCVsyncCallbackTimer@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C1810, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object ./Debug/lib_display_manager.obj, symbol 384); one PDB set is enough. No other deleting destructor
//   calls that destructor.
// Callees: ??1CVsyncCallbackTimer@@QAE@XZ 0x009F7330, operator delete 0x00BFE9BC.
// Was the stand-in ?VecDel@T@@QAEPAXI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CVSYNCCALLBACKTIMER_DTOR
#include "engine/CVsyncCallbackTimer.h"

namespace {
void EmitCVsyncCallbackTimerDeletingDestructor(CVsyncCallbackTimer* p)
{
    p->~CVsyncCallbackTimer();
}
}
