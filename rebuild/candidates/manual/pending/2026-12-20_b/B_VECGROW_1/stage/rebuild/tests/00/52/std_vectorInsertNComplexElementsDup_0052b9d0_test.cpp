// Behaviour test for 0x0052B9D0 std::vector<CThingTypeInfo>::_M_fill_insert(position, n, x): both branches inside the spare room, nothing for n == 0, x inside the vector, and the hand-over to _M_insert_overflow when there is no room.
// Links with the row's object: the member under test is declared only.
#include <stdio.h>
#include <stdlib.h>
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
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    void _M_fill_insert(_Tp* position, unsigned int n, const _Tp& x);
protected:
    void _M_insert_overflow(_Tp* position, const _Tp& x, const __false_type&, unsigned int n, bool atEnd);
};
}
typedef CThingTypeInfo Element;

enum { WORDS = 3 };
static void Fill(Element* p, unsigned int v)      // every word of an element depends on v
{
    for (int i = 0; i < WORDS; ++i) ((unsigned long*)p)[i] = (unsigned long)(v * 16 + i);
}
static bool Is(const Element* p, unsigned int v)
{
    for (int i = 0; i < WORDS; ++i) if (((const unsigned long*)p)[i] != (unsigned long)(v * 16 + i)) return false;
    return true;
}

// The landed growth path it calls; it only records the call here.
static int g_overflows = 0;
static Element* g_position;
static unsigned int g_n;
static bool g_atEnd;
namespace std {
template <> void vector<Element, allocator<Element> >::_M_insert_overflow(Element* position, const Element& x, const __false_type&, unsigned int n, bool atEnd)
{
    if (Is(&x, 99)) ++g_overflows;
    g_position = position; g_n = n; g_atEnd = atEnd;
}
}

// size elements 1, 2, 3 .. in a block for twelve, then n copies of 99 (or of element inside) before element pos
static bool Run(int size, int pos, unsigned int n, int inside)
{
    static unsigned long block[12 * WORDS];
    unsigned long one[WORDS];
    std::vector<Element> v;
    int i;
    memset(block, 0xEE, sizeof(block));
    v._M_start = (Element*)block;
    v._M_finish = v._M_start + size;
    v._M_end_of_storage = v._M_start + 12;
    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);
    Fill((Element*)one, 99);
    g_live = size;
    v._M_fill_insert(v._M_start + pos, n, inside >= 0 ? v._M_start[inside] : *(Element*)one);
    const int total = size + (int)n;
    const int value = inside >= 0 ? inside + 1 : 99;
    if (v._M_start != (Element*)block || v._M_finish - v._M_start != total || v._M_end_of_storage - v._M_start != 12) return false;
    if (g_live != total) return false;               // one string per element, the copy of x is gone
    for (i = 0; i < total; ++i)
        if (!Is(v._M_start + i, i < pos ? i + 1 : i < pos + (int)n ? value : i - (int)n + 1)) return false;
    for (i = total * WORDS; i < 12 * WORDS; ++i) if (block[i] != 0xEEEEEEEE) return false;
    return g_overflows == 0;
}

int main()
{
    if (!Run(5, 2, 0, -1)) { printf("FAIL none\n"); return 1; }
    if (!Run(6, 1, 2, -1)) { printf("FAIL long tail\n"); return 1; }
    if (!Run(5, 3, 2, -1)) { printf("FAIL equal tail\n"); return 1; }
    if (!Run(5, 4, 4, -1)) { printf("FAIL short tail\n"); return 1; }
    if (!Run(5, 5, 3, -1)) { printf("FAIL at the end\n"); return 1; }
    if (!Run(6, 1, 2, 3)) { printf("FAIL x inside\n"); return 1; }
    if (!Run(9, 0, 3, -1)) { printf("FAIL exact room\n"); return 1; }

    static unsigned long full[3 * WORDS], one[WORDS];
    std::vector<Element> v;
    v._M_start = (Element*)full;
    v._M_finish = v._M_start + 2;
    v._M_end_of_storage = v._M_start + 3;
    Fill((Element*)one, 99);
    v._M_fill_insert(v._M_start + 1, 2, *(Element*)one);
    if (g_overflows != 1 || g_position != v._M_start + 1 || g_n != 2 || g_atEnd || v._M_finish != v._M_start + 2) { printf("FAIL no room\n"); return 1; }
    printf("0052b9d0_TEST PASS\n");
    return 0;
}
