// NUISystem::CFrontEndManager::ClearComponents() -- empty the screen stack, delete every registered screen component and clear the screen map
// Leaf: ?ClearComponents@CFrontEndManager@NUISystem@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0059525D, 70 bytes, plain `ret` via the tail `jmp` (thiscall, no arguments).
// Name: FableWin.pdb `?ClearComponents@CFrontEndManager@NUISystem@@QAEXXZ`; no direct callers in the image.
// Callees: deque<CComponent*>::pop_back() @ 0x0059AEE5 (the inline stack::pop), the STLport tree successor
// `_Rb_global<bool>::_M_increment` @ 0x004292C0 (`__cdecl`), each component's scalar deleting destructor (vtable
// slot 0 with 1), map<FRONTEND_SCREEN, CComponent*>::clear() @ 0x0059AF2A (the landed "CTCCarryable::OnKill" is
// that `_Rb_tree::clear`), reached by a tail `jmp`.
// Label: the catalog "CCreatureAction_FireMissileWeapon_Finalize" is propagated and wrong.
// Body: `while (!m_stackScreens.empty()) m_stackScreens.pop(); for (it = m_mapScreens.begin(); it !=
// m_mapScreens.end(); ++it) delete it->second; m_mapScreens.clear();`.
// Shape: the stack in esi (`empty()` compares the two cursors `[esi+10h]` / `[esi]`, the loop entered at its test),
// the map in edi (end() re-read each pass, the node value at +0x14). Size TU (`#pragma optimize("s", on)`), frameless.
// Layout: retail CFrontEndManager m_stackScreens +0x20 (STLport deque, 0x28 bytes), m_vComponents +0x48, m_mapScreens
// +0x54 -- engine/CFrontEndManager.h carries the Ego_r.pdb (Dinkumware) layout, so the class is modelled locally, as
// the landed GotoNextScreen 0x00596763 does.
#pragma optimize("s", on)
#include <stddef.h>

namespace NUISystem {
class CComponent {
public:
    virtual ~CComponent();                           // slot 0: the scalar deleting destructor
};
}

enum FRONTEND_SCREEN { FRONTEND_SCREEN_NONE };

#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_DEQUE_COPY_CTOR
#define FABLE_RETAIL_STLP_STACK_TOP_POP
#define FABLE_RETAIL_STLP_STACK_EMPTY
#include "stlport/fable_deque.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_CLEAR_OUTOFLINE
#define FABLE_RETAIL_STLP_RB_INCREMENT_SIZE_OWNER_PASS27
#include "stlport/fable_map.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif

namespace NUISystem {
class CFrontEndManager {
public:
    unsigned char                                   _pad00[0x20];     // vtable, MediaPlayerErrorString, ...
    std::stack<CComponent*>                         m_stackScreens;   // +0x20
    std::vector<CComponent*>                        m_vComponents;    // +0x48
    std::map<FRONTEND_SCREEN, CComponent*>          m_mapScreens;     // +0x54
    void ClearComponents();
};

void CFrontEndManager::ClearComponents()
{
    while (!m_stackScreens.empty())
        m_stackScreens.pop();
    for (std::map<FRONTEND_SCREEN, CComponent*>::iterator it = m_mapScreens.begin(); it != m_mapScreens.end(); ++it)
        delete it->second;
    m_mapScreens.clear();
}
}