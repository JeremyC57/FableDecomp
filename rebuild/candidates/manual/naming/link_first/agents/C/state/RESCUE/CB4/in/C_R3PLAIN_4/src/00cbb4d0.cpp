// void __fastcall std::__adjust_heap<struct std::pair<class CCharString, class CCountedPointer<class CEntityScriptBindingBase>> *, int, struct std::pair<class CCharString, class CCountedPointer<class CEntityScriptBindingBase>>, class CCompareString<class CCountedPointer<class CEntityScriptBindingBase>>>(struct std::pair<class CCharString, class CCountedPointer<class CEntityScriptBindingBase>> *, int, int, struct std::pair<class CCharString, class CCountedPointer<class CEntityScriptBindingBase>>, class CCompareString<class CCountedPointer<class CEntityScriptBindingBase>>)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBB4D0.
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ??$__adjust_heap@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@HU12@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@HHU10@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@Z
// Layout: SGI heap iterator stride and by-value element/comparator sizes are taken from oracle indexed accesses and ret cleanup.
#include "rebuild_abi.h"
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CEntityScriptBindingBase;
#include "stlport/fable_containers.h"
template <class V> class CCompareString {                  // empty, passed by value (4-byte slot)
public:
    bool operator()(const std::pair<CCharString, V>& a, const std::pair<CCharString, V>& b) const { return a.first.FastCompare(b.first); }
};
typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > CBindingPair;   // 12 bytes
typedef CCompareString<CCountedPointer<CEntityScriptBindingBase> > CBindingLess;
namespace std {
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __push_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __topIndex, _Tp __val, _Compare __comp);   // 0x00CBAC70
template <class _RandomAccessIterator, class _Distance, class _Tp, class _Compare>
void __fastcall __adjust_heap(_RandomAccessIterator __first, _Distance __holeIndex, _Distance __len, _Tp __val, _Compare __comp)
{
    _Distance __topIndex = __holeIndex;
    _Distance __secondChild = 2 * __holeIndex + 2;
    while (__secondChild < __len) {
        if (__comp(*(__first + __secondChild), *(__first + (__secondChild - 1))))
            __secondChild--;
        *(__first + __holeIndex) = *(__first + __secondChild);
        __holeIndex = __secondChild;
        __secondChild = 2 * (__secondChild + 1);
    }
    if (__secondChild == __len) {
        *(__first + __holeIndex) = *(__first + (__secondChild - 1));
        __holeIndex = __secondChild - 1;
    }
    __push_heap(__first, __holeIndex, __topIndex, __val, __comp);
}
template void __fastcall __adjust_heap(CBindingPair*, int, int, CBindingPair, CBindingLess);
}
