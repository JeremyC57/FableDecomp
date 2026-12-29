// Behaviour test of 0x00C20B00, run on the object of the row: state 1 is checked, the virtual player starts with sample, position and pitch, state 5
#define ROW "00c20b00"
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
struct CSoundEventManager; struct CSample; struct CStreamBuffer; struct CPhysicalPlayer; struct SSamplePlaybackPosition; static long g_e[0xb4 / 4], g_m[0x890 / 4], g_smp[8]; static Table g_t;
struct CSoundEvent { void CheckState(long); void WaitForMemory(CSoundEventManager*); void WaitForPhysicalPlayer(CSoundEventManager*, CStreamBuffer*); void PlayVirtual(CSoundEventManager*); }; class CSampleRef { public: CSample* GetSample() const; }; struct CQuadHolder { float GetPitch(const CSoundEventManager*) const; }; struct CVirtualPlayer { void Start(CSample*, SSamplePlaybackPosition*, float); };
void CSoundEvent::CheckState(long s) { CHECK((void*)this == g_e && s == 1); Step("c"); } CSample* CSampleRef::GetSample() const { CHECK((void*)this == g_e + 6); Step("s"); return (CSample*)g_smp; } float CQuadHolder::GetPitch(const CSoundEventManager* m) const { CHECK((void*)this == g_e + 14 && (void*)m == g_m); Step("p"); return 0.75f; }
void CVirtualPlayer::Start(CSample* s, SSamplePlaybackPosition* at, float pitch) { CHECK((void*)this == g_e + 30 && (void*)s == g_smp && (void*)at == g_e + 1 && pitch == 0.75f); Step("v"); }
int main()
{
    memset(g_e, 0x55, sizeof g_e); Dirty((CSoundEvent*)g_e)->PlayVirtual((CSoundEventManager*)g_m); ORDER("cspv"); for (int i = 0; i < 0xb4 / 4; ++i) if (i != 43) CHECK(g_e[i] == 0x55555555); CHECK(g_e[43] == (0x55550000 | 5));
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c20b00_TEST FAIL\n"); return 1; }
    printf("00c20b00_TEST PASS\n");
    return 0;
}
