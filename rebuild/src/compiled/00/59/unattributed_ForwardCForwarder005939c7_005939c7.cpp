// Leaf: ?ForwardCopyBackward_005939c7@@YIPAU?$pair@JV?$CDefPointer@$$CBVCContextSensitiveItemDef@@@@@std@@PAU12@00H@Z
#pragma optimize("s",on)
// ForwardCopyBackward_005939c7(first, last, result, unused) -- frame-pointer forwarder to the __fastcall helper @ 0x005930C4 with an empty tag (homed in the dead second slot) and a zero; the second argument is unused
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005939C7, oracle length 21 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebp ; mov ebp,esp ; push 0 ; lea eax,[ebp+0Bh] ; push eax ; push [ebp+8] ; call Helper ; pop ebp ; ret 8
// A two-argument forwarder in a frame-pointer translation unit: the first argument and a zero
// are passed to the __fastcall helper @ 0x005930C4 together with a 1-byte empty tag
// temporary that VC homes in the high byte of the (dead) second argument's slot; the helper's
// result rides through eax. The manifest label (`_Copy_impl<CArray<...>>`) is propagated.
// One of 46 bodies of this shape.
#pragma optimize("y", off)              // frame pointer kept in this TU

class CContextSensitiveItemDef;
template <class T> class CDefPointer;
#include "stlport/fable_containers.h"   // random_access_iterator_tag
namespace std {
template <class _RandomAccessIter, class _BidirectionalIter, class _Distance>
_BidirectionalIter __fastcall __copy_backward(_RandomAccessIter, _RandomAccessIter, _BidirectionalIter, const random_access_iterator_tag&, _Distance*);   // 0x005930C4
}
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> >* TItemPair;
TItemPair __fastcall ForwardCopyBackward_005939c7(TItemPair first, TItemPair last, TItemPair result, int unused)
{
    return std::__copy_backward(first, last, result, std::random_access_iterator_tag(), (int*)0);
}
