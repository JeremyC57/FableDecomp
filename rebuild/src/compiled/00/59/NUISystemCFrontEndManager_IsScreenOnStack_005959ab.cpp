// NUISystem::CFrontEndManager::IsScreenOnStack(NUISystem::CComponent* screen) const -- walk a copy of the screen stack from the top and report whether the screen is on it
// Leaf: ?IsScreenOnStack@CFrontEndManager@NUISystem@@QBE_NPAVCComponent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005959AB, 88 bytes, `ret 4` (thiscall; bool in al).
// Name: FableWin.pdb `?IsScreenOnStack@CFrontEndManager@NUISystem@@QBE_NPAVCComponent@2@@Z`. Only caller 0x00597CA2.
// Callees: deque<CComponent*>::deque(const deque&) @ 0x0059B4FE (the local stack's implicit copy ctor),
// deque::back() @ 0x0059B039 (stack::top; it calls the iterator's _M_decrement 0x0059AC41), deque::_M_pop_back_aux() @ 0x0059AD35 (the slow arm of the inline
// pop_back), deque::~deque() @ 0x0059AC77 (the local's implicit destructor).
// Label: the catalog "CShaderRenderManager_IterateElements" is propagated and wrong.
// Body: `stack<CComponent*> screens = m_stackScreens; while (!screens.empty()) { if (screens.top() == screen)
// return true; screens.pop(); } return false;` -- the result sits in bl across the copy's destructor.
// Shape: the copy at [ebp-28h]; `empty()` re-reads `_M_finish._M_cur` ([ebp-18h], kept in esi) against
// `_M_start._M_cur` (cached across the out-of-line back(), whose body and _M_decrement's must be visible); here pop_back is inline (`cmp esi,[ebp-14h] ; sub esi,4`), unlike ClearComponents 0x0059525D
// whose member stack calls the out-of-line copy 0x0059AEE5. Frame-pointer size TU: `optimize("y", off)` +
// `optimize("s", on)`.
// Layout: retail CFrontEndManager m_stackScreens +0x20 (STLport deque of CComponent*, 32 per 128-byte node); local
// model as in ClearComponents 0x0059525D (engine/CFrontEndManager.h is the Ego_r.pdb layout).
#pragma optimize("y", off)
#pragma optimize("s", on)
#include <stddef.h>

namespace NUISystem {
class CComponent;
}

#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DEQUE_DTOR_EXPANDED_ONE
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR_DECL_ONLY_ONE
#define FABLE_RETAIL_STLP_DEQUE_BACK_POP_BODIES
#define FABLE_RETAIL_STLP_DEQUE_MDECREMENT_BODY_ONE
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_STLP_STACK_EMPTY
#include "stlport/fable_deque.h"


namespace NUISystem {
class CFrontEndManager {
public:
    unsigned char           _pad00[0x20];            // vtable, MediaPlayerErrorString, ...
    std::stack<CComponent*> m_stackScreens;          // +0x20
    bool IsScreenOnStack(CComponent* screen) const;
};

bool CFrontEndManager::IsScreenOnStack(CComponent* screen) const
{
    std::stack<CComponent*> screens = m_stackScreens;
    while (!screens.empty()) {
        if (screens.top() == screen)
            return true;
        screens.pop();
    }
    return false;
}
}