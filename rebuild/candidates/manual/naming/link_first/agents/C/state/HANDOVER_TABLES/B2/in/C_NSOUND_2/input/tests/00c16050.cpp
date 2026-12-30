// Behaviour test of 0x00C16050, run on the object of the row: system, send faders and gains in their places; the instance manager gets file manager, granularity and the two buffer counts, the three PCM counts and the gain; no memory leaves none
#define ROW "00c16050"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#include <new>
#include "libpk/CSoundPlayer.h"
#include "engine/LHA_CSystem.h"
struct PKCBufferedReaderParams { long a, b, c; }; class PKCFileManager; struct CInstanceManager { CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long samples, unsigned long prime, float gain); };
static long g_mem[0x340 / 4]; static int g_fail; static long g_a[7]; static float g_gain; static unsigned g_size; void* __cdecl operator new(unsigned int size) { g_size = size; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void* p) { CHECK(p == g_mem); Step("d"); }
CInstanceManager::CInstanceManager(PKCFileManager* f, const PKCBufferedReaderParams& s, unsigned long a, unsigned long b, unsigned long c, float g) { CHECK(this == (void*)g_mem); long v[7] = { (long)f, s.a, s.b, s.c, a, b, c }; memcpy(g_a, v, sizeof v); g_gain = g; Step("m"); }
float CSoundPlayer::GetGain() { CHECK(Gain == 1.0f && Pitch == 1.0f && !Instances); Step("g"); return 0.25f; } CSoundPlayer::~CSoundPlayer() { }
static int g_slot; void CSoundPlayer::Play(const unsigned short*, const LHA::CMusicPlayOptions&) { g_slot = 1; } void CSoundPlayer::Stop(unsigned int) { g_slot = 2; } void CSoundPlayer::SetGlobalGain(float) { g_slot = 3; } void CSoundPlayer::SetGlobalPitch(float) { g_slot = 4; } void CSoundPlayer::SetGlobalPan(float) { g_slot = 5; }
LHA::CMusicSystem::EStatus CSoundPlayer::GetEngineStatus(float&) { g_slot = 6; return E_STATUS_STOPPED; } void CSoundPlayer::SetOutputPCMBufferCount(unsigned int) { g_slot = 7; } void CSoundPlayer::SetOutputPCMBufferSampleSize(unsigned int) { g_slot = 8; } void CSoundPlayer::SetOutputPCMPreloadBufferCount(unsigned int) { g_slot = 9; }
void CSoundPlayer::SetDiskByteGranularity(unsigned int) { g_slot = 10; } void CSoundPlayer::SetDiskFrontBufferCount(unsigned int) { g_slot = 11; } void CSoundPlayer::SetDiskBackBufferCount(unsigned int) { g_slot = 12; }
int main()
{
    static long system[0x20]; system[0x5c / 4] = 0x1234; LHA::CInitialiseMusicOptions o; o.GainSendFaders = 0x11; o.PitchSendFaders = 0x22; o.OutputPCMBufferCount = 4; o.OutputPCMBufferSampleSize = 512; o.OutputPCMPreloadBufferCount = 2; o.DiskByteGranularity = 21; o.DiskFrontBufferCount = 23; o.DiskBackBufferCount = 22;
    long raw[7]; memset(raw, 0x55, sizeof raw); CSoundPlayer* p = new (raw) CSoundPlayer((CSoundSystem*)system, o, 0); ORDER("gnm"); CHECK((void*)p == raw && raw[1] == (long)system && raw[2] == (long)g_mem && raw[3] == 0x220011 && F(raw, 0x10) == 1.0f && F(raw, 0x14) == 1.0f && raw[6] == 0x55555555 && g_size == 0x340);
    long want[7] = { 0x1234, 21, 22, 23, 4, 512, 2 }; CHECK(!memcmp(g_a, want, sizeof want) && g_gain == 0.25f); LHA::CMusicSystem* i = p; i->Stop(0); CHECK(g_slot == 2); i->SetDiskBackBufferCount(0); CHECK(g_slot == 12); i->SetGlobalPan(0); CHECK(g_slot == 5);
    g_fail = 1; new (raw) CSoundPlayer((CSoundSystem*)system, o, 0); ORDER("gn"); CHECK(raw[2] == 0);
    if (g_bad) { printf("00c16050_TEST FAIL\n"); return 1; }
    printf("00c16050_TEST PASS\n");
    return 0;
}
