// std::uninitialized_fill_n<NSpeechGainManager::CDialogueLayerDef*, unsigned int, CDialogueLayerDef>(first, n, x) -- STLport 4.6 _uninitialized.h
// Leaf: ??$uninitialized_fill_n@PAVCDialogueLayerDef@NSpeechGainManager@@IV12@@std@@YIPAVCDialogueLayerDef@NSpeechGainManager@@PAV12@IABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00472E58, size-optimised unit.
// Identity: called by _M_fill_insert 0x00472C2A. Was a function named after its address, on a struct outside the namespace.
#include <new>
#pragma optimize("s", on)
namespace NSpeechGainManager {
class CDialogueLayerDef { public:                          // retail sizeof 0x40, polymorphic
    unsigned long Data[15];                         // +0x04
    CDialogueLayerDef(const CDialogueLayerDef& other);   // 0x004663E7
    virtual ~CDialogueLayerDef();
};
}
namespace std {
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall uninitialized_fill_n(ForwardIter first, Size n, const T& x)
{
    for (; n > 0; --n, ++first)
        new (first) T(x);
    return first;
}
typedef NSpeechGainManager::CDialogueLayerDef _Def;
template _Def* __fastcall uninitialized_fill_n(_Def*, unsigned int, const _Def&);
}
