// Behaviour test for 0x00526FE0 std::__copy_backward(first, last, result, tag, 0): the range ends at result, overlapping ranges included; returns the first element written; the element is CThingTypeInfo.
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
struct random_access_iterator_tag { };
template <class _I, class _O, class _D> _O __fastcall __copy_backward(_I first, _I last, _O result, const random_access_iterator_tag&, _D*);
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
    std::random_access_iterator_tag tag;
    if (std::__copy_backward(At(1), At(6), At(8), tag, (int*)0) != At(3)) { printf("FAIL start\n"); return 1; }
    for (i = 0; i < 5; ++i) if (!Is(At(3 + i), 2 + i)) { printf("FAIL element %d\n", i); return 1; }
    if (!Untouched(0, 3) || !Untouched(8, 12)) { printf("FAIL outside\n"); return 1; }
    if (std::__copy_backward(At(9), At(9), At(11), tag, (int*)0) != At(11) || !Untouched(8, 12)) { printf("FAIL empty\n"); return 1; }
    if (g_live != 0) { printf("FAIL references %d\n", g_live); return 1; }
    printf("00526fe0_TEST PASS\n");
    return 0;
}
