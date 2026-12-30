// Behaviour test of 0x00C1EA60, run on the object of the row: slot 2 of the sample gets the pool memory of the buffer; its answer is the answer
#define ROW "00c1ea60"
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
struct CSoundEventManager; struct CStreamBuffer { void* GetPoolData(CSoundEventManager*); }; struct CSample { long LoadData(CSoundEventManager*, CStreamBuffer*); }; static Table g_t; static void* g_s = &g_t; static long g_m[2], g_b[2]; void* CStreamBuffer::GetPoolData(CSoundEventManager* m) { CHECK((void*)this == g_b && (void*)m == g_m); Step("g"); return (void*)0x77; } static void* __fastcall Copy(void* self, int, void* p) { CHECK(self == &g_s && p == (void*)0x77); Step("c"); return (void*)-5; }
int main()
{
    g_t.slot[2] = Copy; CHECK(Dirty((CSample*)&g_s)->LoadData((CSoundEventManager*)g_m, (CStreamBuffer*)g_b) == -5); ORDER("gc");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1ea60_TEST FAIL\n"); return 1; }
    printf("00c1ea60_TEST PASS\n");
    return 0;
}
