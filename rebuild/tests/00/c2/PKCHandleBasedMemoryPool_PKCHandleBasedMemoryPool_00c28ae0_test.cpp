// Behaviour test for 0x00C28AE0: PKCHandleBasedMemoryPool::PKCHandleBasedMemoryPool()
// Every word of the 0x454 bytes that is set, the three that are not, the order (the lists are cleared before the handler is set), and the default handler through its class table.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GPKCFailedAllocationHandler@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?CanMoveResource@PKCHandleBasedMemoryPool@@UAEHPAXJ@Z=_Unused")
#pragma comment(linker, "/alternatename:?MoveResource@PKCHandleBasedMemoryPool@@UAEXPAXJ00K@Z=_Unused")
#pragma comment(linker, "/alternatename:?ValidateResource@PKCHandleBasedMemoryPool@@UAEXPAX@Z=_Unused")
#pragma comment(linker, "/alternatename:?_Xlen@?$vector@VCHandleInfo@PKCHandleBasedMemoryPool@@V?$allocator@VCHandleInfo@PKCHandleBasedMemoryPool@@@std@@@std@@IBEXXZ=_Unused")
extern "C" void* __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=??0PKCHandleBasedMemoryPool@@QAE@XZ")
static long g_pool[0x454 / 4 + 1]; extern "C" { long g_nil = 0x5150; }
extern "C" void __fastcall Clear(long* self) { CHECK(self == g_pool && !self[0x38 / 4] && self[0x44c / 4] == -1); Log("clear"); for (int i = 0; i < 256; ++i) self[0x3c / 4 + i] = 0; }
extern "C" int __fastcall Failed(void* self, void*, long size) { CHECK(self == g_pool + 0x34 / 4 && size == 9); Log("handler"); return 3; }
#pragma comment(linker, "/alternatename:?ClearFreeLists@PKCHandleBasedMemoryPool@@AAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:?HandleFailedAllocation@PKCFailedAllocationHandler@@UAEHJ@Z=@Failed@12")
#pragma comment(linker, "/alternatename:?_afxPchNil@@3PADA=_g_nil")
int main()
{
    int i; for (i = 0; i < 0x454 / 4 + 1; ++i) g_pool[i] = 0x5A5A5A5A; CHECK(Function(g_pool) == g_pool); EXPECT("clear "); for (i = 1; i < 7; ++i) CHECK(!g_pool[i]); CHECK(g_pool[7] == 0x5A5A5A5A && g_pool[0x30 / 4] == 0x5A5A5A5A);          // the largest size and the word at +0x30 are not set
    CHECK(g_pool[8] == 0x80000 && g_pool[9] == 0x100000 && g_pool[10] == 1 && g_pool[11] == 0x10 && g_pool[0x38 / 4] == (long)(g_pool + 0x34 / 4)); for (i = 0; i < 256; ++i) CHECK(!g_pool[0x3c / 4 + i]);
    CHECK(!g_pool[0x440 / 4] && !g_pool[0x444 / 4] && !g_pool[0x448 / 4] && g_pool[0x44c / 4] == -1 && g_pool[0x450 / 4] == 0x5150 && g_pool[0x454 / 4] == 0x5A5A5A5A);
    typedef int (__fastcall *THandler)(void*, void*, long); void* handler = (void*)g_pool[0x38 / 4]; CHECK(((THandler)(*(void***)handler)[1])(handler, 0, 9) == 3); EXPECT("handler ");
    printf(g_fails ? "00c28ae0_TEST FAIL\n" : "00c28ae0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
