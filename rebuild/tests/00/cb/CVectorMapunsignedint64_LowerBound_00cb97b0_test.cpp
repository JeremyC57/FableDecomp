// Behaviour test for 0x00CB97B0: CVectorMap<unsigned __int64, CPersistInfo>::LowerBound(key) const -- the first entry whose key is not below the key
// Maps of 0 to 40 entries with double keys and keys above 2^32; every key in and between them against a plain search.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
struct Entry { unsigned __int64 Key; unsigned __int64 Uid; long Text; long Pad; };

extern "C" const Entry* __fastcall Function(const void* self, void* edx, const unsigned __int64* key);
#pragma comment(linker, "/alternatename:@Function@12=?LowerBound@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QBEPBU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@AB_K@Z")
int main()
{
    static Entry entries[41]; int i; for (i = 0; i < 41; ++i) { entries[i].Key = ((unsigned __int64)(i / 9) << 32) + (i % 9 / 2) * 0x40000000ui64; entries[i].Uid = 0; }
    for (int n = 0; n <= 40; ++n) { const Entry* self[4] = { entries, entries + n, 0, 0 }; for (int high = 0; high < 6; ++high) for (int low = 0; low < 12; ++low) { unsigned __int64 key = ((unsigned __int64)high << 32) + low * 0x15555555ui64 + (low % 3 == 0 ? low / 3 : 0); for (i = 0; i < n && entries[i].Key < key; ++i) ; CHECK((FillStack(), Function)(self, 0, &key) == entries + i); } }
    printf(g_fails ? "00cb97b0_TEST FAIL\n" : "00cb97b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
