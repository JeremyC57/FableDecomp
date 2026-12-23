// Behaviour test for 0x00526E40 std::__uninitialized_fill_n(first, n, x, tag): n copies of x in raw storage, returns the end; the element is CThingTypeInfo.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <string.h>

// The string class of the element: declared as retail has it, defined here with a reference count.
static int g_live = 0;                       // references held by all strings
class CCharString {
public:
    CCharString(const CCharString& other);
    ~CCharString();
    const CCharString& operator=(const CCharString& other);
    unsigned long Data;
};
CCharString::CCharString(const CCharString& other) : Data(other.Data) { ++g_live; }
CCharString::~CCharString() { --g_live; }
const CCharString& CCharString::operator=(const CCharString& other) { Data = other.Data; return *this; }
class CThingTypeInfo { public: long DefType; unsigned long ThingTypeFlags; CCharString DefClassType; };
namespace std {
struct __false_type { };
template <class _I, class _S, class _T> _I __fastcall __uninitialized_fill_n(_I first, _S n, const _T& x, const __false_type&);
}
typedef CThingTypeInfo Element;

enum { WORDS = 3 };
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
    if (g_live != 4) { printf("FAIL references %d\n", g_live); return 1; }
    if (std::__uninitialized_fill_n(At(8), 0u, x, tag) != At(8) || !Untouched(7, 12)) { printf("FAIL none\n"); return 1; }
    printf("00526e40_TEST PASS\n");
    return 0;
}
