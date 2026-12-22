// NUISystem::CChangingStateComponent::GetCurrentState() -- the state record of the current state index, or null
// Leaf: ?GetCurrentState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052CF10, 44 bytes (plain `ret`).
// Callee: map<unsigned long, CUIState>::find(const unsigned long&) @ 0x0042B402 (manifest
// "CRegion::SetMiniMapRegionExitTextOffsetX" is propagated; the body is the thiscall find front end returning the iterator
// through a hidden pointer, `ret 8`).
// Label: the catalog "NUISystem::CSprite::vfunc_50" is the first vtable (0x0122F5D4 slot 50) listing this body;
// Ego_r.pdb names ?GetCurrentState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@XZ. It is GetState(CurrentState)
// with the map lookup inlined (the same non-const find as GetState slot 135, 0x0052CEB0).
// Layout: CComponent::States (STLport map<unsigned long, CUIState>, 12 bytes: header, count, comparator) at retail +0x24;
// a tree node keeps the key at +0x10 and the CUIState at +0x14.
// CurrentState is the retail CChangingStateComponent +0x144 (landed 0x0052C8B0 layout); its address is the key reference.
// Shape: the map's address kept in esi across the call, the iterator returned into the dead `push ecx` slot, `end()`
// (the header) read after the call, `&it->second` = node + 0x14; the found
// arm written first (`if (it != end()) return &it->second; return 0;`) keeps retail's block order.
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_map.h"
#include "engine/NUISystem_CUIState.h"
typedef std::pair<const unsigned long, NUISystem::CUIState> CStateEntry;
typedef std::_Rb_tree<unsigned long, CStateEntry, std::_Select1st<CStateEntry>, std::less<unsigned long>, std::allocator<CStateEntry> > CStateTree;
template <> CStateTree::iterator CStateTree::find(const unsigned long&);               // 0x0042B402
namespace NUISystem {
// Ego_r.pdb: map<unsigned long, CUIState>. Its tree is named here: map::find 0x0042B6DC is another retail body and must not be emitted from this file.
typedef CStateTree CStateMap;

class CChangingStateComponent {
public:
    virtual void v000();
    unsigned char _pad04[0x24 - 4];
    CStateMap States;                             // +0x24
    unsigned char _pad30[0x144 - 0x30];
    unsigned long CurrentState;                   // +0x144
    virtual CUIState* GetCurrentState();
};

CUIState* CChangingStateComponent::GetCurrentState()
{
    CStateMap::iterator it = States.find(CurrentState);
    if (it != States.end())
        return &it->second;
    return 0;
}
}