"""t12C.py : tests of part 12C. Seven rows whose text was changed by hand run on the row's own object; 00c49820 is HEAD's test (it holds the row's own source) with the callee's name of today. Writes w/12C/rebuild/tests/.."""
import sys,os
src=open(os.environ['S']+'/keep/ED6/e/t12A.py').read(); exec(src[:src.index("for a in ('006ddcd0'")].replace("P='w/12A'","P='w/12C'"))
re_('00c49820',('AudioObject_Play(','CODA_SourceCreateQueue(',1))
EHS=('___CxxFrameHandler','__except_list','__fltused')
S_={'??1CString@@QAE@XZ':'@StringGone@4','??6CString@@QAIAAV0@PBD@Z':'@AddText@8','??6CString@@QAIAAV0@J@Z':'@AddLong@8','?_afxPchNil@@3PADA':'_g_nil','?g_pfnAssertHook@@3P6IXPBD@ZA':'_g_hook','??0CDebugBreak@@QAE@XZ':'@Break@4'}
WANT='#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\\n", __LINE__, #x); } } while (0)\nstatic int g_bad;\n'
LOG='''static char g_none[1], g_line[512], g_said[512]; static int g_gone, g_breaks, g_hooks;
struct Str { char* text; };
extern "C" {
char* g_nil = g_none;
Str* __fastcall AddText(Str* s, const char* t) { if (s->text == g_none) { g_line[0] = 0; s->text = g_line; } WANT(s->text == g_line); strcat(g_line, t); return s; }
Str* __fastcall AddLong(Str* s, long v) { sprintf(g_line + strlen(g_line), "%ld", v); return s; }
void __fastcall StringGone(Str* s) { WANT(s->text == g_line); ++g_gone; }
void __fastcall Hook(const char* t) { WANT(g_gone == g_hooks); ++g_hooks; strcat(g_said, t); }      // the line is written while its string lives
void (__fastcall* g_hook)(const char*) = Hook;
void* __fastcall Break(void* s) { WANT(g_gone == g_hooks || g_hook == 0); ++g_breaks; return s; }
}
static void Clear() { g_said[0] = 0; g_gone = g_breaks = g_hooks = 0; g_hook = Hook; }
'''
def END(a): return '    printf(g_bad ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n");\n    return g_bad ? 1 : 0;\n}\n'%(a,a)
def T(a,name,say,row,OWN,body,crt=()): own(a,row,OWN,'// Behaviour test for 0x%s %s: links the row\'s object. %s\n'%(a.upper(),name,say)+'#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n@@LINKS@@\n'+WANT+body+END(a),crt=EHS+tuple(crt))

T('00c31560','CDriverRecordMap::CreateEntry','A record of 0x30 bytes is made from the number and added through slot 9; without memory the line is written and the null record is added.',
 '@CreateRow@12=?CreateEntry@CDriverRecordMap@@QAEPAUSDriverRecord@@PBK@Z',dict(S_,**{'??0SDriverRecord@@QAE@K@Z':'@Make@12'}),LOG+'''struct Map { void** vft; };
extern "C" void* __fastcall CreateRow(Map* self, int, const unsigned long* number);
static char g_record[0x40]; static bool g_full; static int g_made, g_added; static void* g_got; static Map g_map; static void* g_table[20];
void* __cdecl operator new(size_t size) { WANT(size == 0x30); return g_full ? 0 : g_record; }
void __cdecl operator delete(void*) { WANT(!"nothing is freed"); }
extern "C" void* __fastcall Make(void* self, int, unsigned long number) { WANT(self == g_record && number == 77 && g_added == 0); ++g_made; return self; }
static long __fastcall Add(Map* self, int, void* record) { WANT(self == &g_map); ++g_added; g_got = record; return 5; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
int main()
{
    unsigned long number = 77;
    for (int i = 0; i < 20; ++i) g_table[i] = (void*)NotASlot;
    g_table[9] = (void*)Add; g_map.vft = g_table;
    WANT(CreateRow(&g_map, 0, &number) == g_record); WANT(g_made == 1 && g_added == 1 && g_got == g_record && g_breaks == 0 && g_hooks == 0 && g_gone == 0);
    g_full = true; g_added = 0;
    WANT(CreateRow(&g_map, 0, &number) == 0); WANT(g_made == 1 && g_added == 1 && g_got == 0 && g_breaks == 1 && g_gone == 1);
    WANT(strcmp(g_said, "d:\\\\dev\\\\audio\\\\ver_fable_1.5_b\\\\libpk\\\\PKCAutoMap.h(40) : EMEM\\n") == 0);
    Clear(); g_hook = 0; g_added = 0;                    // no hook: nothing is written, the rest stays
    WANT(CreateRow(&g_map, 0, &number) == 0); WANT(g_added == 1 && g_breaks == 1 && g_gone == 1 && g_said[0] == 0);
''',crt=('??2@YAPAXI@Z','??3@YAXPAX@Z'))

T('00c31660','CSampleTableReader_012b4d40::OnRecord','The entry of the name is found through slot 17 or made, its array takes the new count and the values.',
 '@RecordRow@24=?OnRecord@CSampleTableReader_012b4d40@@UAEXPAXPBDKPBK@Z',{'??0CString@@QAE@PBD@Z':'@MakeString@12','??1CString@@QAE@XZ':'@StringGone@4','?CreateEntry@CAutoMapOwner_00c31710@@QAEPAUCEntry_00c31710@@PAX@Z':'@CreateEntry@12',
  '?Resize@?$PKCAutoDeleteArray@K@@QAEXK@Z':'@Resize@12','??A?$PKCAutoDeleteArray@K@@QAEAAKK@Z':'@At@12'},'''struct Str { const char* text; }; struct Array { unsigned long* data; unsigned long count; }; struct Entry { void* key; Array values; };
struct Map { void** vft; }; struct Bank { char pad[0x20]; Map samples; }; struct Reader { void* vft; Bank* bank; };
extern "C" void __fastcall RecordRow(Reader* self, int, void* context, const char* name, unsigned long count, const unsigned long* values);
static Bank g_bank; static Entry g_old, g_new; static unsigned long g_store[2][8]; static int g_live, g_found, g_created, g_sized; static Str* g_key; static bool g_known; static void* g_table[20];
extern "C" {
Str* __fastcall MakeString(Str* s, int, const char* text) { s->text = text; ++g_live; g_key = s; return s; }
void __fastcall StringGone(Str* s) { WANT(s == g_key && g_live == 1); --g_live; }
Entry* __fastcall CreateEntry(Map* self, int, void* key) { WANT(self == &g_bank.samples && key == g_key && g_live == 1 && g_found == 1); ++g_created; return &g_new; }
void __fastcall Resize(Array* a, int, unsigned long count) { WANT(g_live == 0 && g_sized++ == 0); a->data = a == &g_old.values ? g_store[0] : g_store[1]; a->count = count; }
unsigned long* __fastcall At(Array* a, int, unsigned long index) { WANT(index < a->count && g_sized == 1); return a->data + index; }
}
static Entry* __fastcall Find(Map* self, int, Str* key) { WANT(self == &g_bank.samples && key == g_key && g_live == 1 && strcmp(key->text, "steps") == 0); ++g_found; return g_known ? &g_old : 0; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
int main()
{
    for (int i = 0; i < 20; ++i) g_table[i] = (void*)NotASlot;
    g_table[17] = (void*)Find; g_bank.samples.vft = g_table;
    Reader reader = { 0, &g_bank }; unsigned long v[3] = { 4, 5, 6 };
    g_known = true; RecordRow(&reader, 0, 0, "steps", 3, v);
    WANT(g_found == 1 && g_created == 0 && g_old.values.count == 3 && g_store[0][0] == 4 && g_store[0][1] == 5 && g_store[0][2] == 6 && g_live == 0);
    g_known = false; g_found = g_sized = 0; RecordRow(&reader, 0, 0, "steps", 1, v + 2);
    WANT(g_found == 1 && g_created == 1 && g_new.values.count == 1 && g_store[1][0] == 6 && g_store[1][1] == 0 && g_live == 0);
    g_known = true; g_found = g_sized = 0; RecordRow(&reader, 0, 0, "steps", 0, v);
    WANT(g_old.values.count == 0 && g_sized == 1 && g_store[0][0] == 4);
''')

T('00c388a0','CInstance::CheckFrameStreamer','A missing streamer and a wrong state are each reported; the free frame comes from slot 3 only when slot 1 counts one.',
 '@CheckRow@4=?CheckFrameStreamer@CInstance@@QAEJXZ',S_,LOG+'''struct Streamer { void** vft; };
extern "C" long __fastcall CheckRow(void* self);
static long g_state[0x200 / 4]; static Streamer g_streamer; static void* g_table[12]; static long g_free; static int g_frames;
static long __fastcall FreeCount(Streamer* s) { WANT(s == &g_streamer); return g_free; }
static void* __fastcall Frame(Streamer* s) { WANT(s == &g_streamer); ++g_frames; return &g_free; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
struct Swap { void* __fastcall operator()(void*); };
extern "C" void __fastcall LateStreamer(const char* t) { Hook(t); *(Streamer**)((char*)g_state + 0x16c) = &g_streamer; }      // the row reads the member again after the report
int main()
{
    for (int i = 0; i < 12; ++i) g_table[i] = (void*)NotASlot;
    g_table[1] = (void*)FreeCount; g_table[3] = (void*)Frame; g_streamer.vft = g_table;
    long& state = g_state[0xf8 / 4]; Streamer*& streamer = *(Streamer**)((char*)g_state + 0x16c);
    state = 2; streamer = &g_streamer; g_free = 2;
    WANT(CheckRow(g_state) == (long)&g_free && g_frames == 1 && g_hooks == 0 && g_breaks == 0);
    g_free = 0; WANT(CheckRow(g_state) == 0 && g_frames == 1 && g_hooks == 0);
    state = 3; g_free = 1; WANT(CheckRow(g_state) == (long)&g_free && g_frames == 2 && g_hooks == 1 && g_breaks == 1 && g_gone == 1);
    WANT(strcmp(g_said, ".\\\\CInstance.cpp(9) : ESTATE\\n") == 0);
    Clear(); streamer = 0; g_hook = LateStreamer; WANT(CheckRow(g_state) == (long)&g_free && g_hooks == 2 && g_breaks == 2 && g_gone == 2);
    WANT(strcmp(g_said, ".\\\\CInstance.cpp(8) : Null frame streamer\\n.\\\\CInstance.cpp(9) : ESTATE\\n") == 0);
    Clear(); g_hook = 0; WANT(CheckRow(g_state) == (long)&g_free && g_breaks == 1 && g_gone == 1 && g_said[0] == 0);
'''.replace('struct Swap { void* __fastcall operator()(void*); };\n',''))

T('00c39af0','CInstanceStopMailbox::GetCount','The count comes from slot 2 of the queue at +0x18 while the section of the mailbox is held.',
 '@CountRow@4=?GetCount@CInstanceStopMailbox@@QAEJXZ',{'??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z':'@Enter@12','??1PKCProtectionInstance@@QAE@XZ':'@Leave@4'},'''struct Queue { void** vft; }; struct Box { char section[0x18]; Queue* queue; char rest[16]; };
extern "C" long __fastcall CountRow(Box* self);
static Box g_box; static Queue g_queue; static void* g_table[8]; static int g_held, g_entered; static void* g_lock;
extern "C" {
void* __fastcall Enter(void* lock, int, void* section) { WANT(section == &g_box && g_held == 0); ++g_held; ++g_entered; g_lock = lock; return lock; }
void __fastcall Leave(void* lock) { WANT(lock == g_lock && g_held == 1); --g_held; }
}
static long __fastcall Count(Queue* q) { WANT(q == &g_queue && g_held == 1); return 7; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
int main()
{
    for (int i = 0; i < 8; ++i) g_table[i] = (void*)NotASlot;
    g_table[2] = (void*)Count; g_queue.vft = g_table; g_box.queue = &g_queue;
    WANT(CountRow(&g_box) == 7); WANT(g_held == 0 && g_entered == 1);
''')

T('00c3baa0','SDriverRecord::SDriverRecord','The number is kept, the name is the shared empty text, all other fields are zero, no byte after the record changes.',
 '@MakeRow@12=??0SDriverRecord@@QAE@K@Z',{'?_afxPchNil@@3PADA':'_g_nil'},'''static char g_none[1]; extern "C" char* g_nil = g_none;
extern "C" void* __fastcall MakeRow(void* self, int, unsigned long number);
int main()
{
    unsigned long raw[16]; memset(raw, 0xee, sizeof raw);
    WANT(MakeRow(raw, 0, 0x12345678) == raw); WANT(raw[0] == 0x12345678 && raw[1] == 0 && raw[2] == (unsigned long)g_none);
    for (int i = 3; i < 12; ++i) WANT(raw[i] == 0);
    for (int j = 12; j < 16; ++j) WANT(raw[j] == 0xeeeeeeee);
''')

T('00c4c1d0','CRACBuffer::CheckAlignmentOffset','The quotient by the alignment at +0x0C; a remainder is reported with both numbers.',
 '@CheckRow@12=?CheckAlignmentOffset@CRACBuffer@@QAEKK@Z',dict(S_,**{'??6CString@@QAIAAV0@K@Z':'@AddNumber@8'}),LOG+'''extern "C" unsigned long __fastcall CheckRow(void* self, int, unsigned long bytes);
extern "C" Str* __fastcall AddNumber(Str* s, unsigned long v) { sprintf(g_line + strlen(g_line), "%lu", v); return s; }
static unsigned long g_buffer[8] = { 101, 102, 103, 2048, 105, 106, 107, 108 };
int main()
{
    WANT(CheckRow(g_buffer, 0, 6144) == 3 && CheckRow(g_buffer, 0, 0) == 0 && g_hooks == 0 && g_breaks == 0 && g_gone == 0);
    WANT(CheckRow(g_buffer, 0, 0xfffff800u) == 0x1fffff && g_hooks == 0);
    WANT(CheckRow(g_buffer, 0, 0xffffffffu) == 0x1fffff && g_hooks == 1 && g_breaks == 1 && g_gone == 1);
    WANT(strcmp(g_said, ".\\\\PKRACBuffer.cpp(81) : your byte request (4294967295) was not aligned to 2048\\n") == 0);
    Clear(); g_hook = 0; WANT(CheckRow(g_buffer, 0, 2049) == 1 && g_breaks == 1 && g_gone == 1 && g_said[0] == 0);
''')

T('00c73a00','ClassifyAudioExtension','The string comes in ecx; .ogg gives 1, .wma 0 in any case of letters, everything else and short names 3, the test tone 2.',
 '@KindRow@4=?ClassifyAudioExtension@@YIJABVCString@@@Z',{'?g_ForceTestTone@@3_NA':'_g_tone','?SafeStrlen@CString@@SGHPBD@Z':'_Length@4','?Right@CString@@QBE?AV1@H@Z':'@Right@16','?CompareNoCase@CString@@QBEHPBD@Z':'@Compare@12','??1CString@@QAE@XZ':'@StringGone@4'},'''struct Str { const char* text; };
extern "C" long __fastcall KindRow(const Str* name);
static const Str* g_name; static Str* g_tail; static int g_live, g_made;
extern "C" {
bool g_tone = false;
int __stdcall Length(const char* t) { WANT(t == g_name->text); return t ? (int)strlen(t) : 0; }
Str* __fastcall Right(const Str* s, int, Str* out, int count) { WANT(s == g_name && count == 4); out->text = s->text + strlen(s->text) - count; ++g_live; ++g_made; g_tail = out; return out; }
int __fastcall Compare(const Str* s, int, const char* t) { WANT(s == g_tail && g_live == 1); return _stricmp(s->text, t); }
void __fastcall StringGone(Str* s) { WANT(s == g_tail); --g_live; }
}
static long Kind(const char* text) { Str s = { text }; g_name = &s; long k = KindRow(&s); WANT(g_live == 0); return k; }
int main()
{
    WANT(Kind("song.ogg") == 1 && Kind("SONG.OGG") == 1 && Kind(".ogg") == 1 && Kind("x.wma") == 0 && Kind("tune.mp3") == 3 && Kind("song.ogg.bak") == 3 && g_made == 6);
    WANT(Kind("ogg") == 3 && Kind("") == 3 && Kind(0) == 3 && g_made == 6);
    g_tone = true; WANT(Kind("song.ogg") == 2 && Kind("") == 2 && g_made == 6);
''')
T('00c59d40','CSalBaseVoice::CalcLinearDelta','The step per frame is the distance over the frames of TimeToFrames, and the whole distance for zero frames.',
 '_DeltaRow=?CalcLinearDelta@CSalBaseVoice@@KAMMMM@Z',{'?TimeToFrames@CSalBaseVoice@@KAHM@Z':'_Frames'},'''extern "C" float __cdecl DeltaRow(float from, float to, float seconds);
static float g_seconds; static int g_frames, g_calls;
extern "C" int __cdecl Frames(float seconds) { WANT(seconds == g_seconds); ++g_calls; return g_frames; }
static float Delta(float from, float to, float seconds, int frames) { g_seconds = seconds; g_frames = frames; g_calls = 0; float d = DeltaRow(from, to, seconds); WANT(g_calls == 1); return d; }
int main()
{
    WANT(Delta(0.0f, 1.0f, 3.0f, 4) == 0.25f);           // a rise over four frames
    WANT(Delta(1.0f, 0.5f, 0.75f, 8) == -0.0625f);       // a fall over eight
    WANT(Delta(0.25f, 1.0f, 5.0f, 1) == 0.75f);          // one frame
    WANT(Delta(0.25f, 1.0f, 7.0f, 0) == 0.75f);          // no frame: the whole distance
    WANT(Delta(2.0f, 2.0f, 7.0f, 0) == 0.0f && Delta(2.0f, 2.0f, 7.0f, 3) == 0.0f);
''')

T('00c59e20','CCodaVoice::UpdateEnvelopeStages','One step of the level envelope: delay, attack, hold, decay, sustain, with the stage in the bits 0x5E of the status.',
 '@StepRow@16=?UpdateEnvelopeStages@CCodaVoice@@QAE_NPBUSEnvelopeParams@@_N@Z',{'?TimeToFrames@CSalBaseVoice@@KAHM@Z':'_Frames','?CalcLinearDelta@CSalBaseVoice@@KAMMMM@Z':'_LinearDelta','?CalcExpDelta@CSalBaseVoice@@KAMMM@Z':'_ExpDelta'},'''struct Env { float delay, attack, hold, decay, sustain, release; };
struct Voice { char pad00[0x28]; unsigned int status, params; float gain, delta; int frames; char pad3c[0x1c]; };
extern "C" bool __fastcall StepRow(Voice* self, int, const Env* env, bool recompute);
static Env g_env = { 0.2f, 0.4f, 0.1f, 1.5f, 0.3f, 0.5f }; static int g_time, g_linear, g_exp;
extern "C" {
int __cdecl Frames(float seconds) { WANT(seconds == g_env.hold); ++g_time; return 1; }
float __cdecl LinearDelta(float from, float to, float seconds) { WANT(from == 0.0f && to == 1.0f && seconds == g_env.attack); ++g_linear; return 0.25f; }
float __cdecl ExpDelta(float from, float seconds) { WANT(from == 1.0f && seconds == g_env.decay); ++g_exp; return 0.5f; }
}
static Voice g_voice;
static bool Step(bool recompute) { return StepRow(&g_voice, 0, &g_env, recompute); }
static bool Is(unsigned int stage, float gain, int frames) { return g_voice.status == (0x80000021u | stage) && g_voice.gain == gain && g_voice.frames == frames; }
static bool Calls(int time, int linear, int exponential) { bool same = g_time == time && g_linear == linear && g_exp == exponential; g_time = g_linear = g_exp = 0; return same; }
int main()
{
    g_voice.status = 0x80000021u; g_voice.params = 0x1234; g_voice.frames = 2;
    WANT(!Step(false) && Is(0, 0.0f, 1)); WANT(!Step(true) && Is(0, 0.0f, 0) && Calls(0, 0, 0));       // the delay counts down
    WANT(Step(false) && Is(2, 0.25f, -1) && Calls(0, 1, 0));                                           // the attack begins in the same step
    WANT(Step(true) && Is(2, 0.5f, -1) && Calls(0, 1, 0)); WANT(Step(false) && Is(2, 0.75f, -1) && Calls(0, 0, 0));
    WANT(Step(false) && Is(4, 1.0f, 1) && Calls(1, 0, 0));                                             // full level: hold
    WANT(!Step(true) && Is(4, 1.0f, 0) && Calls(0, 0, 0));
    WANT(Step(false) && Is(8, 0.5f, -1) && Calls(0, 0, 1));                                            // the decay begins in the same step
    WANT(Step(true) && Is(8, 0.25f, -1) && Calls(0, 0, 1));
    WANT(Step(false) && Is(0x10, 0.3f, -1) && Calls(0, 0, 0));                                         // under the sustain level: it is taken
    WANT(!Step(false) && !Step(true) && Is(0x10, 0.3f, -1));
    g_env.sustain = 0.6f; WANT(!Step(false) && Is(0x10, 0.3f, -1)); WANT(Step(true) && Is(0x10, 0.6f, -1) && Calls(0, 0, 0));
    g_env.sustain = 0.5f; g_voice.status = 0x80000029u; g_voice.gain = 0.50001f; WANT(Step(false) && Is(0x10, 0.5f, -1));      // less than 1/32768 above it
    g_voice.status = 0x80000029u; g_voice.gain = 0.5625f; g_voice.delta = 0.5f; WANT(Step(false) && Is(8, 0.28125f, -1));
    g_voice.status = 0x80000061u; WANT(!Step(true) && Is(0x40, 0.28125f, -1) && Calls(0, 0, 0));       // released: nothing
    WANT(!StepRow(&g_voice, 0, 0, false) && Is(0x40, 0.28125f, -1)); WANT(StepRow(&g_voice, 0, 0, true) && Is(0x40, 1.0f, -1) && Calls(0, 0, 0));
    WANT(g_voice.params == 0x1234);
''')
print('tests 10')
