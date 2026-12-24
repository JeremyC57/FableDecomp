// std::__final_insertion_sort of pair<unsigned long, CCountedPointer<CFaction> > -- insertion sort of the first 16, unguarded insertion sort of the rest
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BAF40, oracle length 80 bytes.
// Leaf: ??$__final_insertion_sort@PAU?$pair@KV?$CCountedPointer@VCFaction@@@@@std@@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@std@@YIXPAU?$pair@KV?$CCountedPointer@VCFaction@@@@@0@0V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@Z
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,edx ; sub edx,ecx ; (divide by 12) ; cmp eax,10h ; jle S ; push ebx ; mov ebx,[comp] ; push edi ; lea edi,[ecx+0xc0] ; push ebx ; mov edx,edi ; call __insertion_sort ; push ebx ; push 0 ; mov edx,esi ; mov ecx,edi ; call __unguarded_insertion_sort_aux ; pop edi ; pop ebx ; pop esi ; ret 4 ; S: mov edx,[comp] ; push edx ; mov edx,esi ; call __insertion_sort ; pop esi ; ret 4
// SGI-STL `__final_insertion_sort(first, last, comp)`: ranges longer than __stl_threshold (16)
// get `__insertion_sort(first, first + 16, comp)` @ 0x006BAD60 followed by
// `__unguarded_insertion_sort_aux(first + 16, last, (T*)0, comp)` @ 0x006B9ED0; shorter
// ones a single `__insertion_sort`. The comparator is a 4-byte functor passed by value. /Gr TU
// (__fastcall: first in ecx, last in edx, comp on the stack).
class CFaction; template <class T> class CCountedPointer;
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Cmp> void __fastcall __insertion_sort(_It, _It, _Cmp);
template <class _It, class _Tp, class _Cmp> void __fastcall __unguarded_insertion_sort_aux(_It, _It, _Tp*, _Cmp);
template <class _It, class _Cmp> void __fastcall __final_insertion_sort(_It, _It, _Cmp);
}
namespace std { template <> struct pair<unsigned long, CCountedPointer<CFaction> > {
    unsigned char _body[0xc];
}; }
typedef std::pair<unsigned long, CCountedPointer<CFaction> > SElement12;

template <> class CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> > { public:                        // 4-byte comparison functor passed by value
    void* m_context;
};
typedef CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> > SCompare;


namespace std {
template <> void __fastcall __final_insertion_sort(SElement12* first, SElement12* last, SCompare comp)
{
    if (last - first > 16) {
        std::__insertion_sort(first, first + 16, comp);
        std::__unguarded_insertion_sort_aux(first + 16, last, (SElement12*)0, comp);
    }
    else
        std::__insertion_sort(first, last, comp);
}
}
