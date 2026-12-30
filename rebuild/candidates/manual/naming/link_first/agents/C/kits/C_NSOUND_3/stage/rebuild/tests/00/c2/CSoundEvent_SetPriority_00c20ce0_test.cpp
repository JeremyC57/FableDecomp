// Behaviour test of 0x00C20CE0, run on the object of the row: nothing for the same priority; else the event leaves the list by priority and joins it again; waiting for a player or for memory it changes places in that list, and its buffer changes its users: once the priority while it waits, twice while it plays
#define ROW "00c20ce0"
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
struct List { Table table; char out[3], in[3]; long at; }; static List g_l[3]; static void* __fastcall Out(void* self, int, void* e) { CHECK(e == g_e && g_e[5] == 33); for (int i = 0; i < 3; ++i) if (self == (char*)g_m + g_l[i].at) { Step(g_l[i].out); return 0; } CHECK(!"list"); return 0; } static void* __fastcall In(void* self, int, void* e) { CHECK(e == g_e && g_e[5] == 50); for (int i = 0; i < 3; ++i) if (self == (char*)g_m + g_l[i].at) { Step(g_l[i].in); return 0; } CHECK(!"list"); return 0; }
static void Run(int state, long priority) { memset(g_e, 0, sizeof g_e); g_e[5] = 33; State() = (unsigned short)state; g_e[41] = (long)g_b; Dirty((CSoundEvent*)g_e)->SetPriority((CSoundEventManager*)g_m, priority); CHECK(g_e[5] == priority && State() == state); }
int main()
{
    g_state = -1; static const long at[3] = { 0x164, 0x194, 0x1c4 }; for (int i = 0; i < 3; ++i) { g_l[i].at = at[i]; g_l[i].out[0] = (char)('p' + (i == 1 ? -3 : i == 2 ? 2 : 0)); g_l[i].in[0] = (char)(g_l[i].out[0] - 32); *(void**)((char*)g_m + at[i]) = &g_l[i].table; g_l[i].table.slot[8] = Out; g_l[i].table.slot[9] = In; }
    Run(3, 33); ORDER("c"); Run(1, 50); ORDER("crR"); Run(3, 50); ORDER("c-prR+P"); CHECK(g_users == 50); Run(4, 50); ORDER("cmrRM"); Run(6, 50); ORDER("c-rR+"); CHECK(g_users == 100);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c20ce0_TEST FAIL\n"); return 1; }
    printf("00c20ce0_TEST PASS\n");
    return 0;
}
