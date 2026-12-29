// Behaviour test for 0x00CB80F0: NScript::CRuntimeScriptedEntityPersist::Clear() -- erases every entry, then gives the storage back
// The range and the order of the two calls.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_fill = 0x5A; static void FillStack() { char area[0x400]; memset(area, g_fill, sizeof area); }                  // what lies below the stack pointer is known at each call
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?Clear@CRuntimeScriptedEntityPersist@NScript@@QAEXXZ")
static char g_entries[0x48]; static void* g_self[4];
extern "C" void* __fastcall Erase(void* self, void*, void* first, void* last) { CHECK(self == g_self && first == g_entries && last == g_entries + 0x30); Log("erase"); return first; }
extern "C" void __fastcall Deallocate(void* self) { CHECK(self == g_self); Log("deallocate"); }
#pragma comment(linker, "/alternatename:?erase@?$vector@U?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$allocator@U?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@@2@@std@@QAEPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@2@PAU32@0@Z=@Erase@16")
#pragma comment(linker, "/alternatename:?DeallocateMemory@?$CVectorMap@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@@QAEXXZ=@Deallocate@4")
int main()
{
    g_self[0] = g_entries; g_self[1] = g_entries + 0x30; g_self[2] = g_entries + 0x48; (FillStack(), Function)(g_self); EXPECT("erase deallocate ");
    printf(g_fails ? "00cb80f0_TEST FAIL\n" : "SETSTATICCAST_OK\n");
    return g_fails ? 1 : 0;
}
