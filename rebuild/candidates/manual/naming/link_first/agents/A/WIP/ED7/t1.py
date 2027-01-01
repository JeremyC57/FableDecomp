"""t1.py : the texts of C_TWOPI_1 -> lanes/ED7/w/TP1/{rebuild,rows}; repeatable"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *; import shutil
st=L7+'w/TP1'; shutil.rmtree(st+'/rebuild',ignore_errors=True); os.makedirs(st,exist_ok=True); D='(double)6.2831855f'; done={}
def rt(p): return open(W+p,encoding='latin1',newline='').read()
def wr(p,t): q=st+'/'+p; os.makedirs(os.path.dirname(q),exist_ok=True); open(q,'w',encoding='latin1',newline='').write(t)
def one(t,a,b): assert t.count(a)==1,(a[:60],t.count(a)); return t.replace(a,b)
def src(a,f): s='rebuild/src/compiled/'+C()[a]['Source']; t=rt(s); n=f(t); assert n!=t,a; wr(s,n); done[a]=1
def tst(a,f): s='rebuild/tests/'+C()[a]['TestSource']; t=rt(s); n=f(t); assert n!=t,a; wr(s,n)
sw=lambda t: re.subn(r'^#define FABLE_RETAIL_MATH_TRIG_TWO_PI[^\n]*\n','',t,flags=re.M)[0]
def gen(t):
    t=re.sub(r'^extern const double TWO_PI;[^\n]*\n','',sw(t),flags=re.M); o=[]
    for l in t.split('\n'):
        if not l.startswith('//'): c,x,m=l.partition('//'); l=re.sub(r'\bTWO_PI\b',D,c)+x+m
        o.append(l)
    return '\n'.join(o)
for a in '00697f80 006e94d0 007348c0 0074a5d0 00787ae0 00803540 0080d300 00853830 00872af0 008764e0 0087bd70 0087d590 0089bdf0 008fc050 0097a1b0 00a0c450 00a55f90 00770de0 00666820 00867a70 007331e0 00733340 00734340 00734880 00737880 006e8520 006e93c0'.split(): src(a,gen)
src('00853ba0',lambda t: gen(t))
src('00b16410',lambda t: gen(one(t,'(GFSin / GFCos on the double TWO_PI 0x0124F2B8)','(GFSin / GFCos; their factor is the constant 0x0124F2B8, the float 6.2831855f as a double)')))
src('00b81820',lambda t: gen(one(t,'TWO_PI 0x0124F2B8, N3DMeshAllocators::ClothMemoryPool 0x013D2D70 (TWO_PI a bound spelling; the pool global is','the constant (double)6.2831855f 0x0124F2B8, N3DMeshAllocators::ClothMemoryPool 0x013D2D70 (the pool global is')))
# 0074e140: InitialiseFromAngles of engine/C3DVector.h (FableWin.pdb), with a pitch of 0 and a length of 1
def f(t):
    t=one(t,'extern const double TWO_PI;\n',''); t=one(t,'#define FABLE_RETAIL_CWORLD\n','#define FABLE_RETAIL_CWORLD\n#define FABLE_RETAIL_C3DVECTOR\n#define FABLE_RETAIL_C3DVECTOR_ANGLE_BODIES\n')
    t=one(t,'// Flags:\n','// Shape: ?InitialiseFromAngles@C3DVector@@QAEABV1@MMM@Z of engine/C3DVector.h stands in place with a pitch of 0 and a length of 1:\n//   0x0074E1DD cos(0.0) kept as a float, 0x0074E1E9 the angle times 0x0124F2B8 ((double)6.2831855f), 0x0074E205 sin(0.0).\n// Flags:\n')
    return one(t,'    float cosPitch = (float)cos(0.0);\n    double yaw = angle * TWO_PI;\n    C3DVector direction((float)(sin(yaw) * cosPitch), (float)(cos(yaw) * cosPitch), (float)(sin(0.0)));\n','    C3DVector direction;\n    direction.InitialiseFromAngles(angle, 0.0f, 1.0f);\n')
src('0074e140',f)
def f(t):
    t=one(t,'globals TWO_PI 0x0124F2B8, DELTA_NOTIONAL_ZERO','constant (double)6.2831855f 0x0124F2B8 (engine/GFSin.h, GFCos.h), global DELTA_NOTIONAL_ZERO')
    t=one(t,'#include "stlport/fable_containers.h"\n#ifndef _MSC_VER\n#define __cdecl\n#define __fastcall\n#endif\nextern "C" { double __cdecl sin(double);double __cdecl cos(double);double __cdecl tan(double);double __cdecl fabs(double); }\n#pragma intrinsic(sin,cos,tan,fabs)\n','#include "stlport/fable_containers.h"\n#include "rebuild_abi.h"\n#include <math.h>\n#ifdef _MSC_VER\n#pragma intrinsic(fabs)\n#endif\n')
    i=t.index('#define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30'); j=t.index('extern const float DELTA_NOTIONAL_ZERO;'); t=t[:i]+'#include "engine/GFSin.h"\n#include "engine/GFCos.h"\n'+t[j:]
    return re.sub(r'^inline double __fastcall GF(Sin|Cos)\(float angle\)[^\n]*\n','',t,flags=re.M)
src('008185b0',f)
def f(t):
    t=one(t,'//   TWO_PI comes from engine/GFTwoPi_Flee.h (the shared pick-any definition of 0x0124F2B8, value visible).\n','//   the factor 0x0124F2B8 is the constant (double)6.2831855f of engine/GFSin.h and GFCos.h.\n')
    return re.sub(r'^#(define FABLE_RETAIL_CREATURE_NAV_FLEE_COVER_PASS30|include "engine/GFTwoPi_Flee.h")[^\n]*\n','',sw(t),flags=re.M)
src('0087aa10',f); src('0087aff0',f)
def f(t):
    t=one(t,'* TWO_PI\n//   (1.4835298638662664: GFCos(float turns) with the ?TWO_PI@@3NB const double, folded).','* (double)6.2831855f\n//   (1.4835298638662664: GFCos(float turns) of engine/GFCos.h, folded).')
    t=re.sub(r'^const double TWO_PI[^\n]*\n','',t,flags=re.M); t=re.sub(r'^inline double FABLE_FASTCALL GFCos[^\n]*\n\n?','',t,flags=re.M)
    return one(t,'#include "engine/CAIStateGroup_MeleeCombatNearby.h"\n','#include "engine/CAIStateGroup_MeleeCombatNearby.h"\n#include "engine/GFCos.h"\n')
src('0096e830',f)
# headers: the branch that named the constant goes
for h,F in(('GFSin','sin'),('GFCos','cos')):
    p='rebuild/include/engine/%s.h'%h; t=rt(p); i=t.index('#ifdef FABLE_RETAIL_MATH_TRIG_TWO_PI\n'); j=t.index('#ifdef FABLE_RETAIL_TRIG_GROUPED_RESULT'); assert t[i:j].endswith('#else\n'); t=t[:i]+'// The factor is the compiler\'s constant at 0x0124F2B8: the float 6.2831855f as a double. No PDB names it.\n'+t[j:]; assert t.rstrip().endswith('#endif\n#endif\n#endif'); t=t.rstrip()[:-len('\n#endif')]+'\n'; wr(p,t)
p='rebuild/include/engine/NCameraModes_CProjectileWeaponParams.h'; t=rt(p); i=t.index('#ifdef FABLE_RETAIL_MATH_TRIG_TWO_PI\n'); j=t.index('inline double FABLE_FASTCALL GFTan(float angle){return tan(angle * static_cast<double>(6.2831855f));}\n#endif\n'); t=t[:i]+t[j:].replace('#endif\n','',1); wr(p,t)
# tests: the switch and the object's constant go; the test's own 2 pi is a constant of the test
loc=lambda t: re.sub(r'^(extern )?const double TWO_PI ?= ?','static const double TWO_PI = ',sw(t),flags=re.M)
for a in '008764e0 00872af0 0087cfe0 0087d590 0097a1b0 00803540 007348c0 00a55f90 00697f80'.split(): tst(a,loc)
tst('007877e0',lambda t: one(loc(t),'// Original double at 0124F2B8, exactly promoted from its float value.','// the float 6.2831855f as a double'))
tst('00b16410',lambda t: one(one(loc(t),'DELTA_NOTIONAL_ZERO, TWO_PI and NParticleEngine','DELTA_NOTIONAL_ZERO and NParticleEngine'),'// 0x0124F2B8 (the float two-pi as a double)','// the float 6.2831855f as a double'))
tst('008fc050',loc)
rows=sorted(list(done)+['00816410']); open(st+'/rows','w').write('\n'.join(rows)+'\n'); print(len(rows),'rows',len(glob.glob(st+'/rebuild/tests/*/*/*')),'tests')
# ---- tests on the rows' own objects / own text
wr('rebuild/tests/'+C()['0074e140']['TestSource'],r'''// Behaviour test of 0x0074E140 CTCContainerRewardHero::GeneratePopoutVectorFromVars, run on the row's own object.
// The object calls four functions; the test supplies them and records what they get: GetFacingAngleXY through slot 63 of the physics component's class
// table, CTCBase::PeekWorld, CWorld::GetWorldSeed, GFFloatRandom and AdjustTrajectoryVector. Expected values come from the formula written here in double.
#include <stdio.h>
#include <string.h>
#include <math.h>
class C3DVector { public: float X, Y, Z; C3DVector() {} C3DVector(const C3DVector& v) : X(v.X), Y(v.Y), Z(v.Z) {} };
class CWorld { public: unsigned long* GetWorldSeed() const; };
class CTCBase { public: void* Table; unsigned char* ParentThing; protected: const CWorld& PeekWorld() const; };
class CTCContainerRewardHero : public CTCBase {
protected:
    void AdjustTrajectoryVector(long row, C3DVector& direction) const;
private:
    C3DVector GeneratePopoutVectorFromVars(long index, long count, long row, float spread) const;
    friend C3DVector Call(const CTCContainerRewardHero& c, long index, long count, long row, float spread);
};
C3DVector Call(const CTCContainerRewardHero& c, long index, long count, long row, float spread) { return c.GeneratePopoutVectorFromVars(index, count, row, spread); }

static int g_fail, g_order, g_atFacing, g_atWorld, g_atRandom, g_atAdjust;
static float g_facing, g_random, g_range;
static long g_row;
static C3DVector g_seen;
static const void* g_who[3];
static unsigned char g_physics[16], g_thing[0x80], g_worldObject[16];
static unsigned long g_seed = 77;
static void Check(bool ok, const char* what) { if (!ok) { ++g_fail; printf("FAIL %s\n", what); } }

struct Physics { float Facing() { g_atFacing = ++g_order; g_who[0] = this; return g_facing; } };
const CWorld& CTCBase::PeekWorld() const { g_atWorld = ++g_order; g_who[1] = this; return *(const CWorld*)g_worldObject; }
unsigned long* CWorld::GetWorldSeed() const { g_who[2] = this; return &g_seed; }
float __fastcall GFFloatRandom(float range, unsigned long* seed) { g_atRandom = ++g_order; g_range = range; Check(seed == &g_seed, "the seed of the world"); return g_random; }
void CTCContainerRewardHero::AdjustTrajectoryVector(long row, C3DVector& direction) const
{
    g_atAdjust = ++g_order; g_row = row; g_seen = direction; direction.Z += 10.0f + row;
}

static void* g_table[80];
static void Case(const CTCContainerRewardHero& c, long index, long count, long row, float spread, float facing, float random)
{
    g_order = 0; g_facing = facing; g_random = random;
    C3DVector r = Call(c, index, count, row, spread);
    double step = 1.0 / count; if (step > 1.0 / 24.0) step = 1.0 / 24.0;
    double angle = random - step * 0.5 + facing + ((double)index / count * 2.0 - 1.0) * (spread * 0.5), turn = 6.283185307179586 * angle;
    Check(fabs(g_range - step) < 1e-7, "range of the random part");
    Check(fabs(g_seen.X - sin(turn)) < 1e-5 && fabs(g_seen.Y - cos(turn)) < 1e-5 && g_seen.Z == 0.0f, "direction handed to AdjustTrajectoryVector");
    Check(r.X == g_seen.X && r.Y == g_seen.Y && r.Z == 10.0f + row, "the adjusted direction is returned");
    Check(g_row == row, "row");
    Check(g_atFacing == 1 && g_atWorld == 2 && g_atRandom == 3 && g_atAdjust == 4 && g_order == 4, "order of the calls");
    Check(g_who[0] == g_physics && g_who[1] == &c && g_who[2] == g_worldObject, "objects of the calls");
}

int main()
{
    float (Physics::*f)() = &Physics::Facing; memcpy(&g_table[63], &f, 4);           // +0xFC
    *(void**)g_physics = g_table; *(void**)(g_thing + 0x60) = g_physics;
    CTCContainerRewardHero c; c.Table = 0; c.ParentThing = g_thing;
    Case(c, 0, 8, 3, 0.0f, 0.0f, 0.0f);
    Case(c, 0, 8, 1, 0.5f, 0.0f, 0.02f);          // the left end of the arc
    Case(c, 8, 8, 0, 0.5f, 0.0f, 0.02f);          // the right end
    Case(c, 2, 8, 2, 0.25f, 0.3f, 0.01f);
    Case(c, 5, 24, 4, 1.0f, 0.75f, 0.04f);        // 1/24 exactly
    Case(c, 11, 32, 5, 0.6f, 0.1f, 0.03f);        // a step below 1/24
    Case(c, 31, 100, 6, 0.9f, 0.9f, 0.005f);
    Case(c, 1, 3, 7, -0.4f, 0.5f, 0.0f);
    printf(g_fail ? "0074e140_TEST FAIL\n" : "0074e140_TEST PASS\n"); return g_fail != 0;
}
''')
def f(t):
    i=t.index('// Behaviour test'); j=t.index('int main()')
    return '''// Behaviour test for CCamera::GetAngleXZ (0x00A0C450), run on the row's own object: the camera's roll in turns from the rebuilt unrolled up vector.
// Expected values: geometry. The camera looks along a heading and a pitch; its up vector is the unrolled one turned about the view direction by the roll.
#include <cstdio>
#include <math.h>

class C3DVector { public: float X, Y, Z; C3DVector() {} C3DVector(float x, float y, float z) : X(x), Y(y), Z(z) {} };
class CRightHandedSet { public: C3DVector Up; C3DVector Forward; };
class CCamera {
public:
    C3DVector       WorldPosition;      // +0x00
    CRightHandedSet RHSet;              // +0x0C
    bool            HeightLocked, ViewVecZLocked;
    unsigned long   FOVFlags;
    float           HorizontalFOV, VerticalFOV, Zoom;
    float GetAngleXZ() const;           // the row
};

static bool Near(float a, float b) { return fabs(a - b) < 0.002f; }
static int g_fail;

static void Roll(double heading, double pitch, double roll)
{
    const double T = 6.283185307179586; double h = heading * T, p = pitch * T, r = roll * T;
    double f[3] = { sin(h) * cos(p), cos(h) * cos(p), sin(p) }, u[3] = { -sin(h) * sin(p), -cos(h) * sin(p), cos(p) };
    double s[3] = { f[1] * u[2] - f[2] * u[1], f[2] * u[0] - f[0] * u[2], f[0] * u[1] - f[1] * u[0] };
    CCamera c; c.WorldPosition = C3DVector(5.0f, 6.0f, 7.0f);
    c.RHSet.Forward = C3DVector((float)f[0], (float)f[1], (float)f[2]);
    c.RHSet.Up = C3DVector((float)(u[0] * cos(r) + s[0] * sin(r)), (float)(u[1] * cos(r) + s[1] * sin(r)), (float)(u[2] * cos(r) + s[2] * sin(r)));
    float got = c.GetAngleXZ();
    if (!Near(got, (float)fabs(roll))) { ++g_fail; std::printf("FAIL heading %g pitch %g roll %g: %g\\n", heading, pitch, roll, got); }
}

'''+t[j:].replace('''    if (!Near(a, 0.0f)''','''    static const double at[7][3] = { { 0.1, 0.05, 0.1 }, { 0.3, -0.1, 0.25 }, { 0.6, 0.2, 0.4 }, { 0.85, -0.2, 0.05 }, { 0.45, 0.12, -0.3 }, { 0.999, 0.01, 0.2 }, { 0.25, 0.0, 0.33 } };
    for (int i = 0; i < 7; ++i) Roll(at[i][0], at[i][1], at[i][2]);
    if (g_fail || !Near(a, 0.0f)''')
tst('00a0c450',f)
# the three instances over a class of an unnamed namespace: HEAD's test, which now takes GFSin from the row's object instead of TWO_PI; both modes stay
RT=('0087aa10','0087aff0','008185b0')
def root(a):
    def f(t):
        t=sw(t); t=t.replace("takes TWO_PI from the row's object","takes GFSin from the row's object").replace('TWO_PI 0x0124F2B8','the constant 0x0124F2B8')
        t,n=re.subn(r"(takes GFSin from the row's object \(it does not link without it\), checks)\n// its value and computes with it, and has two modes",r'\1\n// its values, and has two modes',t); assert n==1
        t,n=re.subn(r'^extern const double TWO_PI;[^\n]*',"double __fastcall GFSin(float angle);                                       // from the row's object\nstatic const double TWO_PI = 6.283185482025146484375;                      // the float 6.2831855f as a double: the value at 0x0124F2B8",t,flags=re.M); assert n==1
        t,n=re.subn(r'^    if \(TWO_PI != 6[^\n]*\n','    if (fabs(GFSin(0.25f) - sin(0.25 * TWO_PI)) > 1e-15 || fabs(GFSin(0.1f) - sin((double)0.1f * TWO_PI)) > 1e-15) Fail("GFSin", GFSin(0.1f), sin((double)0.1f * TWO_PI));\n',t,flags=re.M); assert n==1
        return t
    return f
for a in RT: tst(a,root(a))
# tests that stand alone and keep a model with the made-up constant
loc2=lambda t: re.sub(r'^(extern )?const double TWO_PI ?= ?','static const double TWO_PI = ',t,flags=re.M)
def f(t):
    t=one(t,'extern const double TWO_PI;\n',''); return one(t,'const double TWO_PI=6.283185482025146484375;\n','')
tst('0074a5d0',lambda t: f(t).replace('*TWO_PI','*(double)6.2831855f'))
