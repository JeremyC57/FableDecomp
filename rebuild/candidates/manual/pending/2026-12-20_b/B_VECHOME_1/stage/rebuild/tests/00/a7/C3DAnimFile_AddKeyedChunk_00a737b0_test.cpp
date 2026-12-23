// Behaviour test for 0x00A737B0 CVectorMap<long, C3DMeshVolume>::Insert(key, value): the pair goes to the end, inside the spare room and through growth, the map is marked
// and the temporary copies of the value are released.
// Links with the row's object: the function under test is declared only.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// The string of the element: declared as retail has it, defined here with a count of the live ones.
static int g_live = 0;
class CCharString { public: void* PStringData; CCharString() : PStringData(0) { ++g_live; } CCharString(const CCharString& other); ~CCharString(); };
CCharString::CCharString(const CCharString& other) : PStringData(other.PStringData) { ++g_live; }
CCharString::~CCharString() { --g_live; }
struct CCPPointerInfo { long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };
template <class T> class CCountedPointer { public: T* Data; CCPPointerInfo* Info; };
class CContainmentVolume;
class C3DMeshVolume { public: CCharString Name; CCountedPointer<CContainmentVolume> ConvexVolume; };
namespace std {
struct __false_type { };
template <class _T1, class _T2> struct pair { _T1 first; _T2 second; };
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class vector {
public:
    _Tp* _M_start;
    _Tp* _M_finish;
    _Tp* _M_end_of_storage;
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
typedef std::pair<long, C3DMeshVolume> Element;
static CCPPointerInfo g_info = { 1, 0, 0 };
static void Fill(Element* p, unsigned int v) { p->first = v; p->second.Name.PStringData = (void*)(v * 8); p->second.ConvexVolume.Data = (CContainmentVolume*)(v * 16); p->second.ConvexVolume.Info = &g_info; }
static bool Is(const Element* p, unsigned int v) { return p->first == (long)v && p->second.Name.PStringData == (void*)(v * 8) && p->second.ConvexVolume.Data == (CContainmentVolume*)(v * 16) && p->second.ConvexVolume.Info == &g_info; }
typedef CVectorMap<long, C3DMeshVolume> TMap;

int main()
{
    TMap m;
    Element* e = (Element*)calloc(1, sizeof(Element));
    int i;
    m._M_start = m._M_finish = (Element*)calloc(2, sizeof(Element));
    m._M_end_of_storage = m._M_start + 2;
    g_live = 1;                                 // the caller's string
    for (i = 0; i < 5; ++i) {
        Fill(e, 9 - i);
        m.Dirty = false;
        m.Insert(e->first, e->second);
        if (!m.Dirty) { printf("FAIL dirty %d\n", i); return 1; }
        if (m._M_finish - m._M_start != i + 1) { printf("FAIL size %d\n", i); return 1; }
        if (g_live != i + 2 || g_info.RefCount != i + 2) { printf("FAIL copies %d\n", i); return 1; }
    }
    for (i = 0; i < 5; ++i) if (!Is(m._M_start + i, 9 - i)) { printf("FAIL entry %d\n", i); return 1; }
    printf("00a737b0_TEST PASS\n");
    return 0;
}
