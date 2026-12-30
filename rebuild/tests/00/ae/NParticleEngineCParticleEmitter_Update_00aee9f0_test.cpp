// Behaviour test for 0x00AEE9F0 CParticleEmitter::Update, linked with the row's object: first use initialises; a sleeping emitter does nothing; the velocity is written once the last position or the velocity is not near zero, the last position always; the creation-disabled mark follows waiting, 2D and the distance to the camera; every enabled system that is not dead is updated with the parameters of the emitter; without one the emitter is killed.
#include <stdio.h>
#include <string.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
static void FillStack() { unsigned char area[1024]; memset(area, 0x5a, sizeof area); }     // what the row reads without writing it is 0x5A
extern const float DELTA_NOTIONAL_ZERO = 0.0001f;
struct SEnvironment { void** Table; };
struct SSystem { char Pad[0x50]; unsigned char Bits; char Pad2[0x2f]; };
struct SPointer { SSystem* Data; void* Info; };
#pragma pack(push, 1)
struct SEmitter { char Pad[8]; SPointer *First, *Last, *End; char Update[0x24]; char Pad2[8]; unsigned short Bits; char Pad3[4]; float OldPos[3], Velocity[3]; char Pad4[0x76]; float Place[3]; char Pad5[0x7c]; float MaxDrawDistance; char Pad6[12]; };
#pragma pack(pop)
static SEnvironment g_environment; static float g_camera[3]; static unsigned short g_begin; static int g_strange;
extern "C" bool __fastcall Initialise(SEmitter* self, void*, void* engine) { LOG('I', self, engine, 0); self->Bits = (unsigned short)(self->Bits | g_begin); return true; }
extern "C" void* __fastcall Environment() { LOG('E', 0, 0, 0); return &g_environment; }
static void __fastcall Other(void*, void*, void*) { ++g_strange; }
static void __fastcall CameraPos(void* self, void*, float* place) { LOG('C', self, 0, 0); memcpy(place, g_camera, sizeof g_camera); }
extern "C" void __fastcall UpdateSystem(void* self, void*, const void* parameters) { LOG('U', self, parameters, 0); }
extern "C" void __fastcall Kill(void* self) { LOG('K', self, 0, 0); }
#pragma NAME("?Initialise@CParticleEmitter@NParticleEngine@@QAE_NPAVCIEngine@@@Z", "@Initialise@12")
#pragma NAME("?GetEnvironmentInteraction@NParticleEngine@@YIAAVCAEnvironmentInteraction@1@XZ", "@Environment@0")
#pragma NAME("?Update@CParticleSystem@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z", "@UpdateSystem@12")
#pragma NAME("?Kill@CParticleEmitter@NParticleEngine@@QAEXXZ", "@Kill@4")
extern "C" void __fastcall Update(SEmitter* self);
#pragma NAME("@Update@4", "?Update@CParticleEmitter@NParticleEngine@@QAEXXZ")

static const float VECTORS[][4] = {                                     // the last number: is it more than near zero?
    { 0, 0, 0, 0 }, { 0.00009f, 0, 0, 0 }, { 0, 0.00009f, 0, 0 }, { 0, 0, 0.00009f, 0 }, { 0.00011f, 0, 0, 1 }, { 0, -0.00011f, 0, 1 }, { 0, 0, 0.00011f, 1 },
    { 0.00006f, 0.00006f, 0.00006f, 1 }, { 0.00005f, -0.00005f, 0.00005f, 0 }, { 3, 4, 5, 1 } };
static const float CAMERAS[][5] = {                                     // place, draw distance, is the emitter within it?
    { 10, 20, 30, 1, 1 }, { 13, 20, 30, 3, 0 }, { 13, 20, 30, 3.5f, 1 }, { 10, 24, 30, 4, 0 }, { 10, 24, 30, 4.5f, 1 }, { 10, 20, 35, 5, 0 }, { 10, 20, 25, 5.5f, 1 }, { 12, 17, 36, 7, 0 }, { 12, 17, 36, 7.5f, 1 } };

int main()
{
    if (sizeof(SEmitter) != 0x16c || (char*)&((SEmitter*)0)->MaxDrawDistance != (char*)0x15c || (char*)((SEmitter*)0)->Place != (char*)0xd4) return 2;
    static void* table[12]; static SEmitter e, want; static SSystem system[3]; static SPointer list[3]; int i;
    for (i = 0; i < 12; ++i) table[i] = (void*)Other;
    table[6] = (void*)CameraPos; g_environment.Table = table;
    for (int o = 0; o < 10; ++o) for (int v = 0; v < 10; ++v) for (int c = 0; c < 9; ++c) for (int mode = 0; mode < 64; ++mode) {
        int n = mode & 3, systems = (o * 7 + v * 5 + c * 3 + mode) & 63; bool ready = (mode & 4) != 0, disabled = (mode & 8) != 0, waiting = (mode & 16) != 0, flat = (mode & 32) != 0;
        g_case = ((o * 10 + v) * 10 + c) * 100 + mode; g_calls = 0; memset(&e, 0x5a, sizeof e); memset(system, 0xff, sizeof system);
        for (i = 0; i < 3; ++i) { list[i].Data = &system[i]; list[i].Info = 0; system[i].Bits = (unsigned char)(0xf9 | (systems >> i * 2 & 3) << 1); }
        e.First = list; e.Last = list + n; e.End = list + 3; e.Bits = (unsigned short)(0xf03f | (ready ? 0x100 : 0) | (disabled ? 0x40 : 0) | (waiting ? 0x200 : 0) | (flat ? 0x800 : 0)); g_begin = 0x100;
        memcpy(e.OldPos, VECTORS[o], 12); memcpy(e.Velocity, VECTORS[v], 12); memcpy(g_camera, CAMERAS[c], 12); e.MaxDrawDistance = CAMERAS[c][3]; e.Place[0] = 10; e.Place[1] = 20; e.Place[2] = 30; want = e;
        FillStack(); Update(&e); int k = 0;
        if (!ready) { CHECK(IS(k, 'I', &e, 0, 0)); ++k; want.Bits |= 0x100; }
        if (VECTORS[o][3] != 0 || VECTORS[v][3] != 0) for (i = 0; i < 3; ++i) want.Velocity[i] = e.Place[i] - want.OldPos[i];
        memcpy(want.OldPos, e.Place, 12); CHECK(IS(k, 'E', 0, 0, 0) && IS(k + 1, 'C', &g_environment, 0, 0)); k += 2;
        bool off = waiting || (!flat && CAMERAS[c][4] == 0); want.Bits = (unsigned short)((want.Bits & ~0x40) | (off ? 0x40 : 0)); int running = 0;
        for (i = 0; i < n; ++i) if ((systems >> i * 2 & 3) == 1) { CHECK(IS(k, 'U', &system[i], e.Update, 0)); ++k; ++running; }
        if (running == 0) { CHECK(IS(k, 'K', &e, 0, 0)); ++k; }
        CHECK(g_calls == k && g_strange == 0 && memcmp(&e, &want, sizeof e) == 0);
    }
    for (int s = 0; s < 4; ++s) {                                       // asleep, before the call or by Initialise
        g_case = -1 - s; g_calls = 0; memset(&e, 0x5a, sizeof e); e.First = e.Last = e.End = list; g_begin = (unsigned short)(s & 1 ? 0x100 : 0x500); e.Bits = (unsigned short)(0xf03f | (s & 1 ? 0x400 : 0) | (s & 2 && s & 1 ? 0x100 : 0)); want = e;
        FillStack(); Update(&e); bool first = (want.Bits & 0x100) == 0; if (first) { CHECK(IS(0, 'I', &e, 0, 0)); want.Bits |= g_begin; }
        CHECK(g_calls == (first ? 1 : 0) && memcmp(&e, &want, sizeof e) == 0);
    }
    puts("00aee9f0_TEST PASS");
    return 0;
}
