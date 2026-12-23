# gen.py : writes the tests of the reverb engine's constructors, destructors and members to t/<addr>.cpp (__P__ = the row's own source, filled by run.sh)
import os
T='/opt/fable_lane/p9_b7/kr4/t/'
HEAD='''#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#define private public                      // the checks read the members of the shared classes
#define protected public
%s#undef private
#undef protected
'''
ROW='#include "../src/compiled/__P__"\n'
LOG='''// Every part of the reverb has the base CReverbDspProcessor: its constructor and destructor note at which offset of the object they run (a destructor as -1 - offset).
static char* g_origin = 0; static int g_log[64]; static int g_n = 0;
static void Note(const void* p, bool gone) { int at = (int)((const char*)p - g_origin); if (g_n < 64) g_log[g_n++] = gone ? -1 - at : at; }
CReverbDspProcessor::CReverbDspProcessor() { Note(this, false); }
CReverbDspProcessor::~CReverbDspProcessor() { Note(this, true); }
CReverbFns* CReverbDspProcessor::m_pDSP = 0;
int CReverbDspProcessor::m_iDSP_ResourceCount = 0;
static bool Logged(const int* want, int count) { return g_n == count && std::memcmp(g_log, want, count * sizeof(int)) == 0; }
'''
FREE='''static int g_frees = 0; static void* g_freed = 0;
void operator delete(void* p) { ++g_frees; g_freed = p; }        // storage comes from the tests, so nothing is given back
'''
# stubs for unit 00c6a650, the engine's base class not included
ENG_BASE='''CReverbDspEngine::CReverbDspEngine() { m_pvParams = 0; m_pvParamsNew = 0; m_pvParamsIncoming = 0; m_uiSizeOfParams = 0; m_bIsFading = false; }
CReverbDspEngine::~CReverbDspEngine() { }
void CReverbDspEngine::Commit(void*, bool) { }
bool CReverbDspEngine::Process(void*, bool, void**, unsigned int) { return false; }
void CReverbDspEngine::Clear() { }
bool CReverbDspEngine::CreateParameterBuffers() { return false; }
void CReverbDspEngine::DestroyParameterBuffers() { }
extern "C" void* __cdecl CodaMalloc(unsigned int) { return 0; }
extern "C" void __cdecl CodaFree(void*) { }
void CFloatReverbDspEngine::CreateComponents(CFloatReverbConstants*, void*, int*) { }
'''
ENG='''CFloatAllpassSection::~CFloatAllpassSection() { }
bool CFloatReverbDspEngine::ProcessReverb(void*, bool, void**, unsigned int) { return false; }
void CFloatReverbDspEngine::Clear() { }
'''
LONG='CFloatLongReverb::CFloatLongReverb() { }\n'
DIFF='''CFloatDiffuser::CFloatDiffuser() { }
CFloatDiffuser::~CFloatDiffuser() { }
void CFloatDiffuser::Release() { }
'''
def arr(l): return 'static const int want[] = { %s };'%', '.join(str(x) for x in l)
def end(a,pat=None):
    p=pat or a+'_TEST PASS'
    return '    std::printf(ok ? "%s\\n" : "%s_TEST FAIL\\n");\n    return ok ? 0 : 1;\n}\n'%(p,a)
def w(a,first,body): open(T+a+'.cpp','w').write('// Behaviour test for 0x%s %s; the row\'s own source is compiled in\n'%(a.upper(),first)+body)
A=HEAD%ROW+LOG+FREE+ENG_BASE+ENG+DIFF+LONG
Bu=HEAD%ROW+LOG+FREE           # unit 00c75980
D=lambda l:[-1-x for x in reversed(l)]
SM=[0,4]; LM=[0,0x10]
SR=[0]+[4+0x28*i+j for i in range(4) for j in SM]
LR=[0,4,0x18,0x2c]+[0x40+0x28*i+j for i in range(2) for j in LM]
parts={ # class: size, base order
'CFloatFilter':(0x14,[0]),'CFloatEcho':(0x14,[0]),'CFloatPitch':(0x18,[0]),'CFloatReflection':(0x14,[0]),
'CFloatShortReverbModule':(0x28,SM),'CFloatLongReverbModule':(0x28,LM),'CFloatShortReverb':(0xb0,SR),'CFloatLongReverb':(0x9c,LR)}
what={'CFloatFilter':'the base alone','CFloatEcho':'the base alone','CFloatPitch':'the base alone','CFloatReflection':'the base alone',
'CFloatShortReverbModule':'the base, then the filter at +0x04','CFloatLongReverbModule':'the base, then the filter at +0x10',
'CFloatShortReverb':'the base, then the four modules, each with its filter','CFloatLongReverb':'the base, then the three filters, then the two modules, each with its filter'}
off={'CFloatShortReverbModule':[('m_Filter',4),('m_Buffer',0x18),('m_iMyFaderToken',0x24)],'CFloatLongReverbModule':[('m_Buffer',4),('m_Filter',0x10),('m_iMyFaderToken',0x24)],
'CFloatShortReverb':[('m_shortReverbModule',4),('m_uiNumOutputs',0xa4)],'CFloatLongReverb':[('m_longReverbModule',0x40),('m_pRvbConstants',0x90)]}
# which bytes the constructor writes: the class-table pointers, and m_pRvbConstants of the long reverb
def ctor(a,c,pre):
    size,l=parts[c]; wr=list(l)+([0x90] if c=='CFloatLongReverb' else [])
    extra=''.join(' && (char*)&p->%s - (char*)p == 0x%x'%x for x in off.get(c,[]))+(' && p->m_pRvbConstants == 0' if c=='CFloatLongReverb' else '')
    w(a,'%s::%s -- %s%s; every other byte is left alone'%(c,c,what[c],', no constants yet' if c=='CFloatLongReverb' else ''),pre+'''
int main()
{
    static double raw[sizeof(%(c)s) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw); g_origin = (char*)raw;
    %(c)s* p = new (raw) %(c)s;
    %(want)s
    bool ok = Logged(want, sizeof want / sizeof want[0]) && sizeof(%(c)s) == 0x%(size)x%(extra)s;
    static const int written[] = { %(wr)s };          // the class-table pointers%(more)s
    for (int i = 0; i < (int)(sizeof raw / 4); ++i) {
        bool expected = false;
        for (int k = 0; k < (int)(sizeof written / sizeof written[0]); ++k) if (written[k] == i * 4) expected = true;
        if ((((unsigned int*)raw)[i] == 0x3c3c3c3c) == expected) ok = false;
    }
'''%dict(c=c,size=size,want=arr(l),extra=extra,wr=', '.join('0x%x'%x for x in wr),more=' and the constants' if c=='CFloatLongReverb' else '')+end(a))
def dtor(a,c,pre):
    size,l=parts[c]
    w(a,'%s::~%s -- %s, in reverse order; the storage stays'%(c,c,what[c]),pre+'''
int main()
{
    static double raw[4 * sizeof(%(c)s) / 8 + 2]; g_origin = (char*)raw;
    %(c)s* p = new (raw) %(c)s; g_n = 0;
    p->%(c)s::~%(c)s();                                  // the destructor itself, not through the class table
    %(want)s
    bool ok = Logged(want, sizeof want / sizeof want[0]) && g_frees == 0 && sizeof(%(c)s) == 0x%(size)x;
    int bases = 0;
    { %(c)s parts[4]; g_n = 0; }
    for (int i = 0; i < g_n; ++i) ++bases;
    ok = ok && bases == 4 * %(n)d && g_frees == 0;
'''%dict(c=c,size=size,want=arr(D(l)),n=len(l))+end(a))
def gdel(a,c,pre,pat=None):
    size,l=parts[c]
    w(a,'%s scalar deleting destructor -- the destructor, then ::operator delete when bit 0 of the flags is set; it returns the object'%c,pre+'''
typedef void* (__fastcall* FDelete)(void* self, int, unsigned int flags);    // the first slot of the class table, called as the member it is
int main()
{
    static double raw[sizeof(%(c)s) / 8 + 2]; g_origin = (char*)raw;
    CReverbDspProcessor* p = new (raw) %(c)s; g_n = 0;
    %(want)s
    bool ok = (**(FDelete**)p)(p, 0, 0) == raw && Logged(want, sizeof want / sizeof want[0]) && g_frees == 0;
    p = new (raw) %(c)s; g_n = 0;
    ok = ok && (**(FDelete**)p)(p, 0, 1) == raw && Logged(want, sizeof want / sizeof want[0]) && g_frees == 1 && g_freed == raw;
    p = new (raw) %(c)s; g_n = 0;
    delete p;                                            // the compiler's own call
    ok = ok && Logged(want, sizeof want / sizeof want[0]) && g_frees == 2 && g_freed == raw;
'''%dict(c=c,want=arr(D(l)))+end(a,pat))
for a,c in [('00c69660','CFloatFilter'),('00c69720','CFloatEcho'),('00c697a0','CFloatPitch'),('00c69880','CFloatReflection'),('00c698d0','CFloatShortReverbModule'),('00c6a280','CFloatShortReverb')]: ctor(a,c,A)
for a,c in [('00c69680','CFloatFilter'),('00c69740','CFloatEcho'),('00c697c0','CFloatPitch'),('00c698a0','CFloatReflection'),('00c69930','CFloatShortReverbModule'),('00c69990','CFloatLongReverbModule'),('00c6a2e0','CFloatShortReverb'),('00c6a340','CFloatLongReverb')]: 
    dtor(a,c,A)
for a,c,p in [('00c696a0','CFloatFilter',None),('00c69780','CFloatEcho',None),('00c69800','CFloatPitch',None),('00c699f0','CFloatReflection','CLandscapeBackgroundPatch_00c699f0_TEST PASS'),('00c69a10','CFloatShortReverbModule','PASS_00c69a10'),('00c6a3b0','CFloatShortReverb','CLandscapeBackgroundPatch_00c6a3b0_TEST PASS')]: gdel(a,c,A,p)
ctor('00c75530','CFloatLongReverbModule',Bu); ctor('00c75980','CFloatLongReverb',Bu)
gdel('00c75590','CFloatLongReverbModule',Bu,'CLandscapeBackgroundPatch_00c75590_TEST PASS'); gdel('00c75a00','CFloatLongReverb',Bu)

# ---- the engine: its own source and the source of its base class, so the base is the real one
FNS='''// The mixer: only the call of Type counts here.
static int g_types = 0;
CReverbFns::eReverbType CReverbFns::Type() { ++g_types; return eReverb_Float; }
void CReverbFns::ScaleSamples(float*, const float, const unsigned int) { }
void CReverbFns::ScaleSamples(float*, const float*, const float, const unsigned int) { }
void CReverbFns::ScaleSamples(float*, float, float, unsigned int) { }
void CReverbFns::ScaleSamples(float*, const float*, float, float, unsigned int) { }
void CReverbFns::AddSamples(float*, const float*, const unsigned int) { }
void CReverbFns::ScaleAddSamples(float*, const float*, float, const unsigned int) { }
void CReverbFns::ScaleAddSamples(float*, const float*, float, const float, const unsigned int) { }
void CReverbFns::ApplyFilterOrder2(float*, const float*, const float*, const float*, float*, const unsigned int) { }
'''
MEM='''// The heap: a fixed store; every block and every release is noted.
static double g_heap[2][1024]; static int g_mallocs = 0, g_codaFrees = 0, g_failFrom = 1000; static unsigned int g_sizes[8]; static void* g_released[8];
extern "C" void* __cdecl CodaMalloc(unsigned int size)
{
    if (g_mallocs >= g_failFrom) return 0;
    g_sizes[g_mallocs & 7] = size; char* p = (char*)g_heap[g_mallocs++ & 1] + 8;
    std::memset(p, 0xab, size); return p;
}
static void* g_watched = 0; static void* g_table = 0;    // the class table of a watched object at the time of a release
extern "C" void __cdecl CodaFree(void* p) { g_released[g_codaFrees++ & 7] = p; if (g_watched) g_table = *(void**)g_watched; }
'''
DLOG='''static int g_diffusers = 0, g_diffuserReleases = 0, g_freesAtRelease = 0;
CFloatDiffuser::CFloatDiffuser() { Note(this, false); ++g_diffusers; }
CFloatDiffuser::~CFloatDiffuser() { Note(this, true); --g_diffusers; }
void CFloatDiffuser::Release() { ++g_diffuserReleases; g_freesAtRelease = g_codaFrees; }
'''
CC='''static int g_builds = 0; static void* g_builtAt[2];
void CFloatReverbDspEngine::CreateComponents(CFloatReverbConstants* constants, void* memory, int* bytes)
{ g_builtAt[g_builds++ & 1] = memory; if (constants->m_uiNumOutputs != m_ReverbConstants.m_uiNumOutputs) g_builds = 99; m_iFaderToken = 42; *bytes = 32; }
'''
BASE='#include "../src/compiled/00/c7/CVtable012bf0c8_CVtable012bf0c8_00c77440.cpp"      // CReverbDspEngine, the base class\n'
E_=HEAD%(ROW+BASE)+LOG+FREE+MEM+FNS+ENG+DLOG+LONG+CC
EO=[0,0x6c,0x80]+[0x94+x for x in SR]+[0x144+x for x in LR]+[0x1e0,0x1f8,0x20c,0x220,0x234,0x248,0x25c]
w('00c6a650','CFloatReverbDspEngine::CFloatReverbDspEngine -- the parts in layout order, 48 kHz with two outputs, nothing created yet, 0x234 bytes of settings',E_+'''
#define OFF(m) ((char*)&r->m - (char*)r)
int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw); g_origin = (char*)raw;
    CFloatReverbDspEngine* r = new (raw) CFloatReverbDspEngine;
    '''+arr(EO)+'''
    bool ok = Logged(want, sizeof want / sizeof want[0]) && r->m_ReverbConstants.m_uiNumOutputs == 2 && r->m_ReverbConstants.m_uiSamplesPerSecond == 48000
          && r->m_ReverbConstants.m_uiMaxReflectionsInputSamples == 0 && r->m_ReverbConstants.m_uiMaxModulationSamples == 0
          && r->m_uiSizeOfParams == 0x234 && !r->m_bCreated && !r->m_bOldInputValid && r->m_pvData == 0 && r->m_pvStaticData == 0
          && r->m_pvParams == 0 && r->m_pvParamsNew == 0 && r->m_pvParamsIncoming == 0 && !r->m_bIsFading && !r->m_bIncomingParameters && g_mallocs == 0
          && sizeof(CFloatReverbDspEngine) == 0x298 && OFF(m_ReverbConstants) == 0x28 && OFF(m_inputFilterLowPass) == 0x6c && OFF(m_ShortReverb) == 0x94 && OFF(m_LongReverb) == 0x144
          && OFF(m_Pitch) == 0x1e0 && OFF(m_reflection) == 0x1f8 && OFF(m_echo) == 0x248 && OFF(m_diffuser) == 0x25c && OFF(m_pvData) == 0x280
          && OFF(m_bOldInputValid) == 0x28c && OFF(m_bCreated) == 0x294;
'''+end('00c6a650'))
FILL='''static void Fill(CFloatReverbDspEngine* r)            // as after Create: component memory, three settings blocks, created
{ r->m_pvData = g_heap[0]; r->m_pvParams = g_heap[1]; r->m_pvParamsNew = g_heap[1] + 8; r->m_pvParamsIncoming = g_heap[1] + 16; r->m_bCreated = true; }
'''
w('00c6a3d0','CFloatReverbDspEngine::Destroy -- not created any more, the component memory freed once, then the settings buffers, then the diffuser released',E_+FILL+'''
int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; g_origin = (char*)raw;
    CFloatReverbDspEngine* r = new (raw) CFloatReverbDspEngine; Fill(r); g_n = 0;
    r->Destroy();
    bool ok = g_codaFrees == 2 && g_released[0] == g_heap[0] && g_released[1] == g_heap[1] && g_diffuserReleases == 1 && g_freesAtRelease == 2
          && r->m_pvData == 0 && r->m_pvParams == 0 && r->m_pvParamsNew == 0 && r->m_pvParamsIncoming == 0 && !r->m_bCreated && g_n == 0 && r->m_uiSizeOfParams == 0x234;
    r->Destroy();                                        // a second call frees nothing more, the diffuser is released again
    ok = ok && g_codaFrees == 2 && g_diffuserReleases == 2 && !r->m_bCreated;
'''+end('00c6a3d0'))
w('00c6a780','CFloatReverbDspEngine::~CFloatReverbDspEngine -- the steps of Destroy, then the parts in reverse order and the base',E_+FILL+'''
int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; g_origin = (char*)raw;
    CFloatReverbDspEngine* r = new (raw) CFloatReverbDspEngine; Fill(r); g_n = 0;
    r->CFloatReverbDspEngine::~CFloatReverbDspEngine();
    '''+arr(D(EO))+'''
    bool ok = Logged(want, sizeof want / sizeof want[0]) && g_codaFrees == 2 && g_released[0] == g_heap[0] && g_released[1] == g_heap[1]
          && g_diffuserReleases == 1 && g_freesAtRelease == 2 && g_diffusers == 0 && g_frees == 0;
    r = new (raw) CFloatReverbDspEngine; g_n = 0;         // nothing created: nothing to free
    r->CFloatReverbDspEngine::~CFloatReverbDspEngine();
    ok = ok && Logged(want, sizeof want / sizeof want[0]) && g_codaFrees == 2 && g_diffuserReleases == 2;
'''+end('00c6a780'))
w('00c6a9f0','CFloatReverbDspEngine scalar deleting destructor -- the destructor, then ::operator delete when bit 0 of the flags is set; it returns the object',E_+FILL+'''
typedef void* (__fastcall* FDelete)(void* self, int, unsigned int flags);    // the first slot of the class table, called as the member it is
int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; g_origin = (char*)raw;
    '''+arr(D(EO))+'''
    CReverbDspProcessor* p = new (raw) CFloatReverbDspEngine; Fill((CFloatReverbDspEngine*)p); g_n = 0;
    bool ok = (**(FDelete**)p)(p, 0, 0) == raw && Logged(want, sizeof want / sizeof want[0]) && g_codaFrees == 2 && g_frees == 0;
    p = new (raw) CFloatReverbDspEngine; g_n = 0;
    delete p;
    ok = ok && Logged(want, sizeof want / sizeof want[0]) && g_codaFrees == 2 && g_frees == 1 && g_freed == raw;
'''+end('00c6a9f0'))
w('00c6a8b0','CFloatReverbDspEngine::Create -- unchanged constants keep what stands; else release, take the constants, settings buffers, size pass, aligned memory, build pass',E_+'''
int main()
{
    static double raw[sizeof(CFloatReverbDspEngine) / 8 + 2]; g_origin = (char*)raw;
    CReverbFns ops; CReverbDspProcessor::m_pDSP = &ops;
    CFloatReverbDspEngine* s = new (raw) CFloatReverbDspEngine;
    CFloatReverbConstants c; c.m_uiNumOutputs = 1; c.m_uiSamplesPerSecond = 2; c.m_uiMaxReflectionsInputSamples = 3; c.m_uiMaxShortReverbInputSamples = 4;
    c.m_uiMaxLongReverbInputSamples = 5; c.m_uiMaxModulationSamples = 6;
    for (int i = 0; i < 4; ++i) c.m_ShortRvbConstants[i].uiBufferLength = 7 + i;
    s->m_uiNumComponents = 0;
    if (!s->Create(&c) || !s->m_bCreated || s->m_iFaderToken != -1 || s->m_uiNumComponents != 42 || g_builds != 2 || g_types != 1) return 1;
    if (s->m_ReverbConstants.m_ShortRvbConstants[3].uiBufferLength != 10 || s->m_ReverbConstants.m_uiSamplesPerSecond != 2 || s->m_ReverbConstants.m_uiMaxModulationSamples != 6) return 1;
    if (g_mallocs != 2 || g_sizes[0] != 3 * 0x234 || g_sizes[1] != 47 || g_codaFrees != 0 || g_diffuserReleases != 1) return 1;
    if (g_builtAt[0] != 0 || g_builtAt[1] != s->m_pvStaticData || ((unsigned int)s->m_pvStaticData & 15) || (char*)s->m_pvStaticData - (char*)s->m_pvData > 15 || s->m_pvStaticData < s->m_pvData) return 1;
    CReverbDspProcessor::m_iDSP_ResourceCount = 1; c.m_ShortRvbConstants[3].uiBufferLength = 11;      // same main constants: nothing happens, whatever the short reverb's say
    if (!s->Create(&c) || g_builds != 2 || g_mallocs != 2 || s->m_ReverbConstants.m_ShortRvbConstants[3].uiBufferLength != 10) return 2;
    unsigned int* fields[6] = { &c.m_uiNumOutputs, &c.m_uiSamplesPerSecond, &c.m_uiMaxReflectionsInputSamples, &c.m_uiMaxShortReverbInputSamples, &c.m_uiMaxLongReverbInputSamples, &c.m_uiMaxModulationSamples };
    for (int f = 0; f < 6; ++f) { *fields[f] += 100; int before = g_builds; if (!s->Create(&c) || g_builds != before + 2 || !s->m_bCreated) return 5; }   // each of the six counts
    int frees = g_codaFrees, builds = g_builds; void* data = s->m_pvData;
    c.m_uiNumOutputs = 12; g_failFrom = g_mallocs;        // no settings buffers: the component memory is gone, nothing is built
    if (s->Create(&c) || s->m_bCreated || g_codaFrees != frees + 2 || g_released[frees & 7] != data || s->m_pvData || g_builds != builds) return 3;
    g_failFrom = g_mallocs + 1; CReverbDspProcessor::m_iDSP_ResourceCount = 0;   // settings buffers, but no component memory: the size pass alone
    if (s->Create(&c) || s->m_bCreated || s->m_pvData || g_builds != builds + 1) return 4;
    std::puts("00c6a8b0_TEST PASS");
    return 0;
}
''')
# ---- the base class
P_=HEAD%ROW+LOG+FREE+MEM+'''class CTestEngine : public CReverbDspEngine {       // the base class is abstract: ProcessReverb counts the samples and gives a set answer
public:
    int m_iProcessed; bool m_bAnswer; void* m_pvInput; void** m_ppvOutputs; bool m_bActive;
    CTestEngine() : m_iProcessed(0), m_bAnswer(true) { }
    bool ProcessReverb(void* input, bool active, void** outputs, unsigned int count) { m_pvInput = input; m_bActive = active; m_ppvOutputs = outputs; m_iProcessed += (int)count; return m_bAnswer; }
};
'''
Q='CReverbDspEngine'
w('00c77440',Q+'::'+Q+' -- the base, then no settings and no fade; the fade counters are left alone',P_+'''
int main()
{
    static double raw[sizeof(CTestEngine) / 8 + 2]; std::memset(raw, 0xaa, sizeof raw); g_origin = (char*)raw;
    CReverbDspEngine* o = new (raw) CTestEngine;
    static const int want[] = { 0 };
    bool ok = Logged(want, 1) && !o->m_pvParams && !o->m_pvParamsNew && !o->m_pvParamsIncoming && !o->m_uiSizeOfParams && !o->m_bIsFading && !o->m_bIncomingParameters
          && o->m_iFaderToken == (int)0xaaaaaaaa && o->m_iSamplesToFade == (int)0xaaaaaaaa && o->m_uiNumComponents == 0xaaaaaaaa && sizeof(CReverbDspEngine) == 0x28;
'''+end('00c77440'))
for a,m,pre,chk,txt in [('00c77410','StartFading','c.m_bIsFading = false; c.m_bIncomingParameters = true;','c.m_bIsFading == true && c.m_iFaderToken == 0 && c.m_iSamplesToFade == 0x200 && c.m_bIncomingParameters','sets the three fade fields and nothing else'),
 ('00c77430','StopFading','c.m_bIsFading = true; c.m_bIncomingParameters = true;','c.m_bIsFading == false && c.m_iFaderToken == -1 && c.m_iSamplesToFade == -1 && c.m_bIncomingParameters','sets the three fade fields and nothing else')]:
    w(a,Q+'::'+m+' -- '+txt,P_+'''
int main()
{
    CTestEngine c; c.m_uiNumComponents = 7; c.m_uiSizeOfParams = 9; c.m_pvParams = 0; c.m_pvParamsNew = &c; c.m_pvParamsIncoming = &g_n; c.m_iFaderToken = 5; c.m_iSamplesToFade = 6; %s
    c.%s();
    bool ok = %s && c.m_uiNumComponents == 7 && c.m_uiSizeOfParams == 9 && c.m_pvParams == 0 && c.m_pvParamsNew == &c && c.m_pvParamsIncoming == &g_n;
'''%(pre,m,chk)+end(a))
w('00c77470',Q+'::DestroyParameterBuffers -- frees the one block once and clears the three pointers; without a block nothing changes',P_+'''
int main()
{
    char block[48];
    CTestEngine s; s.m_pvParams = block; s.m_pvParamsNew = block + 16; s.m_pvParamsIncoming = block + 32; s.m_uiSizeOfParams = 16;
    s.DestroyParameterBuffers();
    bool ok = g_codaFrees == 1 && g_released[0] == block && !s.m_pvParams && !s.m_pvParamsNew && !s.m_pvParamsIncoming && s.m_uiSizeOfParams == 16;
    CTestEngine e; e.m_pvParams = 0; e.m_pvParamsNew = block; e.m_pvParamsIncoming = block; e.m_uiSizeOfParams = 4;
    e.DestroyParameterBuffers();
    ok = ok && g_codaFrees == 1 && e.m_pvParamsNew == block && e.m_pvParamsIncoming == block;
'''+end('00c77470'))
w('00c774a0',Q+'::Commit -- immediate settings go to the current buffer, others to the incoming one with its flag',P_+'''
int main()
{
    char cur[8] = "aaaaaaa", tgt[8] = "bbbbbbb", pend[8] = "ccccccc", one[] = "12345", two[] = "xyzwv";
    CTestEngine s; s.m_pvParams = cur; s.m_pvParamsNew = tgt; s.m_pvParamsIncoming = pend; s.m_uiSizeOfParams = 5;
    s.Commit(one, true);
    bool ok = std::memcmp(cur, "12345aa", 7) == 0 && !s.m_bIncomingParameters && std::memcmp(pend, "ccccccc", 7) == 0;
    s.Commit(two, false);
    ok = ok && std::memcmp(pend, "xyzwvcc", 7) == 0 && s.m_bIncomingParameters && std::memcmp(cur, "12345aa", 7) == 0 && std::memcmp(tgt, "bbbbbbb", 7) == 0;
    s.m_pvParams = 0;                                    // the buffers belong to the test
'''+end('00c774a0'))
w('00c774f0',Q+'::Process -- incoming settings start a fade of 0x200 samples for each component; the answer of ProcessReverb is handed on',P_+'''
int main()
{
    char target[4] = { 0, 0, 0, 0 }, pending[4] = { 1, 2, 3, 4 }; int input = 0; void* outputs[2] = { 0, 0 };
    CTestEngine e; e.m_pvParamsNew = target; e.m_pvParamsIncoming = pending; e.m_uiSizeOfParams = 4; e.m_uiNumComponents = 2; e.m_bIncomingParameters = true;
    bool ok = e.Process(&input, true, outputs, 128) && std::memcmp(target, pending, 4) == 0 && !e.m_bIncomingParameters && e.m_bIsFading && e.m_iSamplesToFade == 0x200 - 128 && e.m_iFaderToken == 0;
    ok = ok && e.m_pvInput == &input && e.m_bActive && e.m_ppvOutputs == outputs;
    pending[0] = 9; e.m_bIncomingParameters = true;      // new settings during a fade wait for its end
    for (int i = 0; i < 3; ++i) e.Process(&input, false, outputs, 128);       // the counter reaches 0: next component, 0x200 samples again
    ok = ok && e.m_iFaderToken == 1 && e.m_iSamplesToFade == 0x200 && e.m_bIsFading && !e.m_bActive && target[0] == 1 && e.m_bIncomingParameters;
    e.m_bAnswer = false;
    for (int i = 0; i < 4; ++i) if (e.Process(&input, true, outputs, 128)) ok = false;       // both components done: the fade is over
    ok = ok && !e.m_bIsFading && e.m_iFaderToken == -1 && e.m_iSamplesToFade == -1 && e.m_iProcessed == 8 * 128 && target[0] == 1;
    e.Process(&input, true, outputs, 128);               // now the waiting settings are taken
    ok = ok && e.m_bIsFading && target[0] == 9 && !e.m_bIncomingParameters;
'''+end('00c774f0'))
w('00c77590',Q+'::Clear -- does nothing: no byte of the object changes',P_+'''
int main()
{
    CTestEngine c; c.m_uiNumComponents = 7; c.m_iFaderToken = 5; c.m_iSamplesToFade = 6; c.m_pvInput = 0; c.m_ppvOutputs = 0; c.m_bActive = true;
    char before[sizeof c]; std::memcpy(before, &c, sizeof c); int notes = g_n;
    c.CReverbDspEngine::Clear();
    CReverbDspEngine* p = &c; p->Clear();                // through the class table too
    bool ok = std::memcmp(before, &c, sizeof c) == 0 && g_n == notes && g_mallocs == 0 && g_codaFrees == 0;
'''+end('00c77590','PASS_00c77590'))
w('00c775a0',Q+'::~'+Q+' -- the settings buffers are freed when there are any, then the base destructor runs',P_+'''
int main()
{
    static double raw[sizeof(CTestEngine) / 8 + 2], block[6]; g_origin = (char*)raw;
    CTestEngine* a = new (raw) CTestEngine; a->m_uiSizeOfParams = 16; a->m_pvParams = block; a->m_pvParamsNew = block + 2; a->m_pvParamsIncoming = block + 4; g_n = 0;
    a->CReverbDspEngine::~CReverbDspEngine();
    static const int want[] = { -1 };
    bool ok = Logged(want, 1) && g_codaFrees == 1 && g_released[0] == block && !a->m_pvParams && !a->m_pvParamsNew && !a->m_pvParamsIncoming && g_frees == 0;
    a = new (raw) CTestEngine; a->m_pvParams = block; g_n = 0;
    CReverbDspProcessor* base = a; delete base;          // through the class table
    ok = ok && Logged(want, 1) && g_codaFrees == 2 && g_frees == 1;
    { CTestEngine empty; g_n = 0; }
    ok = ok && g_codaFrees == 2 && g_n == 1;
'''+end('00c775a0'))
w('00c775e0',Q+'::CreateParameterBuffers -- frees the old block, takes three zeroed buffers in one, and gives false without memory',P_+'''
int main()
{
    std::memset(g_heap, 0x5a, sizeof g_heap);
    CTestEngine s; s.m_uiSizeOfParams = 7;
    bool ok = s.CreateParameterBuffers() && g_mallocs == 1 && g_codaFrees == 0 && g_sizes[0] == 21
        && s.m_pvParamsNew == (char*)s.m_pvParams + 7 && s.m_pvParamsIncoming == (char*)s.m_pvParams + 14;
    for (int i = 0; i < 21; i++) if (((char*)s.m_pvParams)[i] != 0) ok = false;
    ok = ok && ((char*)s.m_pvParams)[21] == 0x5a;        // nothing after the block is written
    void* old = s.m_pvParams; s.m_uiSizeOfParams = 5;
    ok = ok && s.CreateParameterBuffers() && g_codaFrees == 1 && g_released[0] == old && g_mallocs == 2 && g_sizes[1] == 15 && s.m_pvParamsIncoming == (char*)s.m_pvParams + 10;
    g_failFrom = 0;
    ok = ok && !s.CreateParameterBuffers() && g_codaFrees == 2 && s.m_pvParams == 0 && s.m_pvParamsNew == 0 && s.m_pvParamsIncoming == 0;
'''+end('00c775e0'))
w('00c77650',Q+' scalar deleting destructor -- the destructor, then ::operator delete when bit 0 of the flags is set; it returns the object',P_+'''
typedef void* (__fastcall* FDelete)(void* self, int, unsigned int flags);
int main()
{
    static double raw[sizeof(CTestEngine) / 8 + 2], block[6]; g_origin = (char*)raw;
    CTestEngine* a = new (raw) CTestEngine; a->m_pvParams = block; g_watched = raw;
    a->CReverbDspEngine::~CReverbDspEngine();            // while it frees the buffers the object has the class table of CReverbDspEngine itself
    g_watched = 0;
    if (!g_table) return 1;
    static const int want[] = { -1 };
    FDelete destroy = *(FDelete*)g_table;                // its first slot
    a = new (raw) CTestEngine; a->m_pvParams = block; g_n = 0; g_codaFrees = 0;
    bool ok = destroy != **(FDelete**)a && destroy(a, 0, 0) == raw && Logged(want, 1) && g_codaFrees == 1 && g_released[0] == block && g_frees == 0;
    a = new (raw) CTestEngine; g_n = 0;
    ok = ok && destroy(a, 0, 1) == raw && Logged(want, 1) && g_codaFrees == 1 && g_frees == 1 && g_freed == raw;
'''+end('00c77650','PASS_00c77650'))
K='CFloatReverbConstants'
RC='''static bool Kept(const CFloatReverbConstants* f)        // the constructor's values and the four lengths
{ return f->m_uiNumOutputs == 2 && f->m_uiSamplesPerSecond == 48000 && f->m_uiMaxModulationSamples == 0 && f->m_ShortRvbConstants[0].uiBufferLength == 21 && f->m_ShortRvbConstants[3].uiBufferLength == 24; }
static CFloatReverbConstants* Make(void* raw) { CFloatReverbConstants* f = new (raw) CFloatReverbConstants; for (int i = 0; i < 4; ++i) f->m_ShortRvbConstants[i].uiBufferLength = 21 + i; return f; }
'''
w('00c69870',K+'::~'+K+' -- only the base destructor runs: the object ends with the class table of CReverbConstants, its values stand and nothing is freed',A+RC+'''
int main()
{
    static double raw[sizeof(CFloatReverbConstants) / 8 + 2];
    CReverbConstants base; void* baseTable = *(void**)&base;
    CFloatReverbConstants* f = Make(raw);
    bool ok = Kept(f) && sizeof(CFloatReverbConstants) == 0x2c && sizeof(CReverbConstants) == 0x1c && *(void**)raw != baseTable;
    f->CFloatReverbConstants::~CFloatReverbConstants();
    ok = ok && *(void**)raw == baseTable && Kept(f) && g_frees == 0 && g_n == 0;
'''+end('00c69870'))
w('00c698b0',K+' scalar deleting destructor -- the destructor, then ::operator delete when bit 0 of the flags is set; it returns the object',A+RC+'''
typedef void* (__fastcall* FDelete)(void* self, int, unsigned int flags);    // the first slot of the class table, called as the member it is
int main()
{
    static double raw[sizeof(CFloatReverbConstants) / 8 + 2];
    CReverbConstants base; void* baseTable = *(void**)&base;
    CFloatReverbConstants* p = Make(raw);
    bool ok = (**(FDelete**)p)(p, 0, 0) == raw && *(void**)raw == baseTable && Kept(p) && g_frees == 0;
    p = Make(raw);
    ok = ok && (**(FDelete**)p)(p, 0, 1) == raw && *(void**)raw == baseTable && g_frees == 1 && g_freed == raw;
    CReverbConstants* b = Make(raw);
    delete b;                                            // the compiler's own call
    ok = ok && *(void**)raw == baseTable && g_frees == 2 && g_freed == raw;
'''+end('00c698b0'))
w('00c6afc0','the sound output\'s constructor -- the reverb constants (two outputs, 48 kHz), one record, one reverb engine, two zeroes; the rest is left alone',HEAD%ROW+'''static int g_records = 0, g_engines = 0; static void* g_recordAt = 0; static void* g_engineAt = 0;
CSoundRecord00c77770::CSoundRecord00c77770() { ++g_records; g_recordAt = this; }
CReverbDspProcessor::CReverbDspProcessor() { }
CReverbDspProcessor::~CReverbDspProcessor() { }
CReverbDspEngine::CReverbDspEngine() { }
CReverbDspEngine::~CReverbDspEngine() { }
void CReverbDspEngine::Commit(void*, bool) { }
bool CReverbDspEngine::Process(void*, bool, void**, unsigned int) { return false; }
void CReverbDspEngine::Clear() { }
CFloatDiffuser::CFloatDiffuser() { }
CFloatDiffuser::~CFloatDiffuser() { }
CFloatLongReverb::CFloatLongReverb() { }
CFloatReverbDspEngine::CFloatReverbDspEngine() { ++g_engines; g_engineAt = this; }
CFloatReverbDspEngine::~CFloatReverbDspEngine() { }
'''+ENG+'''
int main()
{
    static double raw[sizeof(CSoundOutput00c6afc0) / 8 + 2]; std::memset(raw, 0x3c, sizeof raw);
    CSoundOutput00c6afc0* o = new (raw) CSoundOutput00c6afc0;
    bool ok = o->m_constants.m_uiNumOutputs == 2 && o->m_constants.m_uiSamplesPerSecond == 48000 && o->m_constants.m_uiMaxReflectionsInputSamples == 0
        && o->m_constants.m_uiMaxShortReverbInputSamples == 0 && o->m_constants.m_uiMaxLongReverbInputSamples == 0 && o->m_constants.m_uiMaxModulationSamples == 0
        && g_records == 1 && g_engines == 1 && g_recordAt == (char*)raw + 0x260 && g_engineAt == (char*)raw + 0x28c && o->m_524 == 0 && o->m_528 == 0
        && (char*)&o->m_524 - (char*)o == 0x524 && (char*)&o->m_528 - (char*)o == 0x528 && sizeof(CSoundOutput00c6afc0) == 0x52c;
    for (int i = 0; i < 0x234; ++i) if (o->_pad000[i] != 0x3c) ok = false;
    for (int k = 0; k < 0x2c; ++k) if (o->m_record._body[k] != 0x3c) ok = false;
'''+end('00c6afc0'))
