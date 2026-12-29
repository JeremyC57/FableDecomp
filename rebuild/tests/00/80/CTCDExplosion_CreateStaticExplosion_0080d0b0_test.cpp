// Behaviour test for 0x0080D0B0: CTCDExplosion::CreateStaticExplosion()
// A line of four damage radii gives five emitters, at the start of the line and one radius apart; each that lives is remembered with the frame. A point gives one; no emitter definition gives none and leaves the flag. The camera shakes at the middle of the line only when the definition says so.
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define private public            // the function is private
#define protected public
#include "0080d0b0.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
extern const float DELTA_NOTIONAL_ZERO = 1e-4f;
static char g_self[0x80], g_def[0x80], g_thing[8][0xA0], g_world; static int g_emitters, g_deaths, g_shakes, g_pushes, g_turned, g_frame; static long g_live; static C3DVector g_at[8], g_shake;
static void* g_manager; NParticleEngine::CParticleEmitterManager& __fastcall NParticleEngine::GetParticleEmitterManager() { Log("manager"); return *(CParticleEmitterManager*)&g_manager; }
namespace { float __fastcall GetExplosionEffectInterpolate(const CExplosionDef& def, float radius) { CHECK((const char*)&def == g_def && radius == 2.0f); return 0.25f; } }
C3DVector& C3DVector::AccurateNormalise() { ++g_turned; float n = (float)sqrt(X * X + Y * Y + Z * Z); X /= n; Y /= n; Z /= n; return *this; }
CThing* __fastcall CTCDParticleEmitter::Create(long small_id, long large_id, float interpolate, const C3DVector& pos, bool flag)
{
    CHECK(small_id == At<long>(g_def, 0x3C) && large_id == 22 && interpolate == 0.25f && !flag && g_emitters < 8); g_at[g_emitters] = pos; int k = g_emitters++; if (g_live == k) return 0; At<char>(g_thing[k], 0x91) = k == g_deaths; return (CThing*)g_thing[k];
}
CWorld& CTCBase::GetWorld() const { CHECK((const char*)this == g_self); return *(CWorld*)&g_world; }
long __fastcall CWorld::GetFrame() { return ++g_frame; }
static int g_held; CBaseIntelligentPointer::CBaseIntelligentPointer() { At<void*>(this, 4) = 0; ++g_held; } CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_held; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return At<CBaseObject*>((void*)this, 4); } void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { At<CBaseObject*>(this, 4) = item; }
static void* g_kept[8]; static long g_keptFrame[8];
namespace std { template<> void vector<pair<CIntelligentPointer<CThing>, long> >::push_back(const pair<CIntelligentPointer<CThing>, long>& x) { CHECK((char*)this == g_self + 0x40); g_kept[g_pushes] = x.first.GetPItem(); g_keptFrame[g_pushes++] = x.second; } }
CThing* __fastcall CTCDRumble::Create(const C3DVector& pos, EQuakeStrength strength, EQuakeLength length, bool global) { ++g_shakes; g_shake = pos; CHECK((long)strength == 3 && (long)length == 4 && !global); return 0; }
static void Run(const C3DVector& start, const C3DVector& end, long small_id, bool shake, int live, int dead)
{
    memset(g_self, 0, sizeof g_self); memset(g_def, 0, sizeof g_def); At<float>(g_self, 0x0C) = 2.0f; At<C3DVector>(g_self, 0x20) = start; At<C3DVector>(g_self, 0x2C) = end; At<void*>(g_self, 0x38) = g_def; At<long>(g_def, 0x3C) = small_id; At<long>(g_def, 0x40) = 22; At<bool>(g_def, 0x66) = shake; At<long>(g_def, 0x68) = 3; At<long>(g_def, 0x6C) = 4;
    g_emitters = g_shakes = g_pushes = g_turned = 0; g_live = live; g_deaths = dead; ((CTCDExplosion*)g_self)->CreateStaticExplosion(); EXPECT("manager "); CHECK(g_held == 0);
}
int main()
{
    int i; Run(C3DVector(1.0f, 2.0f, 3.0f), C3DVector(1.0f, 2.0f, 11.0f), 0, true, -1, -1); CHECK(g_emitters == 5 && g_pushes == 5 && g_turned == 1 && At<char>(g_self, 0x3C) == 1 && At<char>(g_self, 0x3D) == 0);
    for (i = 0; i < 5; ++i) CHECK(g_at[i].X == 1.0f && g_at[i].Y == 2.0f && g_at[i].Z == 3.0f + 2.0f * i && g_kept[i] == g_thing[i] && g_keptFrame[i] == i + 1);
    CHECK(g_shakes == 1 && g_shake.X == 1.0f && g_shake.Y == 2.0f && g_shake.Z == 7.0f);
    Run(C3DVector(1.0f, 2.0f, 3.0f), C3DVector(9.0f, 2.0f, 3.0f), 11, false, 1, 3); CHECK(g_emitters == 5 && g_pushes == 3 && g_shakes == 0); CHECK(g_kept[0] == g_thing[0] && g_kept[1] == g_thing[2] && g_kept[2] == g_thing[4]); CHECK(g_at[4].X == 9.0f && g_at[4].Z == 3.0f); CHECK(g_keptFrame[0] == 6 && g_keptFrame[2] == 8);
    Run(C3DVector(1.0f, 2.0f, 3.0f), C3DVector(1.0f, 2.0f, 3.0f), 11, false, -1, -1); CHECK(g_emitters == 1 && g_turned == 0 && g_at[0].Y == 2.0f && g_pushes == 1);
    Run(C3DVector(1.0f, 2.0f, 3.0f), C3DVector(3.0f, 8.0f, 3.0f), -1, true, -1, -1); CHECK(g_emitters == 0 && g_pushes == 0 && At<char>(g_self, 0x3C) == 0 && g_shakes == 1 && g_shake.X == 2.0f && g_shake.Y == 5.0f && g_shake.Z == 3.0f);
    printf(g_fails ? "0080d0b0_TEST FAIL\n" : "0080d0b0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
