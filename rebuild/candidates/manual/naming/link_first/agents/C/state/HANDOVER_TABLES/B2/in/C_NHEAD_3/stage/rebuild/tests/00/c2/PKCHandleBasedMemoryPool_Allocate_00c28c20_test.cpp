// Behaviour test for 0x00C28C20: PKCHandleBasedMemoryPool::Allocate(handle, size)
// No failure handler; the handler makes room, gives up, or is not asked because enough is free; no, a first and a second partial defragmentation; the full one with and without the flag at +0x28.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
extern "C" int __fastcall Function(void* self, void*, long* handle, long size);
#pragma comment(linker, "/alternatename:@Function@16=?Allocate@PKCHandleBasedMemoryPool@@QAEHPAJJ@Z")
static long g_pool[0x454 / 4]; static long g_handle; static int g_asked, g_enough, g_frees, g_partial, g_partials;
struct CHandler { virtual void Slot0(); virtual int Failed(long size); }; static CHandler g_handler; void CHandler::Slot0() { CHECK(0); }
int CHandler::Failed(long size) { CHECK(this == &g_handler && size == 0x100); Log("ask"); if (++g_asked > g_enough) return 0; g_pool[4] -= g_frees; g_pool[7] += g_frees; return 0x100; }
extern "C" int __fastcall Partial(void* self, void*, long size) { CHECK(self == g_pool && size == 0x100); Log("partial"); if (g_partial == -1) g_pool[7] = 0x100; return ++g_partials == g_partial; }
extern "C" void __fastcall Full(void* self) { CHECK(self == g_pool); Log("full"); }
extern "C" int __fastcall Take(void* self, void*, long* handle, long size) { CHECK(self == g_pool && handle == &g_handle && size == 0x100); Log("take"); return 0x55; }
#pragma comment(linker, "/alternatename:?PartialDefragment@PKCHandleBasedMemoryPool@@QAEHJ@Z=@Partial@12")
#pragma comment(linker, "/alternatename:?Defragment@PKCHandleBasedMemoryPool@@QAEXXZ=@Full@4")
#pragma comment(linker, "/alternatename:?InternalAllocate@PKCHandleBasedMemoryPool@@AAEHPAJJ@Z=@Take@16")
static int Run(int free, int largest, int enough, int frees, int partial, int flag) { g_pool[3] = 0x10000; g_pool[4] = 0x10000 - free; g_pool[7] = largest; g_pool[8] = 0x80; g_pool[9] = 0x200; g_pool[10] = flag; g_asked = g_partials = 0; g_enough = enough; g_frees = frees; g_partial = partial; return Function(g_pool, 0, &g_handle, 0x100); }
int main()
{
    CHECK(Run(0, 0, 0, 0, 0, 0) == 0x55); EXPECT("take "); g_pool[0x38 / 4] = (long)&g_handler;
    CHECK(Run(0x100, 0x100, 0, 0, 0, 0) == 0x55); EXPECT("take "); CHECK(Run(0xFF, 0x100, 0, 0, 0, 0) == 0); EXPECT("ask "); CHECK(Run(0, 0, 9, 0x40, 0, 0) == 0x55); EXPECT("ask ask ask ask take ");
    CHECK(Run(0x100, 0x20, 9, 0x20, 1, 0) == 0x55); EXPECT("ask ask ask ask partial take "); CHECK(Run(0x17F, 0x20, 0, 0, 1, 0) == 0x55); EXPECT("ask partial take "); CHECK(Run(0x180, 0x20, 0, 0, 1, 0) == 0x55); EXPECT("partial take "); CHECK(Run(0x100, 0xC0, 9, 0x40, 0, 0) == 0x55); EXPECT("ask take ");
    CHECK(Run(0x180, 0, 1, 0x20, 2, 0) == 0x55); EXPECT("partial ask ask partial take "); CHECK(Run(0x300, 0, 9, 0x20, 2, 0) == 0x55); EXPECT("partial partial take "); CHECK(Run(0x180, 0xE0, 9, 0x20, 0, 0) == 0x55); EXPECT("partial ask take "); CHECK(Run(0x2C0, 0, 9, 0x20, 2, 0) == 0x55); EXPECT("partial ask ask partial take ");
    CHECK(Run(0, 0, 2, 0x40, 1, 0) == 0); EXPECT("ask ask ask "); CHECK(Run(0x180, 0, 0, 0, -1, 0) == 0x55); EXPECT("partial take ");
    CHECK(Run(0x300, 0, 0, 0, 0, 0) == 0); EXPECT("partial partial "); CHECK(Run(0x300, 0, 0, 0, 0, 0x100) == 0x55); EXPECT("partial partial full take ");
    printf(g_fails ? "00c28c20_TEST FAIL\n" : "00c28c20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
