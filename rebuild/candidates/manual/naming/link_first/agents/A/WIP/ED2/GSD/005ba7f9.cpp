// std::find<EClothingSuitPart*, EClothingSuitPart>(first, last, const value&) -- STLport 4.6 _algobase.h find: forward to __find (0x005BA30D).
// Leaf: ??$find@PAW4EClothingSuitPart@@W41@@std@@YIPAW4EClothingSuitPart@@PAW41@0ABW41@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA7F9, 19 bytes, __fastcall COMDAT, `ret 4`. Caller CTCInventoryClothing::AddClothingToThing 0x005B43A2.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_FIND
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
enum EClothingSuitPart { };                      // Ego_r.pdb (enumerators not needed)

namespace std {
template <class _RandomAccessIter, class _Tp>
_RandomAccessIter FABLE_FASTCALL __find(_RandomAccessIter __first, _RandomAccessIter __last, const _Tp& __val,
                                        const random_access_iterator_tag&);   // 0x005BA30D (out of line)
template <class _InputIter, class _Tp>
_InputIter FABLE_FASTCALL find(_InputIter __first, _InputIter __last, const _Tp& __val)
{
    return __find(__first, __last, __val, random_access_iterator_tag());
}
}
template EClothingSuitPart* FABLE_FASTCALL std::find<EClothingSuitPart*, EClothingSuitPart>(EClothingSuitPart*, EClothingSuitPart*, const EClothingSuitPart&);
