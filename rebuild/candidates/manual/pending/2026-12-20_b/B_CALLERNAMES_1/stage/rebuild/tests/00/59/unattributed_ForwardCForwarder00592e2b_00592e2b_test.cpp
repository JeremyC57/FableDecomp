// Behaviour test for 0x00592E2B std::__copy_backward_ptrs(CFadeInFadeOutBase* first, CFadeInFadeOutBase* last, CFadeInFadeOutBase* result, const __false_type&)
// Links with the row's object: first, last and result go through with a zero distance pointer, and the callee's result comes back.
#include <stdio.h>

class CFadeInFadeOutBase { public: int Dummy; };
namespace std {
struct __false_type { __false_type() { } };
struct random_access_iterator_tag { random_access_iterator_tag() { } };
template <class _It1, class _It2> _It2 __fastcall __copy_backward_ptrs(_It1 first, _It1 last, _It2 result, const __false_type&);
template <class _It1, class _It2, class _Distance> _It2 __fastcall __copy_backward(_It1 first, _It1 last, _It2 result, const random_access_iterator_tag&, _Distance*);
}
static int g_calls = 0;
static CFadeInFadeOutBase g_block[8];
namespace std {
template <> CFadeInFadeOutBase* __fastcall __copy_backward(CFadeInFadeOutBase* first, CFadeInFadeOutBase* last, CFadeInFadeOutBase* result, const random_access_iterator_tag& tag, int* distance)   // 0x005927AB
{
    if (first == g_block + 1 && last == g_block + 4 && result == g_block + 7 && &tag != 0 && distance == 0) ++g_calls;
    return result - (last - first);
}
}

int main()
{
    CFadeInFadeOutBase* first = g_block + 1;
    if (std::__copy_backward_ptrs(first, first + 3, first + 6, std::__false_type()) != g_block + 4 || g_calls != 1) { printf("FAIL\n"); return 1; }
    printf("00592e2b_TEST PASS\n");
    return 0;
}
