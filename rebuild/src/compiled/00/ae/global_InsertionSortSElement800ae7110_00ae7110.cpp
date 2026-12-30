// Leaf: ??$__insertion_sort@PAU?$pair@JK@std@@U?$less@U?$pair@JK@std@@@2@@std@@YIXPAU?$pair@JK@0@0U?$less@U?$pair@JK@std@@@0@@Z
// STLport __insertion_sort<SElement8*, Compare> -- __linear_insert(first, i, T(*i), comp) @ 0x00AE6760 for every element after the first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AE7110, oracle length 62 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; push edi ; mov edi,edx ; mov ebx,ecx ; cmp ebx,edi ; je E ; lea esi,[ebx+0x8] ; cmp esi,edi ; je E ; mov ebp,[comp] ; L: (push comp ; build the 8-byte copy of *i in the argument area) ; mov edx,esi ; mov ecx,ebx ; call __linear_insert ; add esi,0x8 ; cmp esi,edi ; jne L ; E: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// STLport `__insertion_sort(first, last, comp)`: `if (first != last) for (i = first + 1; i != last;
// ++i) __linear_insert(first, i, T(*i), comp);` -- the value travels BY VALUE (copied into the
// argument area) with the 4-byte comparator functor. /Gr TU (`__fastcall`: first in ecx, last in
// edx, comp on the stack). The manifest label (`_Insertion_sort1`) is propagated. One of 9 bodies.
namespace std { template <class, class> struct pair; template <> struct pair<long, unsigned long> {
    long m_00;
    long m_04;
    pair(const pair& o) : m_00(o.m_00), m_04(o.m_04) { }   // user copy constructor: the by-value argument is built in the argument area
}; } typedef std::pair<long, unsigned long> SElement8;

namespace std { template <class> struct less; template <> struct less<struct std::pair<long, unsigned long> > {                        // 4-byte comparison functor passed by value
    void* m_context;
}; } typedef std::less<struct std::pair<long, unsigned long> > SCompare;

namespace std { template <class _A0, class _A1, class _A2> void __fastcall __linear_insert(_A0, _A0, _A1, _A2); }   // 0x00AE6760

namespace std { template <class _A0, class _A1> void __fastcall __insertion_sort(_A0, _A0, _A1); }
template <> void __fastcall std::__insertion_sort<struct std::pair<long, unsigned long> *, struct std::less<struct std::pair<long, unsigned long> > >(struct std::pair<long, unsigned long> * first, struct std::pair<long, unsigned long> * last, struct std::less<struct std::pair<long, unsigned long> > comp)
{
    if (first != last)
        for (SElement8* i = first + 1; i != last; ++i)
            std::__linear_insert<struct std::pair<long, unsigned long> *, struct std::pair<long, unsigned long>, struct std::less<struct std::pair<long, unsigned long> > >(first, i, SElement8(*i), comp);
}