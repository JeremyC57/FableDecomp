// Behaviour test for 0x00C22100: CSoundEventSet::AllocateHandle(manager, size, key)
// The handler stands in the pool during the call and the pool's own one after it; the handle, or -1 without an area; a call that throws.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??_GPKCFailedAllocationHandler@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:?HandleFailedAllocation@PKCFailedAllocationHandler@@UAEHJ@Z=_Unused")
extern "C" long __fastcall Function(void* self, void*, void* manager, long size, long key);
#pragma comment(linker, "/alternatename:@Function@20=?AllocateHandle@CSoundEventSet@@QAEJPAUCSoundEventManager@@JJ@Z")
static char g_set[0x334 + 0x454]; static int g_owner, g_result, g_throw; static void* g_default; static char* g_handler; static long g_table;
extern "C" void* __fastcall Construct(long* self, void*, void* manager, long key) { CHECK(manager == &g_owner && key == 7); self[0] = 0x1111; self[1] = 0x2222; self[2] = 0x3333; g_handler = (char*)self; Log("handler"); return self; }
extern "C" int __fastcall Allocate(void* self, void*, long* handle, long size) { CHECK(self == g_set + 0x334 && size == 60); CHECK(At<char*>(self, 0x38) == g_handler && At<long>(g_handler, 0) == 0x1111 && At<long>(g_handler, 4) == 0x2222); Log("allocate"); *handle = 0x55; if (g_throw) throw 5; return g_result; }
#pragma comment(linker, "/alternatename:??0CPanelFailedAllocationHandler@@QAE@PAUCSoundEventManager@@J@Z=@Construct@16")
#pragma comment(linker, "/alternatename:?Allocate@PKCHandleBasedMemoryPool@@QAEHPAJJ@Z=@Allocate@16")
static void Fresh() { memset(g_set, 0x5A, sizeof g_set); At<void*>(g_set, 0x334 + 0x38) = 0; g_default = g_set + 0x334 + 0x34; }
int main()
{
    Fresh(); g_result = 1; CHECK(Function(g_set, 0, &g_owner, 60, 7) == 0x55); EXPECT("handler allocate "); CHECK(At<void*>(g_set, 0x334 + 0x38) == g_default && At<long>(g_set, 0x334 + 0x34) == 0x5A5A5A5A);
    Fresh(); g_result = 0; CHECK(Function(g_set, 0, &g_owner, 60, 7) == -1); EXPECT("handler allocate "); CHECK(At<void*>(g_set, 0x334 + 0x38) == g_default);
    Fresh(); g_result = 256; CHECK(Function(g_set, 0, &g_owner, 60, 7) == 0x55); EXPECT("handler allocate ");                                          // the whole int is tested
    Fresh(); g_throw = 1; int caught = 0; try { Function(g_set, 0, &g_owner, 60, 7); } catch (int value) { caught = value; g_table = At<long>(g_handler, 0); }      // in the handler of the exception the frame still stands
    CHECK(caught == 5 && g_table != 0x1111 && g_table != 0x5A5A5A5A); EXPECT("handler allocate "); CHECK(At<char*>(g_set, 0x334 + 0x38) == g_handler);           // the unwind function has run the destructor: the class table of the base; the pool keeps the pointer, as in Fable.exe
    printf(g_fails ? "00c22100_TEST FAIL\n" : "00c22100_TEST PASS\n");
    return g_fails ? 1 : 0;
}
