// Behaviour test for 0x00527BB0 std::__uninitialized_copy(first, last, result, tag): copies [first, last) into raw storage and returns the end; the element is CThingTypeInfo.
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
template <class _I, class _O> _O __fastcall __uninitialized_copy(_I first, _I last, _O result, const __false_type&);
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
    if (std::__uninitialized_copy(At(1), At(4), At(6), tag) != At(9)) { printf("FAIL end\n"); return 1; }
    for (i = 0; i < 3; ++i) if (!Is(At(6 + i), 2 + i)) { printf("FAIL element %d\n", i); return 1; }
    if (!Untouched(0, 6) || !Untouched(9, 12)) { printf("FAIL outside\n"); return 1; }
    if (g_live != 3) { printf("FAIL references %d\n", g_live); return 1; }
    if (std::__uninitialized_copy(At(2), At(2), At(10), tag) != At(10) || !Untouched(9, 12)) { printf("FAIL empty\n"); return 1; }
    printf("00527bb0_TEST PASS\n");
    return 0;
}
