// NUISystem::CChangingStateComponent::GetState(unsigned long index) -- the component's state record with this index, or null
// Leaf: ?GetState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052CEB0, 44 bytes (`ret 4`).
// Callee: map<unsigned long, CUIState>::find(const unsigned long&) @ 0x0042B402 (manifest
// "CRegion::SetMiniMapRegionExitTextOffsetX" is propagated; the body is the thiscall find front end returning the iterator
// through a hidden pointer, `ret 8`).
// Label: the catalog "NUISystem::CSprite::vfunc_135" is the first vtable (0x0122F5D4 slot 135) listing this body;
// Ego_r.pdb has ?GetState@CChangingStateComponent@NUISystem@@UAEPAVCUIState@2@K@Z and its const twin
// ?GetState@..@UBEPBVCUIState@2@K@Z. VC7.1 lays the two overloads out in reverse declaration order: slot 134 (0x0052CEE0,
// the const find 0x0052D6B0) is the const one, slot 135 this non-const one (HasState, 0x0041C5C0, calls slot 135; the
// non-const GetCurrentState 0x0052CF10 uses the same find as this row).
// Layout: CComponent::States (STLport map<unsigned long, CUIState>, 12 bytes: header, count, comparator) at retail +0x24;
// a tree node keeps the key at +0x10 and the CUIState at +0x14.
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
    virtual CUIState* GetState(unsigned long index);
};

CUIState* CChangingStateComponent::GetState(unsigned long index)
{
    CStateMap::iterator it = States.find(index);
    if (it != States.end())
        return &it->second;
    return 0;
}
}