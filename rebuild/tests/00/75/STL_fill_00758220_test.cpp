// Behaviour test for 0x00758220 std::fill(first, last, x): x assigned to every element of [first, last); the element is std::pair<EBodyLocation, CWoundMorphs::CEntry>.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <string.h>

enum EBodyLocation { BODY_LOCATION_0 };
class CWoundMorphs { public: class CEntry { public: unsigned long W[10]; }; };
namespace std {
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _I, class _T> void __fastcall fill(_I first, _I last, const _T& x);
}
typedef std::pair<EBodyLocation, CWoundMorphs::CEntry> Element;

enum { WORDS = 11 };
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
    std::fill(At(2), At(7), x);
    for (i = 2; i < 7; ++i) if (!Is(At(i), 99)) { printf("FAIL element %d\n", i); return 1; }
    if (!Untouched(0, 2) || !Untouched(7, 12)) { printf("FAIL outside\n"); return 1; }
    std::fill(At(9), At(9), x);
    if (!Untouched(7, 12)) { printf("FAIL empty\n"); return 1; }
    printf("00758220_TEST PASS\n");
    return 0;
}
