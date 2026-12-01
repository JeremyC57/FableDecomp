#pragma optimize("t", on)
// Leaf: ?CInputProcessCombat_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// wfr3 C01 (u1): the +0x28 member is the STLport std::deque<C2DVector> (stlport/fable_deque.h; FableWin.pdb
//   ??1?$deque@VC2DVector@@V?$allocator@VC2DVector@@@std@@@std@@QAE@XZ, the landed 0x0048D520 self); its destructor is called out of
//   line, kept so by a declaration-only explicit specialization (RHP23-2), where a free __fastcall stand-in DestructMember_0048d520
//   named it before. The base destructor is engine/CAInputProcess.h's ~CAInputProcess (0x00A0D3D0).
#define FABLE_RETAIL_INPUTPROCESS
#include "stlport/fable_deque.h"
#include "engine/C2DVector.h"
#include "engine/CAInputProcess.h"
template<> std::deque<C2DVector>::~deque();         // 0x0048D520
void* __fastcall CInputProcessCombat_CompositeScalarDeletingDestructor(void* process, int, unsigned int flags)
{
    reinterpret_cast<std::deque<C2DVector>*>(static_cast<unsigned char*>(process) + 40)->std::deque<C2DVector>::~deque();
    ((CAInputProcess*)(process))->CAInputProcess::~CAInputProcess();
    if (flags & 1)
        operator delete(process);
    return process;
}
