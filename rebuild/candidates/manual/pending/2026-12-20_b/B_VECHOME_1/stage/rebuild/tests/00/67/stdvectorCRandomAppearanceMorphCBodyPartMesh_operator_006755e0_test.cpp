// Behaviour test for 0x006755E0 std::vector<CRandomAppearanceMorph::CBodyPartMesh>::operator=(other): self, growth past the capacity, fewer and more elements than before.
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
    vector& operator=(const vector& other);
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
static void Make(std::vector<Element>* v, int size, int cap, unsigned int first)
{
    v->_M_start = (Element*)malloc(cap * sizeof(Element));
    v->_M_finish = v->_M_start + size;
    v->_M_end_of_storage = v->_M_start + cap;
    for (int i = 0; i < size; ++i) Fill(v->_M_start + i, first + i);
}
static bool Run(int size, int cap, int other)
{
    std::vector<Element> a, b;
    Make(&a, size, cap, 1);
    Make(&b, other, other + 1, 20);
    const Element* block = a._M_start;
    if (&(a = b) != &a || (a._M_start == block) != (other <= cap)) return false;
    if (a._M_finish - a._M_start != other || b._M_finish - b._M_start != other) return false;
    if (a._M_end_of_storage - a._M_start != (other <= cap ? cap : other)) return false;
    for (int i = 0; i < other; ++i)
        if (!Is(a._M_start + i, 20 + i) || !Is(b._M_start + i, 20 + i) || a._M_start[i].TextureMorphs._M_start == b._M_start[i].TextureMorphs._M_start) return false;
    return true;
}

int main()
{
    std::vector<Element> s;
    Make(&s, 3, 3, 1);
    const Element* block = s._M_start;
    s = s;
    if (s._M_start != block || s._M_finish != block + 3 || !Is(block + 2, 3)) { printf("FAIL self\n"); return 1; }
    if (!Run(2, 3, 6)) { printf("FAIL growth\n"); return 1; }
    if (!Run(5, 6, 2)) { printf("FAIL fewer\n"); return 1; }
    if (!Run(2, 6, 5)) { printf("FAIL more\n"); return 1; }
    if (!Run(3, 4, 0)) { printf("FAIL none\n"); return 1; }
    printf("006755e0_TEST PASS\n");
    return 0;
}
