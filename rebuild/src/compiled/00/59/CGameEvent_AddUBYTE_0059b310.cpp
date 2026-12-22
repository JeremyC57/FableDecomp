// std::stack<NUISystem::CComponent*>::stack() -- an empty stack (the deque base constructor with count 0)
// Leaf: ??0?$stack@PAVCComponent@NUISystem@@V?$deque@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059B310.
// Identity: no-argument constructor of member CFrontEndManager::m_stackScreens, a stack in Ego_r.pdb.
// Callee: _Deque_base<NUISystem::CComponent*>::_Deque_base(const allocator&, size_t) 0x0059AEF9.
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR
#define FABLE_RETAIL_STLP_DEQUE_ALLOCATOR_CTOR
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#include "stlport/fable_deque.h"
namespace NUISystem { class CComponent; }
template std::stack<NUISystem::CComponent*>::stack();
