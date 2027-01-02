"""tests of C_USED_10 into w/T10/{st,hd}/rebuild/tests ; on/<row>.obj = the object they run"""
import os,shutil,glob
W=os.environ['W']+'/'; S=os.environ['S']
def one(a,ed):
    p=glob.glob(W+'rebuild/tests/00/c9/*%s_test.cpp'%a)[0]; s=open(p,newline='',encoding='latin1').read(); cr='\r\n' in s; s=s.replace('\r\n','\n')
    for x,y in ed: assert s.count(x)==1,(a,s.count(x),x); s=s.replace(x,y)
    for q in ('st','hd'):
        d='w/T10/%s/%s'%(q,p[len(W):]); os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',newline='',encoding='latin1').write(s.replace('\n','\r\n') if cr else s)
        os.makedirs('w/T10/%s/on'%q,exist_ok=True); o='w/T10/o/%s.obj' if q=='st' else 'w/J/w/used/obj/%s.obj'
        if a in('00c9c620','00c9c870','00c93e30'): shutil.copy(o%a,'w/T10/%s/on/%s.obj'%(q,a))
for a,w,dn in (('00c9c620','backward','the inverse transform, which the decoder runs'),('00c9c870','forward','the forward transform')):
    call='    mdct_%s(&m, %s, out);'%(w,'x' if w=='backward' else 'xin')
    one(a,[('static int check(int n)\n{\n','''// The row's own object: @mdct_%s@12 with the butterflies, statics of the same file, that it calls. It has to equal the definition too.
extern "C" void __fastcall RowTransform(mdct_lookup* init, float* in, float* out);
#pragma comment(linker, "/alternatename:@RowTransform@12=@mdct_%s@12")
static int check(int n, bool of_the_row)
{
'''%(w,w)),
     (call,'    if (of_the_row) RowTransform(&m, %s, out); else mdct_%s(&m, %s, out);'%(('x' if w=='backward' else 'xin'),w,('x' if w=='backward' else 'xin'))),
     ('    if (check(64) || check(256)) {','    for (int n = 64; n <= 2048; n *= 2) if (check(n, true)) { std::printf("the row\'s object, n = %d: not the transform\\n'+a+'_TEST FAIL\\n", n); return 1; }\n    if (check(64, false) || check(256, false)) {')])
one('00c93e30',[('P_LEVEL_0)*.1);','P_LEVEL_0)*.1f);                        // 0.1f: the constant at 0x01238B48 is 3FB99999A0000000'),
 ('int main()\n{\n','''// The row's own object, with seed_curve, seed_loop, seed_chase and max_seeds, statics of the same file.
extern "C" void __fastcall RowToneMask(vorbis_look_psy* p, float* logfft, float* logmask, float global_specmax, float local_specmax);
#pragma comment(linker, "/alternatename:@RowToneMask@20=@_vp_tonemask@20")
// Which of the eight curves is taken: (amp + dBoffset - 30) * 0.1f, cut to a whole number. 40 - 0.0000001 - 30 is just below 10: 0.1f, which is a little more
// than 0.1, gives curve 1, and 0.1 would give curve 0. Curve l takes l + 1 from the first bin and 2 * (l + 1) from the second.
static bool CurveIsRight(void (__fastcall* mask)(vorbis_look_psy*, float*, float*, float, float), float amp, float specmax, int level)
{
    static vorbis_info_psy vi; static float ath[4]; static long octave[4] = { 4, 6, 8, 10 }; static float posts[P_LEVELS][20]; static const float* levels[P_LEVELS]; static const float** bands[P_BANDS];
    for (int l = 0; l < P_LEVELS; ++l) { posts[l][0] = 16; posts[l][1] = 18; posts[l][2 + 16] = -(l + 1.f); posts[l][2 + 17] = -2 * (l + 1.f); levels[l] = posts[l]; }
    for (int b = 0; b < P_BANDS; ++b) bands[b] = levels;
    vi.ath_adjatt = -30; vi.ath_maxatt = -40; vi.tone_abs_limit = 1000; vi.max_curve_dB = 0;
    vorbis_look_psy p;
    p.n = 4; p.vi = &vi; p.tonecurves = (float***)bands; p.ath = ath; p.octave = octave; p.firstoc = 0; p.shiftoc = 0; p.eighth_octave_lines = 2; p.total_octave_lines = 16;
    float logfft[4] = { amp, -200, -200, -200 }, logmask[4];
    mask(&p, logfft, logmask, specmax, 0);
    return near_(logmask[0], amp - (level + 1)) && near_(logmask[1], amp - 2 * (level + 1)) && near_(logmask[2], amp - 2 * (level + 1)) && near_(logmask[3], -30);
}
static void __fastcall ModelToneMask(vorbis_look_psy* p, float* logfft, float* logmask, float global_specmax, float local_specmax) { _vp_tonemask(p, logfft, logmask, global_specmax, local_specmax); }
static bool CurvesAreRight(void (__fastcall* mask)(vorbis_look_psy*, float*, float*, float, float))
{
    static const struct { float amp, specmax; int level; } cases[] = { { 20, 0, 0 }, { 35, 0, 0 }, { 45, 0, 1 }, { 55, 0, 2 }, { 65, 0, 3 }, { 75, 0, 4 }, { 85, 0, 5 }, { 95, 0, 6 }, { 105, 0, 7 }, { 150, 0, 7 },
        { 40, 1e-7f, 1 }, { 40, 1e-5f, 0 } };
    for (int i = 0; i < 12; ++i) if (!CurveIsRight(mask, cases[i].amp, cases[i].specmax, cases[i].level)) { printf("the wrong curve, case %d\\n", i); return false; }
    return true;
}
int main()
{
    if (!CurvesAreRight(&RowToneMask) || !CurvesAreRight(&ModelToneMask)) { printf("00c93e30_TEST FAIL\\n"); return 1; }
''')])
def test8():
    a='008e8e50'; p=glob.glob(W+'rebuild/tests/00/8e/*%s_test.cpp'%a)[0]; s=open(p,newline='',encoding='latin1').read(); cr='\r\n' in s; s=s.replace('\r\n','\n')
    for x,y in [('CCharString FABLE_FASTCALL GetStrafingAnimationName(const C3DVector&, const C3DVector&, EMovementType);\n}\n','CCharString FABLE_FASTCALL GetStrafingAnimationName(const C3DVector&, const C3DVector&, EMovementType);\n}\n#include "engine/EPlayerMode.h"\n'),
     ('#ifdef FABLE_TEST_THING_CALLER\nextern "C" void ExerciseThingCaller();','''// The overload for a CThing, 0x008E8FF0, stands in the same object. It needs these two functions; they are models here.
class CPlayer { public: EPlayerMode GetCurrentMode() const; };
class CThing { public: const CPlayer& PeekPlayer() const; };
namespace NCreatureMode { CCharString FABLE_FASTCALL GetStrafingAnimationName(const CThing&, EMovementType); }
static long player; static int playerMode, playerAsked;
EPlayerMode CPlayer::GetCurrentMode() const { if ((const void*)this != &player) abort(); ++playerAsked; return (EPlayerMode)playerMode; }
const CPlayer& CThing::PeekPlayer() const { return *(const CPlayer*)&player; }
static float facingOfThing[3];
static float* __fastcall GetFacing(void*, int, float* result) { for (int i = 0; i < 3; ++i) result[i] = facingOfThing[i]; return result; }
// The place now less the place before, the facing of slot 70, and the idle name for a player in mode 0x19.
static void exerciseThing(float dx, float dy, float dz, unsigned char type, int mode, int expected)
{
    void* table[71]; memset(table, 0, sizeof table); table[70] = (void*)&GetFacing;
    unsigned char thing[0x64]; float physics[9]; memset(thing, 0xCD, sizeof thing); memset(physics, 0xCD, sizeof physics);
    *(void***)physics = table; physics[6] = 1; physics[7] = 2; physics[8] = 4; physics[3] = 1 + dx; physics[4] = 2 + dy; physics[5] = 4 + dz;       // +0x18 before, +0x0C now
    thing[0x10] = type; *(float**)(thing + 0x60) = physics; facingOfThing[0] = 0; facingOfThing[1] = 2; facingOfThing[2] = 0; playerMode = mode; playerAsked = 0;
    CCharString result = NCreatureMode::GetStrafingAnimationName(*(const CThing*)thing, EMovementType(0));
    if (strcmp(texts[slot(&result)], names[expected]) || playerAsked != (type == 2)) { fprintf(stderr, "thing: expected %s got %s\\n", names[expected], texts[slot(&result)]); exit(1); }
}
#ifdef FABLE_TEST_THING_CALLER
extern "C" void ExerciseThingCaller();'''),
     ('    puts("008e8e50_TEST PASS");','''    exerciseThing(0, 1, 0, 1, 0x19, 1); exerciseThing(0, -1, 0, 1, 0, 2); exerciseThing(-1, 0, 0, 1, 0, 3); exerciseThing(1, 0, 0, 1, 0, 4); exerciseThing(0, 0, 0, 1, 0, 0);
    exerciseThing(0, 1, 0, 2, 0x19, 0); exerciseThing(0, 1, 0, 2, 0x18, 1); exerciseThing(0, 0, 3, 2, 3, 4);
    puts("008e8e50_TEST PASS");''')]: assert s.count(x)==1,(s.count(x),x); s=s.replace(x,y)
    for q in ('st','hd'):
        d='w/T10/%s/%s'%(q,p[len(W):]); os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',newline='',encoding='latin1').write(s.replace('\n','\r\n') if cr else s)
    shutil.copy('w/T10/o11/008e8ff0.obj','w/T10/st/on/008e8e50.obj')
test8()
