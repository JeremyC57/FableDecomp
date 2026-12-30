// Behaviour test of 0x00C20A20, run on the object of the row: state 1 is checked, buffer and player are kept, the buffer gets twice the priority as users, the player gets mode with position or pan, sample position, pitch and gain; state 6
#define ROW "00c20a20"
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
CSoundPosition::CSoundPosition() { x = y = z = 0.0f; w = 0; } struct CQuadHolder { CSoundPosition GetValue() const; float GetPitch(const CSoundEventManager*) const; float GetGain(const CSoundEventManager*) const; float GetPan() const; }; struct CPhysicalPlayer { void Play(CSoundEventManager*, SPlayDesc*, CSoundEvent*, SSamplePlaybackPosition*, float, float); }; static long g_mode; CSoundPosition CQuadHolder::GetValue() const { CHECK((void*)this == g_e + 14 && g_mode); Step("q"); return *(const CSoundPosition*)this; }
#define Q CHECK((void*)this == g_e + 14 && (void*)m == g_m)
float CQuadHolder::GetPitch(const CSoundEventManager* m) const { Q; return 0.75f; } float CQuadHolder::GetGain(const CSoundEventManager* m) const { Q; return 0.5f; } float CQuadHolder::GetPan() const { CHECK((void*)this == g_e + 14 && !g_mode); return 0.125f; }
void CPhysicalPlayer::Play(CSoundEventManager* m, SPlayDesc* d, CSoundEvent* e, SSamplePlaybackPosition* at, float pitch, float gain) { CHECK((void*)this == g_p && (void*)m == g_m && (void*)e == g_e && (void*)at == g_e + 1 && pitch == 0.75f && gain == 0.5f && d->mode == g_mode && d->least == 0.0f && d->most == 0.0f); if (g_mode) CHECK(!memcmp(&d->at, g_e + 14, 16)); else CHECK(d->pan == 0.125f); Step("P"); }
int main()
{
    for (int k = 0; k < 2; ++k) { for (int i = 0; i < 0xb4 / 4; ++i) g_e[i] = 0x100 + i; g_e[5] = 33; g_e[18] = g_mode = k * 7; Dirty((CSoundEvent*)g_e)->PlayPhysical((CSoundEventManager*)g_m, (CStreamBuffer*)g_b, (CPhysicalPlayer*)g_p); ORDER(k ? "cq+P" : "c+P"); CHECK(g_users == 66 && g_e[41] == (long)g_b && g_e[40] == (long)g_p && State() == 6 && g_e[42] == 0x100 + 42 && g_e[44] == 0x100 + 44); }
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c20a20_TEST FAIL\n"); return 1; }
    printf("00c20a20_TEST PASS\n");
    return 0;
}
