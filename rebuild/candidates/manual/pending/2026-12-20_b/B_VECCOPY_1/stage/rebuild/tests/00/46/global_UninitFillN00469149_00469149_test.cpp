// Behaviour test for 0x00469149 std::uninitialized_fill_n(first, n, x): n copies of x in raw storage, returns the end; the element is CRGBColour.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <string.h>

class CRGBColour { public: unsigned long W[1]; };
namespace std {
template <class _I, class _S, class _T> _I __fastcall uninitialized_fill_n(_I first, _S n, const _T& x);
}
typedef CRGBColour Element;

// The landed std::_Construct 0x0045BB8F; it counts here.
static int g_copies = 0;
namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* p, const _T2& value);
template <> void __fastcall _Construct(CRGBColour* p, const CRGBColour& value) { ++g_copies; *p = value; }
}

enum { WORDS = 1 };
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
    if (std::uninitialized_fill_n(At(3), 4u, x) != At(7)) { printf("FAIL end\n"); return 1; }
    for (i = 3; i < 7; ++i) if (!Is(At(i), 99)) { printf("FAIL element %d\n", i); return 1; }
    if (!Untouched(0, 3) || !Untouched(7, 12)) { printf("FAIL outside\n"); return 1; }
    if (g_copies != 4) { printf("FAIL copies %d\n", g_copies); return 1; }
    if (std::uninitialized_fill_n(At(8), 0u, x) != At(8) || !Untouched(7, 12)) { printf("FAIL none\n"); return 1; }
    printf("00469149_TEST PASS\n");
    return 0;
}
