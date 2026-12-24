// Behaviour test for 0x005F9A29: std::uninitialized_fill_n over pair<long, CDefPointer<const CHeroAbilityDef> > forwards to __uninitialized_fill_n with a __false_type tag.
// Links the row's object; the test defines the callee __uninitialized_fill_n and checks the four arguments and the returned pointer.
#include <cstdio>
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefPointer.h"
class CHeroAbilityDef;
namespace std {
struct __false_type { __false_type() { } };
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall __uninitialized_fill_n(ForwardIter first, Size n, const T& x, const __false_type&);
template <class ForwardIter, class Size, class T>
ForwardIter __fastcall uninitialized_fill_n(ForwardIter first, Size n, const T& x);
}
typedef std::pair<long, CDefPointer<const CHeroAbilityDef> > TElement;
static TElement* g_first = 0;
static unsigned int g_count = 0;
static const TElement* g_value = 0;
static const void* g_tag = 0;
static int g_calls = 0;
namespace std {
template <>
TElement* __fastcall __uninitialized_fill_n(TElement* first, unsigned int n, const TElement& x, const __false_type& tag)
{
    ++g_calls;
    g_first = first; g_count = n; g_value = &x; g_tag = &tag;
    return (TElement*)((char*)first + 0x40);
}
}
int main()
{
    static long memory[64];
    TElement* first = (TElement*)&memory[4];
    const TElement& value = *(const TElement*)&memory[40];
    TElement* end = std::uninitialized_fill_n(first, 7u, value);
    if (g_calls != 1) { std::printf("BAD_CALLS\n"); return 1; }
    if (g_first != first || g_count != 7) { std::printf("BAD_RANGE\n"); return 1; }
    if (g_value != &value) { std::printf("BAD_VALUE\n"); return 1; }
    if (g_tag == 0 || g_tag == (const void*)&value) { std::printf("BAD_TAG\n"); return 1; }
    if (end != (TElement*)((char*)first + 0x40)) { std::printf("BAD_RESULT\n"); return 1; }
    std::printf("UMOVE_005f9a29_OK\n");
    return 0;
}
