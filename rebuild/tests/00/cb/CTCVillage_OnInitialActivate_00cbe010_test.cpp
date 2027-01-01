// Behaviour test for 0x00CBE010 CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Update: links the row's object. The pairs are sorted only when the map is marked; the mark is taken off afterwards, nothing else changes.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(linker, "/alternatename:@SortRow@4=?Update@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@@QAEXXZ")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
static unsigned char g_want;
struct Map { char* first; char* last; char* room; unsigned char less; unsigned char dirty; unsigned char rest[2]; };
extern "C" void __fastcall SortRow(void* self);
static Map* g_map; static int g_sorted;
extern "C" void __fastcall SortAll(char* first, char* last, unsigned long less)
{
    WANT(first == g_map->first && last == g_map->last && (less & 0xff) == 0x5a); ++g_sorted;
    WANT(g_map->dirty == g_want);                     // the mark goes only after the sort
}
template<class T> class CCountedPointer;
namespace std { template<class A, class B> struct pair; }
class CActiveEntityScriptBase; template<class K, class V> class CKeyPairCompareLess { public: unsigned char less; };
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TEntry; typedef CKeyPairCompareLess<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TCompare;
namespace std { template<class I, class C> void __fastcall sort(I first, I last, C less); template<> void __fastcall sort(TEntry* first, TEntry* last, TCompare less) { SortAll((char*)first, (char*)last, less.less); } }
int main()
{
    unsigned char raw[64]; char pairs[64]; Map* map = (Map*)(raw + 0); g_map = map;
    for (int mark = 0; mark < 2; ++mark) {
        memset(raw, 0x11, sizeof raw); map->first = pairs; map->last = pairs + 48; map->room = pairs + 64; map->less = 0x5a; map->dirty = (unsigned char)mark; g_want = map->dirty; g_sorted = 0;
        unsigned char before[64]; memcpy(before, raw, 64); before[0 + 13] = 0;
        SortRow(raw);
        WANT(g_sorted == mark); WANT(memcmp(before, raw, 64) == 0);
    }
    printf(g_bad ? "00cbe010_TEST FAIL\n" : "BEHAVIOR_PASS_cbe010\n");
    return g_bad ? 1 : 0;
}
