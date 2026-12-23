// Behaviour test for 0x009E1870 std::vector<CQuickDrawTriInfo>::push_back(x): a copy at the end, inside the spare room and through growth.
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
    void push_back(const _Tp& x);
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

int main()
{
    Element* block = (Element*)calloc(2, sizeof(Element));
    std::vector<Element> v;
    Element* one = (Element*)calloc(1, sizeof(Element));
    v._M_start = v._M_finish = block;
    v._M_end_of_storage = block + 2;
    Fill(one, 5);
    v.push_back(*one);
    Fill(one, 6);
    v.push_back(*one);
    if (v._M_start != block || v._M_finish != block + 2 || !Is(block, 5) || !Is(block + 1, 6) || g_copies != 2) { printf("FAIL spare room\n"); return 1; }
    Fill(one, 7);
    v.push_back(*one);
    if (v._M_finish - v._M_start != 3 || v._M_end_of_storage - v._M_start != 4 || g_copies != 5 || g_strings != 2 || g_textures != 2) { printf("FAIL growth\n"); return 1; }
    for (int i = 0; i < 3; ++i) if (!Is(v._M_start + i, i + 5)) { printf("FAIL element %d\n", i); return 1; }
    printf("009e1870_TEST PASS\n");
    return 0;
}
