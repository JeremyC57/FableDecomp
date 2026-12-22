// CThreadedFileCallback::CThreadedFileCallback() -- the base constructor 0x0099A2F0, then this class's table 0x0129B388; returns this
// Leaf: ??0CThreadedFileCallback@@QAE@XZ
// Inline-budget: #pragma inline_depth(0) round the scaffold MakeOne only, set back directly after it -- the call of the inline constructor in it stays a call and VC7.1 emits the constructor, which retail has out of line; the retail function of this row is compiled outside it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009BDBE0, 18 bytes. One of 57 bodies of this shape.
// Model (2026-12-22, kit B_DELDTOR_3): the shared header, where the constructor is inline; this is its out-of-line copy, pick-any like those of the units that build
//   the class. Was a strong definition on a local model, which clashed with them in the link. Retail has it directly before 0x009BDC00, 0x009BDC10 and 0x009BDC30.
#define FABLE_RETAIL_CTHREADEDFILECALLBACK_COMPGEN_DTOR   // compiler-generated in Ego_r.pdb, FableWin.pdb and Ego_d.pdb
#include "engine/CThreadedFileCallback.h"

namespace {
#pragma inline_depth(0)
// Fidelity: scaffolding, not retail: a call that is not expanded makes VC7.1 emit the constructor. Never called.
void* MakeOne()
{
    return new CThreadedFileCallback;
}
#pragma inline_depth()
}
