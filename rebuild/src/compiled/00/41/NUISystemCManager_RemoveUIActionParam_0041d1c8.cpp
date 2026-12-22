// NUISystem::CManager::RemoveUIActionParam(NUISystem::CActionParam*) -- body unchanged from the landed source, which already defines the proven leaf (catalog respell only)
// Leaf: ?RemoveUIActionParam@CManager@NUISystem@@UAEXPAVCActionParam@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0041D1C8, thiscall, `ret 4`.
// Identity (agentFAM03 proof, re-verified by agentFAM04): slot 28 of NUISystem::CManager's vtable 0x01230134 (the slot holds this body in 1 vtable(s), owner NUISystem::CManager); the Xbox 360 Test PDB virtual order (third source) aligned on 17 TLC-named slots of that vtable puts RemoveUIActionParam(NUISystem::CActionParam *) at this slot [gap kind GS]; Ego_r/FableWin name set: ?RemoveUIActionParam@CManager@NUISystem@@UAEXPAVCActionParam@2@@Z; `ret` matches the signature.
// Was: NUISystem::CManager::vfunc_28 (rebuild/src/compiled/00/41/CTCBoastingCrowdControl_OnKillCrowd_0041d1c8.cpp).
// NUISystem::CManager::RemoveUIActionParam(CActionParam* param) -- unlink one UI action param from the manager's list
// Retail 0x0041D1C8, 63 bytes: NUISystem::CManager vtable 0x01230134 slot 28. Ego_r.pdb declares
// ?RemoveUIActionParam@CManager@NUISystem@@UAEXPAVCActionParam@2@@Z next to RemoveThingActionParam(long); the
// retail slots are 24 AddThingActionParam (+0x5C list), 25 RemoveThingActionParam (+0x5C, 0x0041D8A8, this
// body's twin over list<long>), 27 AddUIActionParam (+0x60), 28 this, 29 ClearActionParams (clears +0x60 then
// +0x5C). The catalog label "CTCBoastingCrowdControl::OnKillCrowd" is propagated (that class is 0x24 bytes).
// Body (STLport): it = find(UIActionParams.begin(), UIActionParams.end(), param); if (it != end()) erase(it);
//   find   @ 0x0042A2EC -- `iterator __fastcall find(iterator first, iterator last, const T& value)` (ecx = hidden
//            result, edx = &value, the by-value iterators built in their stack slots by the user copy ctor);
//   erase  @ 0x00429AB9 -- `iterator list::erase(iterator)` (unlinks, free()s the node, result by hidden pointer).
// Shape: frame-pointer size TU (`optimize("y",off)` + `("s",on)`, odd address); the found iterator lives in the
// `push ecx` frame word, the discarded erase result is homed in the dead `param` slot ([ebp+8]). That homing
// needs the STLport find / __find instantiations (COMDATs of this TU in retail: find 0x0042A2EC forwards to
// __find 0x004294AC with an input_iterator_tag temporary) as same-TU noinline template bodies that only READ
// the value through its reference; with find declared only, `&param` escapes and the erase result takes its
// own frame word (frame 8 v 4).
// Model: retail offsets (the STLport map Keys is 12 bytes and the lists 4, so the PDB's +0x70/+0x7C lists sit at
// +0x5C/+0x60); engine/CManager.h carries the PDB layout and does not fit, hence the local view.

#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#pragma optimize("y", off)              // after the include (GOTCHAS F519-3)
#pragma optimize("s", on)

namespace NUISystem { class CActionParam; }

template <> std::list<NUISystem::CActionParam*>::iterator std::list<NUISystem::CActionParam*>::erase(iterator position);   // 0x00429AB9, out of line
namespace std {   // STLport 4.6 _algo.h, both kept out of line; the caller sees that they only read `val`
#pragma auto_inline(off)
template <class _InputIter, class _Tp>
__declspec(noinline) _InputIter __fastcall __find(_InputIter __first, _InputIter __last, const _Tp& __val, const input_iterator_tag&)   // 0x004294AC
{
    while (__first != __last && !(*__first == __val))
        ++__first;
    return __first;
}
template <class _InputIter, class _Tp> _InputIter __fastcall find(_InputIter __first, _InputIter __last, const _Tp& __val);   // 0x0042A2EC
template <> __declspec(noinline) inline list<NUISystem::CActionParam*>::iterator __fastcall find(   // the instance in this place, so that it keeps this TU's frame pointer
    list<NUISystem::CActionParam*>::iterator __first, list<NUISystem::CActionParam*>::iterator __last, NUISystem::CActionParam* const& __val)
{
    return __find(__first, __last, __val, bidirectional_iterator_tag());
}
#pragma auto_inline(on)
}

namespace NUISystem
{
    class CManager
    {
    public:
        virtual void RemoveUIActionParam(CActionParam* param);
        unsigned char _members[0x5c - 4];           // +0x04..+0x5B (banks, input, inventories, player)
        std::list<long> ThingActionParams;               // +0x5C
        std::list<CActionParam*> UIActionParams;         // +0x60
    };

    void CManager::RemoveUIActionParam(CActionParam* param)
    {
        std::list<CActionParam*>::iterator it = std::find(UIActionParams.begin(), UIActionParams.end(), param);
        if (it != UIActionParams.end())
            UIActionParams.erase(it);
    }
}
#pragma optimize("y", on)               // the other instances of this TU have no frame pointer in retail
