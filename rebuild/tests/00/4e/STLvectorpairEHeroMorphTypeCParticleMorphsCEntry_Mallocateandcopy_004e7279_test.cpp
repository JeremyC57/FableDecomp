// Behaviour test for 0x004E7279 std::vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >::_M_allocate_and_copy(n, first, last): a block for n elements that holds copies of [first, last), and no block for n == 0.
// Links with the row's object: the member under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>

enum EHeroMorphType { HERO_MORPH_0 };
class CParticleMorphs { public: class CEntry { public: unsigned long W[9]; }; };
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
    template <class _It> _Tp* _M_allocate_and_copy(unsigned int n, _It first, _It last);
};
}
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> Element;

enum { WORDS = 10 };
static void Fill(Element* p, unsigned int v)      // every word of an element depends on v
{
    for (int i = 0; i < WORDS; ++i) ((unsigned long*)p)[i] = (unsigned long)(v * 16 + i);
}
static bool Is(const Element* p, unsigned int v)
{
    for (int i = 0; i < WORDS; ++i) if (((const unsigned long*)p)[i] != (unsigned long)(v * 16 + i)) return false;
    return true;
}

class CTestVector : public std::vector<Element> {
public:
    Element* Copy(unsigned int n, const Element* first, const Element* last) { return _M_allocate_and_copy(n, first, last); }
};

int main()
{
    static unsigned long src[4 * WORDS];
    const Element* first = (const Element*)src;
    CTestVector v;
    int i;
    for (i = 0; i < 4; ++i) Fill((Element*)src + i, i + 1);
    Element* p = v.Copy(6, first, first + 4);
    if (p == 0 || p == first || _msize(p) < 6 * sizeof(Element)) { printf("FAIL block\n"); return 1; }
    for (i = 0; i < 4; ++i) if (!Is(p + i, i + 1) || !Is(first + i, i + 1)) { printf("FAIL element %d\n", i); return 1; }
    free(p);
    p = v.Copy(1, first + 2, first + 3);
    if (!Is(p, 3)) { printf("FAIL one\n"); return 1; }
    free(p);
    if (v.Copy(0, first, first) != 0) { printf("FAIL none\n"); return 1; }
    printf("004e7279_TEST PASS\n");
    return 0;
}
