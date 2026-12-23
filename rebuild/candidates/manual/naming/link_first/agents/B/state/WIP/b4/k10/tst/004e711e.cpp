// Behaviour test for 0x004E711E std::vector<std::pair<EHeroMorphType, CParticleMorphs::CEntry> >::operator=(const vector&): grow (new block, old one cleared), shrink, fill in place, self assignment.
// Links with the row's object: operator= is declared only; _M_allocate_and_copy and _M_clear are counting stubs.
#include <stdio.h>
#include <string.h>

enum EHeroMorphType { };
class CParticleMorphs { public: class CEntry { public: unsigned long Words[9]; }; };
namespace std {
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector& operator=(const vector&);
protected:
    template <class _ForwardIter> _Tp* _M_allocate_and_copy(unsigned int, _ForwardIter, _ForwardIter);
    void _M_clear();
};
}
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry> Element;
typedef char ElementSize[sizeof(Element) == 40 ? 1 : -1];

static int g_allocated = 0, g_cleared = 0;
static Element g_block[3];
namespace std {
template <> vector<Element>& vector<Element>::operator=(const vector<Element>&);      // the row's object defines it
template <> template <> Element* vector<Element>::_M_allocate_and_copy<const Element*>(unsigned int n, const Element* first, const Element* last)
{
    ++g_allocated;
    if (n != 3 || last - first != 3) return 0;
    memcpy(g_block, first, sizeof(g_block));
    return g_block;
}
template <> void vector<Element>::_M_clear() { ++g_cleared; }
}

static void Fill(Element* p, int n, int seed)
{
    unsigned char* b = (unsigned char*)p;
    for (unsigned int i = 0; i < n * sizeof(Element); ++i) b[i] = (unsigned char)(seed + i * 5);
}
static bool Same(const std::vector<Element>& v, const Element* from, int n)
{
    return v._M_finish - v._M_start == n && memcmp(v._M_start, from, n * sizeof(Element)) == 0;
}
#define CHECK(c) if (!(c)) { printf("FAIL line %d\n", __LINE__); return 1; }

int main()
{
    static Element data[4], other[5], old[2];
    std::vector<Element> source, target;
    Fill(data, 4, 11);
    source._M_start = data; source._M_finish = data + 3; source._M_end_of_storage = data + 4;

    Fill(old, 2, 90);                                    // grow: two elements, room for two
    target._M_start = old; target._M_finish = old + 2; target._M_end_of_storage = old + 2;
    CHECK(&(target = source) == &target);
    CHECK(g_allocated == 1 && g_cleared == 1 && target._M_start == g_block && target._M_end_of_storage == g_block + 3 && Same(target, data, 3));

    target = target;                                     // self assignment
    CHECK(g_allocated == 1 && g_cleared == 1 && Same(target, data, 3));

    Fill(other, 5, 40);                                  // shrink: five elements, three remain
    Element fourth = other[3];
    target._M_start = other; target._M_finish = other + 5; target._M_end_of_storage = other + 5;
    target = source;
    CHECK(target._M_start == other && target._M_end_of_storage == other + 5 && Same(target, data, 3) && memcmp(&other[3], &fourth, sizeof(Element)) == 0);

    Fill(other, 5, 40);                                  // fill in place: one element, room for five
    target._M_finish = other + 1;
    target = source;
    CHECK(target._M_start == other && Same(target, data, 3) && memcmp(&other[3], &fourth, sizeof(Element)) == 0);
    CHECK(g_allocated == 1 && g_cleared == 1);

    printf("004e711e_TEST PASS\n");
    return 0;
}
