// Behaviour test for 0x0059387C std::uninitialized_fill_n(CFadeInFadeOutBase* first, unsigned int n, const CFadeInFadeOutBase& x)
// Links with the row's object: the three arguments and the result go through, and the tag is an object of the caller.
#include <stdio.h>

class CFadeInFadeOutBase { public: int Dummy; };
namespace std {
struct __false_type { __false_type() { } };
template <class _ForwardIter, class _Size, class _Tp> _ForwardIter __fastcall uninitialized_fill_n(_ForwardIter first, _Size n, const _Tp& x);
template <class _ForwardIter, class _Size, class _Tp> _ForwardIter __fastcall __uninitialized_fill_n(_ForwardIter first, _Size n, const _Tp& x, const __false_type&);
}
static int g_calls = 0;
static CFadeInFadeOutBase g_block[8];
static CFadeInFadeOutBase g_x;
namespace std {
template <> CFadeInFadeOutBase* __fastcall __uninitialized_fill_n(CFadeInFadeOutBase* first, unsigned int n, const CFadeInFadeOutBase& x, const __false_type& tag)   // 0x00592FD5
{
    if (first == g_block && n == 5 && &x == &g_x && &tag != 0) ++g_calls;
    return first + n;
}
}

int main()
{
    if (std::uninitialized_fill_n((CFadeInFadeOutBase*)g_block, 5U, (const CFadeInFadeOutBase&)g_x) != g_block + 5 || g_calls != 1) { printf("FAIL\n"); return 1; }
    printf("UMOVE_0059387c_OK\n");
    return 0;
}
