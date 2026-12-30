// Test for 0x0065571A std::uninitialized_fill_n<C2DCoordI*, unsigned int, C2DCoordI>: forwards the three arguments and an empty tag to
// __uninitialized_fill_n and returns its result. The row's object is linked; the callee is defined here.
#include <cstdio>
class C2DCoordI { public: long X, Y; };
namespace std {
struct __false_type { __false_type() { } };
template <class I, class S, class T> I __fastcall __uninitialized_fill_n(I first, S n, const T& x, const __false_type&);
template <class I, class S, class T> I __fastcall uninitialized_fill_n(I first, S n, const T& x);   // the row (linked)
}
static C2DCoordI* g_first; static unsigned int g_n; static const C2DCoordI* g_x; static const void* g_tag; static int g_calls;
namespace std {
template <> C2DCoordI* __fastcall __uninitialized_fill_n(C2DCoordI* first, unsigned int n, const C2DCoordI& x, const __false_type& tag)
{ g_first = first; g_n = n; g_x = &x; g_tag = &tag; ++g_calls; return first + n; }
}
int main()
{
    C2DCoordI a[4]; C2DCoordI value; value.X = 3; value.Y = 4;
    C2DCoordI* end = std::uninitialized_fill_n(&a[0], 3u, value);
    if (g_calls != 1 || g_first != a || g_n != 3 || g_x != &value) { std::printf("BAD_P\n"); return 1; }
    if (g_tag == 0) { std::printf("BAD_LOCAL\n"); return 1; }
    if (end != a + 3) { std::printf("BAD_RESULT\n"); return 1; }
    std::printf("UMOVE_0065571a_OK\n");
    return 0;
}
