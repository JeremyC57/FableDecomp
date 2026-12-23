// Behaviour test for 0x0040EAC0 std::__uninitialized_fill_n(first, n, x, tag): n copies of x in raw storage, returns the end; the element is CActionInputControl.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <string.h>

class CActionInputControl { public: unsigned long W[7]; };
namespace std {
struct __false_type { };
template <class _I, class _S, class _T> _I __fastcall __uninitialized_fill_n(_I first, _S n, const _T& x, const __false_type&);
}
typedef CActionInputControl Element;

enum { WORDS = 7 };
static unsigned long g_block[12 * WORDS];
static Element* At(int i) { return (Element*)g_block + i; }
static void Fill(Element* p, unsigned int v)      // every word of an element depends on v
{
    for (int i = 0; i < WORDS; ++i) ((unsigned long*)p)[i] = v * 16 + i;
}
static bool Is(const Element* p, unsigned int v)
{
    for (int i = 0; i < WORDS; ++i) if (((const unsigned long*)p)[i] != v * 16 + i) return false;
    return true;
}
// elements 1 .. 12
static void Reset() { for (int i = 0; i < 12; ++i) Fill(At(i), i + 1); }
static bool Untouched(int from, int to) { for (int i = from; i < to; ++i) if (!Is(At(i), i + 1)) return false; return true; }

int main()
{
    int i;
    static unsigned long one[WORDS];
    const Element& x = *(const Element*)one;
    Fill((Element*)one, 99);
    Reset();
    std::__false_type tag;
    if (std::__uninitialized_fill_n(At(3), 4u, x, tag) != At(7)) { printf("FAIL end\n"); return 1; }
    for (i = 3; i < 7; ++i) if (!Is(At(i), 99)) { printf("FAIL element %d\n", i); return 1; }
    if (!Untouched(0, 3) || !Untouched(7, 12)) { printf("FAIL outside\n"); return 1; }
    if (std::__uninitialized_fill_n(At(8), 0u, x, tag) != At(8) || !Untouched(7, 12)) { printf("FAIL none\n"); return 1; }
    printf("0040eac0_TEST PASS\n");
    return 0;
}
