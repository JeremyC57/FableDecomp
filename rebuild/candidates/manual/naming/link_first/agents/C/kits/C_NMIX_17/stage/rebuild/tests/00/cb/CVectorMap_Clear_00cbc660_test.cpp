// Behaviour test for 0x00CBC660: CVectorMap<unsigned __int64, CPersistInfo>::DeallocateMemory() -- erases the entries, swaps the storage away and ends what is left in it
// An erase that empties the vector and one that leaves entries; the storage is freed once, no null pointer; the map is empty and sorted afterwards.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
// a string of the test is one long, its number; the live ones are counted
static int g_live;
extern "C" void* __fastcall CopyString(long* self, void*, const long* other) { CHECK(*other > 0); *self = *other; ++g_live; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self > 0); *self = -1; --g_live; }
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
struct Entry { unsigned __int64 Key; unsigned __int64 Uid; long Text; long Pad; };

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?DeallocateMemory@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEXXZ")
static Entry* g_self[4]; static int g_left, g_erased;
static int g_frees, g_nulls; static bool g_counting; static void* g_freed;
void __cdecl free(void* memory) { if (!g_counting) return; if (memory) { ++g_frees; g_freed = memory; } else ++g_nulls; }      // notes what is given back and keeps it

extern "C" void* __fastcall Erase(Entry** self, void*, Entry* first, Entry* last) { CHECK(self == g_self && first == self[0] && last == self[1]); self[1] = first + g_left; ++g_erased; return first; }
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$allocator@U?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@@2@@std@@QAEPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@2@PAU32@0@Z=@Erase@16")
int main()
{
    for (g_left = 0; g_left <= 3; ++g_left) {
        g_self[0] = (Entry*)malloc(5 * sizeof(Entry)); g_self[1] = g_self[0] + 4; g_self[2] = g_self[0] + 5; g_self[3] = (Entry*)0x5A5A015A; for (int i = 0; i < 5; ++i) { g_self[0][i].Text = 10 + i; g_self[0][i].Key = g_self[0][i].Uid = 0; } g_live = g_left; g_erased = 0;
        Entry* storage = g_self[0]; g_frees = 0; g_counting = true; (FillStack(), Function)(g_self); g_counting = false; CHECK(g_frees == 1 && g_freed == storage && !g_nulls && g_erased == 1 && g_live == 0 && !g_self[0] && !g_self[1] && !g_self[2] && g_self[3] == (Entry*)0x5A5A005A);
    }
    g_left = 0; g_self[0] = g_self[1] = g_self[2] = 0; g_frees = 0; g_counting = true; (FillStack(), Function)(g_self); g_counting = false; CHECK(g_live == 0 && !g_self[0] && !g_frees && !g_nulls);
    printf(g_fails ? "00cbc660_TEST FAIL\n" : "00cbc660_TEST PASS\n");
    return g_fails ? 1 : 0;
}
