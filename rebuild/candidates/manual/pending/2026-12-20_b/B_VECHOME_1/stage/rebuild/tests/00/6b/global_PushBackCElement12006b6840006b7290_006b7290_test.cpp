// Behaviour test for 0x006B7290 CArray<NEnvironmentInternal::CEnvironmentThemePriorityStack>::push_back(x): a copy at the end, inside the spare room and through growth.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace NEnvironmentInternal {
class CEnvironmentThemePriorityStack { public: void* Entries[3]; CEnvironmentThemePriorityStack(const CEnvironmentThemePriorityStack& other); };
}
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
};
}
template <class T> class CArray : public std::vector<T> { public: void push_back(const T& x); };
typedef NEnvironmentInternal::CEnvironmentThemePriorityStack Element;
static int g_copies = 0;
static int g_destroyed = 0;
// The two landed functions it calls: the element's copy constructor 0x006B6840 and __destroy_aux 0x006B6F50.
NEnvironmentInternal::CEnvironmentThemePriorityStack::CEnvironmentThemePriorityStack(const CEnvironmentThemePriorityStack& other) { ++g_copies; for (int i = 0; i < 3; ++i) Entries[i] = other.Entries[i]; }
namespace std {
template <class _It> void __fastcall __destroy_aux(_It first, _It last, const __false_type&);
template <> void __fastcall __destroy_aux(Element* first, Element* last, const __false_type&) { g_destroyed += last - first; }
}
static void Fill(Element* p, unsigned int v) { for (int i = 0; i < 3; ++i) p->Entries[i] = (void*)(v * 16 + i); }
static bool Is(const Element* p, unsigned int v) { for (int i = 0; i < 3; ++i) if (p->Entries[i] != (void*)(v * 16 + i)) return false; return true; }

int main()
{
    Element* block = (Element*)calloc(2, sizeof(Element));
    CArray<Element> v;
    Element* one = (Element*)calloc(1, sizeof(Element));
    v._M_start = v._M_finish = block;
    v._M_end_of_storage = block + 2;
    Fill(one, 5);
    v.push_back(*one);
    Fill(one, 6);
    v.push_back(*one);
    if (v._M_start != block || v._M_finish != block + 2 || !Is(block, 5) || !Is(block + 1, 6) || g_copies != 2) { printf("FAIL spare room\n"); return 1; }
    Fill(one, 7);
    v.push_back(*one);
    if (v._M_finish - v._M_start != 3 || v._M_end_of_storage - v._M_start != 4 || g_copies != 5 || g_destroyed != 2) { printf("FAIL growth\n"); return 1; }
    for (int i = 0; i < 3; ++i) if (!Is(v._M_start + i, i + 5)) { printf("FAIL element %d\n", i); return 1; }
    printf("006b7290_TEST PASS\n");
    return 0;
}
