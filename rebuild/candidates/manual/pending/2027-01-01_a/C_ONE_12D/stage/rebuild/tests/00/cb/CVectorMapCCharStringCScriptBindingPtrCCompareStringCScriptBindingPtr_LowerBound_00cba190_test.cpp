// Behaviour test for 0x00CBA190 CVectorMap<CCharString, CCountedPointer<CEntityScriptBindingBase> >::LowerBound: links the row's object. The first pair whose name is not less than the key, by CCharString::FastCompare; the mark of the map is not looked at.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?FastCompare@CCharString@@QBE_NABV1@@Z=@Less@12")
#pragma comment(linker, "/alternatename:@FindRow@12=?LowerBound@?$CVectorMap@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@V?$CCompareString@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@@@@QAEPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@ABVCCharString@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Pair { long name; void* data; long* info; }; struct Map { Pair* first; Pair* last; Pair* room; unsigned char less, dirty; };
extern "C" Pair* __fastcall FindRow(Map* self, int, const long* key);
static int g_asked; static const long* g_key;
extern "C" bool __fastcall Less(const long* self, int, const long* other) { WANT(other == g_key); ++g_asked; return *self < *other; }
int main()
{
    Pair pairs[9]; Map map = { pairs, pairs, pairs + 9, 0, 1 };
    for (int n = 0; n <= 9; ++n) {
        for (int i = 0; i < n; ++i) pairs[i].name = 10 * (i < 5 ? i : i - 1);     // the fifth and sixth pair have one name
        map.last = pairs + n;
        for (long key = -5; key < 95; key += 5) {
            int want = 0; while (want < n && pairs[want].name < key) ++want;
            g_key = &key; g_asked = 0; WANT(FindRow(&map, 0, &key) == pairs + want); WANT(g_asked <= 4);
        }
    }
    WANT(map.first == pairs && map.dirty == 1);
    printf(g_bad ? "00cba190_TEST FAIL\n" : "00cba190_TEST PASS\n");
    return g_bad ? 1 : 0;
}
