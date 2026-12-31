// Behaviour test for 0x00726340, run on the object of the row: CApplyAdditionalPlayerImpulseIfTooClose::operator()(thing) -- a creature within the two radii plus 0.1 of the player is pushed away from the player, or along the player's facing when both stand on one spot; an AI creature is told when the player is walking
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Vec { float X, Y, Z; }; struct Entry { long Key; void* Component; };
static char g_phys[2][0x100], g_things[2][0x140]; static Vec g_pos[2]; static Entry g_list[2][3]; static void* g_table[128]; static int g_component[2][4], g_world, g_seed; static void* g_game[16]; extern "C" void* g_mainGame; void* g_mainGame = g_game;
// what the callees answer
static bool g_solid[2], g_collides[2], g_pushable, g_modeAllows; static long g_frame; static float g_random; static Vec g_facing;
// what they were given
static Vec g_impulse; static float g_turns, g_range;
static int Who(const void* thing) { CHECK(thing == g_things[0] || thing == g_things[1]); return thing == g_things[1]; }
static int Body(const void* physics) { CHECK(physics == g_phys[0] || physics == g_phys[1]); return physics == g_phys[1]; }
static void Wrong() { ++g_fails; printf("unexpected virtual call\n"); exit(1); }
static bool Near(double a, double b) { return fabs(a - b) <= 1e-4 * (1 + fabs(b)); }
static int __fastcall Collides(const void* self) { int k = Body(self); Log(k ? "collides" : "own-collides"); return g_collides[k]; }
static void* __fastcall Facing(const void* self, void*, Vec* result) { CHECK(Body(self) == 0); Log("facing"); *result = g_facing; return result; }
static int __fastcall Pushable(const void* self) { CHECK(Body(self) == 1); Log("pushable"); return g_pushable; }
static void __fastcall Impulse(void* self, void*, const Vec* v) { CHECK(Body(self) == 1); Log("impulse"); g_impulse = *v; }
extern "C" const Vec* __fastcall GetPos(const void* thing) { CHECK(Who(thing) == 1); Log("pos"); return &g_pos[1]; }
extern "C" int __fastcall Solid(const void* self, void*, const void* thing) { int k = self == g_component[1]; CHECK(self == g_component[k] && Who(thing) == !k); Log(k ? "solid" : "own-solid"); return g_solid[k]; }
extern "C" long __fastcall Frame() { Log("frame"); return g_frame; }
extern "C" int* __fastcall Seed(const void* world) { CHECK(world == &g_world); return &g_seed; }
extern "C" float __fastcall Random(int* seed, void*, float range) { CHECK(seed == &g_seed); Log("random"); g_range = range; return range * g_random; }
extern "C" void __fastcall Rotate(Vec* v, void*, float turns) { Log("rotate"); g_turns = turns; double a = turns * 6.283185307, x = v->X, y = v->Y; v->X = (float)(x * cos(a) - y * sin(a)); v->Y = (float)(x * sin(a) + y * cos(a)); }
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?IsSolidToThing@CTCSolidToThing@@QBE_NPBVCThing@@@Z=@Solid@12")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@Seed@4")
#pragma comment(linker, "/alternatename:?GFFloatRandom@@YIMMPAK@Z=@Random@12")
#pragma comment(linker, "/alternatename:?RotateXY@C3DVector@@QAEXM@Z=@Rotate@12")
#pragma comment(linker, "/alternatename:?PMainGameComponent@CMainGameComponent@@1PAV1@A=_g_mainGame")
// thing 0 is the player, 1 the other; has: whether the thing has the component 0x4D (solid to thing), between two other components
static void Make(int k, bool has, Vec position, float radius)
{
    memset(g_phys[k], 0x5A, sizeof g_phys[k]); memset(g_things[k], 0, sizeof g_things[k]); g_pos[k] = position; At<void*>(g_phys[k], 0) = g_table; At<void*>(g_phys[k], 4) = g_things[k]; At<Vec>(g_phys[k], 0xC) = position; At<float>(g_phys[k], 0x34) = radius;
    Entry* list = g_list[k]; int n = 0; list[n].Key = 0x12; list[n++].Component = 0; if (has) { list[n].Key = 0x4D; list[n++].Component = g_component[k]; At<unsigned long>(g_things[k], 0x28) = 1 << 13; } list[n].Key = 0x60; list[n++].Component = 0;
    At<Entry*>(g_things[k], 0x44) = list; At<Entry*>(g_things[k], 0x48) = list + n; At<void*>(g_things[k], 0x60) = g_phys[k];
}
static void SetTable() { for (int i = 0; i < 128; ++i) g_table[i] = (void*)Wrong; g_table[57] = (void*)Collides; g_table[70] = (void*)Facing; g_table[81] = (void*)Impulse; g_table[83] = (void*)Pushable; g_game[9] = &g_world; g_mainGame = g_game; }
struct Functor { Vec Position; float Radius; void* Owner; };
static float g_distance; static Vec g_direction;
extern "C" int __fastcall ModeAllows(const void* thing) { CHECK(Who(thing) == 1); Log("mode"); return g_modeAllows; }
extern "C" void __fastcall HeroPush(void* self, void*, const void* pusher, float distance, const Vec* direction) { CHECK(Who(self) == 1 && Who(pusher) == 0); Log("hero-push"); g_distance = distance; g_direction = *direction; }
#pragma comment(linker, "/alternatename:?IsPhysicsPushableByHero@NCreatureMode@@YI_NABVCThing@@@Z=@ModeAllows@4")
#pragma comment(linker, "/alternatename:?OnHeroPush@CThingAICreature@@QAEXABVCThing@@MABVC3DVector@@@Z=@HeroPush@20")
extern "C" void __fastcall Function(const void* self, void*, void* thing);
#pragma comment(linker, "/alternatename:@Function@12=??RCApplyAdditionalPlayerImpulseIfTooClose@@QBEXPAVCThing@@@Z")

int main()
{
    // the offset of the thing: one spot, near, between the radii and the band, outside the band, above
    static const Vec offsets[8] = { { 0, 0, 0 }, { 0.3f, -0.4f, 0.1f }, { -0.9f, 1.2f, -1.0f }, { 1.02f, 1.36f, 0.5f }, { 1.08f, -1.44f, 0 }, { 0.1f, 0.1f, 1.7f }, { 0.1f, 0.1f, -1.6f }, { 3, 4, 0 } };
    static const float walks[3] = { 0, 0.005f, 0.5f }; SetTable();
    for (int at = 0; at < 8; ++at) for (int bits = 0; bits < 64; ++bits) for (int more = 0; more < 24; ++more) {
        bool has = bits & 1; g_solid[0] = (bits & 2) != 0; g_collides[0] = (bits & 4) != 0; g_collides[1] = (bits & 8) != 0; g_pushable = (bits & 16) != 0; g_modeAllows = (bits & 32) != 0;
        int type = more & 1 ? 1 : 2; bool player = (more >> 1 & 1) != 0; float walk = walks[more / 4 % 3]; g_frame = 6 + more / 12; g_random = 0.5f; g_facing.X = 0.6f; g_facing.Y = -0.8f; g_facing.Z = 0.25f;
        Vec p = { 10, 20, 30 }, q = p; q.X += offsets[at].X; q.Y += offsets[at].Y; q.Z += offsets[at].Z; Make(0, has, p, 9); Make(1, true, q, 0.75f);
        g_things[1][0x10] = (char)type; At<unsigned long>(g_things[0], 0x6C) = player ? 8 : 7; At<float>(g_things[0], 0x10C) = walk; At<float>(g_things[0], 0x110) = -walk;
        Functor f; f.Position = p; f.Radius = 0.875f; f.Owner = g_phys[0]; Functor was = f; Function(&f, 0, g_things[1]); CHECK(!memcmp(&was, &f, sizeof f));   // the two radii: 1.625

        double x = q.X - p.X, y = q.Y - p.Y, z = 0, d = sqrt(x * x + y * y), over = 0; char want[256]; strcpy(want, "pos "); bool pushed = false;
        if (fabs(q.Z - p.Z) < 1.625) { strcat(want, "own-collides "); if (g_collides[0]) { strcat(want, "collides "); if (g_collides[1] && d < 1.725) { strcat(want, "pushable "); if (g_pushable) { strcat(want, "mode "); if (g_modeAllows) { pushed = true; if (has) { strcat(want, "own-solid "); pushed = g_solid[0]; } } } } } }
        if (pushed) {
            if (d * d > 0.0001) { over = d - 1.625; double scale = (over > 0 ? (0.1 - over) * 10 : 1) * 0.2 / d; x *= scale; y *= scale; } else { strcat(want, "facing "); x = 0.06; y = -0.08; z = 0.025; }
            strcat(want, "frame random rotate impulse "); double turns = 22.5 / 360, c = cos(turns * 6.283185307), s = sin(turns * 6.283185307), t = x; x = t * c - y * s; y = t * s + y * c;   // the sign of the frame comes twice
            CHECK(g_range == 45 && Near(g_turns, turns) && Near(g_impulse.X, x) && Near(g_impulse.Y, y) && Near(g_impulse.Z, z));
            if (type == 1 && player && walk == 0.5f) { strcat(want, "hero-push "); CHECK(Near(g_distance, 0.1 - over) && !memcmp(&g_direction, &g_impulse, sizeof g_impulse)); }
        }
        EXPECT(want);
    }
    printf(g_fails ? "00726340_TEST FAIL\n" : "00726340_TEST PASS\n");
    return g_fails ? 1 : 0;
}
