// Behaviour test for 0x0040FF80 std::__uninitialized_copy(first, last, result, tag): copies [first, last) into raw storage and returns the end; the element is CActionInputControl.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <string.h>

class CActionInputControl { public: unsigned long W[7]; };
namespace std {
struct __false_type { };
template <class _I, class _O> _O __fastcall __uninitialized_copy(_I first, _I last, _O result, const __false_type&);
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
    if (std::__uninitialized_copy(At(1), At(4), At(6), tag) != At(9)) { printf("FAIL end\n"); return 1; }
    for (i = 0; i < 3; ++i) if (!Is(At(6 + i), 2 + i)) { printf("FAIL element %d\n", i); return 1; }
    if (!Untouched(0, 6) || !Untouched(9, 12)) { printf("FAIL outside\n"); return 1; }
    if (std::__uninitialized_copy(At(2), At(2), At(10), tag) != At(10) || !Untouched(9, 12)) { printf("FAIL empty\n"); return 1; }
    printf("0040ff80_TEST PASS\n");
    return 0;
}
