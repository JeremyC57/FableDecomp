// Behaviour test of 0x00C20B50, run on the object of the row: state 6 is checked, slot 2 of the player gives its progress into the position at +4, the player lets go of the manager, the buffer loses twice the priority as users; buffer and player are forgotten, the buffer is the answer, state 1
#define ROW "00c20b50"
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
struct CSoundEventManager; struct CStreamBuffer; struct CPhysicalPlayer; struct CSoundPosition { float x, y, z; long w; CSoundPosition(); }; struct SPlayDesc { long mode; CSoundPosition at; float range[2]; float pan, least, most; }; struct SSamplePlaybackPosition; struct CSoundEvent { void CheckState(long); void PlayPhysical(CSoundEventManager*, CStreamBuffer*, CPhysicalPlayer*); void SetPriority(CSoundEventManager*, long); CStreamBuffer* StopWaitingForPhysicalPlayer(CSoundEventManager*); CStreamBuffer* StopPhysical(CSoundEventManager*); };
struct CStreamBuffer { void AddUsers(CSoundEventManager*, long); void RemoveUsers(CSoundEventManager*, long); }; static long g_e[0xb4 / 4], g_m[0x890 / 4], g_b[11], g_p[4], g_state = 1; static long g_users; void CSoundEvent::CheckState(long s) { CHECK((void*)this == g_e && s == g_state); Step("c"); }
void CStreamBuffer::AddUsers(CSoundEventManager* m, long n) { CHECK((void*)this == g_b && (void*)m == g_m); g_users = n; Step("+"); } void CStreamBuffer::RemoveUsers(CSoundEventManager* m, long n) { CHECK((void*)this == g_b && (void*)m == g_m); g_users = n; Step("-"); }
static unsigned short& State() { return *(unsigned short*)(g_e + 43); }
struct CCodaPlayback { void Detach(CSoundEventManager*); }; void CCodaPlayback::Detach(CSoundEventManager* m) { CHECK((void*)this == g_p && (void*)m == g_m); Step("d"); } static Table g_v; typedef void* (__fastcall* READ)(void*, int, void*, void*); static void* __fastcall Read(void* self, int, void* m, void* at) { CHECK(self == g_p && m == g_m && at == g_e + 1); Step("g"); return 0; }
int main()
{
    g_state = 6; *(void**)g_p = &g_v; g_v.slot[2] = (SLOT)(READ)Read; g_e[5] = 33; g_e[40] = (long)g_p; g_e[41] = (long)g_b; CHECK((void*)Dirty((CSoundEvent*)g_e)->StopPhysical((CSoundEventManager*)g_m) == g_b); ORDER("cgd-"); CHECK(g_users == 66 && !g_e[40] && !g_e[41] && State() == 1);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c20b50_TEST FAIL\n"); return 1; }
    printf("00c20b50_TEST PASS\n");
    return 0;
}
