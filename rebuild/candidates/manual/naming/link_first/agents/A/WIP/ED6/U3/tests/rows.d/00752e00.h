//T CTCLook::SetBodyMoving: the body of a creature turns when the look is more than half the allowed angle away from it; GetTurningAngles and GetTurningAnglesAndCheckForTurningBody by themselves
#include <math.h>
struct V3 { float X, Y, Z; }; struct Body { void** Table; int A[2]; V3 Pos; }; struct Thing { char Head[0x60]; Body* Physics; char Gap[0x2D]; unsigned char State, More[0x6E]; struct Brain* Mind; }; struct Brain { void** Table; }; struct Look { void* Table; Thing* Of; int A[2]; Thing* Creature; char* Def; int B; float Angle; int C; int Settings[10]; unsigned int Flags; int D; float Speed[2]; int E[2]; unsigned int Mode; V3 To; float Way[2]; };
static Look g_look; static Thing g_thing, g_creature; static Body g_body; static Brain g_brain; static bool g_acts, g_still; static float g_angle, g_to, g_goal; static int g_settings, g_done; extern "C" { float g_speed = 3, g_change = 4, g_nearly = 0.0001f; }
//A 01382698 _g_change
//A 0138269c _g_speed
//A 0129ba3c _g_nearly
static float __fastcall Now(Body* b) { CHECK(b == &g_body); return g_angle; } static int __fastcall Stays(Brain* b) { CHECK(b == &g_brain); return g_still | 0x3300; }
extern "C" int __fastcall Acts(const Thing* t) { CHECK(t == &g_creature && !(t->State & 1)); return g_acts | 0x3300; } extern "C" int __fastcall Fights(const Thing* t) { CHECK(t == &g_creature && !(t->State & 1)); return 1; }
extern "C" float __fastcall AngleTo(const V3* from, const V3* to) { CHECK(from == &g_body.Pos && to == &g_look.To); return g_to; } extern "C" float __fastcall Difference(int, int, float from, float to) { CHECK(from == g_angle); return (to - from) * 0.5f; }
extern "C" void __fastcall Settings(const Look* l, void*, int* place, float* speed, float change, float most, float goal) { CHECK(l == &g_look && place == l->Settings && speed == l->Speed && change == g_change && most == g_speed); g_goal = goal; ++g_settings; } extern "C" void __fastcall Use(Look* l) { CHECK(l == &g_look && g_settings == 1); ++g_done; }
//A 006622a0 Acts 4
//A 00661e80 Fights 4
//A 00661540 AngleTo 8
//A 00a441e0 Difference 16
//A 00751970 Settings 28
//A 00752300 Use 4
typedef int __fastcall Angles(Look* self, void*, float* angle, float* away); extern "C" Angles GetAngles, GetAndCheck; extern "C" void __fastcall Function(Look* self);
//X 00751e80 GetAngles 16
//X 007525c0 GetAndCheck 16
//OWN 4
static double Turn(double x) { return x < 0 || x >= 1 ? x - floor(x) : x; } static bool Near(double a, double b) { double d = fabs(a - b); return d < 0.00002 || fabs(d - 1) < 0.00002; }
int main()
{
    CHECK(&((Look*)0)->Settings == (int (*)[10])0x24 && &((Look*)0)->Flags == (unsigned int*)0x4C && &((Look*)0)->Speed == (float (*)[2])0x54 && &((Look*)0)->Mode == (unsigned int*)0x64 && &((Look*)0)->Way == (float (*)[2])0x74 && &((Thing*)0)->State == (unsigned char*)0x91 && &((Thing*)0)->Mind == (Brain**)0x100 && &((Body*)0)->Pos == (V3*)0xC);
    static void *body[0x40], *brain[0x33]; static char def[0x34]; body[0x3F] = (void*)Now; brain[0x32] = (void*)Stays; g_body.Table = body; g_brain.Table = brain; g_thing.Physics = &g_body; g_creature.Mind = &g_brain; int able = 0, turns = 0, aside = 0, i;
    for (int round = 0; round < 40000; ++round) {
        memset(&g_look, 0x5A, sizeof g_look); g_look.Of = &g_thing; g_look.Creature = Random(8) ? &g_creature : 0; g_look.Def = def; At<float>(def, 0x30) = (float)Random(180); g_look.Angle = (float)Random(1024) / 1024; g_look.Flags = Random(6) ? 0x5A00 | Random(8) << 4 | Random(4) | 2 : Random(256); g_look.Mode = 0x5A00 | (Random(2) ? Random(256) : Random(8)); g_creature.State = (unsigned char)(0xFE | Random(4) == 0); g_acts = Random(3) == 0; g_still = Random(2) != 0; g_angle = (float)Random(1024) / 1024; g_to = (float)Random(1024) / 1024;
        g_body.Pos.X = 5; g_body.Pos.Y = 6; g_body.Pos.Z = 7; g_look.To = g_body.Pos; i = Random(5); if (i < 3) (&g_look.To.X)[i] += Random(2) ? 0.5f : -0.5f; else if (i == 3) g_look.To.X += 0.00005f; do { g_look.Way[0] = (float)(Random(21) - 10); g_look.Way[1] = (float)(Random(21) - 10); } while (g_look.Way[0] == 0 && g_look.Way[1] == 0);
        bool can = g_look.Flags & 2 && !(g_look.Flags & 8) && !(g_look.Creature && !(g_creature.State & 1) && g_acts && g_still), wide = !(g_look.Mode & 0x80) && !(g_look.Mode & 1 && !(g_look.Mode & 6)); double want = g_look.Angle; if (g_look.Mode & 0x40) want = Turn(atan2(g_look.Way[0], g_look.Way[1]) * 0.15915493667125702); else if (i < 3) want = g_to;
        Look was = g_look; float a = 9, b = 9; int got = GetAngles(&g_look, 0, &a, &b) & 0xFF; CHECK(got == can && !memcmp(&was, &g_look, sizeof was)); if (can) CHECK(Near(a, want) && fabs(b - (a - g_angle) * 0.5) < 0.0000001 && a >= 0 && a <= 1); else CHECK(a == 9 && b == 9);
        double limit = wide ? At<float>(def, 0x30) * 0.0027777778450399637 : 0.0001; if (can && fabs(2 * fabs(b) - limit) < 0.00001) continue; float c = 9, d = 9; bool far = can && 2 * fabs(b) > limit; got = GetAndCheck(&g_look, 0, &c, &d) & 0xFF; CHECK(got == far && !memcmp(&a, &c, 4) && !memcmp(&b, &d, 4) && !memcmp(&was, &g_look, sizeof was));
        g_settings = g_done = 0; Function(&g_look); if (far) { double goal = a; if (wide) { goal = Turn(a - limit * (b < 0 ? -1 : 1) * 0.25); ++aside; } CHECK(g_settings == 1 && g_done == 1 && Near(g_goal, goal) && g_goal >= 0 && g_goal <= 1); ++turns; } else { was.Flags |= 8; was.Speed[0] = was.Speed[1] = 0; CHECK(!g_settings && !g_done); } CHECK(!memcmp(&was, &g_look, sizeof was)); able += can; if (g_fails > 10) break;
    }
    CHECK(able > 10000 && turns > 4000 && aside > 2000);
