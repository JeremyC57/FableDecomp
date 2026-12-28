// Behaviour test for 0x0081E1D0: CVectorMap::Update() over EHeroMorphType, CParticleMorphs::CEntry
// It links the row's own object. Expected from the code of Fable.exe: without the mark Dirty (+D) nothing happens; with it std::sort gets the first two words of the map and its comparator (+C), then the mark is cleared; nothing else changes.
#include <stdio.h>
#include <string.h>
static int g_fails; static char g_log[4096], g_want[4096];
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
#define SAME() do { if (strcmp(g_log, g_want)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, g_want); } g_log[0] = g_want[0] = 0; } while (0)
static unsigned char g_map[0x20]; static int g_calls;
static void Sort(char* first, char* last, int compare) { ++g_calls; CHECK(first == (char*)0x1110 && last == (char*)0x2220 && compare == 0x5A && g_map[13] != 0); }
extern "C" void __fastcall Function(void* map);
#pragma comment(linker, "/alternatename:@Function@4=?Update@?$CVectorMap@W4EHeroMorphType@@VCEntry@CParticleMorphs@@V?$CKeyPairCompareLess@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@@@@QAEXXZ")
// /alternatename does not take the names of functions made from templates, so the test defines the callees as templates of these names
enum EHeroMorphType { }; class CParticleMorphs { public: class CEntry; };
template<class K, class V> class CKeyPairCompareLess { };
namespace std { template<class A, class B> struct pair { int Word[10]; }; }
typedef std::pair<EHeroMorphType, CParticleMorphs::CEntry > TElement; typedef CKeyPairCompareLess<EHeroMorphType, CParticleMorphs::CEntry > TCompare;
namespace std {
template<class I, class C> void __fastcall sort(I first, I last, C compare) { Sort((char*)first, (char*)last, (int&)compare); }
}
template void __fastcall std::sort(TElement*, TElement*, TCompare);
int main()
{
    for (int dirty = 0; dirty < 4; ++dirty) {
        unsigned char want[0x20]; memset(g_map, 0xAB, sizeof g_map); *(int*)g_map = 0x1110; *(int*)(g_map + 4) = 0x2220; g_map[12] = 0x5A; g_map[13] = (unsigned char)dirty;
        memcpy(want, g_map, sizeof want); want[13] = 0; g_calls = 0; Function(g_map); CHECK(g_calls == (dirty != 0)); CHECK(!memcmp(g_map, want, sizeof want));
    }
    printf(g_fails ? "0081e1d0_TEST FAIL\n" : "PARITY_OK_0081e1d0\n");
    return g_fails ? 1 : 0;
}
