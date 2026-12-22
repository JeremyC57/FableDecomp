// CThreadedFileCallback::`scalar deleting destructor'(unsigned int) -- calls the base destructor 0x0099A300, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCThreadedFileCallback@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BDC30, 30 bytes, thiscall `ret 4`; slot 0 of the class table 0x0129B388.
// Naming (2026-12-22, kit B_DELDTOR_3): FableWin.pdb; was ?ScalarDeletingDestructor@CThreadedFileCallback@@QAEPAXI@Z on a local model.
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR   // compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb
#include "engine/CThreadedFileCallback.h"

namespace {
// Fidelity: scaffolding, not retail: building one makes VC7.1 emit the class table and with it the deleting destructor. Never called.
void* MakeOne()
{
    return new CThreadedFileCallback;
}
}
