// Behaviour test for 0x005939C7 ForwardCopyBackward_005939c7(first, last, result, unused)
// Links with the row's object: first, last and result go through with a zero distance pointer; the fourth argument is not used.
#include <stdio.h>

class CContextSensitiveItemDef;
template <class T> class CDefPointer { public: T* Data; };
namespace std {
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class T1, class T2> struct pair { T1 first; T2 second; };
template <class _It1, class _It2, class _Distance> _It2 __fastcall __copy_backward(_It1 first, _It1 last, _It2 result, const random_access_iterator_tag&, _Distance*);
}
typedef std::pair<long, CDefPointer<const CContextSensitiveItemDef> > Item;
typedef Item* TItemPair;
TItemPair __fastcall ForwardCopyBackward_005939c7(TItemPair first, TItemPair last, TItemPair result, int unused);
static int g_calls = 0;
static Item g_block[8];
namespace std {
template <> TItemPair __fastcall __copy_backward(TItemPair first, TItemPair last, TItemPair result, const random_access_iterator_tag& tag, int* distance)   // 0x005930C4
{
    if (first == g_block + 1 && last == g_block + 4 && result == g_block + 7 && &tag != 0 && distance == 0) ++g_calls;
    return result - (last - first);
}
}

int main()
{
    if (ForwardCopyBackward_005939c7(g_block + 1, g_block + 4, g_block + 7, 0x1234) != g_block + 4 || g_calls != 1) { printf("FAIL\n"); return 1; }
    printf("005939c7_TEST PASS\n");
    return 0;
}
