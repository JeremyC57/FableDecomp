// Behaviour test for 0x00CBD5D0 CVectorMap<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> >::Insert: links the row's object. The pair goes to the end, the script is counted once more, the map is marked and not sorted.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(linker, "/alternatename:@InsertRow@16=?Insert@?$CVectorMap@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@@QAEXAB_KABV?$CCountedPointer@VCActiveEntityScriptBase@@@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Info { long count; void (__fastcall* gone)(void*); void* data; }; struct Script { void* data; Info* info; };
struct Pair { unsigned __int64 key; Script script; }; struct Map { Pair* first; Pair* last; Pair* room; unsigned char less, dirty; };
extern "C" void __fastcall InsertRow(Map* self, int, const unsigned __int64* key, const Script* script);
static void __fastcall Gone(void*) { ++g_bad; }
int main()
{
    Map map; memset(&map, 0, sizeof map); map.less = 0x5a; Info info[2] = { { 1, Gone, 0 }, { 1, Gone, 0 } }; int seen[2];
    for (int i = 0; i < 40; ++i) {
        unsigned __int64 key = ((unsigned __int64)(40 - i) << 32) + i; Script s = { &seen[i & 1], i % 5 == 4 ? 0 : &info[i & 1] };
        map.dirty = 0; Pair* room = map.room; InsertRow(&map, 0, &key, &s);
        WANT(map.last - map.first == i + 1 && map.last <= map.room && map.dirty == 1 && map.less == 0x5a); WANT(room == map.room || i == 0 || (i & (i - 1)) == 0);
        long counted[2] = { 1, 1 };
        for (int k = 0; k <= i; ++k) {
            const Pair& p = map.first[k]; WANT(p.key == ((unsigned __int64)(40 - k) << 32) + k && p.script.data == &seen[k & 1] && p.script.info == (k % 5 == 4 ? 0 : &info[k & 1]));
            if (k % 5 != 4) ++counted[k & 1];
        }
        WANT(info[0].count == counted[0] && info[1].count == counted[1]);
    }
    printf(g_bad ? "00cbd5d0_TEST FAIL\n" : "00cbd5d0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
