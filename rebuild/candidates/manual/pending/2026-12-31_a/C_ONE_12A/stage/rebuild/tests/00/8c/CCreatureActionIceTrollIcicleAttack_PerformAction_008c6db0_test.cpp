// Behaviour test for 0x008C6DB0 CCreatureAction_IceTrollIcicleAttack::PerformAction(): links the row's object. Handedness 0 aims at the target, 1 leads it by one second
// (ConstantFPS frames) of its last step; the aim is flattened and kept within 60 degrees of the facing, else the facing is turned by 1/6 rad. Counts of the definitions must come out even.
#include <stdio.h>
#include <string.h>
#include <math.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeName@16")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeName@4")
#pragma comment(linker, "/alternatename:?AccurateNormalise@C3DVector@@QAEAAV1@XZ=@Normalise@4")
#pragma comment(linker, "/alternatename:?AddThingToIgnore@CTCDExplosiveTrail@@QAEXAAVCThing@@@Z=@Ignore@12")
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
#pragma comment(linker, "/alternatename:?Create@CTCDExplosiveTrail@@SIPAVCThing@@JABVC3DVector@@0PBV2@@Z=@MakeTrail@16")
#pragma comment(linker, "/alternatename:?DELTA_NOTIONAL_ZERO@@3MB=_g_eps")
#pragma comment(linker, "/alternatename:?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z=@GetDummy@32")
#pragma comment(linker, "/alternatename:?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z=@GetDef@16")
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@GetItem@4")
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@GetPos@4")
#pragma comment(linker, "/alternatename:?Rotate@C3DVector@@QAEXABV1@M@Z=@Rotate@16")
#pragma comment(linker, "/alternatename:@AttackRow@4=?PerformAction@CCreatureAction_IceTrollIcicleAttack@@UAEXXZ")

struct V { float X, Y, Z; };
struct Physics { void** vft; char pad04[8]; V pos, old; };
struct Def { void** vft; long refs; char pad08[0x14]; void* manager; char pad20[8]; long icicle; };
struct Thing { void* vft; char pad04[0x1c]; unsigned long bits[9]; char pad44[0x18]; void* driver; Physics* physics; void* look; char pad68[8]; Def* def; char pad74[0x1d]; unsigned char flags; char pad92[6]; V where; };
struct Ref { void* vft; Thing* thing; };
struct Attack { void* vft; long pad04; Ref creature; char pad10[0x64]; void* entry[2]; char pad7c[0x2c]; Ref target; char padb0[0x64]; };
extern "C" void __fastcall AttackRow(Attack* self);
extern "C" long g_fps = 25; extern "C" const float g_eps = 1e-4f;
static int g_bad, g_names, g_made, g_ignored, g_log, g_turns; static bool g_dummy; static const char* g_name; static V g_facing, g_pos, g_dir, g_dummyPos; static long g_hand[3], g_info[2] = { 77, 0 };
static Attack g_x; static Thing g_troll, g_target, g_trail; static Physics g_tp, g_gp; static Def g_base, g_snow; static int g_manager, g_look, g_entry; static void* g_pt[80]; static void* g_dt[32]; static bool g_noTrail;
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }
static V Vec(float x, float y, float z) { V v = { x, y, z }; return v; }
extern "C" {
void __fastcall MakeName(const char** self, int, const char* text, long n) { WANT(n == -1); *self = text; ++g_names; }
void __fastcall FreeName(const char**) { --g_names; }
Thing* __fastcall GetItem(Ref* r) { return r->thing; }
Def** __fastcall GetDef(void* m, int, Def** out, long index) { WANT(m == &g_manager && index == 77); ++g_snow.refs; *out = &g_snow; return out; }
void __fastcall Ignore(void* driver, int, Thing* t) { WANT(driver == &g_log && t == &g_troll); ++g_ignored; }
Thing* __fastcall MakeTrail(long index, const V* pos, const V* dir, Thing* target) { WANT(index == 1234 && target == g_x.target.thing); ++g_made; g_pos = *pos; g_dir = *dir; return g_noTrail ? 0 : &g_trail; }
void __fastcall Rotate(V* v, int, const V* axis, float angle)
{ WANT(axis->X == 0 && axis->Y == 0 && axis->Z == 1); ++g_turns; float c = (float)cos(angle), s = (float)sin(angle); *v = Vec(v->X * c - v->Y * s, v->X * s + v->Y * c, v->Z); }
V* __fastcall Normalise(V* v) { float l = (float)sqrt(v->X * v->X + v->Y * v->Y + v->Z * v->Z); v->X /= l; v->Y /= l; v->Z /= l; return v; }
bool __fastcall GetDummy(void* look, int, const char** name, long index, unsigned long flags, V* pos, void*, float scale)
{ WANT(look == &g_look && index == 0 && flags == 0 && scale == 1.0f && g_names == 1); g_name = *name; *pos = g_dummyPos; return g_dummy; }
V* __fastcall GetPos(Thing* t) { return &t->where; }
}
class CAnimComponentCombatHandedness { };
class CAnimationEntry { public: template <class T> void GetComponent(T** out); };
template <> void CAnimationEntry::GetComponent<CAnimComponentCombatHandedness>(CAnimComponentCombatHandedness** out)
{ WANT((void*)this == &g_entry); *out = (CAnimComponentCombatHandedness*)g_hand; }
static V* __fastcall Facing(Physics* p, int, V* out) { WANT(p == &g_tp); *out = g_facing; return out; }
static long* __fastcall SubDef(Def* d, int, const char** name) { WANT(d == &g_base && strcmp(*name, "CSnowTrollDef") == 0); return g_info; }
static void __fastcall Wrong(void*) { ++g_bad; }
static void Run(long hand, V target, V step, bool alive)
{
    memset(&g_x, 0, sizeof g_x); memset(&g_troll, 0, sizeof g_troll); memset(&g_target, 0, sizeof g_target); memset(&g_trail, 0, sizeof g_trail); memset(&g_base, 0, sizeof g_base); memset(&g_snow, 0, sizeof g_snow);
    g_x.creature.thing = &g_troll; g_x.target.thing = &g_target; if (hand >= 0) { g_x.entry[0] = &g_entry; static long info[4] = { 5, 5, 5, 5 }; g_x.entry[1] = info; g_hand[2] = hand; }
    g_troll.physics = &g_tp; g_tp.vft = g_pt; g_troll.look = &g_look; g_troll.def = &g_base; g_troll.where = Vec(1, 2, 3); g_base.vft = g_snow.vft = g_dt; g_base.refs = g_snow.refs = 1; g_base.manager = &g_manager; g_snow.icicle = 1234;
    g_target.where = target; g_target.physics = &g_gp; g_gp.pos = target; g_gp.old = Vec(target.X - step.X, target.Y - step.Y, target.Z - step.Z); g_target.flags = alive ? 0xFE : 1;
    g_trail.bits[8] = 0x8000; g_trail.driver = &g_log; g_names = g_made = g_ignored = g_turns = 0; g_name = 0;
    AttackRow(&g_x); WANT(g_made == 1 && g_names == 0 && g_base.refs == 1 && g_snow.refs == 1);
}
static bool Dir(float x, float y, float z) { return Near(g_dir.X, x) && Near(g_dir.Y, y) && Near(g_dir.Z, z); }
int main()
{
    for (int i = 0; i < 80; ++i) g_pt[i] = (void*)Wrong; g_pt[70] = (void*)Facing; for (int j = 0; j < 32; ++j) g_dt[j] = (void*)Wrong; g_dt[14] = (void*)SubDef;
    g_facing = Vec(1, 0, 0); g_dummyPos = Vec(5, 5, 5); V none = Vec(0, 0, 0);
    Run(0, Vec(4, 6, 90), none, true); WANT(Dir(0.6f, 0.8f, 0) && g_pos.X == 1 && g_pos.Z == 3 && strcmp(g_name, "WEAPON_FOCUS_01") == 0 && g_ignored == 1 && g_turns == 0);
    g_dummy = true; Run(0, Vec(9, 8, 5), none, true); WANT(Dir(0.8f, 0.6f, 0) && g_pos.X == 5 && g_pos.Z == 5); g_dummy = false;
    Run(1, Vec(4, 2, 3), Vec(0, 0.16f, 1), true); WANT(Dir(0.6f, 0.8f, 0) && strcmp(g_name, "WEAPON_FOCUS_02") == 0);           // 25 frames * 0.16 = 4
    g_fps = 50; Run(1, Vec(4, 2, 3), Vec(0, 0.08f, 0), true); WANT(Dir(0.6f, 0.8f, 0)); g_fps = 25;
    Run(0, Vec(1, 12, 3), none, true); WANT(g_turns == 1 && Dir((float)cos(1 / 6.0), (float)sin(1 / 6.0), 0));                   // 90 degrees off
    Run(0, Vec(1, 2, 80), none, true); WANT(Dir(1, 0, 0));                                                                        // straight above: the facing
    Run(0, Vec(4, 6, 3), none, false); WANT(Dir(1, 0, 0)); Run(1, Vec(4, 6, 3), none, false); WANT(Dir(1, 0, 0));                 // dead target
    Run(2, Vec(4, 6, 3), none, true); WANT(Dir(1, 0, 0) && g_name == 0); Run(-1, Vec(4, 6, 3), none, true); WANT(Dir(1, 0, 0) && g_name == 0);
    g_noTrail = true; Run(2, none, none, true); WANT(g_ignored == 0); g_noTrail = false;
    printf(g_bad ? "008c6db0_TEST FAIL\n" : "008c6db0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
