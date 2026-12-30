# one-time edit of gent.py after the check of 29 December
p='SCRATCH/lanes/CD2/n2/gent.py'; t=open(p).read()
def r(a,b,n=1):
    global t
    assert t.count(a)==n,(a[:100],t.count(a)); t=t.replace(a,b)
r('''static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
\'\'\'''','''static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
\'\'\'''')
r("AD='#define FABLE_RETAIL_SOPENARGS_CTOR_DECL\\n#define","AD='#define")
# settled
r("struct CInterpolatedFloat { long IsSettledAtZero() const; };","struct CInterpolatedFloat { bool IsSettledAtZero() const; };")
r("struct CInterpolatedFloat { long IsSettledAtZero() const; void ApplyGain","struct CInterpolatedFloat { bool IsSettledAtZero() const; void ApplyGain")
r("static long g_ready, g_settled, g_queued;","static long g_ready, g_queued; static bool g_settled;")
r("long CInterpolatedFloat::IsSettledAtZero() const { CHECK","bool CInterpolatedFloat::IsSettledAtZero() const { CHECK")
r("g_settled = 1; Go(3); ORDER(\"Cgs\"); CHECK(State() == 4); g_settled = 0;","g_settled = true; Go(3); ORDER(\"Cgs\"); CHECK(State() == 4); g_settled = false;")
r("long CInstanceStartMailbox::GetCount() { CHECK","long CInstanceStartMailbox::GetCount() { Throw(); CHECK")
r('''.\\\\\\\\CInstance.cpp(202) : EMEM\\\\n") && !streamer);\n''','''.\\\\\\\\CInstance.cpp(202) : EMEM\\\\n") && !streamer);\n    THROWS(Go(1)); CHECK(State() == 1);\n''')
# 00c168b0
i=t.index("t('00c168b0',"); j=t.index("t('00c44a90',"); t=t[:i]+"""t('00c168b0','both words are zero before the text is assigned, the argument is the text, the object comes back','#include <new>\\n'+'''static const void* g_to; static const void* g_from; static long g_seen[2]; void PKCWideString::Assign(const unsigned short* text) { g_to = this; g_from = text; memcpy(g_seen, this, 8); Step("a"); }
template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { Step("x"); }
INT_MAIN
    long raw[3] = { 7, 7, 7 }; static const unsigned short text[] = { 'a', 0 }; PKCWideString* s = new (raw) PKCWideString(text);
    CHECK((void*)s == raw && g_to == raw && g_from == text); CHECK(g_seen[0] == 0 && g_seen[1] == 0); ORDER("a"); CHECK(raw[0] == 0 && raw[1] == 0 && raw[2] == 7);
''','#define FABLE_RETAIL_PKCWIDESTRING_TEXT_CTOR\\n'+WS.replace('#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL\\n','')+WI)
"""+t[j:]
# 00c169d0
r("void* __cdecl operator new(unsigned int size) { g_size = size; if (g_fail)","void* __cdecl operator new(unsigned int size) { Throw(); g_size = size; if (g_fail)")
r("g_breaks = 0; g_pfnAssertHook = 0; a->Resize(1); CHECK(g_hooks == 1 && g_breaks == 1);\n''',WS+WI)\nt('00c16b10'","g_breaks = 0; g_pfnAssertHook = 0; a->Resize(1); CHECK(g_hooks == 1 && g_breaks == 1); raw[0] = raw[1] = 0; THROWS(a->Resize(2)); CHECK(g_freed == 2 && g_hooks == 1 && raw[0] == 0);\n''',WS+WI)\nt('00c16b10'")
# 00c2d260
i=t.index("t('00c2d260',"); j=t.index("t('00c2d520',"); t=t[:i]+"""t('00c2d260','the instance with the index is set up with file manager, name, seek words, reader parameters, gain and time, each in its place','''class PKCFileManager; struct PKCBufferedReaderParams; struct SThemeRequest; class CInstance { public: void Setup(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float); };
struct CInstanceManager { void UseInstance(unsigned int index, const SThemeRequest* request); };
static const void* g_name; static unsigned short g_t[2]; static long g_a[9]; PKCWideString::operator const unsigned short*() const { g_name = this; return g_t; }
void CInstance::Setup(PKCFileManager* a, const unsigned short* b, long c, float d, long e, const PKCBufferedReaderParams& f, float g, float h) { long v[9] = { (long)this, (long)a, (long)b, c, *(long*)&d, e, (long)&f, *(long*)&g, *(long*)&h }; memcpy(g_a, v, sizeof v); }
INT_MAIN
    static long m[0x340 / 4]; m[0x31c / 4] = 77; union { long w[7]; float f[7]; } q; q.f[0] = 1.5f; q.w[1] = 11; q.w[2] = 12; q.w[3] = 13; q.f[4] = -2.5f; q.w[5] = 15; q.f[6] = 0.75f;
    for (int i = 0; i < 2; ++i) { ((CInstanceManager*)m)->UseInstance(i, (const SThemeRequest*)&q); long want[9] = { (long)m + 0x18 + i * 0x180, 77, (long)g_t, 13, q.w[4], 15, (long)m, q.w[6], q.w[0] }; CHECK(!memcmp(g_a, want, sizeof want)); CHECK(g_name == q.w + 1); }
''',WS+WI)
"""+t[j:]
# 00c2d5e0
r("void UseInstance(unsigned int index, SThemeRequest* request); void Assign","void UseInstance(unsigned int index, const SThemeRequest* request); void Assign")
r("void CInstanceManager::UseInstance(unsigned int index, SThemeRequest* request) { g_started","void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) { g_started")
r("void CInstanceManager::FadeOutAll(float time) { CHECK(this","void CInstanceManager::FadeOutAll(float time) { Throw(); CHECK(this")
r("W(g_m, 0x338) == 16); CHECK(!g_hooks && !g_breaks);\n","W(g_m, 0x338) == 16); CHECK(!g_hooks && !g_breaks); THROWS(m->Assign(1.0f, r)); CHECK(!g_freed);\n")
# 00c38cd0
r("class CInstanceManager; class CInstance { public: void Setup(long, const char*, long, long, long, CInstanceManager*, long, long); };\nstatic long g_raw","class CInstance { public: void Setup(PKCFileManager*, const unsigned short*, long, float, long, const PKCBufferedReaderParams&, float, float); };\nstatic long g_raw")
r("((CInstance*)g_raw)->Setup(1, (const char*)2, 3, 0x40000000, 5, (CInstanceManager*)6, *(long*)&lo, *(long*)&hi);","((CInstance*)g_raw)->Setup((PKCFileManager*)1, (const unsigned short*)2, 3, 2.0f, 5, *(const PKCBufferedReaderParams*)6, lo, hi);")
# open arguments: both members are the compiler's, so the tests declare them on a class of their own
i=t.index("t('00c48d90',"); j=t.index("t('00c48f30',"); t=t[:i]+"""OA='struct SOpenArgs { long word[7]; SOpenArgs(); SOpenArgs(const SOpenArgs& other); };   // declared here: with the shared header the test would write both constructors itself\\n'
t('00c48d90','three zero words and an empty name; file manager and reply stay as they were','#include <new>\\n'+AC+OA+'''INT_MAIN
    long raw[7]; memset(raw, 0x55, sizeof raw); new (raw) SOpenArgs; ORDER("c"); CHECK(g_made == raw + 4); CHECK(raw[0] == 0x55555555 && !raw[1] && !raw[2] && !raw[3] && raw[4] == 0x111 && raw[5] == 0x222 && raw[6] == 0x55555555);
''',WS+WI)
"""+t[j:]
r("AD.replace('#define FABLE_RETAIL_SOPENARGS_CTOR_DECL\\n','')+AI","AD+AI")
r("template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { }\\n'+DS+'''INT_MAIN\n    long raw[7], other[7]","template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Step(\"c\"); } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString& PKCWideString::operator=(const PKCWideString&) { Step(\"=\"); return *this; }\\n'+OA+'''INT_MAIN\n    long raw[7], other[7]")
r("'#define FABLE_RETAIL_SOPENARGS_CTOR_DECL\\n#define FABLE_RETAIL_SOPENARGS_COPY_DECL\\n'+AI)","WS.replace('#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS\\n','')+WI)")
r(" SOpenArgs::SOpenArgs() { }\\n'","\\n'",2)
# requests: the array constructor is the first call
r("template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = 0; Count = 0; Step(\"c\"); } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } static const void* g_dead;","template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Throw(); Data = 0; Count = 0; Step(\"c\"); } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } static const void* g_dead;")
r('''(char*)g_msg + 0x14); %s\\n'%(call,o,chk)''','''(char*)g_msg + 0x14); %s\\n    THROWS(%s);\\n'%(call,o,chk,call[call.index('d->'):-1])''')
# mailbox
r("PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { g_sec","PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { Throw(); g_sec")
r("void PKCSemaphore::Wait() { g_sem = this; Step(\"w\"); }","void PKCSemaphore::Wait() { Throw(); g_sem = this; Step(\"w\"); }")
r("{ SDecoderMessage m = box->Receive(); } CHECK(g_hooks == 1 && g_breaks == 1);\n","{ SDecoderMessage m = box->Receive(); } CHECK(g_hooks == 1 && g_breaks == 1); THROWS(box->Receive());\n")
r("== 1); ORDER(\"(f)\"); CHECK(!q.pushed);\n","== 1); ORDER(\"(f)\"); CHECK(!q.pushed); THROWS(box->Send((const SDecoderMessage*)0x1234));\n")
r("PKCCriticalSection::PKCCriticalSection() { g_a[0] = this;","PKCCriticalSection::PKCCriticalSection() { Throw(); g_a[0] = this;")
r("g_c[0] == 0 && g_c[1] == 8 && raw[0] == 0x55555555);\n","g_c[0] == 0 && g_c[1] == 8 && raw[0] == 0x55555555); THROWS(new (raw) PKCMailbox<SDecoderMessage>((PKCQueue<SDecoderMessage>*)0x1234, 8));\n")
r("PKCStaticQueue<SDecoderMessage>::PKCStaticQueue(long c) { g_a[4] = this;","PKCStaticQueue<SDecoderMessage>::PKCStaticQueue(long c) { Throw(); g_a[4] = this;")
r("(void**)raw[0]; run(w); CHECK(g_runs == 1);\n" if "(void**)raw[0]; run(w)" in t else "raw[0]; run(w); CHECK(g_runs == 1);\n","raw[0]; run(w); CHECK(g_runs == 1); THROWS(new (raw) CASyncDecoderWorker);\n")
r("CASyncDecoderWorker::CASyncDecoderWorker() : m_queue(1), m_requests(0, 1) { g_w","CASyncDecoderWorker::CASyncDecoderWorker() : m_queue(1), m_requests(0, 1) { Throw(); g_w")
r("    long raw[15]; memset(raw, 0x55, sizeof raw); void* p = new (raw) CASyncDecoder;","    long raw[16]; memset(raw, 0x55, sizeof raw); void* p = new (raw) CASyncDecoder;")
r("&& !g_breaks); CHECK(raw[0] == 0x55555555);\n    g_fail = 1;","&& !g_breaks); CHECK(raw[0] == 0x55555555); CHECK(raw[15] == 0x55555555);   // the word behind the object\n    g_fail = 1;")
r(".\\\\\\\\CASyncDecoder.cpp(193) : EMEM\\\\n\"));\n",".\\\\\\\\CASyncDecoder.cpp(193) : EMEM\\\\n\")); THROWS(new (raw) CASyncDecoder);\n")
r("void* __cdecl operator new[](unsigned int size) { g_size","void* __cdecl operator new[](unsigned int size) { Throw(); g_size")
r("ORDER(\"\"); CHECK(raw[1] == 5 && !raw[2]);\n","ORDER(\"\"); CHECK(raw[1] == 5 && !raw[2]); THROWS(new (raw) PKCStaticQueue<SDecoderMessage>(3));\n")
r("PKCStaticQueue<SDecoderMessage>::OldestIndex() { CHECK(!g_old);","PKCStaticQueue<SDecoderMessage>::OldestIndex() { Throw(); CHECK(!g_old);")
i=t.index("t('00c48e00',"); j=t.index("t('00c2d420',"); s=t[i:j]
def q(a,b):
    global s
    assert s.count(a)==1,(a,s.count(a)); s=s.replace(a,b)
q("static const void* g_from; SOpenArgs::SOpenArgs(const SOpenArgs& other) { g_from = &other; long* w = (long*)this; for (int i = 0; i < 7; ++i) w[i] = 500 + i; Step(\"a\"); } PKCWideString::PKCWideString(const PKCWideString&) { }\nstruct FMsg { long w[16]; };\n",
  "static const void* g_from; static const void* g_to; PKCWideString::PKCWideString(const PKCWideString& other) { g_from = &other; g_to = this; Data = (unsigned short*)0x111; Count = 0x222; Step(\"n\"); }\n")
q("CHECK(w[i] == (i < 8 ? 499 + i : 1032 + i)); }","CHECK(w[i] == (i == 5 ? 0x111 : i == 6 ? 0x222 : 1032 + i)); CHECK(g_to == w + 5); }")
q('!strncmp(g_log, "oa", 2)','!strncmp(g_log, "on", 2)'); q("g_from == slots + 33","g_from == slots + 37")
q("(67) : Nothing in this queue - you should have checked first!\\\\n\"));\n","(67) : Nothing in this queue - you should have checked first!\\\\n\")); THROWS(Q(4, slots, 2, 0)->PKCStaticQueue<SDecoderMessage>::Pop()); CHECK(g_hooks == 1);\n")
q("'#define FABLE_RETAIL_SOPENARGS_COPY_DECL\\n#define","'#define"); t=t[:i]+s+t[j:]
# run
r("template<> SDecoderMessage PKCMailbox<SDecoderMessage>::Receive()\n{\n    CHECK","template<> SDecoderMessage PKCMailbox<SDecoderMessage>::Receive()\n{\n    Throw(); CHECK")
r("::Run(); ORDER(\"E\"); CHECK(g_step == 10);\n","::Run(); ORDER(\"E\"); CHECK(g_step == 10); THROWS(((CASyncDecoderWorker*)g_who)->CASyncDecoderWorker::Run()); CHECK(g_step == 10);\n")
# 00c46f40 / 00c44a90: the shared class is a class
r("struct CSoundAtmosChannel { float GetGain() const; };","class CSoundAtmosChannel { public: float GetGain() const; };",3)
r("class CSoundAtmosChannel { public: float GetGain() const; }; struct CAmbientSource {","class CSoundAtmosChannel { public: float GetGain() const; }; class CAmbientSource { public:")
# pass words of a propagated name
r("        if w and w not in","        if r in ('00c38a20',): w=''   # AddTrigger_PASS goes: CATALOG_EDITS.tsv (names6.py)\n        if w and w not in")
open(p,'w').write(t)
