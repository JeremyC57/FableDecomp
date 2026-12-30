// Behaviour test of 0x00C10C90, run on the object of the row: a free player at once; else the event found for the priority gives its player back, and the next free one is the answer; without such an event none
#define ROW "00c10c90"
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
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
struct CSoundEventManager; struct CPhysicalPlayer; struct CSoundEvent { void YieldPhysicalPlayer(CSoundEventManager*); }; struct CSoundEventEntry; struct CSoundEventSet { void* GetFreeSlot(); CSoundEventEntry* FindEntry(unsigned long); }; struct CSoundEventManager { CPhysicalPlayer* GetPhysicalPlayer(unsigned long); }; static long g_m[0x890 / 4], g_e[4]; static void *g_slot[2], *g_entry[2]; static int g_n; static bool g_has;
void* CSoundEventSet::GetFreeSlot() { CHECK((void*)this == g_m + 11); Step("f"); return g_slot[g_n++]; } CSoundEventEntry* CSoundEventSet::FindEntry(unsigned long p) { CHECK((void*)this == g_m + 11 && p == 77); Step("e"); return g_has ? (CSoundEventEntry*)g_entry : 0; } void CSoundEvent::YieldPhysicalPlayer(CSoundEventManager* m) { CHECK((void*)this == g_e && (void*)m == g_m); Step("y"); }
int main()
{
    CSoundEventManager* m = (CSoundEventManager*)g_m; g_slot[0] = (void*)0x11; g_entry[1] = g_e; CHECK((void*)Dirty(m)->GetPhysicalPlayer(77) == (void*)0x11); ORDER("f"); g_slot[0] = 0; g_slot[1] = (void*)0x22; g_n = 0; CHECK(!Dirty(m)->GetPhysicalPlayer(77)); ORDER("fe"); g_has = true; g_n = 0; CHECK((void*)Dirty(m)->GetPhysicalPlayer(77) == (void*)0x22); ORDER("feyf");
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c10c90_TEST FAIL\n"); return 1; }
    printf("00c10c90_TEST PASS\n");
    return 0;
}
