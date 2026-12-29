// NUISystem::CSwappingStateComponent::Update(float deltaTime) -- the changing-state update, then cycle the swap states: after a state change remember when a swap state was entered; when settled in a swap state whose dwell time has run out, change to the next swap state (or a random different one) and restart the dwell clock
// Leaf: ?Update@CSwappingStateComponent@NUISystem@@UAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00547380, 311 bytes (+ int3 padding), `ret 4`. Slot 1 of the primary vtable
//   0x012485AC (rtti-vtables.tsv); Ego_r.pdb ?Update@CSwappingStateComponent@NUISystem@@UAEXM@Z.
// Callees: NUISystem::CChangingStateComponent::Update(float) @ 0x0052C7E0 (qualified), the virtual slots 137 (+0x224)
//   ChangedStateLastUpdate @ 0x0041C5E0, 142 (+0x238) IsRandomSwap @ 0x00547970 (FlagsSetTwo bit 3) and 48 (+0xC0)
//   ChangeState(unsigned long) @ 0x0052CF40, the STLport `__find_if(first, last, pred, const random_access_iterator_tag&)`
//   instance @ 0x00547790 (__fastcall; manifest "std::find_int_array"; the tag temporary homed in the dead deltaTime
//   slot) and GFRandomNoRepeat @ 0x005472A0 (landed, __fastcall).
// Layout: CChangingStateComponent as the landed InternalChanged 0x0052C780 (CurrentState +0x144, TargetState +0x148)
//   and the component clock at +0x30; CSwappingStateComponent (retail) SwappingStates +0x15C (the STLport vector of
//   (state, dwell time) pairs, as the landed GetDataFromDef 0x00547500), LastSwapTime +0x168 and Seed +0x16C (Ego_r.pdb names).
// Shape: the pair predicate is a 4-byte functor holding the state (pushed by value; the out-of-line __find_if
//   compares `[eax]` with it); the dwell test is `Time - LastSwapTime >= dwell` (`test ah,1 ; jne` to the exit);
//   the next index is `index < size() - 1 ? index + 1 : 0` (unsigned, `jae`); the empty iterator tag needs a
//   user default constructor (else its temporary is zero-filled, `mov byte ptr [esp+14h],0`).
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_OVERRIDES
#define FABLE_RETAIL_CSWAPPINGSTATECOMPONENT_MEMBERS
#include "stlport/fable_containers.h"
#include "engine/NUISystem_CSwappingStateComponent.h"

namespace std {
template <class _RandomAccessIter, class _Predicate>
_RandomAccessIter __fastcall __find_if(_RandomAccessIter __first, _RandomAccessIter __last, _Predicate __pred,
                                       const random_access_iterator_tag&);     // 0x00547790

template <class _InputIter, class _Predicate>
inline _InputIter find_if(_InputIter __first, _InputIter __last, _Predicate __pred)
{
    return __find_if(__first, __last, __pred, random_access_iterator_tag());
}

} // namespace std

class CIsStateSwapping {                               // Ego_r.pdb, 4 bytes, by value
public:
    explicit CIsStateSwapping(unsigned long index) : Index(index) {}
    bool operator()(const std::pair<unsigned long, float>& entry) const { return entry.first == Index; }
    unsigned long Index;
};

unsigned long __fastcall GFRandomNoRepeat(unsigned long range, unsigned long previous, unsigned long* seed);   // 0x005472A0

namespace NUISystem {

void CSwappingStateComponent::Update(float deltaTime)
{
    CChangingStateComponent::Update(deltaTime);
    if (ChangedStateLastUpdate()) {
        for (unsigned long i = 0; i < SwappingStates.size(); ++i) {
            if (SwappingStates[i].first == CurrentState) {
                LastSwapTime = Time;
                return;
            }
        }
    } else if (TargetState == CurrentState) {
        std::vector<std::pair<unsigned long, float> >::iterator it = std::find_if(SwappingStates.begin(), SwappingStates.end(), CIsStateSwapping(TargetState));
        if (it != SwappingStates.end() && Time - LastSwapTime >= it->second) {
            unsigned long next;
            if (IsRandomSwap() && !SwappingStates.empty())
                next = GFRandomNoRepeat(SwappingStates.size(), TargetState, &Seed);
            else {
                unsigned long index = it - SwappingStates.begin();
                next = index < SwappingStates.size() - 1 ? index + 1 : 0;
            }
            ChangeState(SwappingStates[next].first);
            LastSwapTime = Time;
        }
    }
}
}
