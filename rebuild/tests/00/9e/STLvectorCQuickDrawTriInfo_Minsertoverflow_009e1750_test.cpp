// Behaviour test for 0x009E1750 std::vector<CQuickDrawTriInfo>::_M_insert_overflow(position, x, tag, n, atEnd): the block grows to size + max(size, n), the head, n copies of x
// and (unless atEnd) the tail go into it, the old block is freed.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The three landed functions of an element that growth calls: its copy constructor 0x009DE890 and, for its string at +0x14 and its texture
// at +0x18, the string's destructor and CTexture::Uninitialise 0x009F9F70. They count here.
class CWideString { public: void* PStringData; ~CWideString(); };
class CTexture { public: unsigned long W[2]; void Uninitialise(); };
class CQuickDrawTriInfo { public: unsigned long W[15]; CQuickDrawTriInfo(const CQuickDrawTriInfo& other); };
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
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
typedef CQuickDrawTriInfo Element;
static int g_copies = 0;
static int g_strings = 0;
static int g_textures = 0;
CWideString::~CWideString() { if ((unsigned long)PStringData % 16 == 5) ++g_strings; }
void CTexture::Uninitialise() { if (W[0] % 16 == 6) ++g_textures; }
CQuickDrawTriInfo::CQuickDrawTriInfo(const CQuickDrawTriInfo& other) { ++g_copies; for (int i = 0; i < 15; ++i) W[i] = other.W[i]; }
static void Fill(Element* p, unsigned int v) { for (int i = 0; i < 15; ++i) p->W[i] = v * 16 + i; }
static bool Is(const Element* p, unsigned int v) { for (int i = 0; i < 15; ++i) if (p->W[i] != v * 16 + i) return false; return true; }

static int g_hook = 0;                          // the run-time library frees blocks of its own before main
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
    static double old[8 * sizeof(Element) / 8];
    static double one[sizeof(Element) / 8 + 1];
    CTestVector v;
    int i;
    v._M_start = size ? (Element*)old : 0;
    v._M_finish = v._M_start + size;
    v._M_end_of_storage = v._M_finish;
    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);
    Fill((Element*)one, 99);
    g_frees = g_copies = g_strings = g_textures = 0;
    g_hook = 1;
    v.Overflow(pos, *(Element*)one, n, atEnd);
    g_hook = 0;
    if (g_copies != (atEnd ? pos : size) + (int)n || g_strings != size || g_textures != size) return false;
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
    printf("009e1750_TEST PASS\n");
    return 0;
}
