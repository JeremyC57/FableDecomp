// Behaviour test of 0x00C26480, run on the object of the row: the buffer leaves the busy list and loses the users; with users left it goes back, state 2; without, its memory is unlocked, it gets the next stamp and joins the idle list, state 3
#define ROW "00c26480"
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
struct CSoundEventManager; struct CStreamBuffer { void AddUsers(CSoundEventManager*, long); void RemoveUsers(CSoundEventManager*, long); }; class PKCHandleBasedMemoryPool { public: void Lock(long); void Unlock(long); }; static long g_m[0x890 / 4], g_b[11]; static Table g_busy, g_idle; void PKCHandleBasedMemoryPool::Lock(long h) { CHECK((void*)this == g_m + 0x360 / 4 && h == 5); Step("L"); } void PKCHandleBasedMemoryPool::Unlock(long h) { CHECK((void*)this == g_m + 0x360 / 4 && h == 5); Step("U"); }
static void* __fastcall BusyOut(void* self, int, void* b) { CHECK(self == g_m + 0x2e4 / 4 && b == g_b); Step("b"); return 0; } static void* __fastcall BusyIn(void* self, int, void* b) { CHECK(self == g_m + 0x2e4 / 4 && b == g_b); Step("B"); return 0; } static void* __fastcall IdleOut(void* self, int, void* b) { CHECK(self == g_m + 0x2b4 / 4 && b == g_b); Step("i"); return 0; } static void* __fastcall IdleIn(void* self, int, void* b) { CHECK(self == g_m + 0x2b4 / 4 && b == g_b); Step("I"); return 0; }
static void Set(int state, long users) { memset(g_b, 0x55, sizeof g_b); g_b[1] = 5; g_b[4] = users; *(unsigned char*)(g_b + 5) = (unsigned char)state; *(void**)(g_m + 0x2e4 / 4) = &g_busy; *(void**)(g_m + 0x2b4 / 4) = &g_idle; g_busy.slot[8] = BusyOut; g_busy.slot[9] = BusyIn; g_idle.slot[8] = IdleOut; g_idle.slot[9] = IdleIn; g_m[0x35c / 4] = 70; }
int main()
{
    CStreamBuffer* b = (CStreamBuffer*)g_b; CSoundEventManager* m = (CSoundEventManager*)g_m; Set(2, 10); Dirty(b)->RemoveUsers(m, 3); ORDER("bB"); CHECK(g_b[4] == 7 && g_b[5] == 0x55555502 && g_b[3] == 0x55555555 && g_m[0x35c / 4] == 70); Set(1, 10); Dirty(b)->RemoveUsers(m, 3); ORDER("bB"); CHECK(g_b[5] == 0x55555502); Set(2, 4); Dirty(b)->RemoveUsers(m, 4); ORDER("bUI"); CHECK(g_b[4] == 0 && g_b[5] == 0x55555503 && g_b[3] == 70 && g_m[0x35c / 4] == 71);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c26480_TEST FAIL\n"); return 1; }
    printf("00c26480_TEST PASS\n");
    return 0;
}
