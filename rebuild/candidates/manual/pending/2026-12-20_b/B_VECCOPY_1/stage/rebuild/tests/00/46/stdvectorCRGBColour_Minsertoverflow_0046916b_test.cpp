// Behaviour test for 0x0046916B std::vector<CRGBColour>::_M_insert_overflow(position, x, tag, n, atEnd): the block grows to size + max(size, n), the head, n copies of x and (unless atEnd) the tail go into it, the old block goes.
// Links with the row's object: the member under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

class CRGBColour { public: unsigned long W[1]; };
namespace std {
struct __false_type { };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
protected:
    void _M_insert_overflow(_Tp* position, const _Tp& x, const __false_type&, unsigned int n, bool atEnd);
};
}
typedef CRGBColour Element;

// The landed std::_Construct 0x0045BB8F; it counts here.
static int g_copies = 0;
namespace std {
template <class _T1, class _T2> void __fastcall _Construct(_T1* p, const _T2& value);
template <> void __fastcall _Construct(CRGBColour* p, const CRGBColour& value) { ++g_copies; *p = value; }
}

enum { WORDS = 1 };
static void Fill(Element* p, unsigned int v)      // every word of an element depends on v
{
    for (int i = 0; i < WORDS; ++i) ((unsigned long*)p)[i] = (unsigned long)(v * 16 + i);
}
static bool Is(const Element* p, unsigned int v)
{
    for (int i = 0; i < WORDS; ++i) if (((const unsigned long*)p)[i] != (unsigned long)(v * 16 + i)) return false;
    return true;
}

static int g_hook = 0;                       // the run-time library frees blocks of its own before main
static int g_frees = 0;
static void* g_freed = 0;
extern "C" void __cdecl free(void* p) { if (g_hook) { ++g_frees; g_freed = p; } }

class CTestVector : public std::vector<Element> {
public:
    void Overflow(int pos, const Element& x, unsigned int n, bool atEnd) { _M_insert_overflow(_M_start + pos, x, std::__false_type(), n, atEnd); }
};

// size elements 1, 2, 3 .., then n copies of 99 before element pos
static bool Run(int size, int pos, unsigned int n, bool atEnd)
{
    static unsigned long old[8 * WORDS];
    unsigned long one[WORDS];
    CTestVector v;
    int i;
    v._M_start = size ? (Element*)old : 0;
    v._M_finish = v._M_start + size;
    v._M_end_of_storage = v._M_finish;
    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);
    Fill((Element*)one, 99);
    g_frees = 0;
    g_hook = 1;
    v.Overflow(pos, *(Element*)one, n, atEnd);
    g_hook = 0;
    const int total = atEnd ? pos + (int)n : size + (int)n;
    if (v._M_finish - v._M_start != total) return false;
    if (v._M_end_of_storage - v._M_start != size + (size < (int)n ? (int)n : size)) return false;
    if (g_frees != (size ? 1 : 0) || (size && g_freed != old)) return false;
    for (i = 0; i < total; ++i)
        if (!Is(v._M_start + i, i < pos ? i + 1 : i < pos + (int)n ? 99 : i - (int)n + 1)) return false;
    return true;
}

int main()
{
    if (!Run(0, 0, 1, true)) { printf("FAIL first element\n"); return 1; }
    if (!Run(3, 3, 1, true)) { printf("FAIL push_back\n"); return 1; }
    if (!Run(4, 1, 1, false)) { printf("FAIL one in the middle\n"); return 1; }
    if (!Run(4, 2, 3, false)) { printf("FAIL three in the middle\n"); return 1; }
    if (!Run(2, 0, 7, false)) { printf("FAIL more than size\n"); return 1; }
    printf("0046916b_TEST PASS\n");
    return 0;
}
