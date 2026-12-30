// Behaviour test for 0x006E14E0 CTCDParticleEmitter::CreateParticleWaitingFor, linked with the row's object: an interpolated or a plain emitter is made at the place of the thing; it takes the update parameters, the creation-disabled and the always-update mark, becomes the emitter of the component, and the waiting and its parameters end. Without an emitter nothing changes.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SPointer { void* Table; void* Data; };                           // CIntelligentPointer
struct SInfo { long Count; void (__fastcall *Delete)(void* data); void* Data; };
struct SParams { bool Interpolating, Disabled, UpdateSet, Always; long Start, End; float Interpolate; float RightHanded[6]; char Update[0x24]; };
struct SThing { char Pad[0x91]; unsigned char Flags; char Pad2[0x20]; float Position[3]; };
struct SEmitter { char Pad[0x40]; unsigned short Bits; char Pad2[2]; unsigned char Bits2; char Pad3[0x40]; };
struct SComponent { long Table; SThing* Thing; char Pad[8]; long Type; char Pad2[8]; SPointer Attached; char Pad3[0x18]; SParams* Params; SInfo* Info; unsigned char Bits, Bits2; char Pad4[0x10]; };
static SEmitter* g_emitter; static void* g_position; static bool g_bullet; static float g_interpolate; static int g_manager;
static void __fastcall DeleteParams(void* data) { LOG('X', data, 0, 0); }
void __cdecl operator delete(void* p) { LOG('d', p, 0, 0); }
extern "C" void* __fastcall GetPosition(SThing* self) { return self->Position; }
extern "C" void* __fastcall Manager() { return &g_manager; }
extern "C" void* __fastcall MakeInterpolated(void* self, void*, long start, long end, float t, const void* at, const void* set, bool flag) { LOG(self == &g_manager && at == g_position && !flag ? 'I' : '?', start, end, set); g_interpolate = t; return g_emitter; }
extern "C" void* __fastcall MakePlain(void* self, void*, long id, const void* at, bool flag, const void* set) { LOG(self == &g_manager && at == g_position ? 'E' : '?', id, flag, set); return g_emitter; }
extern "C" void __fastcall SetParameters(void* self, void*, const void* p) { LOG('U', self, p, 0); }
extern "C" void __fastcall SetEmitter(SComponent* self, void*, void* emitter) { LOG((self->Bits & 1) && self->Params ? 'P' : '?', self, emitter, 0); }
extern "C" void* __fastcall GetItem(SPointer* self) { return self->Data; }
extern "C" bool __fastcall Bullet(void*) { return g_bullet; }
#pragma NAME("?GetPos@CThing@@QBEABVC3DVector@@XZ", "@GetPosition@4")
#pragma NAME("?GetParticleEmitterManager@NParticleEngine@@YIAAVCParticleEmitterManager@1@XZ", "@Manager@0")
#pragma NAME("?CreateInterpolatedEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JJMABVC3DVector@@ABVCRightHandedSet@@_N@Z", "@MakeInterpolated@32")
#pragma NAME("?CreateEmitter@CParticleEmitterManager@NParticleEngine@@QAEPAVCParticleEmitter@2@JABVC3DVector@@_NABVCRightHandedSet@@@Z", "@MakePlain@24")
#pragma NAME("?SetUpdateParameters@CParticleEmitter@NParticleEngine@@QAEXABV?$CParticleUpdateParameters@KK@2@@Z", "@SetParameters@12")
#pragma NAME("?SetPEmitter@CTCDParticleEmitter@@AAEXPAVCParticleEmitter@NParticleEngine@@@Z", "@SetEmitter@12")
#pragma NAME("?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ", "@GetItem@4")
#pragma NAME("?IsAffectedByBulletTime@CThing@@QBE_NXZ", "@Bullet@4")
extern "C" void __fastcall Create(SComponent* self);
#pragma NAME("@Create@4", "?CreateParticleWaitingFor@CTCDParticleEmitter@@AAEXXZ")

int main()
{
    static SComponent c, before; static SEmitter emitter; static SThing thing, other; static SParams params; static SInfo info; g_position = &thing.Position;
    for (int mode = 0; mode < 512; ++mode) for (int who = 0; who < 4; ++who) {
        g_case = mode * 10 + who; g_calls = 0; int k; memset(&c, 0, sizeof c); memset(&emitter, 0xff, sizeof emitter); memset(&params, 0, sizeof params);
        bool made = (mode & 1) != 0, attached = (mode & 32) != 0, always = (mode & 16) != 0, disabled = (mode & 4) != 0;
        params.Interpolating = (mode & 2) != 0; params.Disabled = disabled; params.UpdateSet = (mode & 8) != 0; params.Always = always; params.Start = 11; params.End = 12; params.Interpolate = 0.75f; if (mode & 64) { emitter.Bits = 0; emitter.Bits2 = 0; }
        c.Thing = &thing; c.Type = 21; c.Attached.Data = who ? &other : 0; other.Flags = who == 2 ? 0xff : 0xfe; g_bullet = who == 3; c.Params = &params; c.Info = mode & 128 ? &info : 0; info.Count = mode & 256 ? 2 : 1; info.Delete = DeleteParams; info.Data = &params; c.Bits = 0xff; c.Bits2 = (unsigned char)(attached ? 0xfd : 0xfc);
        g_emitter = made ? &emitter : 0; unsigned short bits = emitter.Bits; unsigned char bits2 = emitter.Bits2; before = c;
        Create(&c);
        if (params.Interpolating) CHECK(IS(0, 'I', 11, 12, &params.RightHanded) && g_interpolate == 0.75f); else CHECK(IS(0, 'E', 21, 0, &params.RightHanded)); k = 1;
        if (!made) { CHECK(g_calls == 1 && memcmp(&c, &before, sizeof c) == 0); continue; }
        if (params.UpdateSet) { CHECK(IS(k, 'U', &emitter, &params.Update, 0)); ++k; }
        bool on = attached && (who == 1);                               // attached to a living thing that bullet time leaves alone
        CHECK(IS(k, 'P', &c, &emitter, 0)); ++k; CHECK(c.Info == 0 && c.Params == 0);
        bits = (unsigned short)((bits & ~0x40) | (disabled ? 0x240 : 0)); bits2 = (unsigned char)((bits2 & ~0x10) | (on || always ? 0x10 : 0)); CHECK(emitter.Bits == bits && emitter.Bits2 == bits2);
        if (mode & 128) { CHECK(info.Count == (mode & 256 ? 1 : 0)); if (!(mode & 256)) { CHECK(IS(k, 'X', &params, 0, 0) && IS(k + 1, 'd', &info, 0, 0)); k += 2; } }
        CHECK(g_calls == k && c.Bits == 0xfe && c.Bits2 == (before.Bits2 | (on ? 2 : 0)));
    }
    puts("006e14e0_TEST PASS");
    return 0;
}
