// Behaviour test for 0x0086E5C0 std::vector<CRandomAppearanceMorph::CBodyPartMesh>::_M_fill_insert(position, n, x): both branches inside the spare room, nothing for n == 0,
// x inside the vector, and growth when there is no room. Every element keeps a texture morph block of its own.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
    vector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
    vector& operator=(const vector& other);
    void _M_fill_insert(_Tp* position, unsigned int n, const _Tp& x);
};
}
template <class K, class V> class CKeyPairCompareLess { };
template <class T> class CArray : public std::vector<T> { };
template <class K, class V, class C = CKeyPairCompareLess<K, V> > class CVectorMap : public CArray<std::pair<K, V> > {
public:
    C Compare;                                  // +0x0C
    bool Dirty;                                 // +0x0D
    void Insert(const K& key, const V& value);
};
class CRandomAppearanceMorph {
public:
    class CTextureMorph { public: unsigned long NewTexture; unsigned long GroupID; };
    typedef CVectorMap<unsigned long, CTextureMorph> TTextureMorphMap;
    class CBodyPartMesh { public: long MeshIndex; long Priority; TTextureMorphMap TextureMorphs; };
};
typedef CRandomAppearanceMorph::CBodyPartMesh Element;
typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> Morph;

// The landed function it calls, 0x006741E0.
namespace std {
template <> vector<Morph, allocator<Morph> >& vector<Morph, allocator<Morph> >::operator=(const vector& other)
{
    if (this == &other) return *this;
    const int n = other._M_finish - other._M_start;
    free(_M_start);
    _M_start = (Morph*)malloc((n + 1) * sizeof(Morph));
    memcpy(_M_start, other._M_start, n * sizeof(Morph));
    _M_finish = _M_start + n;
    _M_end_of_storage = _M_finish + 1;
    return *this;
}
}

static void Fill(Element* p, unsigned int v)            // v & 3 texture morphs
{
    p->MeshIndex = v; p->Priority = v * 3; p->TextureMorphs.Dirty = (v & 1) != 0;
    Morph* m = (Morph*)malloc(4 * sizeof(Morph));
    p->TextureMorphs._M_start = m; p->TextureMorphs._M_finish = m + (v & 3); p->TextureMorphs._M_end_of_storage = m + 4;
    for (unsigned int i = 0; i < 4; ++i) { m[i].first = v * 8 + i; m[i].second.NewTexture = v + i; m[i].second.GroupID = i; }
}
static bool Is(const Element* p, unsigned int v)
{
    const Morph* m = p->TextureMorphs._M_start;
    if (p->MeshIndex != (long)v || p->Priority != (long)(v * 3) || p->TextureMorphs.Dirty != ((v & 1) != 0) || p->TextureMorphs._M_finish - m != (int)(v & 3)) return false;
    for (unsigned int i = 0; i < (v & 3); ++i) if (m[i].first != v * 8 + i || m[i].second.NewTexture != v + i || m[i].second.GroupID != i) return false;
    return true;
}

class CTestVector : public std::vector<Element> {
public:
    void FillInsert(int pos, unsigned int n, const Element& x) { _M_fill_insert(_M_start + pos, n, x); }
};

// size elements 1, 2, 3 .. in a block with room for cap, then n copies of 99 (or of element inside) before element pos
static bool Run(int size, int cap, int pos, unsigned int n, int inside)
{
    CTestVector v;
    int i;
    v._M_start = (Element*)malloc(cap * sizeof(Element));
    v._M_finish = v._M_start + size;
    v._M_end_of_storage = v._M_start + cap;
    memset(v._M_start, 0, cap * sizeof(Element));
    for (i = 0; i < size; ++i) Fill(v._M_start + i, i + 1);
    Element* one = (Element*)calloc(1, sizeof(Element));
    Fill(one, 99);
    Element* block = v._M_start;
    v.FillInsert(pos, n, inside < 0 ? *one : v._M_start[inside]);
    const unsigned int x = inside < 0 ? 99 : inside + 1;
    if (size + (int)n > cap ? !(v._M_end_of_storage - v._M_start == 2 * size) : v._M_start != block || v._M_end_of_storage != block + cap) return false;
    if (v._M_finish - v._M_start != size + (int)n) return false;
    for (i = 0; i < v._M_finish - v._M_start; ++i)
        if (!Is(v._M_start + i, i < pos ? i + 1 : i < pos + (int)n ? x : i - (int)n + 1)) return false;
    for (i = 1; i < v._M_finish - v._M_start; ++i) if (v._M_start[i].TextureMorphs._M_start == v._M_start[i - 1].TextureMorphs._M_start) return false;
    return true;
}

int main()
{
    if (!Run(6, 12, 1, 2, -1)) { printf("FAIL two before a long tail\n"); return 1; }
    if (!Run(6, 12, 5, 4, -1)) { printf("FAIL four before a short tail\n"); return 1; }
    if (!Run(6, 12, 6, 3, -1)) { printf("FAIL three at the end\n"); return 1; }
    if (!Run(6, 12, 1, 2, 4)) { printf("FAIL an element of the vector\n"); return 1; }
    if (!Run(6, 12, 3, 0, -1)) { printf("FAIL none\n"); return 1; }
    if (!Run(4, 5, 2, 3, -1)) { printf("FAIL no room\n"); return 1; }
    printf("0086e5c0_TEST PASS\n");
    return 0;
}
