// Leaf: ??$__insertion_sort@PAU?$pair@MW4EConversationAttitude@@@std@@V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@std@@YIXPAU?$pair@MW4EConversationAttitude@@@0@0V?$CKeyPairCompareLess@MW4EConversationAttitude@@@@@Z
// STLport __insertion_sort<SElement8*, Compare> -- __linear_insert(first, i, T(*i), comp) @ 0x004D0F10 for every element after the first
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004D14A0, oracle length 62 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push ebx ; push ebp ; push esi ; push edi ; mov edi,edx ; mov ebx,ecx ; cmp ebx,edi ; je E ; lea esi,[ebx+0x8] ; cmp esi,edi ; je E ; mov ebp,[comp] ; L: (push comp ; build the 8-byte copy of *i in the argument area) ; mov edx,esi ; mov ecx,ebx ; call __linear_insert ; add esi,0x8 ; cmp esi,edi ; jne L ; E: pop edi ; pop esi ; pop ebp ; pop ebx ; ret 4
// STLport `__insertion_sort(first, last, comp)`: `if (first != last) for (i = first + 1; i != last;
// ++i) __linear_insert(first, i, T(*i), comp);` -- the value travels BY VALUE (copied into the
// argument area) with the 4-byte comparator functor. /Gr TU (`__fastcall`: first in ecx, last in
// edx, comp on the stack). The manifest label (`_Insertion_sort1`) is propagated. One of 9 bodies.
enum EConversationAttitude { };
template <class K, class V> class CKeyPairCompareLess;
namespace std {
template <class _T1, class _T2> struct pair;
template <class _It, class _Tp, class _Cmp> void __fastcall __linear_insert(_It, _It, _Tp, _Cmp);
template <class _It, class _Cmp> void __fastcall __insertion_sort(_It, _It, _Cmp);
}
namespace std { template <> struct pair<float, EConversationAttitude > {
    long m_00;
    long m_04;
    pair(const pair& o) : m_00(o.m_00), m_04(o.m_04) { }   // user copy constructor: the by-value argument is built in the argument area
}; }
typedef std::pair<float, EConversationAttitude > SElement8;

template <> class CKeyPairCompareLess<float, EConversationAttitude > { public:                        // 4-byte comparison functor passed by value
    void* m_context;
};
typedef CKeyPairCompareLess<float, EConversationAttitude > SCompare;


namespace std {
template <> void __fastcall __insertion_sort(SElement8* first, SElement8* last, SCompare comp)
{
    if (first != last)
        for (SElement8* i = first + 1; i != last; ++i)
            std::__linear_insert(first, i, SElement8(*i), comp);
}
}