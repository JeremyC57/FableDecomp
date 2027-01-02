// Behaviour test of 0x00A148D0, CAsyncLoadingMemoryPool::CAsyncLoadingMemoryPool(), run on the row's own object.
// Expected from the code of Fable.exe: the base constructor runs on the object, then the class table is stored over the base's; nothing else is written, and the object is returned. Slot 0 of the table
// (0x00A14B40) puts the table back, runs the base destructor once and frees the object when bit 0 of the flag is set. Slots 1 to 3 are MoveResource, CanMoveResource and ValidateResource of the base.
#include <cstdio>
#include <cstring>
#include <malloc.h>
static int g_fails;
static void Fail(int line) { if (++g_fails < 20) printf("line %d\n", line); }
#define CHECK(x) do { if (!(x)) Fail(__LINE__); } while (0)
typedef unsigned long D;
extern "C" void* __fastcall Construct(D* pool);
#pragma comment(linker, "/alternatename:@Construct@4=??0CAsyncLoadingMemoryPool@@QAE@XZ")
extern "C" void* const PoolTable[4];
#pragma comment(linker, "/alternatename:_PoolTable=??_7CAsyncLoadingMemoryPool@@6B@")
static D g_pool[16]; static int g_based, g_undone, g_deleted;
extern "C" void* __fastcall StubBase(D* pool) { CHECK(pool == g_pool + 4); ++g_based; pool[0] = 0x77; pool[1] = 0x78; return 0; }
#pragma comment(linker, "/alternatename:??0CHandleBasedMemoryPool@@QAE@XZ=@StubBase@4")
extern "C" void __fastcall StubBaseGone(D* pool) { CHECK(pool == g_pool + 4 && pool[0] == (D)PoolTable && !g_deleted); ++g_undone; pool[0] = 0x79; }
#pragma comment(linker, "/alternatename:??1CHandleBasedMemoryPool@@UAE@XZ=@StubBaseGone@4")
extern "C" void __fastcall StubMove(void*, int, void*, long, void*, void*, unsigned long) { }
#pragma comment(linker, "/alternatename:?MoveResource@CHandleBasedMemoryPool@@MAEXPAXJ00K@Z=@StubMove@28")
extern "C" bool __fastcall StubCanMove(void*, int, void*, long) { return true; }
#pragma comment(linker, "/alternatename:?CanMoveResource@CHandleBasedMemoryPool@@MAE_NPAXJ@Z=@StubCanMove@16")
extern "C" void __fastcall StubValidate(void*, int, void*) { }
#pragma comment(linker, "/alternatename:?ValidateResource@CHandleBasedMemoryPool@@MAEXPAX@Z=@StubValidate@12")
void __cdecl operator delete(void* p) { CHECK(p == g_pool + 4 && g_undone == 1); ++g_deleted; }
typedef void* (__fastcall* Slot0)(void* self, int, unsigned int flag);
int main()
{
    int i; D want[16]; for (i = 0; i < 16; ++i) g_pool[i] = want[i] = 0x5A000000 + i;
    want[4] = (D)PoolTable; want[5] = 0x78;
    char* level = (char*)_alloca(16); void* made = Construct(g_pool + 4); CHECK(level - (char*)_alloca(16) == 16);
    CHECK(made == g_pool + 4 && g_based == 1 && !g_undone && !g_deleted); for (i = 0; i < 16; ++i) CHECK(g_pool[i] == want[i]);
    CHECK(PoolTable[1] == (void*)StubMove && PoolTable[2] == (void*)StubCanMove && PoolTable[3] == (void*)StubValidate);
    for (unsigned int flag = 0; flag < 8; ++flag) {
        Slot0 destroy = (Slot0)PoolTable[0]; g_pool[4] = 0x1234; g_undone = g_deleted = 0; want[4] = 0x79;
        level = (char*)_alloca(16); made = destroy(g_pool + 4, 0, flag); CHECK(level - (char*)_alloca(16) == 16);
        CHECK(made == g_pool + 4 && g_based == 1 && g_undone == 1 && g_deleted == (int)(flag & 1)); for (i = 0; i < 16; ++i) CHECK(g_pool[i] == want[i]);
    }
    printf(g_fails ? "00a148d0_TEST FAIL\n" : "00a148d0_TEST PASS\n"); return g_fails ? 1 : 0;
}
