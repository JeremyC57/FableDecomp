// Behaviour test for 0x00655E40, std::__copy_backward_ptrs for arrays of CIntelligentPointer<CThing>. It links the row's object.
// It hands the two ends and the place unchanged to std::__copy_backward (0x00655884, here the test's own), with a tag and a null distance pointer, and returns what that returns.
#include <cstdio>

class CThing;
template <class T> class CIntelligentPointer { public: void* Table; T* Item; };
namespace std {
template <class A, class B> struct pair { A first; B second; };
struct random_access_iterator_tag; struct __false_type { };
template <class A, class B> B __fastcall __copy_backward_ptrs(A first, A last, B result, const __false_type& plain);
template <class A, class B, class D> B __fastcall __copy_backward(A first, A last, B result, const random_access_iterator_tag& tag, D* distance);
}
typedef CIntelligentPointer<CThing> Entry;
static int g_calls; static Entry *g_a, *g_b, *g_c; static bool g_tag, g_null;
template <> Entry* __fastcall std::__copy_backward<Entry*, Entry*, int>(Entry* first, Entry* last, Entry* result, const std::random_access_iterator_tag& tag, int* distance)
{
    ++g_calls; g_a = first; g_b = last; g_c = result; g_tag = &tag != 0; g_null = distance == 0;
    return result + (last - first) * 2 + 1;
}
#define CHECK(x) if (!(x)) { std::printf("00655e40_TEST FAIL line %d\n", __LINE__); return 1; }
int main()
{
    static Entry e[20]; std::__false_type plain;
    for (int i = 0; i < 4; ++i) for (int n = 0; n < 4; ++n) for (int to = 0; to < 9; ++to) {
        g_calls = 0; g_tag = g_null = false;
        Entry* end = std::__copy_backward_ptrs<Entry*, Entry*>(e + i, e + i + n, e + to, plain);
        CHECK(end == e + to + 2 * n + 1)
        CHECK(g_calls == 1 && g_a == e + i && g_b == e + i + n && g_c == e + to && g_tag && g_null)
    }
    std::printf("00655e40_TEST PASS\n");
    return 0;
}
