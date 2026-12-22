#define FABLE_RETAIL_DEF_CLASS_BASE
#include "stlport/fable_containers.h"
#include "engine/CDefPointer.h"
#include "engine/CContextSensitivePriorityCompare.h"
#include <cstdio>

// The row's instance of std::__final_insertion_sort is declared only, so the calls below go to the row. Its two callees are defined here and record
// their arguments.
namespace std {
template<class I, class C> void __fastcall __final_insertion_sort(I first, I last, C comp);
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C comp);
template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T*, C comp);
}
class CContextSensitiveItemDef;
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > CElement;
typedef CContextSensitivePriorityCompare CCompare;

static int g_sort_calls = 0;
static int g_aux_calls = 0;
static CElement* g_sort_first = 0;
static CElement* g_sort_last = 0;
static CElement* g_aux_first = 0;
static CElement* g_aux_last = 0;
static CElement* g_aux_tag = (CElement*)1;

namespace std {
template<> void __fastcall __insertion_sort(CElement* first, CElement* last, CCompare)                          // 0x00594B59
{
    g_sort_calls++; g_sort_first = first; g_sort_last = last;
}
template<> void __fastcall __unguarded_insertion_sort_aux(CElement* first, CElement* last, CElement* tag, CCompare)   // 0x00593E10
{
    g_aux_calls++; g_aux_first = first; g_aux_last = last; g_aux_tag = tag;
}
}

int main()
{
    static char buf[64 * 8];
    CElement* e = (CElement*)buf;
    int size_ok = (sizeof(CElement) == 8);

    // 16 elements: one guarded sort over the whole range
    std::__final_insertion_sort(e, e + 16, CCompare());
    int small_ok = (g_sort_calls == 1 && g_aux_calls == 0 && g_sort_first == e && g_sort_last == e + 16);

    // 17 elements: guarded sort of the first 16, unguarded sort of the rest
    g_sort_calls = 0; g_aux_calls = 0;
    std::__final_insertion_sort(e, e + 17, CCompare());
    int big_ok = (g_sort_calls == 1 && g_aux_calls == 1 && g_sort_first == e && g_sort_last == e + 16
                  && g_aux_first == e + 16 && g_aux_last == e + 17 && g_aux_tag == 0);

    if (size_ok && small_ok && big_ok)
        printf("PASS_004711f5_OK\n");
    else
        printf("FAIL_00594c33 size=%d small=%d big=%d\n", size_ok, small_ok, big_ok);
    return 0;
}
