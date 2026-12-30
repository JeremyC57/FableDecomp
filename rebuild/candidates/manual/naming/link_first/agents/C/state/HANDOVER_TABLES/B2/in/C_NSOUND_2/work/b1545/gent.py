"""gent.py: the tests of C_NSOUND_2. Each links the object of its row (tests/ROW.cpp); callees are stubs that write down how they are called"""
D='SCRATCH/lanes/CD2/n2/tests/'
PRE='''#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
'''
STR='''static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); };
static void Add(CString* s, const char* t) { if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; }
static void __fastcall Hook(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Hook;
'''
T={}
def t(r,say,body,head=''): T[r]=f'// Behaviour test of 0x{r.upper()}, run on the object of the row: {say}\n{head}#define ROW "{r}"\n{PRE}'+body.replace('INT_MAIN','int main()\n{').rstrip()+f'\n    if (g_bad) {{ printf("{r}_TEST FAIL\\n"); return 1; }}\n    printf("{r}_TEST PASS\\n");\n    return 0;\n}}\n'
WS='#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS\n#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME\n#define FABLE_RETAIL_PKCWIDESTRING_BUFFER\n#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL\n'
WI='#include "libpk/PKCWideString.h"\n'
AD='#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL\n#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL\n#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL\n'
AI='#include "libpk/CASyncDecoder.h"\n'
# --- floats
t('00c0b4c0','an angle outside [-pi, pi) comes back turned once; both ends are tried on either side','''float __stdcall WrapAngle(float angle);
static long Bits(float f) { return *(long*)&f; }
static float Next(float f, int d) { long b = Bits(f) + d; return *(float*)&b; }
INT_MAIN
    const float pi = 3.14159265f, two = 6.28318531f; CHECK(Bits(pi) == 0x40490fdb && Bits(two) == 0x40c90fdb);
    float in[] = { 0.0f, 1.5f, -1.5f, Next(pi, -1), -pi }; for (int i = 0; i < 5; ++i) CHECK(Bits(WrapAngle(in[i])) == Bits(in[i]));
    CHECK(Bits(WrapAngle(pi)) == Bits(pi - two)); CHECK(Bits(WrapAngle(4.0f)) == Bits(4.0f - two));
    CHECK(Bits(WrapAngle(Next(-pi, 1))) == Bits(Next(-pi, 1) + two)); CHECK(Bits(WrapAngle(-4.0f)) == Bits(-4.0f + two)); CHECK(WrapAngle(20.0f) > 13.0f);
''')
t('00c0b510','value, target and first coefficient take the value, an angle is wrapped first, the ramp is cleared, nothing behind it is touched','''struct CRampedParam { void SetImmediate(float value); };
INT_MAIN
    for (int angle = 0; angle < 2; ++angle) for (int k = 0; k < 3; ++k) {
        static const float in[3] = { 2.0f, 4.0f, -4.0f }; float want = !angle || !k ? in[k] : in[k] + (k == 1 ? -6.28318531f : 6.28318531f);
        unsigned char raw[0x38]; memset(raw, 0x55, sizeof raw); raw[0x30] = (unsigned char)angle; ((CRampedParam*)raw)->SetImmediate(in[k]);
        for (unsigned o = 0; o < 0x30; o += 4) { float v = o == 0 || o == 4 || o == 0x1c ? want : 0.0f; if (F(raw, o) != v) { CHECK(!"a word of the ramp"); printf("+%x %f\\n", o, F(raw, o)); } }
        CHECK(raw[0x30] == angle && raw[0x31] == 0x55 && W(raw, 0x34) == 0x55555555);
    }
''')
RP='    unsigned char raw[0x60]; memset(raw, 0, sizeof raw);\n'
t('00c25f00','the wrapped value of the ramp times the level','''struct CFader { float GetOutput() const; };
INT_MAIN
'''+RP+'''    *(float*)(raw + 4) = 0.5f; CFader* f = (CFader*)raw;
    *(float*)(raw + 8) = 4.0f; CHECK(f->GetOutput() == 2.0f); raw[0x38] = 1; CHECK(f->GetOutput() == (4.0f - 6.28318531f) * 0.5f);
    *(float*)(raw + 8) = -4.0f; CHECK(f->GetOutput() == (-4.0f + 6.28318531f) * 0.5f); *(float*)(raw + 8) = 3.0f; CHECK(f->GetOutput() == 1.5f); *(float*)(raw + 4) = 2.0f; CHECK(f->GetOutput() == 6.0f);
''')
t('00c38510','the wrapped value of the ramp at +0x0C','''class CSoundAtmosChannel { public: float GetGain() const; };
INT_MAIN
'''+RP+'''    CSoundAtmosChannel* c = (CSoundAtmosChannel*)raw; float* v = (float*)(raw + 0x0c); *(float*)(raw + 0x10) = 9.0f;
    *v = 4.0f; CHECK(c->GetGain() == 4.0f); raw[0x3c] = 1; CHECK(c->GetGain() == 4.0f - 6.28318531f); *v = -4.0f; CHECK(c->GetGain() == -4.0f + 6.28318531f); *v = 3.0f; CHECK(c->GetGain() == 3.0f); *v = 3.14159265f; CHECK(c->GetGain() < 0.0f);
''')
t('00c3a8f0','1 only when the time has reached the duration and the value is 0','''struct CInterpolatedFloat { bool IsSettledAtZero() const; };
INT_MAIN
'''+RP+'''    CInterpolatedFloat* p = (CInterpolatedFloat*)raw; float* v = (float*)raw; CHECK(p->IsSettledAtZero() == 1); *v = 0.5f; CHECK(p->IsSettledAtZero() == 0); *v = -0.5f; CHECK(p->IsSettledAtZero() == 0); *v = 0.0f; *(float*)(raw + 0x18) = 2.0f; CHECK(p->IsSettledAtZero() == 0); *(float*)(raw + 0x18) = 0.0f;
    *(float*)(raw + 0x14) = 1.0f; CHECK(p->IsSettledAtZero() == 0); *(float*)(raw + 0x18) = 1.0f; CHECK(p->IsSettledAtZero() == 1);
    *v = 6.28318531f; CHECK(p->IsSettledAtZero() == 0); raw[0x30] = 1; CHECK(p->IsSettledAtZero() == 1); *v = -6.28318531f; CHECK(p->IsSettledAtZero() == 1); raw[0x30] = 0; CHECK(p->IsSettledAtZero() == 0);
''')
t('00c46f40','the gain of the channel at +4 times the scale of the owner at +0','''class CSoundAtmosChannel { public: float GetGain() const; }; class CAmbientSource { public: float GetVolume(); };
static const void* g_this; float CSoundAtmosChannel::GetGain() const { g_this = this; return 0.25f; }
INT_MAIN
    float owner[8]; for (int i = 0; i < 8; ++i) owner[i] = 10.0f + i; long channel[4]; void* source[2]; source[0] = owner; source[1] = channel;
    CHECK(((CAmbientSource*)source)->GetVolume() == 14.0f * 0.25f); CHECK(g_this == channel); owner[4] = -2.0f; CHECK(((CAmbientSource*)source)->GetVolume() == -0.5f);
''')
# --- string and array
ARR='static unsigned short g_text[16]; static unsigned long g_index = 99; static const void* g_array;\ntemplate<> unsigned short& PKCAutoDeleteArray<unsigned short>::operator[](unsigned long index) { g_array = this; g_index = index; Step("i"); return Data[index]; }\n'
def buf(call,ty): return 'INT_MAIN\n    long raw[2] = { 0, 0 }; PKCWideString* s = (PKCWideString*)raw; CHECK(%s == 0); ORDER("");\n    raw[0] = (long)g_text; CHECK(%s == 0); ORDER(""); raw[1] = 3; CHECK(%s == g_text); ORDER("i"); CHECK(g_index == 0 && g_array == raw); CHECK(raw[0] == (long)g_text && raw[1] == 3);\n'%((call,)*3)
t('00c167e0','no text for an empty array, else the address of element 0 through the checked index',ARR+buf('s->GetBuffer()',''),WS+WI)
t('00c16800','no text for an empty array, else the address of element 0 through the checked index',ARR+buf('((const PKCWideString*)s)->GetText()',''),WS+WI)
t('00c16820','the array gets the length plus the end mark, is resized only when the count differs, and ends with 0',ARR.replace('Step("i"); ','CHECK(index < Count); ')+'''static int g_resizes; template<> void PKCAutoDeleteArray<unsigned short>::Resize(unsigned long count) { ++g_resizes; Data = g_text; Count = count; memset(g_text, 0x77, sizeof g_text); }
static unsigned int __cdecl Length(const unsigned short* s) { unsigned int n = 0; while (s[n]) ++n; return n; }
extern "C" { unsigned int (__cdecl* _imp__wcslen)(const unsigned short*) = Length; }
INT_MAIN
    static const unsigned short abc[] = { 'a', 'b', 'c', 0 }, xyz[] = { 'x', 'y', 'z', 0 }, none[] = { 0 }; long raw[2] = { 0, 0 }; PKCWideString* s = (PKCWideString*)raw;
    s->Assign(abc); CHECK(g_resizes == 1 && raw[1] == 4 && !memcmp(g_text, abc, 8) && g_text[4] == 0x7777); s->Assign(xyz); CHECK(g_resizes == 1 && !memcmp(g_text, xyz, 8));
    s->Assign(none); CHECK(g_resizes == 2 && raw[1] == 1 && g_text[0] == 0 && g_text[1] == 0x7777); g_text[0] = 5; s->Assign(0); CHECK(g_resizes == 2 && g_text[0] == 0); CHECK(raw[0] == (long)g_text);
''',WS+WI)
t('00c16890','the answer of GetText on the same string','''static const void* g_this; static unsigned short g_t[2]; const unsigned short* PKCWideString::GetText() const { g_this = this; Step("t"); return g_t; }
INT_MAIN
    long raw[2]; const PKCWideString* s = (PKCWideString*)raw; const unsigned short* p = s->operator const unsigned short*(); CHECK(p == g_t && g_this == raw); ORDER("t");
''',WS+WI)
t('00c168a0','the answer of GetBuffer on the same string','''static const void* g_this; static unsigned short g_t[2]; unsigned short* PKCWideString::GetBuffer() { g_this = this; Step("b"); return g_t; }
INT_MAIN
    long raw[2]; PKCWideString* s = (PKCWideString*)raw; unsigned short* p = s->operator unsigned short*(); CHECK(p == g_t && g_this == raw); ORDER("b");
''',WS+WI)
GA='''static const void* g_from; static const void* g_to; static const unsigned short* g_got; static unsigned short g_t[2];
const unsigned short* PKCWideString::GetText() const { g_from = this; Step("t"); return g_t; }
void PKCWideString::Assign(const unsigned short* text) { g_to = this; g_got = text; Step("a"); }
'''
t('00c16900','the array is built, then the text of the other string is assigned','#include <new>\n'+GA+'''template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { Step("x"); }
INT_MAIN
    long raw[2] = { 7, 7 }, other[2] = { 1, 1 }; PKCWideString* s = new (raw) PKCWideString(*(const PKCWideString*)other); CHECK((void*)s == raw && g_from == other && g_to == raw && g_got == g_t); ORDER("ta"); CHECK(raw[0] == 0 && raw[1] == 0); CHECK(other[0] == 1 && other[1] == 1);
''',WS.replace('#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL\n','')+WI)
t('00c168b0','both words are zero before the text is assigned, the argument is the text, the object comes back','#include <new>\n'+'''static const void* g_to; static const void* g_from; static long g_seen[2]; void PKCWideString::Assign(const unsigned short* text) { g_to = this; g_from = text; memcpy(g_seen, this, 8); Step("a"); }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { Step("x"); }
INT_MAIN
    long raw[3] = { 7, 7, 7 }; static const unsigned short text[] = { 'a', 0 }; PKCWideString* s = new (raw) PKCWideString(text);
    CHECK((void*)s == raw && g_to == raw && g_from == text); CHECK(g_seen[0] == 0 && g_seen[1] == 0); ORDER("a"); CHECK(raw[0] == 0 && raw[1] == 0 && raw[2] == 7);
''','#define FABLE_RETAIL_PKCWIDESTRING_TEXT_CTOR\n'+WS.replace('#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL\n','')+WI)
t('00c44a90','the gain of the channel at +4 times the word at +0x160 of the owner','class CSoundAtmosChannel { public: float GetGain() const; }; class CAmbientEmitter { public: float GetVolume() const; };\n'+'''static const void* g_this; float CSoundAtmosChannel::GetGain() const { g_this = this; return 0.25f; }
INT_MAIN
    static float owner[0x60]; for (int i = 0; i < 0x60; ++i) owner[i] = 10.0f + i; long channel[4]; void* source[2]; source[0] = owner; source[1] = channel;
    CHECK(((const CAmbientEmitter*)source)->GetVolume() == (10.0f + 0x58) * 0.25f); CHECK(g_this == channel); owner[0x58] = -2.0f; CHECK(((const CAmbientEmitter*)source)->GetVolume() == -0.5f);
''')
t('00c16950','the text of the other string is assigned and the string itself comes back',GA+'''INT_MAIN
    long raw[2] = { 7, 7 }, other[2] = { 1, 1 }; PKCWideString& r = (*(PKCWideString*)raw = *(const PKCWideString*)other); CHECK((void*)&r == raw && g_from == other && g_to == raw && g_got == g_t); ORDER("ta");
''',WS+WI)
t('00c169d0','the same count changes nothing; 0 frees; a new count keeps the elements that fit; no memory is reported with file and line','''static char g_heap[4][64]; static int g_news, g_dels, g_fail; static void* g_last; static unsigned g_size;
void* __cdecl operator new(unsigned int size) { Throw(); g_size = size; if (g_fail) return 0; memset(g_heap[g_news & 3], 0x66, 64); return g_heap[g_news++ & 3]; }
void __cdecl operator delete(void* p) { ++g_dels; g_last = p; }
'''+STR+'''INT_MAIN
    long raw[2] = { 0, 0 }; PKCAutoDeleteArray<unsigned short>* a = (PKCAutoDeleteArray<unsigned short>*)raw; a->Resize(0); CHECK(!g_news && !g_dels);
    a->Resize(3); CHECK(g_news == 1 && g_size == 6 && !g_dels && raw[0] == (long)g_heap[0] && raw[1] == 3); unsigned short* d = (unsigned short*)raw[0]; d[0] = 1; d[1] = 2; d[2] = 3; d[3] = d[4] = 0x1234;   // the two behind the end must stay behind
    a->Resize(3); CHECK(g_news == 1); a->Resize(5); CHECK(g_news == 2 && g_size == 10 && g_dels == 1 && g_last == g_heap[0] && raw[1] == 5); d = (unsigned short*)raw[0]; CHECK((char*)d == g_heap[1] && d[0] == 1 && d[1] == 2 && d[2] == 3 && d[3] == 0x6666);
    a->Resize(2); d = (unsigned short*)raw[0]; CHECK(g_news == 3 && g_dels == 2 && raw[1] == 2 && d[0] == 1 && d[1] == 2 && d[2] == 0x6666);
    a->Resize(0); CHECK(g_news == 3 && g_dels == 3 && g_last == g_heap[2] && raw[0] == 0 && raw[1] == 0); CHECK(!g_hooks && !g_breaks);
    g_fail = 1; a->Resize(4); CHECK(g_hooks == 1 && g_breaks == 1 && g_freed == 1 && raw[0] == 0 && raw[1] == 4); CHECK(!strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDeleteArray.h(57) : EMEM\\n"));
    raw[1] = 0; g_breaks = 0; g_pfnAssertHook = 0; a->Resize(1); CHECK(g_hooks == 1 && g_breaks == 1); raw[0] = raw[1] = 0; THROWS(a->Resize(2)); CHECK(g_freed == 2 && g_hooks == 1 && raw[0] == 0);
''',WS+WI)
t('00c16b10','the element; an index outside is reported with file, line and both numbers, and answered all the same',STR+'''INT_MAIN
    unsigned short d[8]; long raw[2] = { (long)d, 3 }; PKCAutoDeleteArray<unsigned short>& a = *(PKCAutoDeleteArray<unsigned short>*)raw; CHECK(&a[0] == d && &a[2] == d + 2 && !g_hooks && !g_breaks);
    CHECK(&a[3] == d + 3 && g_hooks == 1 && g_breaks == 1 && g_freed == 1); CHECK(!strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoDeleteArray.h(77) : Index 3 is out of range (3)\\n"));
    g_breaks = 0; g_pfnAssertHook = 0; CHECK(&a[7] == d + 7 && g_hooks == 1 && g_breaks == 1);
''',WS+WI)
# --- instances
CI='class CInstance; class CInstanceManager;\n'
t('00c2d260','the instance with the index is set up with file manager, name, seek words, reader parameters, gain and time, each in its place','''class PKCFileManager; struct PKCBufferedReaderParams; struct SThemeRequest; class CInstance { public: void Setup(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float); };
struct CInstanceManager { void UseInstance(unsigned int index, const SThemeRequest* request); };
static const void* g_name; static unsigned short g_t[2]; static long g_a[9]; PKCWideString::operator const unsigned short*() const { g_name = this; return g_t; }
void CInstance::Setup(PKCFileManager* a, const unsigned short* b, long c, float d, long e, const PKCBufferedReaderParams& f, float g, float h) { long v[9] = { (long)this, (long)a, (long)b, c, *(long*)&d, e, (long)&f, *(long*)&g, *(long*)&h }; memcpy(g_a, v, sizeof v); }
INT_MAIN
    static long m[0x340 / 4]; m[0x31c / 4] = 77; union { long w[7]; float f[7]; } q; q.f[0] = 1.5f; q.w[1] = 11; q.w[2] = 12; q.w[3] = 13; q.f[4] = -2.5f; q.w[5] = 15; q.f[6] = 0.75f;
    for (int i = 0; i < 2; ++i) { ((CInstanceManager*)m)->UseInstance(i, (const SThemeRequest*)&q); long want[9] = { (long)m + 0x18 + i * 0x180, 77, (long)g_t, 13, q.w[4], 15, (long)m, q.w[6], q.w[0] }; CHECK(!memcmp(g_a, want, sizeof want)); CHECK(g_name == q.w + 1); }
''',WS+WI)
t('00c2d520','the busy instance with the smallest wrapped volume, none when both are idle','''class CInstance { public: bool IsIdle() const; }; class CInstanceManager { public: CInstance* FindQuietestInstance(); };
static long g_m[0x340 / 4]; static bool g_idle[2]; bool CInstance::IsIdle() const { return g_idle[((char*)this - (char*)g_m - 0x18) / 0x180]; }
static void Volume(int i, float v, bool angle) { char* p = (char*)g_m + 0x18 + i * 0x180 + 0x138; *(float*)p = v; p[0x30] = angle; }
INT_MAIN
    CInstanceManager* m = (CInstanceManager*)g_m; char* a = (char*)g_m + 0x18; char* b = a + 0x180; Volume(0, 0.5f, false); Volume(1, 0.25f, false);
    CHECK((char*)m->FindQuietestInstance() == b); Volume(1, 0.5f, false); CHECK((char*)m->FindQuietestInstance() == a); Volume(1, 4.0f, false); CHECK((char*)m->FindQuietestInstance() == a); Volume(1, 4.0f, true); CHECK((char*)m->FindQuietestInstance() == b);
    Volume(1, -4.0f, true); CHECK((char*)m->FindQuietestInstance() == a); Volume(1, -4.0f, false); CHECK((char*)m->FindQuietestInstance() == b); Volume(0, 4.0f, true); Volume(1, 0.0f, false); CHECK((char*)m->FindQuietestInstance() == a); Volume(0, -4.0f, true); CHECK((char*)m->FindQuietestInstance() == b);
    g_idle[1] = true; CHECK((char*)m->FindQuietestInstance() == a); g_idle[0] = true; CHECK(!m->FindQuietestInstance()); g_idle[1] = false; CHECK((char*)m->FindQuietestInstance() == b);
''')
t('00c2d5e0','fade all out, then the first idle instance starts the request; without one the quietest is faded to 0 and the request is kept','''class CInstance { public: bool IsIdle() const; }; struct SThemeRequest; struct CInterpolatedFloat { void SetTarget(float target, float time); };
struct CInstanceManager { void FadeOutAll(float time); CInstance* FindQuietestInstance(); void UseInstance(unsigned int index, const SThemeRequest* request); void Assign(float fadeTime, const SThemeRequest* request); };
'''+STR+'''static long g_m[0x344 / 4]; static bool g_idle[2]; static float g_fade; static long g_started = -1; static const void* g_req; static const void* g_soft; static float g_target = 9, g_time = 9; static CInstance* g_quiet; static const void* g_from; static const void* g_to;
void CInstanceManager::FadeOutAll(float time) { Throw(); CHECK(this == (void*)g_m); g_fade = time; Step("f"); } CInstance* CInstanceManager::FindQuietestInstance() { Step("q"); return g_quiet; }
void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) { g_started = index; g_req = request; Step("s"); }
bool CInstance::IsIdle() const { Step("i"); return g_idle[((char*)this - (char*)g_m - 0x18) / 0x180]; } void CInterpolatedFloat::SetTarget(float target, float time) { g_soft = this; g_target = target; g_time = time; Step("v"); }
PKCWideString& PKCWideString::operator=(const PKCWideString& other) { g_to = this; g_from = &other; Step("n"); return *this; }
INT_MAIN
    CInstanceManager* m = (CInstanceManager*)g_m; long q[7] = { 10, 11, 12, 13, 14, 15, 16 }; const SThemeRequest* r = (const SThemeRequest*)q; g_m[0x318 / 4] = 5; g_idle[1] = true;
    m->Assign(1.5f, r); ORDER("fiis"); CHECK(g_fade == 1.5f && g_started == 1 && g_req == q && g_m[0x318 / 4] == 1 && !g_m[0x33c / 4]); g_idle[0] = true; m->Assign(0.5f, r); ORDER("fis"); CHECK(g_started == 0 && g_m[0x318 / 4] == 0);
    g_idle[0] = g_idle[1] = false; g_quiet = (CInstance*)((char*)g_m + 0x198); g_m[0x318 / 4] = 1; m->Assign(2.0f, r); ORDER("fiiqvn"); CHECK((char*)g_soft == (char*)g_quiet + 0x138 && g_target == 0 && g_time == 0); CHECK(((char*)g_m)[0x33c] == 1 && g_m[0x318 / 4] == 1);
    CHECK(g_from == q + 1 && g_to == (char*)g_m + 0x324); CHECK(W(g_m, 0x320) == 10 && W(g_m, 0x324) == 0 && W(g_m, 0x32c) == 13 && W(g_m, 0x330) == 14 && W(g_m, 0x334) == 15 && W(g_m, 0x338) == 16); CHECK(!g_hooks && !g_breaks); THROWS(m->Assign(1.0f, r)); CHECK(!g_freed);
''',WS+WI)
def st(n,v): return '''class CInstance { public: bool %s() const; };
INT_MAIN
    long raw[0x40]; for (int i = 0; i < 0x40; ++i) raw[i] = %d; for (int s = -1; s < 9; ++s) { raw[0xf8 / 4] = s; CHECK(((CInstance*)raw)->%s() == (s == %d)); }
'''%(n,v,n,v)
t('00c38830','true for the state 6 at +0xF8 alone',st('IsFinished',6)); t('00c38840','true for the state 0 at +0xF8 alone',st('IsIdle',0))
for r_,n_,o_ in (('00c38870','GetLoopCount','0x178'),('00c38880','GetPosition','0x174')): t(r_,'the word at +'+o_,'''class CInstance { public: long NAME() const; };
INT_MAIN
    long raw[0x60]; for (int i = 0; i < 0x60; ++i) raw[i] = 1000 + i; CHECK(((CInstance*)raw)->NAME() == 1000 + OFF / 4); raw[OFF / 4] = -1; CHECK(((CInstance*)raw)->NAME() == -1);
'''.replace('NAME',n_).replace('OFF',o_))
t('00c38890','the word at +0x170','''class CInstance { public: long GetLength() const; };
INT_MAIN
    long raw[0x60]; for (int i = 0; i < 0x60; ++i) raw[i] = 1000 + i; CHECK(((CInstance*)raw)->GetLength() == 1000 + 0x170 / 4); raw[0x170 / 4] = -1; CHECK(((CInstance*)raw)->GetLength() == -1);
''')
t('00c38a20','the decoder at +0xFC is asked to end with the reply box at +0x0C, then the state is 5','''struct CDecoderExitReplyMailbox; class CASyncDecoder { public: void RequestExit(CDecoderExitReplyMailbox* reply); }; class CInstance { public: void Start(); };
static long g_raw[0x60]; static void* g_reply; void CASyncDecoder::RequestExit(CDecoderExitReplyMailbox* reply) { CHECK((char*)this == (char*)g_raw + 0xfc); CHECK(g_raw[0xf8 / 4] == 3); g_reply = reply; Step("e"); }
INT_MAIN
    g_raw[0xf8 / 4] = 3; ((CInstance*)g_raw)->Start(); ORDER("e"); CHECK(g_reply == (char*)g_raw + 0x0c && g_raw[0xf8 / 4] == 5); g_raw[0xf8 / 4] = 0; for (int i = 0; i < 0x60; ++i) CHECK(!g_raw[i]);
''')
t('00c38cd0','the fade is cleared and set, the open and the seek request go out with their reply boxes, the three words become -1 and the state 1','''struct CInterpolatedFloat { void SetTarget(float target, float time); }; class CInstance { public: void Setup(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float); };
static long g_raw[0x60]; static float g_t[4]; static int g_n; static long g_o[4], g_s[4]; void CInterpolatedFloat::SetTarget(float a, float b) { CHECK((char*)this == (char*)g_raw + 0x138); g_t[g_n++] = a; g_t[g_n++] = b; Step("v"); }
void CASyncDecoder::RequestOpen(PKCFileManager* a, const unsigned short* b, const PKCBufferedReaderParams& c, CDecoderOpenReplyMailbox* d) { CHECK((char*)this == (char*)g_raw + 0xfc); g_o[0] = (long)a; g_o[1] = (long)b; g_o[2] = (long)&c; g_o[3] = (long)d; Step("o"); }
void CASyncDecoder::RequestSeek(long a, float b, long c, CDecoderSeekReplyMailbox* d) { CHECK((char*)this == (char*)g_raw + 0xfc); g_s[0] = a; g_s[1] = *(long*)&b; g_s[2] = c; g_s[3] = (long)d; Step("s"); }
INT_MAIN
    float lo = 0.25f, hi = 3.5f; ((CInstance*)g_raw)->Setup((PKCFileManager*)1, (const unsigned short*)2, 3, 2.0f, 5, *(const PKCBufferedReaderParams*)6, lo, hi); ORDER("vvos"); CHECK(g_t[0] == 0 && g_t[1] == 0 && g_t[2] == lo && g_t[3] == hi);
    CHECK(g_o[0] == 1 && g_o[1] == 2 && g_o[2] == 6 && g_o[3] == (long)g_raw + 0xac); CHECK(g_s[0] == 3 && g_s[1] == 0x40000000 && g_s[2] == 5 && g_s[3] == (long)g_raw + 0x40);
    CHECK(g_raw[0x170 / 4] == -1 && g_raw[0x174 / 4] == -1 && g_raw[0x178 / 4] == -1 && g_raw[0xf8 / 4] == 1 && !g_raw[0x16c / 4] && !g_raw[0x17c / 4]);
''',AD+AI)
# --- messages
def off(call,o): return 'INT_MAIN\n    char raw[0x40]; SDecoderMessage* m = (SDecoderMessage*)raw; CHECK((char*)&m->%s() == raw + 0x%x); CHECK(sizeof(SDecoderMessage) == 0x40);\n'%(call,o)
for r,c,o in(('00c47eb0','OpenArgs',4),('00c47ec0','CloseReply',0x20),('00c47ed0','SeekArgs',0x24),('00c47ee0','ReadArgs',0x34),('00c47ef0','ExitReply',0x3c)): t(r,'the place in the message',off(c,o),AD+AI)
DS='template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }\nstatic const void* g_dead; PKCWideString::~PKCWideString() { g_dead = this; Step("x"); }\n'
t('00c47ea0','the name at +0x10 is destroyed, nothing else is touched',DS+'''struct SOpenArgs { long word[7]; ~SOpenArgs(); };   // declared here: with the shared header the test would write the destructor itself
struct Holder { SOpenArgs part; ~Holder() { } };   // the destructor of a member is called as it stands; a call by name would go through the deleting destructor
INT_MAIN
    long raw[7] = { 1, 2, 3, 4, 5, 6, 7 }; ((Holder*)raw)->~Holder(); ORDER("x"); CHECK(g_dead == raw + 4); for (int i = 0; i < 7; ++i) CHECK(raw[i] == i + 1);
''',WS+WI)
t('00c48740','the name at +0x14 is destroyed, nothing else is touched',DS+'''struct Holder { SDecoderMessage part; ~Holder() { } };   // the destructor of a member is called as it stands; a call by name would go through the deleting destructor
INT_MAIN
    long raw[16]; for (int i = 0; i < 16; ++i) raw[i] = i; ((Holder*)raw)->~Holder(); ORDER("x"); CHECK(g_dead == raw + 5); for (int k = 0; k < 16; ++k) CHECK(raw[k] == k);
''',AD+AI)
AC='static const void* g_made; template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { g_made = this; Data = (unsigned short*)0x111; Count = 0x222; Step("c"); }\n'
OA='struct SOpenArgs { long word[7]; SOpenArgs(); SOpenArgs(const SOpenArgs& other); };   // declared here: with the shared header the test would write both constructors itself\n'
t('00c48d90','three zero words and an empty name; file manager and reply stay as they were','#include <new>\n'+AC+OA+'''INT_MAIN
    long raw[7]; memset(raw, 0x55, sizeof raw); new (raw) SOpenArgs; ORDER("c"); CHECK(g_made == raw + 4); CHECK(raw[0] == 0x55555555 && !raw[1] && !raw[2] && !raw[3] && raw[4] == 0x111 && raw[5] == 0x222 && raw[6] == 0x55555555);
''',WS+WI)
t('00c48f30','type 0, three zero words and an empty name; the rest stays as it was','#include <new>\nstatic long g_raw[16];\ntemplate<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { CHECK((long*)this == g_raw + 5); Data = (unsigned short*)0x111; Count = 0x222; Step("c"); }\n'+DS+'''INT_MAIN
    memset(g_raw, 0x55, sizeof g_raw); new (g_raw) SDecoderMessage; ORDER("c"); CHECK(g_raw[0] == 0 && g_raw[1] == 0x55555555 && !g_raw[2] && !g_raw[3] && !g_raw[4] && g_raw[5] == 0x111 && g_raw[6] == 0x222); for (int i = 7; i < 16; ++i) CHECK(g_raw[i] == 0x55555555);
''',AD+AI)
t('00c48770','four words, the name by its copy constructor, the reply','#include <new>\nstatic const void* g_from; static const void* g_to; PKCWideString::PKCWideString(const PKCWideString& other) { g_from = &other; g_to = this; Data = (unsigned short*)0x111; Count = 0x222; Step("n"); }\ntemplate<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString& PKCWideString::operator=(const PKCWideString&) { Step("="); return *this; }\n'+OA+'''INT_MAIN
    long raw[7], other[7] = { 1, 2, 3, 4, 5, 6, 7 }; memset(raw, 0x55, sizeof raw); void* p = new (raw) SOpenArgs(*(const SOpenArgs*)other); CHECK(p == raw); ORDER("n"); CHECK(g_from == other + 4 && g_to == raw + 4); long want[7] = { 1, 2, 3, 4, 0x111, 0x222, 7 }; CHECK(!memcmp(raw, want, sizeof raw));
''',WS.replace('#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS\n','')+WI)
t('00c49100','every word of the message is copied, the name by its assignment, the message itself comes back','''static const void* g_from; static const void* g_to; PKCWideString& PKCWideString::operator=(const PKCWideString& other) { g_from = &other; g_to = this; Step("n"); return *this; }
INT_MAIN
    long raw[16], other[16]; for (int i = 0; i < 16; ++i) { raw[i] = 0; other[i] = 100 + i; } SDecoderMessage& r = (*(SDecoderMessage*)raw = *(const SDecoderMessage*)other); CHECK((void*)&r == raw); ORDER("n"); CHECK(g_from == other + 5 && g_to == raw + 5);
    for (int k = 0; k < 16; ++k) CHECK(raw[k] == (k == 5 || k == 6 ? 0 : 100 + k));
''',AD+AI)
# --- requests
ARGS='''static SDecoderMessage* g_msg; static long g_copy[16]; static char g_who[0x3c]; SOpenArgs& SDecoderMessage::OpenArgs() { return m_open; } CDecoderCloseReplyMailbox*& SDecoderMessage::CloseReply() { return m_closeReply; } SSeekArgs& SDecoderMessage::SeekArgs() { return m_seek; }
SReadArgs& SDecoderMessage::ReadArgs() { return m_read; } CDecoderExitReplyMailbox*& SDecoderMessage::ExitReply() { return m_exitReply; }
void CASyncDecoder::PostRequest(SDecoderMessage* message) { CHECK((char*)this == g_who); g_msg = message; memcpy(g_copy, message, 0x40); Step("p"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Throw(); Data = 0; Count = 0; Step("c"); } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } static const void* g_dead; PKCWideString::~PKCWideString() { g_dead = this; Step("x"); }
PKCWideString& PKCWideString::operator=(const unsigned short* text) { Data = (unsigned short*)text; Count = 0x222; Step("n"); return *this; }
'''
def rq(call,chk,o): return ARGS+'INT_MAIN\n    CASyncDecoder* d = (CASyncDecoder*)g_who; %s\n    ORDER("%sx"); CHECK((char*)g_dead == (char*)g_msg + 0x14); %s\n    THROWS(%s);\n'%(call,o,chk,call[call.index('d->'):-1])
RH=AI
t('00c48300','a message of type 3 with mode, amount, user data and reply is posted, then its name is destroyed',rq('d->RequestSeek(11, 2.5f, 13, (CDecoderSeekReplyMailbox*)14);','CHECK(g_copy[0] == 3 && g_copy[9] == 11 && F(g_copy, 0x28) == 2.5f && g_copy[11] == 13 && g_copy[12] == 14);','cp'),RH)
t('00c483a0','a message of type 4 with frame and reply is posted, then its name is destroyed',rq('d->RequestRead((CCodaFrame*)11, (CDecoderReadReplyMailbox*)12);','CHECK(g_copy[0] == 4 && g_copy[13] == 11 && g_copy[14] == 12);','cp'),RH)
t('00c48430','a message of type 5 with the reply is posted, then its name is destroyed',rq('d->RequestExit((CDecoderExitReplyMailbox*)11);','CHECK(g_copy[0] == 5 && g_copy[15] == 11);','cp'),RH)
t('00c48560','a message of type 2 with the reply is posted, then its name is destroyed',rq('d->RequestClose((CDecoderCloseReplyMailbox*)11);','CHECK(g_copy[0] == 2 && g_copy[8] == 11);','cp'),RH)
t('00c484b0','a message of type 1 with file manager, name, reader parameters and reply is posted, then its name is destroyed',rq('PKCBufferedReaderParams p(21, 22, 23); d->RequestOpen((PKCFileManager*)11, (const unsigned short*)12, p, (CDecoderOpenReplyMailbox*)14);','CHECK(g_copy[0] == 1 && g_copy[1] == 11 && g_copy[2] == 21 && g_copy[3] == 22 && g_copy[4] == 23 && g_copy[5] == 12 && g_copy[6] == 0x222 && g_copy[7] == 14);','cnp'),RH)
t('00c47f00','the message goes to the mailbox at +0x18','''static const void* g_box; static const void* g_item; template<> long PKCMailbox<SDecoderMessage>::Send(const SDecoderMessage* item) { g_box = this; g_item = item; Step("s"); return 1; }
INT_MAIN
    char raw[0x3c]; ((CASyncDecoder*)raw)->PostRequest((SDecoderMessage*)0x1234); ORDER("s"); CHECK(g_box == raw + 0x18 && g_item == (void*)0x1234);
''',RH)
# --- mailbox and queue
QF='''struct FQueue : public PKCQueue<SDecoderMessage> { long full; unsigned long count; const void* pushed; virtual SDecoderMessage Pop() { Step("p"); return SDecoderMessage(42); } virtual long Push(const SDecoderMessage* item) { Step("u"); pushed = item; return 0; } virtual unsigned long GetCount() { Step("n"); return count; } virtual long IsFull() { Step("f"); return full; } };
static const void* g_sec; PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { Throw(); g_sec = s; Step("("); } PKCProtectionInstance::~PKCProtectionInstance() { Step(")"); }
static const void* g_sem; void PKCSemaphore::Wait() { Throw(); g_sem = this; Step("w"); } void PKCSemaphore::Release() { g_sem = this; Step("r"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = 0; Count = 0; } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } PKCWideString::PKCWideString(const PKCWideString&) { }
'''
MH=AI+'#include "libpk/PKCProtectionInstance.h"\n'
t('00c48860','wait, lock, count, take the oldest message, unlock; an empty queue is reported with file and line and asked all the same',STR+QF+'''INT_MAIN
    FQueue q; q.count = 1; long raw[8] = { 0 }; raw[6] = (long)&q; PKCMailbox<SDecoderMessage>* box = (PKCMailbox<SDecoderMessage>*)raw; { SDecoderMessage m = box->Receive(); CHECK(m.m_type == 42); } ORDER("w(np)"); CHECK(g_sec == raw && g_sem == raw + 7 && !g_hooks && !g_breaks);
    q.count = 0; { SDecoderMessage m = box->Receive(); CHECK(m.m_type == 42); } ORDER("w(np)"); CHECK(g_hooks == 1 && g_breaks == 1 && g_freed == 1); CHECK(!strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\\n"));
    g_breaks = 0; g_pfnAssertHook = 0; { SDecoderMessage m = box->Receive(); } CHECK(g_hooks == 1 && g_breaks == 1); THROWS(box->Receive());
''',MH)
t('00c48960','under the lock: 1 and nothing more when the queue is full, else the semaphore is released, the message pushed and 0 answered',QF+'''INT_MAIN
    FQueue q; q.full = 0; q.pushed = 0; long raw[8] = { 0 }; raw[6] = (long)&q; PKCMailbox<SDecoderMessage>* box = (PKCMailbox<SDecoderMessage>*)raw; CHECK(box->Send((const SDecoderMessage*)0x1234) == 0); ORDER("(fru)"); CHECK(q.pushed == (void*)0x1234 && g_sec == raw && g_sem == raw + 7);
    q.full = 7; q.pushed = 0; CHECK(box->Send((const SDecoderMessage*)0x1234) == 1); ORDER("(f)"); CHECK(!q.pushed); THROWS(box->Send((const SDecoderMessage*)0x1234));
''',MH)
CS='static const void* g_a[8]; PKCCriticalSection::PKCCriticalSection() { Throw(); g_a[0] = this; Step("l"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); }\nstatic long g_c[2]; PKCSemaphore::PKCSemaphore(long a, long b) { g_a[2] = this; g_c[0] = a; g_c[1] = b; Step("s"); } PKCSemaphore::~PKCSemaphore() { g_a[3] = this; Step("S"); }\n'
MD=AD+AI+'#include "libpk/PKCProtectionInstance.h"\n'
t('00c48800','lock, queue pointer and a semaphore that starts at 0 with the capacity as its limit','#include <new>\n'+CS+'''INT_MAIN
    long raw[8]; memset(raw, 0x55, sizeof raw); void* p = new (raw) PKCMailbox<SDecoderMessage>((PKCQueue<SDecoderMessage>*)0x1234, 8); CHECK(p == raw); ORDER("ls"); CHECK(g_a[0] == raw && g_a[2] == raw + 7 && raw[6] == 0x1234 && g_c[0] == 0 && g_c[1] == 8 && raw[0] == 0x55555555); THROWS(new (raw) PKCMailbox<SDecoderMessage>((PKCQueue<SDecoderMessage>*)0x1234, 8));
''',MD)
QS='static long g_cap; template<> PKCStaticQueue<SDecoderMessage>::PKCStaticQueue(long c) { Throw(); g_a[4] = this; g_cap = c; Step("q"); } template<> PKCStaticQueue<SDecoderMessage>::~PKCStaticQueue() { g_a[5] = this; Step("Q"); }\ntemplate<> SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop() { return SDecoderMessage(); } template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { return 0; }\nSDecoderMessage::SDecoderMessage() { } SDecoderMessage::~SDecoderMessage() { } template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }\n'
RUN='static int g_runs; void CASyncDecoderWorker::Run() { ++g_runs; }\n'
t('00c485e0','the class table with Run in its slot, a queue for 8 messages at +4, its mailbox at +0x18','#include <new>\n'+CS+QS+RUN+'''static const void* g_q; static long g_n; template<> PKCMailbox<SDecoderMessage>::PKCMailbox(PKCQueue<SDecoderMessage>* q, long n) : m_available(0, 0) { g_a[6] = this; g_q = q; g_n = n; Step("m"); }
INT_MAIN
    long raw[14]; memset(raw, 0x55, sizeof raw); CASyncDecoderWorker* w = new (raw) CASyncDecoderWorker; g_log[0] = 0; CHECK((void*)w == raw && g_a[4] == raw + 1 && g_cap == 8 && g_a[6] == raw + 6 && g_q == raw + 1 && g_n == 8); w->Run(); CHECK(!g_runs || g_runs == 1); g_runs = 0;
    void (__fastcall* run)(void*) = *(void (__fastcall**)(void*))raw[0]; run(w); CHECK(g_runs == 1); THROWS(new (raw) CASyncDecoderWorker);
''',MD)
t('00c48220','the class table is stored, then semaphore, lock and queue are destroyed',CS+QS+RUN+'''INT_MAIN
    long raw[14]; memset(raw, 0, sizeof raw); ((CASyncDecoderWorker*)raw)->~CASyncDecoderWorker(); ORDER("SLQ"); CHECK(g_a[3] == raw + 13 && g_a[1] == raw + 6 && g_a[5] == raw + 1); CHECK(raw[0] != 0); void (__fastcall* run)(void*) = *(void (__fastcall**)(void*))raw[0]; run(raw); CHECK(g_runs == 1);
''',MD)
MB='template<> PKCMailbox<SDecoderMessage>::PKCMailbox(PKCQueue<SDecoderMessage>*, long) : m_available(0, 0) { }\n'
WK=(CS+QS+MB).replace('Step(','(void)(')+'static const void* g_w; CASyncDecoderWorker::CASyncDecoderWorker() : m_queue(1), m_requests(0, 1) { Throw(); g_w = this; memset(this, 0x55, sizeof *this); Step("w"); } CASyncDecoderWorker::~CASyncDecoderWorker() { g_w = this; Step("W"); }\n'
t('00c48640','the worker, then a thread object with the decoder, a stack of 0x3000 and flags 0; no memory is reported with file and line','#include <new>\nstruct SThreadParams_00c355e0 { long a, b; }; struct CWorkerThread_00c355e0 { CWorkerThread_00c355e0(void* owner, const SThreadParams_00c355e0* p); };\nstatic void* g_owner; static long g_p[2]; static int g_fail; static long g_mem[3]; static unsigned g_size; CWorkerThread_00c355e0::CWorkerThread_00c355e0(void* owner, const SThreadParams_00c355e0* p) { CHECK(this == (void*)g_mem); g_owner = owner; g_p[0] = p->a; g_p[1] = p->b; Step("t"); }\nvoid* __cdecl operator new(unsigned int size) { g_size = size; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void*) { }\n'+STR+WK+RUN+'''INT_MAIN
    long raw[16]; memset(raw, 0x55, sizeof raw); void* p = new (raw) CASyncDecoder; ORDER("wnt"); CHECK(p == raw && g_w == raw && raw[14] == (long)g_mem && g_size == 12 && g_owner == raw && g_p[0] == 0x3000 && g_p[1] == 0 && !g_breaks); CHECK(raw[0] == 0x55555555); CHECK(raw[15] == 0x55555555);   // the word behind the object
    g_fail = 1; new (raw) CASyncDecoder; ORDER("wn"); CHECK(raw[14] == 0 && g_hooks == 1 && g_breaks == 1); CHECK(!strcmp(g_line, ".\\\\CASyncDecoder.cpp(193) : EMEM\\n")); THROWS(new (raw) CASyncDecoder);
''',MD)
t('00c48290','the thread object is destroyed and freed, the pointer cleared, then the worker destroyed','class PKCThreadManager { public: ~PKCThreadManager(); }; static const void* g_t; PKCThreadManager::~PKCThreadManager() { g_t = this; Step("t"); }\nstatic void* g_f; void __cdecl operator delete(void* p) { g_f = p; Step("d"); }\n'+WK+RUN+'''INT_MAIN
    long raw[15] = { 0 }, thread[4]; raw[14] = (long)thread; ((CASyncDecoder*)raw)->~CASyncDecoder(); ORDER("tdW"); CHECK(g_t == thread && g_f == thread && raw[14] == 0 && g_w == raw); ((CASyncDecoder*)raw)->~CASyncDecoder(); ORDER("W");
''',MD)
Z='static unsigned char g_raw[0x14]; static PKCStaticQueue<SDecoderMessage>* Q(long cap, void* slots, long used, long write) { long* w = (long*)g_raw; w[0] = 0; w[1] = cap; w[2] = (long)slots; w[3] = used; w[4] = write; return (PKCStaticQueue<SDecoderMessage>*)w; }\n'
QH='#include "libpk/PKCStaticQueue.h"\nstruct SDecoderMessage;\n'
t('00c48de0','the number of messages',Z+'INT_MAIN\n    CHECK(Q(8, 0, 5, 3)->PKCStaticQueue<SDecoderMessage>::GetCount() == 5); CHECK(Q(8, 0, 0, 3)->PKCStaticQueue<SDecoderMessage>::GetCount() == 0);\n',AD+AI)
t('00c48df0','full when the number has reached the capacity; both are unsigned',Z+'INT_MAIN\n    CHECK(!Q(8, 0, 7, 3)->PKCStaticQueue<SDecoderMessage>::IsFull()); CHECK(Q(8, 0, 8, 3)->PKCStaticQueue<SDecoderMessage>::IsFull() == 1); CHECK(Q(8, 0, 9, 3)->PKCStaticQueue<SDecoderMessage>::IsFull() == 1); CHECK(Q(8, 0, -1, 3)->PKCStaticQueue<SDecoderMessage>::IsFull() == 1);\n',AD+AI)
t('00c48f20','write index minus number, one capacity up when that is below 0',Z+'INT_MAIN\n    CHECK(Q(8, 0, 2, 5)->OldestIndex() == 3); CHECK(Q(8, 0, 5, 5)->OldestIndex() == 0); CHECK(Q(8, 0, 6, 5)->OldestIndex() == 7); CHECK(Q(10, 0, 6, 1)->OldestIndex() == 5);\n',AD+AI)
SD='static long g_sum; SDecoderMessage::SDecoderMessage() { m_type = 7; Step("c"); } static const void* g_dead; SDecoderMessage::~SDecoderMessage() { g_dead = this; g_sum += (long)this; Step("x"); }\ntemplate<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }\n'
VT='template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { Step("3"); return 0; }\n'
VP='template<> SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop() { Step("0"); return SDecoderMessage(); }\n'
t('00c48db0','the class table is stored; the messages are destroyed from the last to the first and the block with its count word is freed',SD+VP+VT+Z+'''static void* g_f; void __cdecl operator delete[](void* p) { g_f = p; Step("d"); } void __cdecl operator delete(void* p) { g_f = p; Step("!"); }
INT_MAIN
    static long block[1 + 3 * 16]; block[0] = 3; PKCStaticQueue<SDecoderMessage>* q = Q(3, block + 1, 0, 0); q->~PKCStaticQueue<SDecoderMessage>(); ORDER("xxxd"); CHECK(g_dead == block + 1 && g_f == block && g_sum == 3 * (long)(block + 1) + 0x40 * 3); CHECK(*(long*)g_raw != 0); ((PKCQueue<SDecoderMessage>*)q)->GetCount(); ((PKCQueue<SDecoderMessage>*)q)->IsFull(); ORDER("23");
    Q(3, 0, 0, 0)->~PKCStaticQueue<SDecoderMessage>(); ORDER("");
''',AD+AI)
t('00c48f80','capacity, that many messages built in one block behind its count word, number and write index 0; no memory leaves no array','#include <new>\n'+SD+VP+VT+'''static long g_block[1 + 3 * 16]; static unsigned g_size; static int g_fail; void* __cdecl operator new[](unsigned int size) { Throw(); g_size = size; return g_fail ? 0 : g_block; } void __cdecl operator delete[](void*) { }
INT_MAIN
    long raw[5]; memset(raw, 0x55, sizeof raw); PKCStaticQueue<SDecoderMessage>* q = new (raw) PKCStaticQueue<SDecoderMessage>(3); ORDER("ccc"); CHECK((void*)q == raw && g_size == 3 * 0x40 + 4 && g_block[0] == 3 && g_block[1] == 7 && g_block[17] == 7 && g_block[33] == 7); CHECK(raw[1] == 3 && raw[2] == (long)(g_block + 1) && !raw[3] && !raw[4]);
    PKCQueue<SDecoderMessage>* i = q; i->Push(0); i->GetCount(); i->IsFull(); ORDER("123"); g_fail = 1; new (raw) PKCStaticQueue<SDecoderMessage>(5); ORDER(""); CHECK(raw[1] == 5 && !raw[2]); THROWS(new (raw) PKCStaticQueue<SDecoderMessage>(3));
''',AD+AI)
t('00c48e00','the oldest message is copied out, the open arguments by their copy constructor, and the number goes down; an empty queue is reported with file and line',STR.replace('class CString {','class CString {').replace('CString() : m_pchData(_afxPchNil) { }','CString() : m_pchData(_afxPchNil) { }')+SD+VT+Z+'''static const void* g_from; SOpenArgs::SOpenArgs() { } SOpenArgs::SOpenArgs(const SOpenArgs& other) { Throw(); g_from = &other; long* w = (long*)this; for (int i = 0; i < 7; ++i) w[i] = 500 + i; Step("a"); } PKCWideString::PKCWideString(const PKCWideString&) { }
INT_MAIN
    static long slots[4 * 16]; for (int i = 0; i < 64; ++i) slots[i] = 1000 + i; PKCStaticQueue<SDecoderMessage>* q = Q(4, slots, 2, 0); { SDecoderMessage m = q->PKCStaticQueue<SDecoderMessage>::Pop(); long* w = (long*)&m; CHECK(w[0] == 1032); for (int i = 1; i < 16; ++i) CHECK(w[i] == (i < 8 ? 499 + i : 1032 + i)); }
    CHECK(!strncmp(g_log, "a", 1)); CHECK(g_from == slots + 33 && ((long*)g_raw)[3] == 1 && ((long*)g_raw)[4] == 0 && !g_hooks && !g_breaks); Q(4, slots, 0, 0); { SDecoderMessage m = q->PKCStaticQueue<SDecoderMessage>::Pop(); } CHECK(g_hooks == 1 && g_breaks == 1 && ((long*)g_raw)[3] == -1);
    CHECK(!strcmp(g_line, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCStaticQueue.h(67) : Nothing in this queue - you should have checked first!\\n")); THROWS(Q(4, slots, 2, 0)->PKCStaticQueue<SDecoderMessage>::Pop()); CHECK(g_hooks == 1);
''',AD+'#define FABLE_RETAIL_SOPENARGS_COPY_DECL\n#define FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED\n'+AI)
t('00c2d420','the words of the current instance; without one, -1, 0, -1 and whether a request waits','''class CInstance { public: long GetLength() const; long GetPosition() const; long GetLoopCount() const; }; class CInstanceManager { public: int GetCurrentInfo(long* a, long* b, long* c); };
static long g_m[0x344 / 4]; static const void* g_this; long CInstance::GetLength() const { g_this = this; Step("p"); return 170; } long CInstance::GetPosition() const { CHECK(!g_this || g_this == this); g_this = this; Step("4"); return 174; } long CInstance::GetLoopCount() const { Step("8"); return 178; }
INT_MAIN
    for (int i = 0; i < 2; ++i) { long a = 0, b = 0, c = 0; g_this = 0; g_m[0x318 / 4] = i; CHECK(((CInstanceManager*)g_m)->GetCurrentInfo(&a, &b, &c) == 1); ORDER("4p8"); CHECK(a == 174 && b == 178 && c == 170 && (char*)g_this == (char*)g_m + 0x18 + i * 0x180); }
    long a = 5, b = 5, c = 5; ((char*)g_m)[0x33c] = 1; CHECK(((CInstanceManager*)g_m)->GetCurrentInfo(&a, &b, &c) == 1); ORDER(""); CHECK(a == -1 && b == 0 && c == -1);
''')
t('00c47f10','the loop answers every message type in the order that is sent, keeps one stream, and ends with the exit message','''class PKCFileManager; class C16BitSamplePtr { public: short* d; long n; C16BitSamplePtr(short* p, long c); ~C16BitSamplePtr(); };
class CCodaFrame { public: unsigned long channels, samples, valid; short* GetData(); };
class CPKDecompressedStream { public: long body[5]; CPKDecompressedStream(PKCFileManager*, const unsigned short*, const PKCBufferedReaderParams&); ~CPKDecompressedStream(); long Seek(long, float, long); long GetPosition(); long Read(C16BitSamplePtr*, unsigned long); long GetLength(); long GetUserData(); long GetRate(); long GetChannels(); };
struct CDecoderCloseReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderSeekReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderReadReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderOpenReplyMailbox { long ProcessMessage(void* m); }; struct CDecoderExitReplyMailbox { long ProcessMessage(void* m); };
static long g_box[5]; static long g_reply[4]; static long g_pos, g_read, g_ch = 2, g_rate = 44100, g_length = 4, g_seek[3], g_open[5], g_dst[2], g_want; static long g_mem[5];
long CDecoderCloseReplyMailbox::ProcessMessage(void*) { CHECK(this == (void*)g_box); Step("C"); return 0; } long CDecoderExitReplyMailbox::ProcessMessage(void*) { CHECK(this == (void*)(g_box + 1)); Step("E"); return 0; }
long CDecoderSeekReplyMailbox::ProcessMessage(void* m) { CHECK(this == (void*)(g_box + 2)); memcpy(g_reply, m, 12); Step("S"); return 0; } long CDecoderReadReplyMailbox::ProcessMessage(void* m) { CHECK(this == (void*)(g_box + 3)); memcpy(g_reply, m, 12); Step("R"); return 0; } long CDecoderOpenReplyMailbox::ProcessMessage(void* m) { CHECK(this == (void*)(g_box + 4)); memcpy(g_reply, m, 16); Step("O"); return 0; }
void* __cdecl operator new(unsigned int size) { CHECK(size == 0x14); return g_mem; } void __cdecl operator delete(void* p) { if (p) { CHECK(p == g_mem); Step("d"); } }
CPKDecompressedStream::CPKDecompressedStream(PKCFileManager* o, const unsigned short* n, const PKCBufferedReaderParams& s) { g_open[0] = (long)o; g_open[1] = (long)n; memcpy(g_open + 2, &s, 12); Step("+"); } CPKDecompressedStream::~CPKDecompressedStream() { CHECK(this == (void*)g_mem); Step("-"); }
long CPKDecompressedStream::Seek(long a, float b, long c) { g_seek[0] = a; g_seek[1] = *(long*)&b; g_seek[2] = c; Step("k"); return 0; } long CPKDecompressedStream::GetPosition() { return g_pos; } long CPKDecompressedStream::GetUserData() { return 99; } long CPKDecompressedStream::GetLength() { return g_length; } long CPKDecompressedStream::GetRate() { return g_rate; } long CPKDecompressedStream::GetChannels() { return g_ch; }
long CPKDecompressedStream::Read(C16BitSamplePtr* d, unsigned long n) { g_dst[0] = (long)d->d; g_dst[1] = d->n; g_want = n; if (g_read >= 0) g_pos += g_read; Step("r"); return g_read; }
C16BitSamplePtr::C16BitSamplePtr(short* p, long c) { d = p; n = c; } C16BitSamplePtr::~C16BitSamplePtr() { Step("~"); } short* CCodaFrame::GetData() { return (short*)0x4444; }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = (unsigned short*)0x777; Count = 1; } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } PKCWideString::PKCWideString(const PKCWideString& o) { Data = o.Data; Count = o.Count; } PKCWideString::operator unsigned short*() { return Data; }
SOpenArgs& SDecoderMessage::OpenArgs() { return m_open; } CDecoderCloseReplyMailbox*& SDecoderMessage::CloseReply() { return m_closeReply; } SSeekArgs& SDecoderMessage::SeekArgs() { return m_seek; } SReadArgs& SDecoderMessage::ReadArgs() { return m_read; } CDecoderExitReplyMailbox*& SDecoderMessage::ExitReply() { return m_exitReply; }
static CCodaFrame g_frame; static int g_step; static long g_who[14];
template<> SDecoderMessage PKCMailbox<SDecoderMessage>::Receive()
{
    Throw(); CHECK((long*)this == g_who + 6); static const long type[14] = { 3, 1, 3, 3, 4, 4, 2, 1, 1, 1, 2, 6, 0, 5 }; int k = g_step++;
    switch (k) {   // what the message before has done
    case 0: break;
    case 1: ORDER("S"); CHECK(!(g_reply[0] & 0xff)); break;
    case 2: ORDER("+O"); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 2 && g_reply[2] == 44100 && g_reply[3] == 4); CHECK(g_open[0] == 31 && g_open[1] == 0x777 && g_open[2] == 32 && g_open[3] == 33 && g_open[4] == 34); g_pos = 50; break;
    case 3: ORDER("kS"); CHECK((g_reply[0] & 0xff) == 1 && g_reply[1] == 50 && g_reply[2] == 99); CHECK(g_seek[0] == 41 && F(g_seek, 4) == 4.5f && g_seek[2] == 43); g_pos = -1; break;
    case 4: ORDER("kS"); CHECK(!(g_reply[0] & 0xff)); g_pos = 60; g_read = 7; g_frame.channels = 2; g_frame.samples = 16; break;
    case 5: ORDER("r~R"); CHECK(g_reply[0] == (long)&g_frame && g_reply[1] == 67 && g_reply[2] == 99 && g_frame.valid == 7 && g_dst[0] == 0x4444 && g_dst[1] == 2 && g_want == 16); g_pos = -1; break;
    case 6: ORDER("R"); CHECK(g_reply[1] == 0 && g_frame.valid == 0); break;
    case 7: ORDER("-dC"); g_ch = 0; break;
    case 8: ORDER("+-dO"); CHECK(!(g_reply[0] & 0xff)); g_ch = 1; g_rate = 0; break;
    case 9: ORDER("+-dO"); CHECK(!(g_reply[0] & 0xff)); g_rate = 1; g_length = -1; break;
    case 10: ORDER("+-dO"); CHECK(!(g_reply[0] & 0xff)); break;
    case 11: ORDER("C"); break;
    case 12: case 13: ORDER(""); break;   // the types 6 and 0 do nothing
    default: CHECK(!"asked again after the exit message"); break;
    }
    SDecoderMessage m(k < 14 ? type[k] : 5); m.m_open.m_opener = (PKCFileManager*)31; m.m_open.m_segment = PKCBufferedReaderParams(32, 33, 34); m.m_open.m_reply = (CDecoderOpenReplyMailbox*)(g_box + 4); m.m_closeReply = (CDecoderCloseReplyMailbox*)g_box;
    m.m_seek.m_mode = 41; m.m_seek.m_amount = 4.5f; m.m_seek.m_userData = 43; m.m_seek.m_reply = (CDecoderSeekReplyMailbox*)(g_box + 2); m.m_read.m_frame = &g_frame; m.m_read.m_reply = (CDecoderReadReplyMailbox*)(g_box + 3); m.m_exitReply = (CDecoderExitReplyMailbox*)(g_box + 1); return m;
}
INT_MAIN
    ((CASyncDecoderWorker*)g_who)->CASyncDecoderWorker::Run(); ORDER("E"); CHECK(g_step == 14); THROWS(((CASyncDecoderWorker*)g_who)->CASyncDecoderWorker::Run()); CHECK(g_step == 14);
''','#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS\n'+AI)
t('00c38d60','each state goes on only when its box has a message: start, prime, read, frame, last frame, end','''class CCodaFrame { public: unsigned long channels, capacity, samples; long rest[2]; void Silence(); }; struct SStreamFormat { unsigned long channels; long rate; };
struct CInstanceFinalMailbox { long GetCount(); }; struct CInstanceFormatMailbox { long GetCount(); }; struct CInstanceFrameMailbox { long GetCount(); }; struct CInstanceStartMailbox { long GetCount(); }; struct CInstanceStopMailbox { long GetCount(); };
struct CDecoderCloseReplyMailbox; struct CDecoderReadReplyMailbox; class CASyncDecoder { public: void RequestClose(CDecoderCloseReplyMailbox*); void RequestRead(CCodaFrame*, CDecoderReadReplyMailbox*); };
struct CInterpolatedFloat { bool IsSettledAtZero() const; void ApplyGainToFrame(CCodaFrame& frame, unsigned long rate); };
class CCodaFrameStreamer { public: CCodaFrameStreamer(unsigned long channels, long rate, unsigned long frames, unsigned long samples, float volume); virtual void SubmitFrame(CCodaFrame*); virtual long GetFreeFrameCount(); virtual long GetQueuedFrameCount(); virtual CCodaFrame* GetFrame(); virtual long GetSampleRate(); virtual void SetSourceVolume(float); virtual ~CCodaFrameStreamer(); };
class CInstance { public: void Update(unsigned long, unsigned long, unsigned long); void Final(); void Stop(); CCodaFrame* Current(); bool Query(bool*, SStreamFormat*); long CheckFrameStreamer(); };
'''+STR+'''static long g_i[0x180 / 4]; static bool g_has[5], g_okay = true, g_stop; static long g_ready, g_queued; static bool g_settled; static CCodaFrame g_frame; static long g_new[5]; static float g_vol; static long g_mem[64]; static int g_none; static unsigned long g_rate;
static bool At(const void* p, unsigned o) { return (const char*)p == (const char*)g_i + o; }
long CInstanceFinalMailbox::GetCount() { CHECK(At(this, 0x0c)); return g_has[0]; } long CInstanceFormatMailbox::GetCount() { CHECK(At(this, 0x40)); return g_has[1]; } long CInstanceFrameMailbox::GetCount() { CHECK(At(this, 0x74)); return g_has[2]; } long CInstanceStartMailbox::GetCount() { Throw(); CHECK(At(this, 0xac)); return g_has[3]; } long CInstanceStopMailbox::GetCount() { CHECK(At(this, 0xd8)); return g_has[4]; }
void CASyncDecoder::RequestClose(CDecoderCloseReplyMailbox* r) { CHECK(At(this, 0xfc) && At(r, 0xd8)); Step("C"); } void CASyncDecoder::RequestRead(CCodaFrame* f, CDecoderReadReplyMailbox* r) { CHECK(At(this, 0xfc) && At(r, 0x74) && f == &g_frame); Step("R"); g_ready = 0; }
bool CInterpolatedFloat::IsSettledAtZero() const { CHECK(At(this, 0x138)); return g_settled; } void CInterpolatedFloat::ApplyGainToFrame(CCodaFrame& f, unsigned long rate) { CHECK(At(this, 0x138) && &f == &g_frame); g_rate = rate; Step("g"); }
CCodaFrameStreamer::CCodaFrameStreamer(unsigned long a, long b, unsigned long c, unsigned long d, float v) { long w[4] = { a, b, c, d }; memcpy(g_new, w, 16); g_vol = v; Step("+"); } void CCodaFrameStreamer::SubmitFrame(CCodaFrame* f) { CHECK(f == &g_frame); Step("s"); } long CCodaFrameStreamer::GetFreeFrameCount() { Step("?"); return 0; } long CCodaFrameStreamer::GetQueuedFrameCount() { return g_queued; }
CCodaFrame* CCodaFrameStreamer::GetFrame() { Step("f"); return &g_frame; } long CCodaFrameStreamer::GetSampleRate() { return 22050; } void CCodaFrameStreamer::SetSourceVolume(float) { Step("?"); } CCodaFrameStreamer::~CCodaFrameStreamer() { Step("-"); } void CCodaFrame::Silence() { Step("0"); }
void CInstance::Final() { Step("F"); } void CInstance::Stop() { Step("T"); } CCodaFrame* CInstance::Current() { return &g_frame; } bool CInstance::Query(bool* stop, SStreamFormat* f) { *stop = g_stop; f->channels = 2; f->rate = 44100; Step("q"); return g_okay; } long CInstance::CheckFrameStreamer() { return g_ready; }
void* __cdecl operator new(unsigned int) { return g_none ? 0 : g_mem; } void __cdecl operator delete(void* p) { if (p) Step("d"); }
static long& State() { return g_i[0xf8 / 4]; } static void Go(long state) { State() = state; ((CInstance*)g_i)->Update(4, 512, 2); }
INT_MAIN
    long& streamer = g_i[0x16c / 4]; *(float*)&g_i[0x17c / 4] = 0.75f; Go(0); CHECK(State() == 0); Go(6); CHECK(State() == 6); Go(9); CHECK(State() == 9); ORDER("");
    Go(1); CHECK(State() == 1); g_has[3] = true; Go(1); CHECK(State() == 1); ORDER(""); g_has[3] = false; g_has[1] = true; Go(1); ORDER(""); g_has[3] = true;
    g_okay = false; Go(1); ORDER("q"); CHECK(State() == 0); g_stop = true; Go(1); ORDER("qC"); CHECK(State() == 4); g_okay = true;
    Go(1); ORDER("q+f0sf0s"); CHECK(State() == 2 && streamer == (long)g_mem); CHECK(g_new[0] == 2 && g_new[1] == 44100 && g_new[2] == 4 && g_new[3] == 512 && g_vol == 0.75f && !g_hooks);
    Go(2); CHECK(State() == 2); ORDER(""); g_ready = (long)&g_frame; Go(2); ORDER("R"); CHECK(State() == 3);
    Go(3); CHECK(State() == 3); ORDER(""); g_has[2] = true; g_frame.samples = 5; Go(3); ORDER("gs"); CHECK(State() == 2 && g_rate == 22050); g_settled = true; Go(3); ORDER("Cgs"); CHECK(State() == 4); g_settled = false; g_frame.samples = 0; Go(3); ORDER("Cgs"); CHECK(State() == 4);
    g_i[0x170 / 4] = g_i[0x174 / 4] = g_i[0x178 / 4] = 5; Go(4); ORDER(""); g_has[4] = true; g_queued = 1; Go(4); ORDER(""); CHECK(State() == 4 && g_i[0x170 / 4] == 5); g_queued = 0; Go(4); ORDER("T-d"); CHECK(State() == 0 && !streamer && g_i[0x170 / 4] == -1 && g_i[0x174 / 4] == -1 && g_i[0x178 / 4] == -1); Go(4); ORDER("T");
    Go(5); CHECK(State() == 5); ORDER(""); g_has[0] = true; Go(5); ORDER("F"); CHECK(State() == 6);
    State() = 1; ((CInstance*)g_i)->Update(1, 512, 2); CHECK(g_hooks == 1 && g_breaks == 1 && !strcmp(g_line, ".\\\\CInstance.cpp(203) : Cannot prime more than the streaming buffer count - it will block!\\n")); g_breaks = 0; g_none = 1; State() = 1; g_ready = 0; ((CInstance*)g_i)->Update(4, 512, 0); CHECK(g_hooks == 2 && g_breaks == 1 && !strcmp(g_line, ".\\\\CInstance.cpp(202) : EMEM\\n") && !streamer);
    THROWS(Go(1)); CHECK(State() == 1);
''')
# --- rows that joined after the check
t('00c354a0','the semaphore is waited for, then a sleep of 20 ms, then the thread handle is closed and cleared, then the semaphore destroyed','''#include "libpk/PKCSemaphore.h"
struct PKCThreadManager { ~PKCThreadManager(); };
extern "C" { __declspec(dllimport) void __stdcall Sleep(unsigned long); __declspec(dllimport) int __stdcall CloseHandle(void*); __declspec(dllimport) void* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static long g_raw[3]; static unsigned long g_ms; static void* g_handle;
static void __stdcall FSleep(unsigned long ms) { g_ms = ms; Step("s"); } static int __stdcall FClose(void* h) { g_handle = h; CHECK(g_raw[1] == 0x1234); Step("c"); return 1; }
void PKCSemaphore::Wait() { CHECK((long*)this == g_raw + 2 && g_raw[1] == 0x1234); Step("w"); } PKCSemaphore::~PKCSemaphore() { CHECK((long*)this == g_raw + 2 && !g_raw[1]); Step("x"); }
static int Redirect(void* from, void* to)   // the entries of this program's import table that lead to `from` lead to `to`
{
    char* base = (char*)GetModuleHandleA(0); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (unsigned long* d = (unsigned long*)(base + *(unsigned long*)(pe + 0x80)); d[3]; d += 5) for (void** p = (void**)(base + d[4]); *p; ++p) if (*p == from) { unsigned long old; VirtualProtect(p, 4, 4, &old); *p = to; ++n; }
    return n;
}
INT_MAIN
    CHECK(Redirect((void*)Sleep, (void*)FSleep) > 0 && Redirect((void*)CloseHandle, (void*)FClose) > 0); g_raw[0] = 5; g_raw[1] = 0x1234; g_raw[2] = 7;
    ((PKCThreadManager*)g_raw)->~PKCThreadManager(); ORDER("wscx"); CHECK(g_ms == 20 && g_handle == (void*)0x1234); CHECK(g_raw[0] == 5 && g_raw[1] == 0 && g_raw[2] == 7);
''')
t('00c25c20','the timers are shut down, the thread object at +0x14 destroyed and freed, the pointer cleared; without one nothing is freed','''class PKCThreadManager { public: ~PKCThreadManager(); }; struct PKCTimerManager { void InitiateShutdown(); }; class CTimerHost { public: ~CTimerHost(); long word[6]; }; struct Holder { CTimerHost part; ~Holder() { } };
static const void* g_a[3]; PKCThreadManager::~PKCThreadManager() { g_a[0] = this; Step("t"); } void PKCTimerManager::InitiateShutdown() { g_a[1] = this; Step("i"); } void __cdecl operator delete(void* p) { g_a[2] = p; Step("d"); }
INT_MAIN
    long raw[7] = { 1, 2, 3, 4, 5, 0, 7 }, thread[3]; raw[5] = (long)thread; ((Holder*)raw)->~Holder(); ORDER("itd"); CHECK(g_a[0] == thread && g_a[1] == raw && g_a[2] == thread && raw[5] == 0 && raw[4] == 5 && raw[6] == 7); ((Holder*)raw)->~Holder(); ORDER("i"); CHECK(raw[5] == 0);
''')
t('00c2d490','every busy instance is updated with the three counts; one that becomes idle while a request waits starts it, becomes the current one and is updated again','''class CInstance { public: bool IsIdle() const; void Update(unsigned long, unsigned long, unsigned long); }; struct SThemeRequest; struct CInstanceManager { void Update(); void UseInstance(unsigned int index, const SThemeRequest* request); };
static long g_m[0x344 / 4]; static int g_busy[2]; static int g_used = -1; static int At(const void* p) { long d = (const char*)p - (const char*)g_m - 0x18; CHECK(d == 0 || d == 0x180); return d != 0; }
bool CInstance::IsIdle() const { return g_busy[At(this)] == 0; }
void CInstance::Update(unsigned long a, unsigned long b, unsigned long c) { int i = At(this); CHECK(a == 4 && b == 512 && c == 2); Step(i ? "B" : "A"); if (g_busy[i] < 9) --g_busy[i]; }
void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) { CHECK((void*)this == g_m && (const char*)request == (const char*)g_m + 0x320 && ((char*)g_m)[0x33c] == 1); g_used = index; g_busy[index] = 9; Step("u"); }
INT_MAIN
    CInstanceManager* m = (CInstanceManager*)g_m; char* wait = (char*)g_m + 0x33c; g_m[3] = 4; g_m[4] = 512; g_m[5] = 2; g_m[0x318 / 4] = 7;
    m->Update(); ORDER(""); g_busy[0] = 9; m->Update(); ORDER("A"); g_busy[1] = 9; m->Update(); ORDER("AB"); *wait = 1; m->Update(); ORDER("AB"); CHECK(g_used == -1 && *wait == 1 && g_m[0x318 / 4] == 7);
    g_busy[1] = 1; m->Update(); ORDER("ABuB"); CHECK(g_used == 1 && g_m[0x318 / 4] == 1 && !*wait); g_busy[0] = 1; m->Update(); ORDER("AB"); CHECK(g_busy[0] == 0 && g_m[0x318 / 4] == 1); g_busy[0] = 1; *wait = 1; m->Update(); ORDER("AuAB"); CHECK(g_used == 0 && g_m[0x318 / 4] == 0 && !*wait);
''')
t('00c2d2f0','reader parameters, counts and file manager in their places, two instances built and given the gain, no request waiting','''#include <new>
struct PKCBufferedReaderParams { long a, b, c; }; class PKCFileManager; class CInstance { public: CInstance(); ~CInstance(); void SetScale(float scale); long body[0x60]; }; struct SThemeRequest { SThemeRequest(); long word[7]; };
struct CInstanceManager { CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long samples, unsigned long prime, float gain); long word[0x340 / 4]; };
static long g_m[0x344 / 4]; static int At(const void* p) { long d = (const char*)p - (const char*)g_m - 0x18; CHECK(d == 0 || d == 0x180); return d != 0; }
CInstance::CInstance() { Throw(); Step(At(this) ? "B" : "A"); } CInstance::~CInstance() { Step("x"); } void CInstance::SetScale(float s) { CHECK(s == 0.25f); Step(At(this) ? "2" : "1"); } SThemeRequest::SThemeRequest() { CHECK((char*)this == (char*)g_m + 0x320); Step("r"); }
class PKCWideString { public: ~PKCWideString(); }; PKCWideString::~PKCWideString() { Step("n"); }
INT_MAIN
    memset(g_m, 0x55, sizeof g_m); PKCBufferedReaderParams p = { 21, 22, 23 }; void* q = new (g_m) CInstanceManager((PKCFileManager*)0x1234, p, 4, 512, 2, 0.25f); CHECK(q == g_m); ORDER("ABr12");
    CHECK(g_m[0] == 21 && g_m[1] == 22 && g_m[2] == 23 && g_m[3] == 4 && g_m[4] == 512 && g_m[5] == 2 && g_m[0x318 / 4] == 0 && g_m[0x31c / 4] == 0x1234 && W(g_m, 0x33c) == 0x55555500 && g_m[0x340 / 4] == 0x55555555);
    THROWS(new (g_m) CInstanceManager((PKCFileManager*)0x1234, p, 4, 512, 2, 0.25f));
''')
t('00c16050','system, send faders and gains in their places; the instance manager gets file manager, granularity and the two buffer counts, the three PCM counts and the gain; no memory leaves none','''#include <new>
#include "libpk/CSoundPlayer.h"
#include "engine/LHA_CSystem.h"
struct PKCBufferedReaderParams { long a, b, c; }; class PKCFileManager; struct CInstanceManager { CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long samples, unsigned long prime, float gain); };
static long g_mem[0x340 / 4]; static int g_fail; static long g_a[7]; static float g_gain; static unsigned g_size; void* __cdecl operator new(unsigned int size) { g_size = size; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void* p) { CHECK(p == g_mem); Step("d"); }
CInstanceManager::CInstanceManager(PKCFileManager* f, const PKCBufferedReaderParams& s, unsigned long a, unsigned long b, unsigned long c, float g) { CHECK(this == (void*)g_mem); long v[7] = { (long)f, s.a, s.b, s.c, a, b, c }; memcpy(g_a, v, sizeof v); g_gain = g; Step("m"); }
float CSoundPlayer::GetGain() { CHECK(Gain == 1.0f && Pitch == 1.0f && !Instances); Step("g"); return 0.25f; } CSoundPlayer::~CSoundPlayer() { }
static int g_slot; void CSoundPlayer::Play(const unsigned short*, const LHA::CMusicPlayOptions&) { g_slot = 1; } void CSoundPlayer::Stop(unsigned int) { g_slot = 2; } void CSoundPlayer::SetGlobalGain(float) { g_slot = 3; } void CSoundPlayer::SetGlobalPitch(float) { g_slot = 4; } void CSoundPlayer::SetGlobalPan(float) { g_slot = 5; }
LHA::CMusicSystem::EStatus CSoundPlayer::GetEngineStatus(float&) { g_slot = 6; return E_STATUS_STOPPED; } void CSoundPlayer::SetOutputPCMBufferCount(unsigned int) { g_slot = 7; } void CSoundPlayer::SetOutputPCMBufferSampleSize(unsigned int) { g_slot = 8; } void CSoundPlayer::SetOutputPCMPreloadBufferCount(unsigned int) { g_slot = 9; }
void CSoundPlayer::SetDiskByteGranularity(unsigned int) { g_slot = 10; } void CSoundPlayer::SetDiskFrontBufferCount(unsigned int) { g_slot = 11; } void CSoundPlayer::SetDiskBackBufferCount(unsigned int) { g_slot = 12; }
INT_MAIN
    static long system[0x20]; system[0x5c / 4] = 0x1234; LHA::CInitialiseMusicOptions o; o.GainSendFaders = 0x11; o.PitchSendFaders = 0x22; o.OutputPCMBufferCount = 4; o.OutputPCMBufferSampleSize = 512; o.OutputPCMPreloadBufferCount = 2; o.DiskByteGranularity = 21; o.DiskFrontBufferCount = 23; o.DiskBackBufferCount = 22;
    long raw[7]; memset(raw, 0x55, sizeof raw); CSoundPlayer* p = new (raw) CSoundPlayer((CSoundSystem*)system, o, 0); ORDER("gnm"); CHECK((void*)p == raw && raw[1] == (long)system && raw[2] == (long)g_mem && raw[3] == 0x220011 && F(raw, 0x10) == 1.0f && F(raw, 0x14) == 1.0f && raw[6] == 0x55555555 && g_size == 0x340);
    long want[7] = { 0x1234, 21, 22, 23, 4, 512, 2 }; CHECK(!memcmp(g_a, want, sizeof want) && g_gain == 0.25f); LHA::CMusicSystem* i = p; i->Stop(0); CHECK(g_slot == 2); i->SetDiskBackBufferCount(0); CHECK(g_slot == 12); i->SetGlobalPan(0); CHECK(g_slot == 5);
    g_fail = 1; new (raw) CSoundPlayer((CSoundSystem*)system, o, 0); ORDER("gn"); CHECK(raw[2] == 0);
''')
BR='''struct SStreamSegment { unsigned long granularity, behind, ahead; }; template<class T> class PKCStaticQueue { public: PKCStaticQueue(long capacity); ~PKCStaticQueue(); long word[5]; }; class PKCMailbox { public: PKCMailbox(void* queue, long capacity); long word[8]; };
class PKCCriticalSection { public: ~PKCCriticalSection(); }; class PKCSemaphore { public: ~PKCSemaphore(); };
class PKCBufferedReader { public: PKCBufferedReader(void* source, const SStreamSegment& segment); ~PKCBufferedReader(); virtual void OnReadComplete(bool success, unsigned char* id); void ReturnAllBuffers(); };
static int g_done; void PKCBufferedReader::OnReadComplete(bool success, unsigned char* id) { g_done = success && *id == 9; }
static const void* g_a[4]; PKCSemaphore::~PKCSemaphore() { g_a[0] = this; Step("S"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); } template<> PKCStaticQueue<unsigned long>::~PKCStaticQueue() { g_a[2] = this; Step("Q"); }
'''
t('00c4b300','the words of the segment, a free mark for every buffer, the memory of all buffers and the size of the source; four faults are reported with file and line','#include <new>\n'+STR+BR+'''static long g_cap[2]; static const void* g_q; template<> PKCStaticQueue<unsigned long>::PKCStaticQueue(long c) { Throw(); g_a[3] = this; g_cap[0] = c; Step("q"); } PKCMailbox::PKCMailbox(void* q, long c) { g_a[0] = this; g_q = q; g_cap[1] = c; Step("m"); }
static unsigned char g_heap[2][8192]; static int g_n, g_fail; static unsigned g_size[2]; void* __cdecl operator new(unsigned int size) { int k = g_n++ & 1; g_size[k] = size; memset(g_heap[k], 0x66, 8192); return g_fail == k + 1 ? 0 : g_heap[k]; } void __cdecl operator delete(void*) { }
class Source { public: virtual bool GetSize(unsigned long* size) { *size = 1234; return ok; } bool ok; };
INT_MAIN
    static long raw[0x74 / 4]; memset(raw, 0x55, sizeof raw); Source s; s.ok = true; SStreamSegment g = { 512, 2, 6 }; void* p = new (raw) PKCBufferedReader(&s, g); CHECK(p == raw); ORDER("qm"); CHECK(g_a[3] == raw + 13 && g_a[0] == raw + 18 && g_q == raw + 13 && g_cap[0] == 8 && g_cap[1] == 8 && !g_breaks);
    CHECK(raw[1] == (long)g_heap[0] && raw[2] == 512 && raw[3] == 6 && raw[4] == 2 && raw[5] == 8 && raw[6] == (long)&s && raw[7] == (long)g_heap[1] && raw[8] == 1234); CHECK(!raw[9] && !raw[10] && !raw[11] && !raw[12] && !raw[26] && !raw[27] && raw[28] == 0x55555555); CHECK(g_size[0] == 8 && g_size[1] == 4096);
    for (int i = 0; i < 8; ++i) CHECK(g_heap[0][i] == 0xff); CHECK(g_heap[0][8] == 0x66); unsigned char id = 9; void (__fastcall* slot)(void*, int, bool, unsigned char*) = *(void (__fastcall**)(void*, int, bool, unsigned char*))raw[0]; slot(raw, 0, true, &id); CHECK(g_done);
    s.ok = false; g.granularity = 16; g.behind = 200; g.ahead = 55; new (raw) PKCBufferedReader(&s, g); CHECK(raw[8] == 0 && g_breaks == 1 && g_hooks == 1 && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(34) : Error: Num buffers must be less than 255 and non zero (255)\\n")); g.ahead = 54; g_breaks = 0; new (raw) PKCBufferedReader(&s, g); CHECK(!g_breaks);
    g.behind = g.ahead = 0; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(34) : Error: Num buffers must be less than 255 and non zero (0)\\n")); g_breaks = 0; g.granularity = 0; g.behind = 1; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(35) : Error: Granularity cannot be 0\\n"));
    g_breaks = 0; g.granularity = 16; g_fail = 2; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !raw[7] && !strcmp(g_line, ".\\\\PKCBufferedReader.cpp(44) : Error: EMEM\\n")); g_breaks = 0; g_pfnAssertHook = 0; int hooks = g_hooks; g_fail = 0; g.granularity = 0; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && g_hooks == hooks);
    g_log[0] = 0; THROWS(new (raw) PKCBufferedReader(&s, g));
''')
QU='#include "libpk/PKCStaticQueue.h"\n'
QV='template<> unsigned long PKCStaticQueue<unsigned long>::Pop() { Step("0"); return 77; } template<> long PKCStaticQueue<unsigned long>::Push(const unsigned long*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<unsigned long>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<unsigned long>::IsFull() { Step("3"); return 0; }\nstatic void Fill() { char room[0x400]; memset(room, 0x5a, sizeof room); }\n'
t('00c4bb00','the class table is stored, the array is freed as one block without a count word, nothing else changes',QV+'''static void* g_f; static int g_frees; void __cdecl operator delete(void* p) { g_f = p; ++g_frees; Step("d"); }
INT_MAIN
    long raw[7]; memset(raw, 0x5a, sizeof raw); static unsigned long ids[3] = { 5, 6, 7 }; raw[1] = 3; raw[2] = (long)ids; raw[3] = 2; raw[4] = 1; PKCStaticQueue<unsigned long>* q = (PKCStaticQueue<unsigned long>*)raw; Fill(); q->~PKCStaticQueue<unsigned long>(); ORDER("d"); CHECK(g_f == ids && g_frees == 1); CHECK(ids[0] == 5 && ids[1] == 6 && ids[2] == 7);
    CHECK(raw[1] == 3 && raw[2] == (long)ids && raw[3] == 2 && raw[4] == 1 && raw[5] == 0x5a5a5a5a && raw[6] == 0x5a5a5a5a); PKCQueue<unsigned long>* i = q; CHECK(i->Pop() == 77); i->Push(0); i->GetCount(); i->IsFull(); ORDER("0123");
    raw[0] = 0; raw[2] = 0; Fill(); q->~PKCStaticQueue<unsigned long>(); ORDER("d"); CHECK(!g_f && g_frees == 2 && raw[0] != 0);
''',QU)
t('00c4be80','capacity, room for that many words, number and write index 0; the words are left as they are','#include <new>\n'+QV+'''static unsigned long g_ids[6]; static unsigned g_size; static int g_fail, g_news; void* __cdecl operator new(unsigned int size) { g_size = size; ++g_news; Step("n"); return g_fail ? 0 : g_ids; } void __cdecl operator delete(void*) { Step("!"); }
INT_MAIN
    long raw[7]; memset(raw, 0x5a, sizeof raw); memset(g_ids, 0x77, sizeof g_ids); Fill(); PKCStaticQueue<unsigned long>* q = new (raw) PKCStaticQueue<unsigned long>(5); ORDER("n"); CHECK((void*)q == raw && g_size == 20 && g_news == 1); CHECK(raw[1] == 5 && raw[2] == (long)g_ids && raw[3] == 0 && raw[4] == 0 && raw[5] == 0x5a5a5a5a && raw[6] == 0x5a5a5a5a); for (int k = 0; k < 6; ++k) CHECK(g_ids[k] == 0x77777777);
    PKCQueue<unsigned long>* i = q; CHECK(i->Pop() == 77); i->Push(0); i->GetCount(); i->IsFull(); ORDER("0123"); memset(raw, 0x5a, sizeof raw); g_fail = 1; Fill(); new (raw) PKCStaticQueue<unsigned long>(9); ORDER("n"); CHECK(g_size == 36 && g_news == 2 && raw[1] == 9 && raw[2] == 0 && raw[3] == 0 && raw[4] == 0);
''',QU)
t('00c4b270','the class table is stored, the buffers handed back, marks and memory freed, then semaphore, lock and queue destroyed',BR+'''static long g_raw[0x70 / 4]; static int g_ret; static void* g_f[2]; static int g_n; void PKCBufferedReader::ReturnAllBuffers() { CHECK((void*)this == g_raw && g_raw[0]); Throw(); ++g_ret; Step("r"); } void __cdecl operator delete(void* p) { g_f[g_n++ & 1] = p; Step("d"); }
struct Holder { PKCBufferedReader part; ~Holder() { } };
INT_MAIN
    g_raw[1] = 0x1111; g_raw[7] = 0x7777; ((Holder*)g_raw)->~Holder(); ORDER("rddSLQ"); CHECK(g_f[0] == (void*)0x1111 && g_f[1] == (void*)0x7777 && g_a[0] == (char*)g_raw + 0x64 && g_a[1] == g_raw + 18 && g_a[2] == g_raw + 13);
    unsigned char id = 9; void (__fastcall* slot)(void*, int, bool, unsigned char*) = *(void (__fastcall**)(void*, int, bool, unsigned char*))g_raw[0]; slot(g_raw, 0, true, &id); CHECK(g_done);
    int caught = 0; g_throw = 1; try { ((Holder*)g_raw)->~Holder(); } catch (int) { caught = 1; } CHECK(caught); ORDER("SLQ");   // the members go even when a buffer cannot be handed back
''')
t('00c38a40','one message from each box; without the received or the valid flag nothing else happens, else length, position and loop count are kept and the format is handed out','''struct SStreamFormat { unsigned long channels; long rate; }; struct CInstanceStartMailbox { void* Receive(void* m); }; struct CInstanceFormatMailbox { void* Receive(void* m); }; class CInstance { public: bool Query(bool* received, SStreamFormat* format); };
static long g_i[0x180 / 4]; static bool g_a, g_b; void* CInstanceStartMailbox::Receive(void* m) { CHECK((char*)this == (char*)g_i + 0xac); long* w = (long*)m; w[0] = 0x55555500 | (g_a ? 1 : 0); w[1] = 2; w[2] = 44100; w[3] = 900; Step("s"); return m; }
void* CInstanceFormatMailbox::Receive(void* m) { CHECK((char*)this == (char*)g_i + 0x40); long* w = (long*)m; w[0] = 0x55555500 | (g_b ? 1 : 0); w[1] = 30; w[2] = 7; Step("f"); return m; }
INT_MAIN
    for (int k = 0; k < 4; ++k) { g_a = (k & 1) != 0; g_b = (k & 2) != 0; memset(g_i, 0x11, sizeof g_i); bool got = !g_a; SStreamFormat f = { 0, 0 }; bool r = ((CInstance*)g_i)->Query(&got, &f); ORDER("sf"); CHECK(r == (k == 3) && got == g_a);
        CHECK(g_i[0x170 / 4] == (r ? 900 : 0x11111111) && g_i[0x174 / 4] == (r ? 30 : 0x11111111) && g_i[0x178 / 4] == (r ? 7 : 0x11111111)); CHECK(f.channels == (r ? 2u : 0u) && f.rate == (r ? 44100 : 0)); CHECK(g_i[0x16c / 4] == 0x11111111 && g_i[0x17c / 4] == 0x11111111); }
    bool got = false; g_i[0x170 / 4] = 0; CHECK(((CInstance*)g_i)->Query(&got, 0)); CHECK(got && g_i[0x170 / 4] == 900);
''')
t('00c38ac0','the message of the frame box: its frame comes back, position and loop count are kept','''class CCodaFrame; struct CInstanceFrameMailbox { void* Receive(void* m); }; class CInstance { public: CCodaFrame* Current(); };
static long g_i[0x180 / 4]; void* CInstanceFrameMailbox::Receive(void* m) { CHECK((char*)this == (char*)g_i + 0x74); long* w = (long*)m; w[0] = 0x1234; w[1] = 30; w[2] = 7; Step("r"); return 0; }
INT_MAIN
    CHECK(((CInstance*)g_i)->Current() == (CCodaFrame*)0x1234); ORDER("r"); for (int i = 0; i < 0x180 / 4; ++i) CHECK(g_i[i] == (i == 0x174 / 4 ? 30 : i == 0x178 / 4 ? 7 : 0));
''')
t('00c39130','the five channels in their order, each box over its own queue with a limit of 1; state 0, the decoder, the volume at 0, no length, position, loop count or streamer, scale 1','''#include <new>
static char* g_at; static int g_k; static long Off(const void* p) { return (const char*)p - g_at; } struct CMessageQueue;
static void Queue(const void* p) { Throw(); static const long at[5] = { 0, 0x2c, 0x60, 0x94, 0xcc }; CHECK(Off(p) == at[g_k]); Step("q"); }
static void Box(const void* box, const void* queue, long limit) { static const long b[5] = { 0x0c, 0x40, 0x74, 0xac, 0xd8 }, q[5] = { 0, 0x2c, 0x60, 0x94, 0xcc }; CHECK(Off(box) == b[g_k] && Off(queue) == q[g_k] && limit == 1); char s[2] = { (char)('1' + g_k++), 0 }; Step(s); }
class CInstanceFinalMessage; class CInstanceFormatMessage; class CInstanceFrameMessage; struct SInstanceStartMessage; class CInstanceStopMessage; template <class T> class PKCOneShotQueue { public: PKCOneShotQueue(); };
#define PART(TAG, ITEM, BOX, CHANNEL) template<> PKCOneShotQueue<ITEM>::PKCOneShotQueue() { Queue(this); } struct BOX { BOX(CMessageQueue* queue, long maximum); }; BOX::BOX(CMessageQueue* q, long n) { Box(this, q, n); } struct CHANNEL { ~CHANNEL(); }; CHANNEL::~CHANNEL() { Step("x"); }
PART(1, CInstanceFinalMessage, CInstanceFinalMailbox, CInstanceFinalChannel)
PART(2, CInstanceFormatMessage, CInstanceFormatMailbox, CInstanceFormatChannel)
PART(3, CInstanceFrameMessage, CInstanceFrameMailbox, CInstanceFrameChannel)
PART(4, SInstanceStartMessage, CInstanceStartMailbox, CInstanceStartChannel)
PART(5, CInstanceStopMessage, CInstanceStopMailbox, CInstanceStopChannel)
class CASyncDecoder { public: CASyncDecoder(); ~CASyncDecoder(); }; CASyncDecoder::CASyncDecoder() { CHECK(Off(this) == 0xfc && W(g_at, 0xf8) == 0); Step("d"); } CASyncDecoder::~CASyncDecoder() { Step("x"); }
struct CInterpolatedFloat { CInterpolatedFloat(float, float); }; CInterpolatedFloat::CInterpolatedFloat(float a, float b) { CHECK(Off(this) == 0x138 && a == 0 && b == 0); Step("v"); }
class PKCCriticalSection { public: ~PKCCriticalSection(); }; PKCCriticalSection::~PKCCriticalSection() { } class PKCSemaphore { public: ~PKCSemaphore(); }; PKCSemaphore::~PKCSemaphore() { }
class CInstance { public: CInstance(); };
INT_MAIN
    static long raw[0x184 / 4]; memset(raw, 0x55, sizeof raw); g_at = (char*)raw; CInstance* p = new (raw) CInstance; CHECK((void*)p == raw); ORDER("q1q2q3q4q5dv"); CHECK(raw[0xf8 / 4] == 0 && raw[0x16c / 4] == 0 && raw[0x170 / 4] == -1 && raw[0x174 / 4] == -1 && raw[0x178 / 4] == -1 && F(raw, 0x17c) == 1.0f && raw[0x180 / 4] == 0x55555555);
    g_k = 0; THROWS(new (raw) CInstance);
''')
if __name__=='__main__':
    import os
    for r in ('00c355e0','00c35510','00c25b10','00c11d00','00c48640'): T[r]=open(D+'../keep/ptm/tests/%s.cpp'%r).read()   # PKCThreadManager (gentp.py)
    import re; PS=open(D+'../../tree/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); n=0
    for r,x in T.items():   # the word the catalog waits for
        b=PS.find("Address = '%s'"%r); w=re.search(r"PassPattern = '([^']*)'",PS[b:])[1] if b>=0 else ''
        if r in ('00c38a20',): w=''   # AddTrigger_PASS goes: CATALOG_EDITS.tsv (names6.py)
        if w and w not in r+'_TEST PASS': assert x.count(r+'_TEST PASS')==1; x=x.replace(r+'_TEST PASS',w); n+=1
        open(D+r+'.cpp','w').write(x)
    print('own pass word of the catalog in',n)
    R=open(D+'../rows.txt').read().split(); print(len(T),'tests; rows without a new one:',[r for r in R if r not in T])
