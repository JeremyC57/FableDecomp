// Behaviour test of Update (0x0076C6B0) on the row's own object: std::sort gets the map's first and last element and its compare object, then the
// "needs sorting" flag at +0x0D is cleared, all of it only when that flag is set. std::sort is a recording stand-in under its retail name.
#include <cstdio>

namespace NParticleEngine {
template <class A, class B> class CParticleUpdateParamDesc { public: A First; B Second; };
template <class A, class B> class CParticleUpdateParameters { public:
    template <class T> class CParticleUpdateCCompareVector { public: bool Flag; };
    template <class T> class CParticleUpdateCCompareParamDesc { public: bool Flag; };
};
}
namespace std {
template <class A, class B> struct pair { A first; B second; };
template <class I, class C> void __fastcall sort(I first, I last, C compare);
}
typedef unsigned long Key;
typedef NParticleEngine::CParticleUpdateParamDesc<unsigned long, unsigned long> Value;
typedef NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareParamDesc<unsigned long> Compare;
typedef std::pair<Key, Value> Element;
template <class K, class V, class C> class CVectorMap { public:
    void Sort();
    void Update();
    std::pair<K, V>* Begin;      // +0x00
    std::pair<K, V>* End;        // +0x04
    std::pair<K, V>* Capacity;   // +0x08
    C Less;                      // +0x0C
    bool NeedsSorting;           // +0x0D
};
typedef CVectorMap<Key, Value, Compare> Map;
template <> void Map::Update();   // the row

static int g_calls; static void* g_first; static void* g_last; static bool g_flag;
namespace std {
template <> void __fastcall sort<Element*, Compare>(Element* first, Element* last, Compare compare)
{
    ++g_calls; g_first = first; g_last = last; g_flag = compare.Flag;
}
}

int main()
{
    static unsigned char room[256];
    Element* elements = reinterpret_cast<Element*>(room);
    Map map;
    map.Begin = elements; map.End = elements + 3; map.Capacity = elements + 4; map.Less.Flag = true; map.NeedsSorting = true;
    map.Update();
    if (g_calls != 1 || g_first != elements || g_last != elements + 3 || !g_flag || map.NeedsSorting) { printf("FAIL first\n"); return 1; }
    map.Less.Flag = false;
    map.Update();                 // the flag is clear now
    if (g_calls != 1 || map.NeedsSorting) { printf("FAIL second\n"); return 1; }
    map.End = elements + 1; map.NeedsSorting = true;
    map.Update();
    if (g_calls != 1 + 1 || g_last != elements + 1 || g_flag || map.NeedsSorting) { printf("FAIL third\n"); return 1; }
    if (map.Begin != elements || map.Capacity != elements + 4) { printf("FAIL map\n"); return 1; }
    printf("PARITY_OK\n");
    return 0;
}
