"""t12A.py : tests of part 12A. The four ConstantFPS rows run on the row's own object; the others are HEAD's tests with the names of today. Writes w/12A/rebuild/tests/.."""
import sys,os,struct; sys.path.insert(0,'.')
from base import *
P='w/12A'
def undefined(p):
    b=open(p,'rb').read(); m,n,t,ps,ns,oh,ch=struct.unpack_from('<HHIIIHH',b,0); st=ps+18*ns; i=0; u=[]
    while i<ns:
        o=ps+18*i; nm=b[o:o+8]; nm=nm.rstrip(b'\0') if nm[:4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',nm,4)[0]:].split(b'\0',1)[0]
        v,s,ty,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if s==0 and c==2: u.append(nm.decode('latin1'))
        i+=1+a
    return u
def write(a,t):
    d=P+'/rebuild/tests/'+ent[a]['TestSource']; os.makedirs(os.path.dirname(d),exist_ok=True); o=open(W+'rebuild/tests/'+ent[a]['TestSource'],'rb').read()
    open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if b'\r\n' in o else t)
def head(a): return open(W+'rebuild/tests/'+ent[a]['TestSource'],encoding='latin1',newline='').read().replace('\r\n','\n')
def re_(a,*subs):
    t=head(a)
    for o,n,c in subs: assert t.count(o)==c,(a,o,t.count(o)); t=t.replace(o,n)
    write(a,t)
def own(a,row,OWN,text,crt=()):
    u=[s for s in undefined(P+'/on/obj/%s.obj'%a) if s!='__fltused' and s not in crt]; assert set(u)==set(OWN),(a,set(u)^set(OWN))
    write(a,text.replace('@@LINKS@@','\n'.join('#pragma comment(linker, "/alternatename:%s=%s")'%(s,OWN[s]) for s in sorted(u))+'\n#pragma comment(linker, "/alternatename:%s")'%row))
for a in ('006ddcd0','006de280','006de8c0'): re_(a,('?g_InvalidSoundHandle@@3KA=','?INVALID_SAMPLE_ID@@3KB=',1))
re_('007a0400',('unsigned long g_InvalidSoundHandle = 0xffffffffUL;','extern const unsigned long INVALID_SAMPLE_ID = 0xffffffffUL;',1),('g_InvalidSoundHandle','INVALID_SAMPLE_ID',2))
re_('0099ebf0',('fable_i32 g_CCharStringInstanceCount_013BD800 = 0;','long g_noStrings = 0;\n#pragma comment(linker, "/alternatename:?NoStrings@CCharString@@1JA=?g_noStrings@@3JA")',1),('g_CCharStringInstanceCount_013BD800','g_noStrings',3))

HEAD_='#include <stdio.h>\n#include <string.h>\n#include <math.h>\n@@LINKS@@\n'
TAIL='''#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\\n", __LINE__, #x); } } while (0)
static bool Near(float a, float b) { return fabs(a - b) < 1e-4f; }
'''
own('0075aec0','@MoveRow@4=?Move@CTCPhysicsRigidBody@@UAEXXZ',{'?ConstantFPS@CMainGameComponent@@1JA':'_g_fps','?GetPositionMatrixFromRHSet@C3DMeshObject@@SI?AVCMatrix3x4@@ABVCRightHandedSet@@@Z':'@GetMatrix@8','?Simulate@CTCPhysicsRigidBody@@AAEXM@Z':'@Simulate@12'},
'// Behaviour test for 0x0075AEC0 CTCPhysicsRigidBody::Move(): links the row\'s object. Its callees are defined here and check their arguments: the simulated time is\n// 1 / ConstantFPS, the facing set is (row Z, row Y) of the orientation, the new position is the mass centre less the turned body-space offset.\n'+HEAD_+'''
struct V { float X, Y, Z; };
struct Set { V Up, Forward; };
struct Body { void** vft; char pad04[0xD8 - 4]; V cmBody; char padE4[0xF0 - 0xE4]; V cmPos; float m[12]; char rest[0x40]; };
extern "C" void __fastcall MoveRow(Body* self);
extern "C" long g_fps = 25;
static int g_bad, g_step; static float g_time; static Set g_set; static V g_pos; static Body g_body; static void* g_vt[96];
'''+TAIL+'''extern "C" {
void __fastcall Simulate(Body* self, int, float time) { WANT(self == &g_body && g_step++ == 0); g_time = time; g_body.m[3] += 1.0f; }   // changes row Y: Move must read it afterwards
float* __fastcall GetMatrix(float* out, const Set* set)
{ WANT(g_step++ == 2 && memcmp(set, &g_set, sizeof g_set) == 0); for (int i = 0; i < 12; ++i) out[i] = (float)(i + 1); return out; }
}
static void __fastcall SetRHSet(Body* self, int, const Set* set) { WANT(self == &g_body && g_step++ == 1); g_set = *set; }
static void __fastcall SetPosition(Body* self, int, const V* pos) { WANT(self == &g_body && g_step++ == 3); g_pos = *pos; }
static void __fastcall NotASlot(void*) { ++g_bad; }
int main()
{
    for (int fps = 25; fps <= 60; fps += 35) {
        for (int i = 0; i < 96; ++i) g_vt[i] = (void*)NotASlot;
        g_vt[30] = (void*)SetPosition; g_vt[75] = (void*)SetRHSet;
        memset(&g_body, 0, sizeof g_body); g_body.vft = g_vt; g_fps = fps; g_step = 0;
        V b = { 1, 2, 3 }, p = { 100, 200, 300 }; g_body.cmBody = b; g_body.cmPos = p;
        for (int k = 0; k < 12; ++k) g_body.m[k] = 10.0f + k;
        MoveRow(&g_body);
        WANT(g_step == 4 && Near(g_time, fps == 25 ? 0.04f : 0.0166667f));
        WANT(g_set.Up.X == 16 && g_set.Up.Y == 17 && g_set.Up.Z == 18 && g_set.Forward.X == 14 && g_set.Forward.Y == 14 && g_set.Forward.Z == 15);
        WANT(Near(g_pos.X, 100 - 30.0f) && Near(g_pos.Y, 200 - 36.0f) && Near(g_pos.Z, 300 - 42.0f));     // (1,2,3) by rows (1,2,3) (4,5,6) (7,8,9)
        WANT(g_body.cmBody.X == 1 && g_body.cmBody.Y == 2 && g_body.cmBody.Z == 3);
    }
    printf(g_bad ? "0075aec0_TEST FAIL\\n" : "0075aec0_TEST PASS\\n");
    return g_bad ? 1 : 0;
}
''')
own('006d8580','@UpdateRow@4=?FrameUpdate@CTCHeroExperience@@UAEXXZ',{'?ConstantFPS@CMainGameComponent@@1JA':'_g_fps','?GetFrame@CWorld@@SIJXZ':'@GetFrame@0','?GetWorld@CTCBase@@IBEAAVCWorld@@XZ':'@GetWorld@4','?PeekWorld@CTCBase@@IBEABVCWorld@@XZ':'@GetWorld@4',
 '?OnComboMultiplierDecrease@CTCHeroExperience@@AAEXXZ':'@OnDecrease@4','?GetActiveComboMultiplierData@CTCHeroExperience@@ABEABVCComboMultiplierData@@XZ':'@GetData@4'},
'// Behaviour test for 0x006D8580 CTCHeroExperience::FrameUpdate(): links the row\'s object. The decay per frame is the data\'s value / ConstantFPS, the attack history is cleared\n// when its last entry is more than 3 * ConstantFPS frames old. An expired pickup is unlinked and its block is freed (the CRT heap is walked).\n'+HEAD_+'''
#include <malloc.h>
struct Node { Node* next; Node* prev; long a, b; };
struct Hero { void* vft; char pad04[0x2c]; float param, last; long timer; long able; Node* pickups; long pad44[3]; Node* attacks; char* def; };
extern "C" void __fastcall UpdateRow(Hero* self);
extern "C" long g_fps = 25;
static int g_bad, g_decrease; static long g_frame; static Hero g_hero; static char g_managerBytes[0x60], g_def[0x70], g_data[0x20];
static void* g_worldTable[8]; static void* g_world[1] = { g_worldTable };
'''+TAIL+'''extern "C" {
long __fastcall GetFrame() { return g_frame; }
void* __fastcall GetWorld(Hero* self) { WANT(self == &g_hero); return g_world; }
void __fastcall OnDecrease(Hero* self) { WANT(self == &g_hero); ++g_decrease; }
char* __fastcall GetData(Hero* self) { WANT(self == &g_hero); return g_data; }
}
static char* __fastcall Manager(void* world) { WANT(world == g_world); return g_managerBytes; }
static char* __fastcall Wrong(void*) { ++g_bad; return g_managerBytes; }
static Node g_p[3], g_a[3];
static bool InUse(void* p) { return _msize(p) == sizeof(Node); }        // the size of a freed block is not known to the heap
static void Ring(Node* n, int c) { for (int i = 0; i < c; ++i) { n[i].next = &n[(i + 1) % c]; n[i].prev = &n[(i + c - 1) % c]; } }
static void Set(float param, long timer, long pickup1, long pickup2, long attribute, long attackFrame, long frame)
{
    memset(&g_hero, 0, sizeof g_hero); Ring(g_p, 3); Ring(g_a, 3); g_p[1].a = pickup1; g_p[2].a = pickup2; g_a[1].a = 4; g_a[1].b = 1; g_a[2].a = attribute; g_a[2].b = attackFrame;
    g_hero.param = param; g_hero.timer = timer; g_hero.pickups = &g_p[0]; g_hero.attacks = &g_a[0]; g_hero.def = g_def; *(float*)(g_def + 0x64) = 10.0f; *(float*)(g_data + 0x10) = 50.0f;
    g_managerBytes[0x54] = g_managerBytes[0x55] = 0; g_decrease = 0; g_frame = frame;
}
int main()
{
    for (int i = 0; i < 8; ++i) g_worldTable[i] = (void*)Wrong; g_worldTable[4] = (void*)Manager;
    Set(21.0f, 0, 2, 5, 3, 100, 175); UpdateRow(&g_hero);                      // decay 50 / 25 = 2: 21 -> 19, multiplier 3 -> 2; age 75 is not more than 3 s
    WANT(Near(g_hero.param, 19.0f) && Near(g_hero.last, 19.0f) && g_decrease == 1 && g_p[1].a == 1 && g_p[2].a == 4 && g_a[2].a == 3 && g_a[1].a == 4);
    Set(29.0f, 0, 9, 5, 3, 100, 176); Node* gone = (Node*)malloc(sizeof(Node)); gone->a = 1; gone->next = &g_p[1]; gone->prev = &g_p[0]; g_p[0].next = g_p[1].prev = gone;
    WANT(InUse(gone)); UpdateRow(&g_hero); WANT(!InUse(gone));                     // same multiplier; first pickup leaves the list; history cleared at age 76
    WANT(Near(g_hero.param, 27.0f) && g_decrease == 0 && g_p[0].next == &g_p[1] && g_p[1].prev == &g_p[0] && g_p[1].a == 8 && g_p[2].a == 4);
    WANT(g_a[1].a == -1 && g_a[1].b == 0 && g_a[2].a == -1 && g_a[2].b == 0);
    g_fps = 50; Set(29.0f, 0, 3, 3, 3, 100, 250); UpdateRow(&g_hero);          // 50 frames a second: decay 1, limit 150 frames
    WANT(Near(g_hero.param, 28.0f) && g_a[2].a == 3); Set(29.0f, 0, 3, 3, 3, 100, 251); UpdateRow(&g_hero); WANT(g_a[2].a == -1); g_fps = 25;
    Set(1.0f, 0, 3, 3, -1, 100, 900); UpdateRow(&g_hero);                      // never below 0; an empty last entry is not cleared again
    WANT(g_hero.param == 0.0f && g_a[1].a == 4 && g_a[1].b == 1);
    Set(21.0f, 7, 3, 3, 3, 100, 100); UpdateRow(&g_hero); WANT(g_hero.timer == 6 && g_hero.param == 21.0f && g_decrease == 0);
    for (int m = 0x54; m <= 0x55; ++m) { Set(21.0f, 7, 3, 3, 3, 100, 176); g_managerBytes[m] = 1; UpdateRow(&g_hero); WANT(g_hero.timer == 7 && g_hero.param == 21.0f && g_p[1].a == 2 && g_a[2].a == -1); }
    Set(21.0f, 7, 3, 3, 3, 100, 900); g_a[0].next = g_a[0].prev = &g_a[0]; UpdateRow(&g_hero); WANT(g_a[2].a == 3);      // empty history
    printf(g_bad ? "006d8580_TEST FAIL\\n" : "006d8580_TEST PASS\\n");
    return g_bad ? 1 : 0;
}
''',('__ftol2','_free'))
own('0057cb7e','@DrinkRow@4=?ProcessDrunkenness@CTCHeroStats@@QAEXXZ',{'?ConstantFPS@CMainGameComponent@@1JA':'_g_fps','?test@?$bitset@$0BBC@@std@@QBE_NI@Z':'@HasBit@12','?PeekWorld@CTCBase@@IBEABVCWorld@@XZ':'@GetWorld@4','?GetWorld@CTCBase@@IBEAAVCWorld@@XZ':'@GetWorld@4',
 '?GetDefinitionManager@CTCBase@@IBEABVCGameDefinitionManager@@XZ':'@GetDefs@4','?RemoveDeedStillSearchingForWitnesses@CTCHeroOpinionDeedLog@@QAEXJ@Z':'@RemoveDeed@12','?GetPControlledCreature@CPlayer@@QBEPAVCThingPlayerCreature@@XZ':'@GetHero@4',
 '?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ':'@GetPlayer@4','?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ':'@GetPlayers@4','?Vomit@CTCHeroStats@@QAEXXZ':'@Vomit@4','?GetFrame@CWorld@@SIJXZ':'@GetFrame@0','?GFRandom@@YIKKPAK@Z':'@Random@8',
 '?GetPWorldSeed@CTCBase@@IBEPAKXZ':'@GetSeed@4','?GetMaxDrunkenness@CTCHeroStats@@QBEMXZ':'@GetMax@4'},
'// Behaviour test for 0x0057CB7E CTCHeroStats::ProcessDrunkenness(): links the row\'s object. Sobering per frame: 1 (pints_per_hour) * TimeStep * 24 / ConstantFPS; the reservoir drains\n// by rate / ConstantFPS; the vomit frame is (min + random) seconds from now. The deed handle is reset before it is handed on (retail passes -1).\n'+HEAD_+'''
struct Stats { void* vft; void* thing; char pad08[0x194]; float drunk, beer, a, b; long vomitAt, deed, vomitEnd; };
extern "C" void __fastcall DrinkRow(Stats* self);
extern "C" long g_fps = 25;
static int g_bad, g_vomits, g_removed; static long g_frame, g_removedHandle; static bool g_movie, g_hasLog; static unsigned long g_range, g_seed;
static Stats g_s; static char g_hero[0x60], g_defs[0xE0], g_hs[0xB0], g_time[0x20], g_worldBytes[0x40]; static void* g_vt[400]; static void* g_script[1] = { g_vt }; static bool g_heroThere; static int g_log, g_player, g_players; static long g_map[2][2];
'''+TAIL+'''extern "C" {
bool __fastcall HasBit(void* bits, int, unsigned long n) { WANT(bits == g_hero + 0x20 && n == 0x51); return g_hasLog; }
void* __fastcall GetWorld(Stats* s) { WANT(s == &g_s); return g_worldBytes; }
void* __fastcall GetDefs(Stats* s) { WANT(s == &g_s); return g_defs; }
void __fastcall RemoveDeed(void* log, int, long handle) { WANT(log == &g_log); ++g_removed; g_removedHandle = handle; }
void* __fastcall GetHero(void* p) { WANT(p == &g_player); return g_heroThere ? g_hero : 0; }
void* __fastcall GetPlayer(void* p) { WANT(p == &g_players); return &g_player; }
void* __fastcall GetPlayers(Stats* s) { WANT(s == &g_s); return &g_players; }
void __fastcall Vomit(Stats* s) { WANT(s == &g_s); ++g_vomits; }
long __fastcall GetFrame() { return g_frame; }
unsigned long __fastcall Random(unsigned long range, unsigned long* seed) { WANT(seed == &g_seed); g_range = range; return 2; }
unsigned long* __fastcall GetSeed(Stats* s) { WANT(s == &g_s); return &g_seed; }
float __fastcall GetMax(Stats* s) { WANT(s == &g_s); return 100.0f; }
}
static bool __fastcall InMovie(void* s) { WANT(s == g_script); return g_movie; }
static void __fastcall Wrong(void*) { ++g_bad; }
static void Set(float drunk, float beer, long vomitAt, long deed, long vomitEnd, long frame)
{
    memset(&g_s, 0, sizeof g_s); g_s.drunk = drunk; g_s.beer = beer; g_s.vomitAt = vomitAt; g_s.deed = deed; g_s.vomitEnd = vomitEnd; g_frame = frame; g_vomits = g_removed = 0; g_range = 0; g_movie = false; g_heroThere = g_hasLog = true;
}
int main()
{
    for (int i = 0; i < 400; ++i) g_vt[i] = (void*)Wrong; g_vt[395] = (void*)InMovie;
    *(void**)(g_worldBytes + 0x1C) = g_time; *(void**)(g_worldBytes + 0x38) = g_script; *(float*)(g_time + 0x10) = 2.0f;
    *(void**)(g_defs + 0xDC) = g_hs; *(long*)(g_hs + 0x94) = 5; *(long*)(g_hs + 0x98) = 9; *(float*)(g_hs + 0x9C) = 75.0f; *(float*)(g_hs + 0xA8) = 100.0f;
    g_map[0][0] = 0x10; g_map[0][1] = 0; g_map[1][0] = 0x51; g_map[1][1] = (long)&g_log; *(void**)(g_hero + 0x44) = g_map; *(void**)(g_hero + 0x48) = g_map + 2;
    Set(50, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 1.92f) && g_s.vomitAt == -1 && !g_vomits && !g_removed);        // 1 * 2 * 24 / 25
    g_fps = 50; Set(50, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 0.96f)); g_fps = 25;
    Set(50, 10, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 1.92f + 4) && Near(g_s.beer, 6));                                // drain 100 / 25
    Set(50, 3, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(Near(g_s.drunk, 50 - 1.92f + 3) && g_s.beer == 0);                                     // less left than one drain
    Set(150, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(g_range == 5 && g_s.vomitAt == 1000 + (5 + 2) * 25 && !g_vomits);
    Set(150, 0, -1, 8, 2000, 1000); DrinkRow(&g_s); WANT(g_range == 0 && g_s.vomitAt == -1 && Near(g_s.drunk, 150 - 1.92f - 3) && g_s.deed == 8 && !g_removed);   // vomiting: 75 / 25 more
    Set(50, 0, 999, -1, 0, 1000); DrinkRow(&g_s); WANT(g_vomits == 1); Set(50, 0, 1000, -1, 0, 1000); DrinkRow(&g_s); WANT(g_vomits == 0);
    Set(1, 0, -1, -1, 0, 1000); DrinkRow(&g_s); WANT(g_s.drunk == 0);
    Set(50, 0, -1, 8, 900, 1000); DrinkRow(&g_s); WANT(g_s.deed == -1 && g_s.vomitEnd == 0 && g_removed == 1 && g_removedHandle == -1);
    Set(50, 0, -1, 8, 900, 1000); g_hasLog = false; DrinkRow(&g_s); WANT(g_s.deed == -1 && !g_removed);
    Set(50, 0, -1, 8, 900, 1000); g_heroThere = false; DrinkRow(&g_s); WANT(g_s.deed == -1 && !g_removed);
    Set(50, 10, 5, 8, 900, 1000); g_movie = true; DrinkRow(&g_s); WANT(g_s.drunk == 50 && g_s.beer == 10 && g_s.deed == 8 && !g_vomits);
    printf(g_bad ? "0057cb7e_TEST FAIL\\n" : "0057cb7e_TEST PASS\\n");
    return g_bad ? 1 : 0;
}
''')
own('008c6db0','@AttackRow@4=?PerformAction@CCreatureAction_IceTrollIcicleAttack@@UAEXXZ',{'?ConstantFPS@CMainGameComponent@@1JA':'_g_fps','?DELTA_NOTIONAL_ZERO@@3MB':'_g_eps','??0CCharString@@QAE@PBDJ@Z':'@MakeName@16','??1CCharString@@QAE@XZ':'@FreeName@4','?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ':'@GetItem@4',
 '?GetPDefFromGlobalIndex@CDefinitionManager@@IAE?AV?$CDefPointer@VCDefClassBase@@@@J@Z':'@GetDef@16','?AddThingToIgnore@CTCDExplosiveTrail@@QAEXAAVCThing@@@Z':'@Ignore@12','?Create@CTCDExplosiveTrail@@SIPAVCThing@@JABVC3DVector@@0PBV2@@Z':'@MakeTrail@16',
 '?Rotate@C3DVector@@QAEXABV1@M@Z':'@Rotate@16','?AccurateNormalise@C3DVector@@QAEAAV1@XZ':'@Normalise@4','?GetDummyObject@CTCGraphicAppearance@NGraphicAppearance@@QBE_NABVCCharString@@JKAAVC3DVector@@AAVCRightHandedSet@@M@Z':'@GetDummy@32',
 '?GetPos@CThing@@QBEABVC3DVector@@XZ':'@GetPos@4'},
'// Behaviour test for 0x008C6DB0 CCreatureAction_IceTrollIcicleAttack::PerformAction(): links the row\'s object. Handedness 0 aims at the target, 1 leads it by one second\n// (ConstantFPS frames) of its last step; the aim is flattened and kept within 60 degrees of the facing, else the facing is turned by 1/6 rad. Counts of the definitions must come out even.\n'+HEAD_+'''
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
'''+TAIL+'''static V Vec(float x, float y, float z) { V v = { x, y, z }; return v; }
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
    printf(g_bad ? "008c6db0_TEST FAIL\\n" : "008c6db0_TEST PASS\\n");
    return g_bad ? 1 : 0;
}
''',('__ftol2','??$GetComponent@VCAnimComponentCombatHandedness@@@CAnimationEntry@@QAEXPAPAVCAnimComponentCombatHandedness@@@Z'))
print('t12A: tests written')
