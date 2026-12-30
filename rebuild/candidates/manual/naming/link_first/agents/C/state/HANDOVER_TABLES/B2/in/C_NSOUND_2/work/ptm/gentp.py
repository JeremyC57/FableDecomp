# gentp.py: tests of the rows of the thread manager: 00c355e0 from C_NSOUND_3's text, 00c25b10 and 00c11d00 new, 00c354a0 00c48290 00c25c20 00c48640 as in the kit
import re,shutil
L='SCRATCH/lanes/CD2/'; O=L+'n2/ptm/tests/'
FILL='''// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*g_fill)() = FillStack;
'''
t=open(L+'n3/old_pass1/tests/00c355e0.cpp').read(); T3=t
a=t.index('// the stack below every call'); b=t.index('static int g_fuse',a)
t=t[:a]+FILL.rstrip('\n')+' template <class P> static P Dirty(P p) { g_fill(); return p; }\n'+t[b:]
t=t.replace('{ int last = 0; Fill();','{ int last = 0; g_fill();'); assert 'Fill();' not in t.replace('g_fill();','')
s='struct SThreadParams_00c355e0 { unsigned long stack; long priority; }; struct CWorkerThread_00c355e0 { CWorkerThread_00c355e0(void*, const SThreadParams_00c355e0*); };'; assert t.count(s)==1
t=t.replace(s,'struct PKCThreadParams { unsigned long stack; long priority; }; class PKCThreadManager { public: PKCThreadManager(void*, const PKCThreadParams*); };').replace('CWorkerThread_00c355e0','PKCThreadManager').replace('SThreadParams_00c355e0','PKCThreadParams')
open(O+'00c355e0.cpp','w').write(t)
i=T3.index('#include <stdio.h>'); j=T3.index('// the stack below every call'); HEAD=T3[i:j]; k=T3.index('static int g_fuse'); m=T3.index('#define UNW('); MID=T3[k:m]
def test(r,say,pre,body): open(O+r+'.cpp','w').write('// Behaviour test of 0x%s, run on the object of the row: %s\n'%(r.upper(),say)+pre[0]+'#include <new>\n#define ROW "%s"\n'%r+HEAD+FILL+MID+pre[1]+'int main()\n{\n'+body+'''    if (g_bad) { printf("%s_TEST FAIL\\n"); return 1; }
    printf("%s_TEST PASS\\n");
    return 0;
}
'''%(r,r))
test('00c25b10','the timer part gets rate, word and target, a thread is made on the host with the parameters handed in; without memory the failure is reported, a throwing thread gives its memory back',('',
'''struct PKCThreadParams; class PKCThreadManager { public: PKCThreadManager(void*, const PKCThreadParams*); }; struct PKCTimerTarget; struct PKCTimerManager { PKCTimerManager(float, long, PKCTimerTarget*); virtual void ThreadMain(); long word[4]; };
class CTimerHost { public: PKCTimerManager m_timer; long thread; CTimerHost(float, long, PKCTimerTarget*, const PKCThreadParams*); };
static long g_mem[3]; static int g_fail, g_early; static unsigned g_size; void* __cdecl operator new(unsigned int n) { Fuse(); g_size = n; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void* p) { CHECK(p == g_mem); Step("d"); }
static long g_t[4]; void PKCTimerManager::ThreadMain() { } PKCTimerManager::PKCTimerManager(float r, long a, PKCTimerTarget* t) { if (g_early) throw 1; Fuse(); g_t[0] = (long)this; g_t[1] = *(long*)&r; g_t[2] = a; g_t[3] = (long)t; for (int i = 0; i < 4; ++i) word[i] = 0x66; Step("m"); }
static long g_p[3]; PKCThreadManager::PKCThreadManager(void* o, const PKCThreadParams* p) { Fuse(); g_p[0] = (long)this; g_p[1] = (long)o; g_p[2] = (long)p; CHECK(((long*)o)[5] == 0); Step("t"); }
static long g_raw[8]; static CTimerHost* Make(float r, long a, long t, long p) { memset(g_raw, 0x55, sizeof g_raw); g_breaks = 0; g_fill(); return new (g_raw) CTimerHost(r, a, (PKCTimerTarget*)t, (const PKCThreadParams*)p); }
'''),'''    CHECK((void*)Make(50.0f, 7, 0x1230, 0x4560) == g_raw); ORDER("mnt"); CHECK(g_t[0] == (long)g_raw && F(g_t, 4) == 50.0f && g_t[2] == 7 && g_t[3] == 0x1230); CHECK(g_size == 12 && g_p[0] == (long)g_mem && g_p[1] == (long)g_raw && g_p[2] == 0x4560);
    CHECK(g_raw[4] == 0x66 && g_raw[5] == (long)g_mem && g_raw[6] == 0x55555555 && g_raw[7] == 0x55555555 && !g_breaks && !g_hooks);
    g_fail = 1; Make(25.0f, 3, 0x1234, 0); ORDER("mn"); CHECK(F(g_t, 4) == 25.0f && g_t[2] == 3 && g_raw[5] == 0 && g_raw[6] == 0x55555555 && g_breaks == 1 && g_hooks == 1 && g_freed == 1 && !strcmp(g_line, ".\\\\PKCTimerManager.cpp(10) : EMEM\\n"));
    g_pfnAssertHook = 0; Make(1.0f, 2, 3, 4); ORDER("mn"); CHECK(g_hooks == 1 && g_breaks == 1 && g_freed == 2); g_pfnAssertHook = Sink;
    SWEEP(Make(1.0f, 2, 3, 4), !g_text && !Cnt('d'), 40); LATE(Make(1.0f, 2, 3, 4), !g_text && !Cnt('d'));
    g_fail = 0; SWEEP(Make(1.0f, 2, 3, 4), !g_text && Cnt('n') == Cnt('d'), 40);   // the thread that throws gives its memory back
    { int last = 0; g_early = 1; try { Make(1.0f, 2, 3, 4); } catch (int) { last = 1; } g_early = 0; CHECK(last); ORDER(""); }
    { int last = 0; g_fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
''')
SL=re.findall(r'^ virtual (.*?);',re.search(r'#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_TABLE   // opt-in.*?#else',open(L+'tree/rebuild/include/libpk/CSoundEventManager.h').read(),re.S)[0],re.M); assert len(SL)==37,len(SL)
def body(d):
    m=re.match(r'(.*?)(\w+)(\(.*)$',d); r=m[1].strip(); return '%s CSoundEventManager::%s%s { %s}'%(r,m[2],m[3],'' if r=='void' else 'return (%s)0; '%r)
bodies=' '.join(body(d).replace('SetHeadroomBits(unsigned int) { }','SetHeadroomBits(unsigned int) { Step("0"); }') for d in SL)
PRE='''#include "engine/LHA_CEngine.h"
#include "engine/LHA_CEventPlayOptions.h"
#include "engine/LHA_CBank.h"
namespace LHA { class CEventParamsCallback; class CCaptureOutput; class CET; class CReverbParameters; }
'''
MANA='''struct CSoundSystem { char before[0x70]; float Rate; long after; }; struct CAudioDevice { float GetDefaultRateRatio(); }; struct PKCThreadParams { unsigned long stack; long priority; }; struct PKCTimerTarget;
class CTimerHost { public: long word[6]; CTimerHost(float, long, PKCTimerTarget*, const PKCThreadParams*); };
struct CSteeringWorldEntry; struct CSoundEventSet { CSoundEventSet(long, long, long); ~CSoundEventSet(); }; struct CFader { CFader(float); ~CFader(); }; struct CStreamCompletionQueue { CStreamCompletionQueue(struct CSoundEventManager*); }; struct CStreamLoadQueue { CStreamLoadQueue(struct CSoundEventManager*); }; struct CAudioResources { CAudioResources(void*, void*); };
struct CSoundEventManager { CSoundEventManager(CSoundSystem*, long, long, long, float, float, CSteeringWorldEntry*);
'''+'\n'.join('    virtual %s;'%d for d in SL)+'''
};
'''+bodies+'''
static long g_raw[0x890 / 4 + 2]; static long g_a[24]; static char g_mem[4][0x400]; static unsigned g_size[4]; static int g_n, g_d, g_early, g_fail;
void* __cdecl operator new(unsigned int n) { Fuse(); if (!g_n) CHECK(!W(g_raw, 0x7b4) && !W(g_raw, 0x7b8) && !W(g_raw, 0x7c4)); CHECK(g_n < 4 && n <= sizeof g_mem[0]); g_size[g_n] = n; Step("n"); ++g_n; return g_fail == g_n ? 0 : g_mem[g_n - 1]; } void __cdecl operator delete(void* p) { CHECK(g_n && p == g_mem[g_n - 1]); Step("d"); }
CSoundEventSet::CSoundEventSet(long a, long b, long c) { if (g_early) throw 1; Fuse(); g_a[0] = (long)this; g_a[1] = a; g_a[2] = b; g_a[3] = c; CHECK(g_raw[2] == 0 && F(g_raw, 0x18) == 1.0f); Step("e"); } CSoundEventSet::~CSoundEventSet() { CHECK((long*)this == g_raw + 11); Step("E"); }
CFader::CFader(float s) { Fuse(); g_a[4] = (long)this; g_a[5] = *(long*)&s; Step("f"); } CFader::~CFader() { CHECK((char*)this == (char*)g_raw + 0x7d8); Step("F"); }
CStreamCompletionQueue::CStreamCompletionQueue(CSoundEventManager* m) { Fuse(); g_a[6] = (long)this; g_a[7] = (long)m; Step("c"); } CStreamLoadQueue::CStreamLoadQueue(CSoundEventManager* m) { Fuse(); g_a[8] = (long)this; g_a[9] = (long)m; Step("l"); }
CAudioResources::CAudioResources(void* m, void* e) { Fuse(); g_a[10] = (long)this; g_a[11] = (long)m; g_a[12] = (long)e; Step("a"); } float CAudioDevice::GetDefaultRateRatio() { Fuse(); g_a[13] = (long)this; Step("g"); return 3.0f; }
CTimerHost::CTimerHost(float r, long a, PKCTimerTarget* t, const PKCThreadParams* p) { Fuse(); g_a[14] = (long)this; g_a[15] = *(long*)&r; g_a[16] = a; g_a[17] = (long)t; g_a[18] = p->stack; g_a[19] = p->priority; Step("t"); }
static CSoundSystem g_owner; static void Make() { g_n = 0; memset(g_a, 0, sizeof g_a); memset(g_raw, 0x55, sizeof g_raw); g_fill(); new (g_raw) CSoundEventManager(&g_owner, 11, 12, 13, 640.0f, 480.0f, (CSteeringWorldEntry*)0x1230); }
static int Zero(unsigned from, unsigned words) { for (unsigned i = 0; i < words; ++i) if (W(g_raw, from + 4 * i)) return 0; return 1; }
static int Gone() { return Cnt('e') == Cnt('E') && Cnt('f') == Cnt('F') && Cnt('d') == (Cnt('n') > Cnt('c') + Cnt('l') + Cnt('a') + Cnt('t')); }   // the parts are destroyed, the memory of the object that threw is given back
'''
BODY='''    g_owner.Rate = 50.0f; Make(); ORDER("efncnlnagnt"); long m = (long)g_raw;
    CHECK(g_a[0] == m + 0x2c && g_a[1] == 11 && g_a[2] == 12 && g_a[3] == 13 && g_a[4] == m + 0x7d8 && F(g_a, 20) == 20.0f);
    CHECK(g_a[6] == (long)g_mem[0] && g_a[7] == m && g_a[8] == (long)g_mem[1] && g_a[9] == m && g_a[10] == (long)g_mem[2] && g_a[11] == m && g_a[12] == 0x1230 && g_a[13] == (long)g_mem[2]);
    CHECK(g_a[14] == (long)g_mem[3] && F(g_a, 60) == 50.0f && g_a[16] == 0 && g_a[17] == (long)g_mem[2] && g_a[18] == 0x3000 && g_a[19] == 15 && g_size[3] == 0x18 && SIZES);
    CHECK(g_raw[1] == (long)&g_owner && Zero(8, 4) && F(g_raw, 0x18) == 1.0f && Zero(0x1c, 3) && F(g_raw, 0x28) == 1.0f); CHECK(W(g_raw, 0x7b0) == 0x55555555 && W(g_raw, 0x7b4) == (long)g_mem[0] && W(g_raw, 0x7b8) == (long)g_mem[1] && W(g_raw, 0x7bc) == (long)g_mem[2]);
    CHECK(F(g_raw, 0x7c0) == 1.0f && W(g_raw, 0x7c4) == (long)g_mem[3] && Zero(0x7c8, 2) && F(g_raw, 0x7d0) == 640.0f && F(g_raw, 0x7d4) == 480.0f); CHECK(W(g_raw, 0x828) == 0x55555500 && Zero(0x82c, 22) && W(g_raw, 0x884) == 0x55550100 && W(g_raw, 0x888) == 500 && W(g_raw, 0x88c) == 0 && W(g_raw, 0x890) == 0x55555555);
    ((CSoundEventManager*)g_raw)->SetHeadroomBits(0); (*(CSoundEventManager**)&m)->SetHeadroomBits(0); g_log[0] = 0;
    for (g_fail = 1; g_fail <= 4; ++g_fail) { if (g_fail == 3) continue; Make(); ORDER(g_fail == 1 ? "efnnlnagnt" : g_fail == 2 ? "efncnnagnt" : "efncnlnagn"); CHECK(W(g_raw, g_fail == 1 ? 0x7b4 : g_fail == 2 ? 0x7b8 : 0x7c4) == 0 && F(g_raw, 0x7c0) == 1.0f); } g_fail = 0;
    SWEEP(Make(), Gone(), 40); { int last = 0; g_early = 1; try { Make(); } catch (int) { last = 1; } g_early = 0; CHECK(last); ORDER(""); }
    { int last = 0; g_fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
'''.replace('SIZES','g_size[0] == 0x40 && g_size[1] == 0x40 && g_size[2] == 0x1c')
test('00c11d00','the listener frame, the event set, the fader and the plain members are set, the two queues, the resources and the timer host made on the manager in that order; a part that throws leaves nothing behind',(PRE,MANA),BODY)
for r in ("00c35510","00c354a0","00c48290","00c25c20","00c48640"):
    t=open(L+("n3/old_pass1" if r=="00c35510" else "n2")+("/b1240" if r=="00c48640" else "")+"/tests/%s.cpp"%r).read()
    if r=='00c48640':
        s='struct SThreadParams_00c355e0 { long a, b; }; struct CWorkerThread_00c355e0 { CWorkerThread_00c355e0(void* owner, const SThreadParams_00c355e0* p); };'
        if s in t: t=t.replace(s,'struct PKCThreadParams { unsigned long a; long b; }; class PKCThreadManager { public: PKCThreadManager(void* owner, const PKCThreadParams* p); };').replace('CWorkerThread_00c355e0','PKCThreadManager').replace('SThreadParams_00c355e0','PKCThreadParams')
        a='static int g_throw; static void Throw()'; assert t.count(a)==1; t=t.replace(a,FILL+a).replace('void* p = new (raw) CASyncDecoder;','g_fill(); void* p = new (raw) CASyncDecoder;').replace('g_fail = 1; new (raw)','g_fail = 1; g_fill(); new (raw)')
    if r=='00c35510':
        x='    { int last = 0;'; assert t.count(x)==1; t=t.replace(x,'''    g_run = 1; { int gone = 0; try { Fill(); PKCThreadProc(g_p); } catch (int) { gone = 1; } CHECK(gone); ORDER(""); CHECK(!g_text); } g_run = 0;   // a target that throws: nothing lives yet\n'''+x)
        x='void Worker::Run() { Step("w"); }'; assert t.count(x)==1; t=t.replace(x,'static int g_run; void Worker::Run() { if (g_run) throw 5; Step("w"); }')
        a=t.index('// the stack below every call'); b=t.index('static int g_fuse',a); t=t[:a]+FILL+t[b:]; t=re.sub(r'\bFill\(\)','g_fill()',t); assert 'FillStack' in t
    assert '355e0' not in t; open(O+r+'.cpp','w').write(t)
