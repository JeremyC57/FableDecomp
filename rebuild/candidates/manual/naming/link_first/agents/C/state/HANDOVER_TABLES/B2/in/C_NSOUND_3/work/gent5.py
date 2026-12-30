"""gent5.py: the cure of 29 December: tests of 0x00C271F0 and 0x00C356F0, new names in the test of 0x00C12300, and in every test the stack below each call of the row's function is filled with 0x5A"""
import re
from tst import t,T
from gent3 import LK
LK2=LK.replace('g_soundSystemLock','g_soundLock')
t('00c271f0','a mono event with a position gets a 3D source, every other a 2D one; start position, envelope, sample record, loop and the order of the calls of the CODA library',LK2+'''struct CPhysicalPlayer; struct CPlayerList { void Add(CPhysicalPlayer*); }; struct CSoundEventManager; struct CStreamBuffer { long GetData(CSoundEventManager*); }; struct CAudioResources { void UpdateSourcePositions(); };
struct CAudioFormat { unsigned long GetBlockAlign(); long HasLoop(); unsigned long GetLoopStart() const; unsigned long GetLoopEnd() const; float GetBytesPerSample(); }; class C3DVector { public: float X, Y, Z; C3DVector SwapYZ() const; };
struct SPlayDesc { long Mode; float at[3]; long relative; float range[2]; float Pan; float least, most; }; struct CSoundEvent; struct SSamplePlaybackPosition { float Fraction; long LoopsRemaining; };
struct CPhysicalPlayer { void Play(CSoundEventManager*, SPlayDesc*, CSoundEvent*, SSamplePlaybackPosition*, float, float); void UpdateManagerTime(CSoundEventManager*); };
static long g_p[12], g_m[0x890 / 4], g_e[0xb4 / 4], g_b[11], g_r[8]; static SPlayDesc g_d; static const int SOURCE = 0x3300; static long g_source; static long g_sample[7]; static float g_env[6], g_gain[2], g_pitch, g_pan, g_pos[3]; static int g_gains; static unsigned long g_cursor; static long g_loop, g_align = 4, g_has;
#define FMT CHECK((void*)this == g_b + 6)
#define SRC CHECK(source == g_source && g_depth == 1)
unsigned long CAudioFormat::GetBlockAlign() { FMT; Step("a"); return g_align; } long CAudioFormat::HasLoop() { FMT; Step("h"); return g_has; } unsigned long CAudioFormat::GetLoopStart() const { FMT; return 100; } unsigned long CAudioFormat::GetLoopEnd() const { FMT; return 901; } float CAudioFormat::GetBytesPerSample() { FMT; return 1.5f; }
C3DVector C3DVector::SwapYZ() const { CHECK((void*)this == g_d.at); C3DVector v; v.X = X; v.Y = Z; v.Z = Y; Step("w"); return v; } long CStreamBuffer::GetData(CSoundEventManager* m) { CHECK((void*)this == g_b && (void*)m == g_m); Step("d"); return 0x4242; } void CAudioResources::UpdateSourcePositions() { CHECK((void*)this == g_r); Step("u"); }
void CPlayerList::Add(CPhysicalPlayer* p) { CHECK((void*)this == g_m + 11 && (void*)p == g_p && ((bool*)g_p)[0x26] == false && ((bool*)g_p)[0x27] == false); Step("A"); } void CPhysicalPlayer::UpdateManagerTime(CSoundEventManager* m) { CHECK((void*)this == g_p && (void*)m == g_m); Step("t"); } float __stdcall FullRange(long, long, long, long) { return 1.0f; }
static double __cdecl Ceil(double x) { CHECK(x == 1.5); Step("^"); return 2.0; } typedef float (__stdcall* RANGE)(long, long, long, long);
extern "C" { double (__cdecl* _imp__ceil)(double) = Ceil;
long __stdcall CODA_3DSourceCreate(unsigned int caps) { CHECK(caps == 0x100813); Step("3"); Throw(); return g_source = SOURCE + 3; } long __stdcall CODA_2DSourceCreate(unsigned int caps) { CHECK(caps == 0x10813); Step("2"); return g_source = SOURCE + 2; }
void __stdcall CODA_SourceSetLevelEnvelope(long source, const float* e) { SRC; memcpy(g_env, e, sizeof g_env); Step("e"); } long __stdcall CODA_BufferCreate(const long* record) { memcpy(g_sample, record, sizeof g_sample); Step("b"); return 0x5a3e; } void __stdcall CODA_3DSourceSetPosition(long source, const float* at) { SRC; memcpy(g_pos, at, sizeof g_pos); Step("p"); }
void __stdcall CODA_SetSourceRangeCallback(long source, RANGE f, long zero) { SRC; CHECK(f == FullRange && !zero); Step("r"); } void __stdcall CODA_SetSourcePropertyFCUnlessAccepted(long source, float pan) { SRC; g_pan = pan; Step("n"); } void __stdcall CODA_SourceSetGain(long source, float gain) { SRC; g_gain[g_gains++ & 1] = gain; Step("g"); } void __stdcall CODA_SetSourcePitch(long source, float pitch) { SRC; g_pitch = pitch; Step("i"); }
int __stdcall CODA_SourceSetBuffer(long source, long sample) { SRC; CHECK(sample == 0x5a3e); Step("s"); return 1; } void __stdcall CODA_SourceSetPlayCursor(long source, unsigned long at) { SRC; g_cursor = at; Step("c"); } long __stdcall CODA_SourcePlay(long source, long looping) { SRC; g_loop = looping; Step("P"); return 0; } }
static void Set(long mode, unsigned short channels, unsigned short codec, long has) { memset(g_p, 0x55, sizeof g_p); memset(g_sample, 0x55, sizeof g_sample); g_d.Mode = mode; g_d.at[0] = 1.0f; g_d.at[1] = 2.0f; g_d.at[2] = 3.0f; g_d.Pan = 9.0f; g_b[6] = 1000; ((unsigned short*)g_b)[18] = channels; ((unsigned short*)g_b)[19] = codec; g_b[10] = 22050; g_has = has; g_gains = 0; g_loop = -5; g_cursor = 77; }
static void Run(float fraction, long loops, float pitch, float gain) { SSamplePlaybackPosition at = { fraction, loops }; ((CPhysicalPlayer*)g_p)->Play((CSoundEventManager*)g_m, &g_d, (CSoundEvent*)g_e, &at, pitch, gain); }
#define KEPT(loops, point, armed, looping, is3d) CHECK(g_p[1] == (long)g_e && g_p[2] == 0x5a3e && g_p[3] == g_source && g_p[4] == loops && g_p[5] == point && g_p[6] == armed && g_p[7] == 7 && g_p[8] == 1000 && ((char*)g_p)[0x24] == looping && ((char*)g_p)[0x25] == is3d && !((char*)g_p)[0x26] && !((char*)g_p)[0x27] && g_p[0] == 0x55555555 && g_p[10] == 0x55555555 && !g_depth)
#define RECORD(type, channels, from, to) CHECK(g_sample[0] == type && g_sample[1] == channels && g_sample[2] == 22050 && g_sample[3] == 1000 && g_sample[4] == from && g_sample[5] == to && g_sample[6] == 0x4242)
#define ENVELOPE(attack) CHECK(g_env[0] == 0.0f && g_env[1] == attack && g_env[2] == 0.0f && g_env[3] == 0.0f && g_env[4] == 1.0f && g_env[5] == 0.25f)
INT_MAIN
    g_e[5] = 7; g_e[41] = (long)g_b; g_m[0x7bc / 4] = (long)g_r; *(float*)(g_m + 0x7c0 / 4) = 0.5f; *(float*)(g_m + 0x7d0 / 4) = 500.0f; *(float*)(g_m + 0x7d4 / 4) = 250.0f;
    // mono with a position, two loops over the loop of the format, from the start
    Set(1, 1, 1, 1); Run(0.0f, 2, 1.25f, 0.75f); ORDER("L3aeh^dbAwprtgiscuPgU"); KEPT(2, 499, 1, 1, 1); RECORD(8, 1, 100, 899); ENVELOPE(0.0f); CHECK(g_pos[0] == 1.0f && g_pos[1] == 3.0f && g_pos[2] == 2.0f && g_gain[0] == 0.0f && g_gain[1] == 0.75f && g_pitch == 1.25f && !g_cursor && g_loop == 1);
    // stereo with a position: a 2D source without position and pan; no loop; the start is rounded down to a block; the gain of the manager
    Set(9, 2, 0, 1); Run(0.3335f, 0, 1.0f, 0.75f); ORDER("L2aedbAtgiscuPgU"); KEPT(0, 1000, 0, 0, 0); RECORD(1, 2, 0, 0); ENVELOPE(0.5f); CHECK(g_gain[1] == 0.375f && g_cursor == 332 && g_loop == 0);
    // no position: the pan; for ever, the format has no loop: half the length; another codec leaves the type alone
    Set(0, 1, 0, 0); Run(0.5f, -1, 1.0f, 1.0f); ORDER("L2aehdbAntgiscuPgU"); KEPT(-1, 500, 1, 1, 0); RECORD(1, 1, 0, 0); CHECK(g_pan == 9.0f && g_gain[1] == 0.5f && g_cursor == 500 && g_loop == 1); Set(0, 1, 2, 0); Run(0.0f, 0, 1.0f, 1.0f); CHECK(g_sample[0] != 1 && g_sample[0] != 8 && g_sample[1] == 1); g_log[0] = 0;
    // at the end or behind it nothing starts; a length above 2^31 is a positive number
    Set(1, 1, 0, 0); Run(1.0f, 0, 1.0f, 1.0f); ORDER("L3aedbAU"); CHECK(g_gains == 0 && g_cursor == 77 && !g_depth); Set(0, 1, 0, 0); g_b[6] = 0x80000000; Run(0.25f, 0, 1.0f, 1.0f); CHECK(g_cursor == 0x20000000 && g_p[8] == 0x80000000 && g_p[5] == 0x80000000); g_log[0] = 0;
    Set(1, 1, 0, 0); UNW(Run(0.0f, 0, 1.0f, 1.0f), "L3U"); CHECK(!g_depth);
''')
t('00c356f0','length, no loop, codec, channels and rate from the header; a codec above 2 fails with -1 and leaves channels, codec and rate alone','''struct CAudioFormat { unsigned long length, start, end; unsigned short channels, codec; unsigned long rate, behind; }; class CSampleHeader { public: unsigned char b[0x24]; long GetFormat(CAudioFormat*, unsigned long) const; };
INT_MAIN
    CSampleHeader h; CAudioFormat f; memset(&h, 0xEE, sizeof h); *(unsigned short*)(h.b + 4) = 2; *(unsigned short*)(h.b + 6) = 48000;
    for (int k = 0; k < 6; ++k) { static const unsigned char codec[6] = { 0, 1, 2, 3, 0x80, 0xff }; h.b[0x0E] = codec[k]; memset(&f, 0x55, sizeof f); long r = h.GetFormat(&f, 0x80001234); CHECK(f.length == 0x80001234 && !f.start && !f.end && f.behind == 0x55555555);
        if (k < 3) CHECK(r == 0 && f.codec == k && f.channels == 2 && f.rate == 48000); else CHECK(r == -1 && f.codec == 0x5555 && f.channels == 0x5555 && f.rate == 0x55555555); }
''')
def sub(r,*R):
    for a,b in R: assert a in T[r],(r,a); T[r]=T[r].replace(a,b)
sub('00c12300',('struct CPanelItemStats { long c[6]; }; struct CPanel { void GetItemStatistics(CPanelItemStats*); }; static CPanelItemStats g_st;','struct CSoundEventStats { long c[6]; }; struct CSoundEventManager { void GetEventStatistics(CSoundEventStats*); }; static CSoundEventStats g_st;'),('CPanel* m = (CPanel*)g_m;','CSoundEventManager* m = (CSoundEventManager*)g_m;'),('m->GetItemStatistics(','m->GetEventStatistics('))
sub('00c267e0',('struct SAudioFormatDesc; struct CAudioFormat','struct CAudioFormat'),('long GetFormat(SAudioFormatDesc*, void*) const;','long GetFormat(CAudioFormat*, unsigned long) const;'),('long CSampleHeader::GetFormat(SAudioFormatDesc* d, void* size) const { CAudioFormat* f = (CAudioFormat*)d; Header(this);','long CSampleHeader::GetFormat(CAudioFormat* f, unsigned long size) const { Header(this);'),('size == (void*)0x25','size == 0x25'))
sub('00c4b300',('PKCStaticQueue<unsigned long>::PKCStaticQueue(long c) { Throw(); g_a[3] = this;','PKCStaticQueue<unsigned long>::PKCStaticQueue(long c) { Throw(); { const long* w = (const long*)this - 13; CHECK(!w[1] && !w[7] && !w[8] && !w[9] && !w[10] && !w[11] && !w[12]); } g_a[3] = this;'),('g_size[k] = size; memset(','g_size[k] = size; Step("N"); memset('),('ORDER("qm");','ORDER("qmNN");'))
sub('00c094a0',('void __fastcall SetSteeringWorld(void* d) { CHECK(d == (void*)0x2828);','void __fastcall SetSteeringWorld(void* d) { CHECK(d == (void*)0x2828 && !g_s[13] && !g_s[14] && !g_s[23] && !g_s[24] && !g_s[25] && !g_s[26] && !g_s[27]);'),('int k = g_n++; g_size[k % 6] = size;','Fuse(); int k = g_n++; g_size[k % 6] = size;'),('U::IsLess(const void*, const void*) const { return 0; }','U::IsLess(const void*, const void*) const { return 0x77; }'),('CHECK(list != 0 && list != *(void***)g_s);','CHECK(list != 0 && list != *(void***)g_s && ((int (__fastcall*)(void*, int, const void*, const void*))list[1])(g_s + 1, 0, 0, 0) == 0x77);'))
sub('00c09380',('LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return 0; }','LHA::CAtmosSystem* CSoundSystem::GetAtmosSystem() { return (LHA::CAtmosSystem*)0x77; }'),('void CSoundSystem::StopMusic() { CHECK((void*)this == g_s);','static long g_own; void CSoundSystem::StopMusic() { CHECK((void*)this == g_s && GetAtmosSystem() == (LHA::CAtmosSystem*)0x77); g_own = g_s[0];'),
 ('PKCTRRedblackTree::~PKCTRRedblackTree() { CHECK((void*)this == g_s + 3); Step("X"); }','PKCTRRedblackTree::~PKCTRRedblackTree() { Gone(this); }'),('CItemDispatcher::~CItemDispatcher() { CHECK((void*)this == g_s + 15); Step("I"); }','static int g_burst; CItemDispatcher::~CItemDispatcher() { CHECK((void*)this == g_s + 15); Step("I"); if (g_burst == 1) { g_burst = 0; throw 4; } }'),
 ('class PKCTRRedblackTree {','static void Gone(void*); class PKCTRRedblackTree {'),('U::IsLess(const void*, const void*) const { return 0; }','U::IsLess(const void*, const void*) const { return 0x77; }'),
 ('struct Holder {','typedef int (__fastcall* LESS)(void*, int, const void*, const void*); static long g_list; static void Gone(void* tree) { CHECK(tree == g_s + 3 && ((LESS*)g_s[1])[1](g_s + 1, 0, 0, 0) == 0x77); g_list = g_s[1]; Step("X"); if (g_burst == 2) { g_burst = 0; throw 4; } }\nstruct Holder {'))
sub('00c1ac40',('void* CMapNodeAllocator::Allocate() { return 0; }','void* CMapNodeAllocator::Allocate() { return (void*)0x77; }'),('CHECK(g_f[7] && g_f[7] != g_f[0]);','CHECK(((CMapNodeAllocator*)(g_f + 7))->Allocate() == (void*)0x77);'))
sub('00c16c10',('CString::~CString() { --g_live;','CString::~CString() { CHECK(m_text && *(const char*)m_text == (*(const char*)m_text == \'x\' ? \'x\' : \'L\')); m_text = 0; --g_live;'))
sub('00c355e0',('a == 0 && b == 1); Step("s");','a == 0 && b == 1 && !g_p[1]); Step("s");'))
BU='static int g_burst; static void Burst(int n) { if (g_burst == n) { g_burst = 0; throw 4; } }   // the destructor of one member throws when it is through\n'
sub('00c4b270',('static const void* g_a[4]; PKCSemaphore',BU+'static const void* g_a[4]; PKCSemaphore'),('Step("S"); }','Step("S"); Burst(1); }'),('Step("L"); }','Step("L"); Burst(2); }'),('Step("Q"); }','Step("Q"); Burst(3); }'),
 ('CHECK(caught); ORDER("SLQ");','CHECK(caught); ORDER("SLQ"); CHECK(g_a[0] == (char*)g_raw + 0x64 && g_a[1] == g_raw + 18 && g_a[2] == g_raw + 13);\n    for (int k = 1; k < 4; ++k) { caught = 0; g_a[0] = g_a[1] = g_a[2] = 0; g_burst = k; try { ((Holder*)g_raw)->~Holder(); } catch (int) { caught = 1; } CHECK(caught); ORDER("rddSLQ"); CHECK(g_a[0] == (char*)g_raw + 0x64 && g_a[1] == g_raw + 18 && g_a[2] == g_raw + 13); }'))
sub('00c885c0',('#include <stddef.h>\n','#include <stddef.h>\n#include <setjmp.h>\n#pragma warning(disable : 4611)\n'),('PKCBufferedReader::~PKCBufferedReader() { CHECK((void*)this == g_s + 1); Step("r"); }',BU+'PKCBufferedReader::~PKCBufferedReader() { CHECK((void*)this == g_s + 1); Step("r"); Burst(1); }'),
 ('{ CHECK((void*)f == g_s + 32); Step("o");','{ CHECK((void*)f == g_s + 32 && ((IAudioStream*)g_s)->GetLength() == 1); g_own = g_s[0]; Step("o");'),('extern "C" int __fastcall ov_clear','static long g_own; extern "C" int __fastcall ov_clear'),
 ('CHECK(g_s[0] != 0);','CHECK(g_s[0] != 0 && g_s[0] != g_own);   // the table of the interface stands in the object at the end\n    { jmp_buf before, after; setjmp(before); ((Holder*)g_s)->~Holder(); setjmp(after); CHECK(g_s[0] != g_own); ORDER("or"); CHECK(!memcmp((long*)before + 1, (long*)after + 1, 12)); }   // ebx, edi and esi are those of the caller\n    { int caught = 0; g_burst = 1; try { ((Holder*)g_s)->~Holder(); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != g_own); ORDER("or"); }'))
sub('00c35770',('g_f[0] == 0.0f);','g_f[0] == 0.0f); g_log[0] = 0;\n    for (int b = 0; b < 8; ++b) { h.f = 0; h.g = (unsigned char)(1 << b); h.FillPlayParameters(g_p); CHECK(!strchr(g_log, \'n\') == (b != 1) && !strchr(g_log, \'x\') == (b != 2) && g_u[7] == (b == 0)); g_log[0] = 0; h.g = 0; h.f = (unsigned char)(1 << b); h.FillPlayParameters(g_p); CHECK(!strchr(g_log, \'s\') == (b != 0) && !strchr(g_log, \'o\') == (b != 1)); g_log[0] = 0; }'))
sub('00c26480',('Set(2, 4); b->RemoveUsers(m, 4);','Set(1, 10); b->RemoveUsers(m, 3); ORDER("bB"); CHECK(g_b[5] == 0x55555502); Set(2, 4); b->RemoveUsers(m, 4);'))
sub('00c20950',('memset(g_e, 0x55, sizeof g_e);','memset(g_e, 0x55, sizeof g_e); g_e[5] = 33;'),('users == 0x55555555','users == 33'),('if (i != 43 && i != 41)','if (i != 43 && i != 41 && i != 5)'))
sub('00c1b470',('CHECK(g_l > 50 && g_r > 50);','CHECK(g_l > 50 && g_r > 50);\n    { memset(&g_map, 0, sizeof g_map); g_map.nil.left = g_map.nil.right = &g_map.nil; g_n = 0; N* x = Mk(10, 0, 0); g_map.root = Mk(30, Mk(20, x, 0), Mk(40, 0, 0)); for (int i = 0; i < g_n; ++i) g_node[i].red = &g_node[i] == x || &g_node[i] == g_map.root; g_map.InsertFixup(x); CHECK(x->red && !g_map.root->red && g_map.root->key == 30 && !x->parent->red); }   // the parent is black and the root still red: the root turns black, nothing else changes'))
# every call of the row's function starts on a stack of 0x5A bytes
FILL='''// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void Fill() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } template <class P> static P Dirty(P p) { Fill(); return p; }
'''
LATE="""// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
"""
def late(r,b):
    n=0
    for a in ('--g_depth; Step("U"); }','g_text = 0; }','--g_live; Step("~"); }','PKCProtectionInstance::~PKCProtectionInstance() { Step("U"); }'):
        n+=b.count(a); b=b.replace(a,a[:-1]+'Late(); }')
    if not n: return None
    L=[]
    if r in SW:
        for z in reversed(list(re.finditer(r'SWEEP\(',b))):
            if z.start()<b.index('int main()'): continue
            e=close(b,z.end()-1); call,gone,most=split(b[z.end():e-1])
            if int(most)>=40: L.append(1); assert b[e]==';'; b=b[:e+1]+f' LATE({call}, {gone});'+b[e+1:]
    else:
        q=b.index('int main()'); z=re.compile(r'(?:UNW|THROWS)\(').search(b,q)
        if not z: return None
        s=b[z.end():close(b,z.end()-1)-1]; call=split(s)[0]; a='    if (g_bad) {'; assert b.count(a)==1; b=b.replace(a,f'    LATE({call}, !g_depth);\n'+a); L=[1]
    return b if L else None
def split(s):
    out=[''];d=0;q=''
    for ch in s:
        if q: q='' if ch==q else q
        elif ch in '"\'': q=ch
        elif ch in '([{': d+=1
        elif ch in ')]}': d-=1
        if ch==',' and not d and not q: out.append('')
        else: out[-1]+=ch
    return [x.strip() for x in out]

def close(s,i):
    n=0
    while 1:
        n+={'(':1,')':-1}.get(s[i],0); i+=1
        if not n: return i
def back(s,i):   # start of the receiver that ends before i: a name or a bracket with a cast in it
    j=i
    if s[j-1]==')':
        n=0
        while 1:
            j-=1; n+={')':1,'(':-1}.get(s[j],0)
            if not n: break
        return j
    while re.match(r'\w',s[j-1]): j-=1
    return j
def dirty(r,x,w,kind):
    m=x.index('static float F(const void* p'); k=x.index('\n',m)+1; h,b=x[:k]+FILL,x[k:]; n=0; i=0
    if kind=='slot': pat=r'\bf\(g_s, 0, \d\)'
    elif kind=='dtor': pat=r'\)->~Holder\(\)'
    elif kind=='ctor': pat=r'\bnew \('
    elif kind=='free': pat=r'(?<![\w:.>~])(?<!void __stdcall )(?<!long __stdcall )(?<!float __stdcall )(?<!long )%s\('%re.escape(w)
    else: pat=r'(->(?:\w+::)?|\.)%s\('%re.escape(w)
    out=''
    while 1:
        z=re.compile(pat).search(b,i)
        if not z: out+=b[i:]; break
        n+=1
        if kind in('slot','free'):
            e=close(b,b.index('(',z.start())); out+=b[i:z.start()]+'(Fill(), '+b[z.start():e]+')'; i=e
        elif kind=='ctor':
            e=close(b,z.end()-1); o=b[z.end():e-1]; out+=b[i:z.start()]+'new (Dirty('+(o if o.startswith('(void*)') else '(void*)'+o)+'))'; i=e
        elif kind=='dtor':
            j=back(b,z.start()+1); o=b[j:z.start()+1]; out+=b[i:j]+'Dirty('+(o[1:-1] if o[0]=='(' and close(o,0)==len(o) else o)+')'; i=z.start()+1
        else:
            j=back(b,z.start()); assert j>=i; o=b[j:z.start()]; o=o[1:-1] if o[0]=='(' and close(o,0)==len(o) else o; dot=b[z.start()]=='.'; out+=b[i:j]+('Dirty(&'+o+')->' if dot else 'Dirty('+o+')'); i=z.start()+(1 if dot else 0)
            e=z.end(); out+=b[i:e]; i=e
    assert n,r
    if r not in SW and 'PKCProtectionInstance::~PKCProtectionInstance() {' in out:   # a row with the lock alone: the same with its first call that meets an exception
        z=re.compile(r'UNW\(').search(out,out.index('int main()'))
        if z: SW[r]='SWEEP('+split(out[z.end():close(out,z.end()-1)-1])[0]+', !g_depth, 40);'
    if r in SW: out,f=fuse(r,out); h+=FUSE
    q=late(r,out)
    if q: out=q; h+=LATE
    a='    if (g_bad) {'; assert out.count(a)==1; out=out.replace(a,'    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back\n'+a)
    return h+out,n
# rows with more than one exception state: every callee in turn throws (the fuse), and after each exception exactly what lived has been destroyed
FUSE="""static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
"""
SW={
'00c10dd0':'SWEEP(m->CSoundEventManager::SetRolloffCurve(0.75f), Cnt(\'L\') == Cnt(\'U\'), 40);',
'00c12880':'SWEEP((g_m[0x7c8 / 4] = 0x86, Dirty(m)->Update()), !g_depth, 40);',
'00c14dd0':'SWEEP((g_s[28] = 41, Dirty(s)->Advance()), !g_depth, 40);',
'00c17740':'p.Object = 0; g_pfnAssertHook = Hook; SWEEP((g_breaks = 0, Dirty(&p)->GetChecked()), !g_text, 40);',
'00c16c10':'SWEEP(Run(0, 0, 77), !g_live, 40); SWEEP(Run(0, -1, 77), !g_live, 40); SWEEP(Run(-1, 0, 77), !g_live, 40);',
'00c1a510':'g_none = false; g_pfnAssertHook = Sink; g_depth = g_text = 0; g_attr = 0xffffffff; SWEEP((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 40); g_attr = 0x20; g_file = (void*)-1; SWEEP((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 40); g_file = (void*)0x99;\n    Clear(); g_f[32] = 300; CHECK(Dirty(m)->OpenFile(g_name, &key)); SWEEP((g_breaks = 0, g_f[32] = 300, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 40); g_none = true; SWEEP((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 10);',
'00c1ac40':'g_thread = (void*)0x99; new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); { long own = g_f[0]; int caught = 0; g_fuse = 1; try { new (Dirty((void*)g_f)) PKCDefaultFileManager(4096); } catch (int) { caught = 1; } CHECK(caught && g_f[0] != own); }   // the first member throws: the table of the base stands in the object again\n    g_pfnAssertHook = Sink; g_thread = 0; SWEEP((g_breaks = 0, new (Dirty((void*)g_f)) PKCDefaultFileManager(4096)), !g_text && Cnt(\'l\') == Cnt(\'E\') && Cnt(\'q\') - Cnt(\'m\') == Cnt(\'K\') && Cnt(\'m\') == Cnt(\'Q\') && Cnt(\'s\') == Cnt(\'S\'), 40);',
'00c312c0':'g_pfnAssertHook = Hook; SWEEP((g_breaks = 0, Dirty(m)->CreateEntry(&key)), !g_text && !Cnt(\'d\'), 40); g_none = false; SWEEP(Dirty(m)->CreateEntry(&key), Cnt(\'n\') == Cnt(\'c\') + Cnt(\'d\'), 39);',
'00c35510':'g_pfnAssertHook = Sink; SWEEP((g_breaks = 0, Fill(), PKCThreadProc(0)), !g_text, 8);',
'00c355e0':'g_pfnAssertHook = Sink; g_thread = 0; SWEEP((g_breaks = 0, new (Dirty((void*)g_p)) CWorkerThread_00c355e0(w, 0)), !g_text && Cnt(\'s\') == Cnt(\'S\'), 40);',
'00c4b300':'#define PARTS !g_text && Cnt(\'q\') == Cnt(\'Q\') && Cnt(\'m\') == Cnt(\'S\') && Cnt(\'m\') == Cnt(\'L\') && (!Cnt(\'Q\') || g_a[2] == raw + 13) && (!Cnt(\'S\') || g_a[0] == (char*)raw + 0x64 && g_a[1] == raw + 18)\n    g_pfnAssertHook = Hook; g_n = 0; g.granularity = 16; g.behind = g.ahead = 0; SWEEP((g_breaks = 0, new (Dirty((void*)raw)) PKCBufferedReader(&s, g)), PARTS, 60); g.granularity = 0; g.behind = 1; SWEEP((g_breaks = 0, new (Dirty((void*)raw)) PKCBufferedReader(&s, g)), PARTS, 60); g.granularity = 16; g_fail = 2; SWEEP((g_n = g_breaks = 0, new (Dirty((void*)raw)) PKCBufferedReader(&s, g)), PARTS, 60); g_fail = 1; SWEEP((g_n = g_breaks = 0, new (Dirty((void*)raw)) PKCBufferedReader(&s, g)), PARTS, 11);',
'00c88780':'Run(3); { long own = g_s[0]; int caught = 0; g_fuse = 1; try { new (Dirty((void*)g_s)) COggVorbisStream((void*)0x77, g_par); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != own); }   // the reader throws: the table of the interface stands in the object again\n    SWEEP(Run(3), Cnt(\'R\') == Cnt(\'r\'), 40);',
'00c12720':'g_count = 4; SWEEP(Dirty(m)->TraceEvents(), !g_live && !g_depth, 40);',
'00c21780':'g_finish = 0; g_load = 0; g_free = 1; SWEEP(Run(1), Cnt(\'n\') == Cnt(\'b\') + Cnt(\'d\') - Cnt(\'~\'), 40);',
'00c267e0':'g_format = g_finish = 0; SWEEP(Run(0x25, 1), !g_depth && Cnt(\'n\') == Cnt(\'b\') + Cnt(\'d\') - Cnt(\'x\'), 40);',
'00c094a0':'s.files = 0; Run(&s); { long own = g_s[0], list = g_s[1]; int caught = 0; g_fuse = 1; try { Run(&s); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != own && g_s[1] != list); }   // the tree throws: the tables of the bases stand in the object again\n    s.files = (PKCFileManager*)0x1414; for (int kind = 0; kind < 2; ++kind) { SWEEP((g_freed = 0, Run(&s)), Cnt(\'T\') == Cnt(\'X\') && Cnt(\'i\') == Cnt(\'I\') && Cnt(\'L\') == Cnt(\'U\') && (g_n == g_at ? !g_freed : g_n == g_at + 1 && g_freed == g_mem[g_n - 1]), 40); s.files = 0; }',
'00c09380':'Parts(); Dirty((Holder*)g_s)->~Holder(); CHECK(g_s[0] != g_own && g_s[1] != g_list);   // the tables of the bases stand in the object at the end\n    for (int late = 1; late < 3; ++late) { int caught = 0; Parts(); g_log[0] = 0; g_burst = late; try { Dirty((Holder*)g_s)->~Holder(); } catch (int) { caught = 1; } CHECK(caught && Cnt(\'I\') == 1 && Cnt(\'X\') == 1 && g_s[1] != g_list); }   // a member that throws while it is destroyed: the others go all the same, none twice\n    SWEEP((Parts(), Dirty((Holder*)g_s)->~Holder()), Cnt(\'I\') == 1 && Cnt(\'X\') == 1, 40);',
}
def fuse(r,b):
    k=b.index('int main()'); d,m=b[:k],b[k:]; out='';i=0;n=0
    if 'CString::~CString() { ++g_freed; }' in d:
        d=d.replace('CString::~CString() { ++g_freed; }','CString::~CString() { ++g_freed; CHECK(g_text == 1 && m_pchData == g_line); g_text = 0; }').replace('static void Add(CString* s, const char* t) {','static void Add(CString* s, const char* t) { g_text = 1;')
        d=re.sub(r'(Add\(this, (?:text|b)\);) return \*this;',r'\1 Fuse(); return *this;',d).replace('CDebugBreak::CDebugBreak() { ++g_breaks; }','CDebugBreak::CDebugBreak() { ++g_breaks; Fuse(); }')
        d=re.sub(r'(static void __fastcall (?:Sink|Hook)\(const char\* text\) \{ \+\+g_hooks; CHECK\(text == g_line\); CHECK\(!g_breaks\);) \}',r'\1 Fuse(); }',d); assert 'CHECK(!g_breaks); Fuse(); }' in d,r
    for z in re.finditer(r'\)(?: const)? \{ ',d):
        if z.start()<i: continue
        e=z.end()-2; q=0
        while 1:
            q+={'{':1,'}':-1}.get(d[e],0); e+=1
            if not q: break
        body=d[z.end():e]; h=back2(d,z.start()+1); 
        if not re.search(r'\b(Step|Seen|Rec)\(',body) or re.search(r'~\w+$|operator delete$|\b(Run|Seen|Step|Cnt|Status|Parts|Rec|Add|Hook|Faults|Gone)$|^static void$',h) or 'define' in d[d.rfind('\n',0,z.start())+1:z.start()][:8]: continue
        out+=d[i:z.end()]+'Fuse(); '; i=z.end(); n+=1
    d=out+d[i:]
    if r=='00c09380': a='struct Holder { CSoundSystem part; ~Holder() { } };\n'; assert a in d; d=d.replace(a,a+'static void Parts() { static const int at[6] = { 13, 14, 27, 26, 24, 23 }; for (int i = 0; i < 6; ++i) g_s[at[i]] = i < 4 ? (long)g_part[i] : (long)&Two::g_two[i - 4]; }\n')
    a='    if (g_bad) {'; assert m.count(a)==1; return d+m.replace(a,'    '+SW[r]+'\n'+a),n
def back2(d,i):   # the name in front of the parameter list that ends before i
    n=0; j=i
    while 1:
        j-=1; n+={')':1,'(':-1}.get(d[j],0)
        if not n: return d[max(0,j-60):j]
KIND={'00c09380':'dtor','00c4b270':'dtor','00c885c0':'dtor','00c0a6b0':'slot','00c88870':'slot','00c094a0':'ctor','00c1ac40':'ctor','00c4b300':'ctor','00c88780':'ctor','00c1bd80':'free','00c35d50':'free','00c16c10':'free'}
NAME={'00c16c10':'ReadBankStandIn'}
for r in ('00c355e0','00c35510'): T.pop(r,None)   # both are in C_NSOUND_2 now
for r in sorted(T):
    q=re.search(r'// Leaf: *(\S+)',open(f'SCRATCH/lanes/CD2/n3/src/{r}.cpp').read())[1]; m=re.match(r'\?(\w+)@',q); w=NAME.get(r) or (m[1] if m else None)
    T[r],n=dirty(r,T[r],w,KIND.get(r,'member')); print(r,KIND.get(r,'member'),n)
