// public: void __thiscall std::vector<CHeroMarriageInfo, std::allocator<CHeroMarriageInfo>>::push_back(CHeroMarriageInfo const &)
// Leaf: ?push_back@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXABVCHeroMarriageInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00580500.
// Name: as in the PDB name sets; the class is the one of the shared header.
#pragma optimize("s",on)
// Leaf: ?push_back@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXABVCHeroMarriageInfo@@@Z
// CRetailVector_CHeroMarriageInfo::push_back(const CHeroMarriageInfo*) -- placement-copy at `last` when there is room (24-byte elements, copy ctor @ 0x0057A3A2), else _M_insert_overflow @ 0x0058044A
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00580500, oracle length 56 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; mov ecx,[esi+4] ; cmp ecx,[esi+8] ; je G ; test ecx,ecx ; je S ; mov eax,[esp+8] ; push eax ; call CHeroMarriageInfo::CHeroMarriageInfo(const CHeroMarriageInfo&) ; S: add dword ptr [esi+4],0x18 ; pop esi ; ret 4 ; G: mov eax,[esp+8] ; push 1 ; push 1 ; lea edx,[esp+10h] ; push edx ; push eax ; push ecx ; mov ecx,esi ; call _M_insert_overflow ; pop esi ; ret 4
// Retail vector push_back for 24-byte elements {first, last, end}: with spare capacity the element
// is copy-constructed in place at `last` (placement new, hence the null test) through the
// out-of-line copy constructor @ 0x0057A3A2 and `last` advances; when full, the reallocating
// insert @ 0x0058044A is called for one element with `noTail` set. Its third argument is a
// const reference to an empty tag object (Dinkumware-style iterator category): the compiler homes
// that 1-byte temporary in this function's dead argument slot, which is the address retail pushes.
// The element type is named from the copy constructor's label when unique. One of 12 bodies.
#include <new>

class CHeroMarriageInfo { public:
    unsigned char _body[0x18];
    CHeroMarriageInfo(const CHeroMarriageInfo& other);           // 0x0057A3A2
};

namespace std { struct __false_type { __false_type() { } }; }   // user constructor: no zero-initialisation of the 1-byte temporary                 // empty iterator-category tag: its 1-byte temporary lives in a dead stack slot

namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
public:
    T* first;
    T* last;
    T* end;
protected:
    void _M_insert_overflow(T* where, const T& value, const __false_type& tag, unsigned int count, bool noTail);   // 0x0058044A
public:
    void push_back(const T& value);
};

template <class T, class A> void vector<T, A>::push_back(const T& value)
{
    if (last != end) {
        new (last) T(value);
        ++last;
    }
    else
        _M_insert_overflow(last, value, __false_type(), 1, true);
}
template void vector<CHeroMarriageInfo>::push_back(const CHeroMarriageInfo&);
}
