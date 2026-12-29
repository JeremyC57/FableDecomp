// Behaviour test for 0x00C28A80: PKCHandleBasedMemoryPool::InternalAllocateHandle()
// A chain of three free slots is used up, then the table grows by one empty slot at a time from nothing to 40; the old slots keep their values.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern "C" void __cdecl Unused() { printf("unexpected call\n"); exit(1); }                                  // what only other functions of the file use
#pragma comment(linker, "/alternatename:??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:??_Glength_error@std@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:??_Glogic_error@std@@UAEPAXI@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@ABV01@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@PBD@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@ABV0@@Z=_Unused")
#pragma comment(linker, "/alternatename:__imp_??0exception@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAE@XZ=_Unused")
#pragma comment(linker, "/alternatename:__imp_??1exception@@UAE@XZ=_Unused")
extern "C" long __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?InternalAllocateHandle@PKCHandleBasedMemoryPool@@AAEJXZ")
static char g_pool[0x450]; extern "C" { static int s_unused; }
int main()
{
    static long table[8] = { 0, 0, 5, 0, 0, -1, 0, 2 }; At<void*>(g_pool, 0x440) = table; At<void*>(g_pool, 0x444) = At<void*>(g_pool, 0x448) = table + 8; At<long>(g_pool, 0x44c) = 7;
    CHECK(Function(g_pool) == 7 && table[7] == -1 && At<long>(g_pool, 0x44c) == 2); CHECK(Function(g_pool) == 2 && table[2] == -1 && At<long>(g_pool, 0x44c) == 5); CHECK(Function(g_pool) == 5 && table[5] == -1 && At<long>(g_pool, 0x44c) == -1);
    At<void*>(g_pool, 0x440) = At<void*>(g_pool, 0x444) = At<void*>(g_pool, 0x448) = 0; for (long i = 0; i < 40; ++i) { CHECK(Function(g_pool) == i && At<long>(g_pool, 0x44c) == -1); long* first = (long*)At<void*>(g_pool, 0x440); CHECK((long*)At<void*>(g_pool, 0x444) == first + i + 1 && first[i] == 0); first[i] = 1000 + i; for (long k = 0; k <= i; ++k) CHECK(first[k] == 1000 + k); }
    printf(g_fails ? "00c28a80_TEST FAIL\n" : "00c28a80_TEST PASS\n");
    return g_fails ? 1 : 0;
}
