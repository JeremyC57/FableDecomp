// Behaviour test of 0x00C26090, run on the object of the row: unlock and drop the users; -1 without a sample or on a failed load; a packed chunk is found, a coded sample decoded into a new block that replaces the old one; then the buffer moves to the idle and cached lists with the next stamp, state 3
#define ROW "00c26090"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
typedef void* (__fastcall* SLOT)(void* self, int, void* argument); static void* __fastcall Wrong(void*, int, void*) { CHECK(!"another slot of the class table"); return 0; }
struct Table { SLOT slot[24]; Table() { for (int i = 0; i < 24; ++i) slot[i] = Wrong; } };
struct CSoundEventManager; struct CAudioFormat { unsigned long GetPCMBufferSize(); long CheckPlayable(); }; class PKCHandleBasedMemoryPool { public: void* GetPointerFromHandle(long); void Lock(long); void Unlock(long); void Free(long); }; struct CSoundEventSet { long AllocateHandle(CSoundEventManager*, long, long); }; struct CStreamBuffer { long FinishLoading(CSoundEventManager*, long); }; static long g_m[0x890 / 4], g_b[12]; static char g_mem[2][64]; static Table g_t[3]; static long g_extent, g_playable, g_new = 8, g_decode;
#define POOL CHECK((void*)this == g_m + 0x360 / 4)
static void H(const char* what, long handle) { char b[4] = { what[0], (char)('0' + handle), 0 }; Step(b); } void PKCHandleBasedMemoryPool::Lock(long h) { POOL; H("L", h); } void PKCHandleBasedMemoryPool::Unlock(long h) { POOL; H("U", h); } void PKCHandleBasedMemoryPool::Free(long h) { POOL; H("F", h); } void* PKCHandleBasedMemoryPool::GetPointerFromHandle(long h) { POOL; H("g", h); return g_mem[h == 8]; }
long __fastcall ReadChunkExtent_00c347b0(void* at, void* size, long* start, long* end) { CHECK(at == g_mem[0] + 10 && size == (void*)500); Step("x"); *start = 6; *end = 400; return g_extent; } long CAudioFormat::CheckPlayable() { CHECK((void*)this == g_b + 6); Step("?"); return g_playable; } unsigned long CAudioFormat::GetPCMBufferSize() { CHECK((void*)this == g_b + 6); return 2000; } long CSoundEventSet::AllocateHandle(CSoundEventManager* m, long size, long users) { CHECK((void*)this == g_m + 11 && (void*)m == g_m && size == 2000 && users == 33); Step("n"); return g_new; }
static long g_at; long __fastcall DecodeAdpcmToPcm(CAudioFormat* f, const void* from, void* to, unsigned long size) { CHECK((void*)f == g_b + 6 && from == g_mem[0] + g_at && to == g_mem[1] && size == 2000); Step("d"); return g_decode; }
static void* __fastcall Remove(void* self, int, void* b) { CHECK(self == g_m + 0x314 / 4 && b == g_b); Step("r"); return 0; } static void* __fastcall Idle(void* self, int, void* b) { CHECK(self == g_m + 0x2b4 / 4 && b == g_b && g_b[3] == 70 && g_m[0x35c / 4] == 71); Step("i"); return 0; } static void* __fastcall Cached(void* self, int, void* b) { CHECK(self == g_m + 0x284 / 4 && b == g_b); Step("c"); return 0; }
static long Run(long ok, int packed) { g_b[1] = 5; g_b[2] = 10; g_b[3] = 0; g_b[4] = 33; g_b[5] = 0x55550001 | (packed << 8); g_b[6] = 500; g_m[0x35c / 4] = 70; return Dirty((CStreamBuffer*)g_b)->FinishLoading((CSoundEventManager*)g_m, ok); }
int main()
{
    *(void**)(g_m + 0x314 / 4) = &g_t[0]; *(void**)(g_m + 0x2b4 / 4) = &g_t[1]; *(void**)(g_m + 0x284 / 4) = &g_t[2]; g_t[0].slot[8] = Remove; g_t[1].slot[9] = Idle; g_t[2].slot[9] = Cached;
    CHECK(Run(1, 0) == -1 && g_b[4] == 0); ORDER("U5"); g_b[0] = 0x100; CHECK(Run(0, 0) == -1 && g_b[4] == 0); ORDER("U5"); CHECK(Run(1, 0) == 0 && g_b[5] == 0x55550003 && g_b[2] == 10 && g_b[1] == 5 && g_b[4] == 0 && g_b[6] == 500); ORDER("U5?ric");
    CHECK(Run(1, 1) == 0 && g_b[2] == 16 && g_b[6] == 400 && g_b[5] == 0x55550003); ORDER("U5L5g5xU5?ric"); g_extent = -1; CHECK(Run(1, 1) == -1 && g_b[2] == 10 && g_b[5] == 0x55550101); ORDER("U5L5g5xU5"); g_extent = 0; g_playable = -1; g_at = 16; CHECK(Run(1, 1) == 0 && g_b[1] == 8 && g_b[2] == 0); ORDER("U5L5g5xU5?nL5L8g5g8dU8U5F5ric");
    g_at = 10; g_decode = -1; CHECK(Run(1, 0) == -1 && g_b[1] == 8 && g_b[2] == 0 && g_m[0x35c / 4] == 70); ORDER("U5?nL5L8g5g8dU8U5F5"); g_new = -1; CHECK(Run(1, 0) == -1 && g_b[1] == 5); ORDER("U5?n");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c26090_TEST FAIL\n"); return 1; }
    printf("00c26090_TEST PASS\n");
    return 0;
}
