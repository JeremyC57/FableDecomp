"""tests.py : the 18 behaviour tests of C_NAMES2_1, each run on the row's own object"""
from src import LEAF
def alt(s,f): return '#pragma comment(linker, "/alternatename:%s=%s")\n'%(s,f)
FRAME='''#include <cstdio>
#include <cstring>
#include <malloc.h>
struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Texture; };
#pragma pack(push, 1)
struct FrameData { unsigned long References; void* Memory; void* Texture; Block* Info; unsigned short Sizes[5]; unsigned char Flags; };   // 0x1B bytes
#pragma pack(pop)
static int g_fails; static char g_log[400]; static int g_textures[2]; static Block g_blocks[2]; static FrameData g_data[2];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static void __fastcall Destroy(void* texture) { Log(texture == &g_textures[0] ? "d0 " : texture == &g_textures[1] ? "d1 " : "d? "); }
// the last reference goes: u = Uninitialise, d = the texture, B = its count block, F = the frame data; the number says which of the two. The data go back with both texture pointers 0.
void __cdecl operator delete(void* p)
{
    for (int i = 0; i < 2; ++i) { if (p == &g_data[i]) { Log(g_data[i].Texture || g_data[i].Info || g_data[i].Sizes[0] != 0x5A5A ? "F-wrong " : i ? "F1 " : "F0 "); return; } if (p == &g_blocks[i]) { Log(i ? "B1 " : "B0 "); return; } }
    Log("F? ");
}
extern "C" void __fastcall StubUninitialise(FrameData* data) { Log(data == &g_data[0] ? "u0 " : data == &g_data[1] ? "u1 " : "u? "); }
'''+alt('?Uninitialise@CGraphicFrameData@@QAEXXZ','@StubUninitialise@4')+'''static void Make(int i, unsigned long references, unsigned char flags, bool block, unsigned long count)
{
    memset(&g_data[i], 0x5A, sizeof(FrameData)); g_data[i].References = references; g_data[i].Flags = flags; g_data[i].Texture = block ? &g_textures[i] : 0; g_data[i].Info = block ? &g_blocks[i] : 0;
    g_blocks[i].Count = count; g_blocks[i].Destroy = Destroy; g_blocks[i].Texture = &g_textures[i]; g_log[0] = 0;
}
static void Fail(const char* what) { ++g_fails; printf("%s: log %s, references %lu %lu, blocks %lu %lu\\n", what, g_log, g_data[0].References, g_data[1].References, g_blocks[0].Count, g_blocks[1].Count); }
static void Want(const char* what, const char* log, unsigned long references, unsigned long count) { if (strcmp(g_log, log) || g_data[0].References != references || g_blocks[0].Count != count) Fail(what); }
'''
UNUSED='''// The object also holds CGraphicInfoFrame::GetFrame; what it calls is not reached here.
extern "C" void __cdecl NotReached() { Log("not reached "); }
'''+''.join(alt(s,'_NotReached') for s in ('?ListRemove@CResource@@AAEXXZ','?ListInsert@CResource@@AAEXPAV1@0@Z','?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z','??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z','?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z'))
def end(a): return '''    printf(g_fails ? "%s_TEST FAIL\\n" : "%s_TEST PASS\\n"); return g_fails ? 1 : 0;
}
'''%(a,a)
def top(a,what,exp): return '// Behaviour test of 0x%s, %s, run on the row\'s own object.\n'%(a.upper(),what)+''.join('// %s\n'%l for l in exp.strip().split('\n'))
SEVEN='''    Make(0, 3, 0x10, true, 1); Run("three references, first", "", 2, 1); Run("second", "", 1, 1); Run("last", "u0 d0 B0 F0 ", 0, 0);
    Make(0, 1, 0x10, true, 2); Run("texture held by another", "u0 F0 ", 0, 1);
    Make(0, 1, 0x10, false, 5); Run("no texture", "u0 F0 ", 0, 5);
    Make(0, 1, 0xEF, true, 1); Run("every other flag, not initialised", "d0 B0 F0 ", 0, 0);
    Make(0, 1, 0, false, 5); Run("nothing to undo", "F0 ", 0, 5);
'''
LEVEL='    char* level = (char*)_alloca(16); %s if (level - (char*)_alloca(16) != 16) Fail("the stack moved");\n'
def forget(a,what,unit):
    return top(a,what,'''Expected from the code of Fable.exe: one reference goes. The last one runs Uninitialise when the bit IsInitialised is set, lets the texture go (count down; at zero its destroy function,
then the block is freed) and frees the data. The pointer of the frame becomes 0 after that, also when others hold the data; its neighbours stay. A frame without data stays as it is.''')+FRAME+(UNUSED if unit else '')+'''extern "C" void __fastcall Function(FrameData** frame);
'''+alt('@Function@4',LEAF[a])+'''static void Run(const char* what, const char* log, unsigned long references, unsigned long count)
{
    FrameData* frames[3] = { &g_data[1], &g_data[0], &g_data[1] }; g_log[0] = 0; g_data[1].References = 9;
'''+LEVEL%'Function(&frames[1]);'+'''    Want(what, log, references, count); if (frames[0] != &g_data[1] || frames[1] != 0 || frames[2] != &g_data[1] || g_data[1].References != 9) Fail(what);
}
int main()
{
'''+SEVEN+'''    FrameData* none = 0; Make(0, 4, 0x10, true, 1); Function(&none); Want("no data", "", 4, 1); if (none) Fail("no data, pointer");
'''+end(a)
INFO='''struct Resource { void** Table; unsigned long Count; struct List* Owner; Resource* Previous; Resource* Next; unsigned long Size; unsigned long LastUsed; };
struct List { unsigned long First; Resource Head; unsigned long Number; long Used, Limit; unsigned long CurrentFrame; };
struct Loaded                                     // CGraphicInfoFrame::CFrameData, 0x44 bytes
{
    Resource Base; FrameData* Frame; unsigned long Table1; Resource* Texture; unsigned long Table2; Resource* LoadingTexture; void* File; void* FileInfo;
    signed char Current, Loading, Touched, Pad; unsigned long TouchedFrame; const void* Info;
};
struct Graphic { unsigned char Header[0x20]; unsigned char* Bank; long Index; struct InfoFrame* Frames; };
struct InfoFrame { void* Table; unsigned short Number; signed char Small; Loaded* Data; Graphic* Owner; };
static List g_list; static Resource g_texture; static Loaded g_old, g_new; static unsigned char g_bank[0x198]; static Graphic g_graphic; static InfoFrame g_infos[3]; static bool g_forced, g_empty; static int g_when;
static void Logn(const char* text, unsigned long a, unsigned long b) { char s[60]; sprintf(s, "%s%lu/%lu ", text, a, b); Log(s); }
static const char* Who(Resource* r) { return r == &g_texture ? "texture " : r == &g_old.Base ? "old " : r == &g_new.Base ? "new " : "? "; }
extern "C" void __fastcall StubRemove(Resource* r) { Log("remove "); Log(Who(r)); }
extern "C" void __fastcall StubInsert(Resource* r, int, Resource* previous, Resource* next) { Log(previous == g_list.Head.Previous && next == &g_list.Head ? "insert " : "insert-wrong "); Log(Who(r)); }
extern "C" void __fastcall StubBegin(Loaded* d, int, unsigned long level, unsigned long flags)
{
    Log(d == &g_old ? "old" : d == &g_new ? "new" : "?"); Logn("-load ", level, flags); if (g_when == 1) d->Frame = &g_data[1]; if (g_when == 2) d->File = &g_list;   // what loading may change is read after it
}
extern "C" void* __fastcall StubMake(Loaded* d, int, const void* info) { Log(info == &g_infos[1] ? "make " : "make-wrong "); return d; }
extern "C" bool __fastcall StubForced(InfoFrame* info, int, unsigned long flags) { Log(info == &g_infos[1] ? "forced" : "forced-wrong"); Logn(" ", 0, flags); if (g_forced && !g_empty && info->Data) info->Data->Frame = &g_data[1]; return g_forced; }
static void __fastcall GoneResource(Resource* r) { Log("gone "); Log(Who(r)); }
static void* g_resourceTable[4] = { 0, (void*)GoneResource, 0, 0 };
void* __cdecl operator new(unsigned int size) { if (size != 0x44) Log("size-wrong "); Log("new "); return &g_new; }
'''+alt('?ListRemove@CResource@@AAEXXZ','@StubRemove@4')+alt('?ListInsert@CResource@@AAEXPAV1@0@Z','@StubInsert@16')+alt('?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z','@StubForced@12')+alt('??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z','@StubMake@12')+alt('?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z','@StubBegin@16')
def getframe(a,what,index):
    call='Function(&g_infos[1], 0, &frames[1], level, flags)' if not index else 'Function(&g_graphic, 0, &frames[1], 1, level, flags)'
    return top(a,what,'''Expected from the code of Fable.exe, for every combination of flags, levels and states. A loaded frame is touched unless flag 8 is set: once in each frame of the bank, or when a level is asked
for that is not coarser than the touched one; the managed texture and, when the level is loaded, the frame data go to the end of their list, each once per frame of the list. A finer level
than the loaded one starts loading; the frame is still handed out unless flag 16 is set and a file is being read. Without a loaded frame loading starts; without frame data they are made first,
unless flag 4 is set. Then only flag 1 and a forced load give a frame. The frame that is handed out shares the data, and the old data of the target lose one reference; the last one deletes them, as Release does.''')+FRAME+INFO+('''extern "C" bool __fastcall Function(%s, int, FrameData** frame, %sunsigned long level, unsigned long flags);
'''%('Graphic* graphic' if index else 'InfoFrame* info','unsigned long index, ' if index else ''))+alt('@Function@%d'%(24 if index else 20),LEAF[a])+'''static char g_want[400]; static void W(const char* text) { strcat(g_want, text); }
static void Wn(const char* text, unsigned long a, unsigned long b) { char s[60]; sprintf(s, "%s%lu/%lu ", text, a, b); W(s); }
struct State { int data, target, current, touched, file, forced, when, texture, resource, seen; };
static void Setup(const State& s)
{
    memset(&g_list, 0, sizeof g_list); g_list.CurrentFrame = 70; static Resource last; g_list.Head.Previous = &last; memset(&g_old, 0, sizeof g_old); memset(&g_new, 0, sizeof g_new); memset(&g_texture, 0, sizeof g_texture);
    Make(0, s.target == 5 ? 2 : 1, s.target == 3 ? 0xEF : 0x10, s.target != 4, s.target == 3 ? 2 : 1); Make(1, 4, 0x10, true, 1); g_forced = s.forced != 0; g_empty = s.forced == 2;   // 2: the forced load reports a frame, but there is none
    g_when = s.when; memset(g_bank, 0, sizeof g_bank); *(unsigned long*)(g_bank + 0x194) = 33;
    memset(g_infos, 0, sizeof g_infos); g_graphic.Bank = g_bank; g_graphic.Frames = g_infos; for (int i = 0; i < 3; ++i) g_infos[i].Owner = &g_graphic; g_infos[1].Data = s.data ? &g_old : 0;
    g_old.Base.Table = g_new.Base.Table = g_resourceTable; g_old.Base.Count = 2; g_new.Base.Count = 1; g_old.Base.Owner = s.resource ? &g_list : 0; g_old.Base.LastUsed = s.resource == 2 ? 70 : 69;
    g_old.Frame = s.data == 2 ? &g_data[1] : 0; g_old.Current = (signed char)s.current; g_old.Touched = (signed char)s.touched; g_old.TouchedFrame = s.seen ? 33 : 32; g_old.File = s.file ? &g_list : 0;
    g_old.Texture = s.texture ? &g_texture : 0; g_texture.Owner = s.texture > 1 ? &g_list : 0; g_texture.LastUsed = s.texture == 3 ? 70 : 69; g_old.Loading = 7;
}
static long g_cases;
static void Case(const State& s, unsigned long level, unsigned long flags)
{
    Setup(s); g_want[0] = 0; bool want = false; FrameData* shared = s.data == 2 ? &g_data[1] : 0; bool file = s.file != 0, done = false, touch = false; const char* d = s.data ? "old" : "new"; ++g_cases;
    if (s.data) {
        if (shared) {
            if (!(flags & 8) && (!s.seen || level <= (unsigned long)(long)(signed char)s.touched)) {
                touch = true; if (s.texture == 2) W("remove texture insert texture ");
                if (level <= (unsigned long)(long)(signed char)s.current && s.resource == 1) W("remove old insert old ");
            }
            if (level < (unsigned long)(long)(signed char)s.current) { W(d); Wn("-load ", level, flags); if (s.when == 2) file = true; if (!(flags & 16) || !file) want = done = true; }
            else want = done = true;
        }
        if (!done) { W(d); Wn("-load ", level, flags); if (s.when == 1) shared = &g_data[1]; }
    } else if (!(flags & 4)) { W("new make "); W(d); Wn("-load ", level, flags); if (s.when == 1) shared = &g_data[1]; }
    else done = true;
    if (!done && (flags & 1)) { W("forced"); Wn(" ", 0, flags); if (s.forced) { want = true; if (s.forced == 1) shared = &g_data[1]; } }
    FrameData* frames[3] = { &g_data[1], s.target == 0 ? 0 : s.target == 2 ? &g_data[1] : &g_data[0], &g_data[1] }; FrameData* before = frames[1]; unsigned long shares = 4; if (before == &g_data[1]) g_data[1].References = ++shares;
    if (want) { if (before == &g_data[0]) W(s.target == 1 ? "u0 d0 B0 F0 " : s.target == 3 ? "F0 " : s.target == 4 ? "u0 F0 " : ""); if (before == &g_data[1]) --shares; if (shared) ++shares; }
    int fails = g_fails;
    char* stack = (char*)_alloca(16); bool got = '''+call+'''; if (stack - (char*)_alloca(16) != 16) Fail("the stack moved");
    if (got != want || strcmp(g_log, g_want) || frames[0] != &g_data[1] || frames[2] != &g_data[1] || frames[1] != (want ? shared : before) || g_data[1].References != shares) Fail("result");
    if (g_data[0].References != (unsigned long)((s.target == 5 ? 2 : 1) - (want && before == &g_data[0])) || g_blocks[0].Count != (unsigned long)((s.target == 3 ? 2 : 1) - (want && (s.target == 1 || s.target == 3)))) Fail("old data of the target");
    if (g_infos[1].Data != (s.data || (flags & 4) ? s.data ? &g_old : 0 : &g_new) || g_infos[0].Data || g_infos[2].Data || g_old.Base.Count != 2 || g_old.Current != s.current || g_old.Loading != 7) Fail("frame data");
    for (int b = 0; b < 32; ++b) if (g_graphic.Header[b]) { Fail("header of the graphic"); break; }   // never written
    if (g_old.TouchedFrame != (unsigned long)(touch ? 33 : s.seen ? 33 : 32) || g_old.Touched != (touch && (unsigned long)(long)(signed char)s.touched > level ? (signed char)level : (signed char)s.touched)) Fail("touched");
    if (g_texture.LastUsed != (unsigned long)(touch && s.texture == 2 ? 70 : s.texture == 3 ? 70 : 69)) Fail("texture, last used");
    if (g_old.Base.LastUsed != (unsigned long)(touch && s.resource == 1 && level <= (unsigned long)(long)(signed char)s.current ? 70 : s.resource == 2 ? 70 : 69)) Fail("frame data, last used");
    if (g_fails != fails) printf("  want %d %s; data %d target %d current %d touched %d file %d forced %d when %d texture %d resource %d seen %d level %lu flags %lu\\n", want, g_want, s.data, s.target, s.current, s.touched, s.file, s.forced, s.when, s.texture, s.resource, s.seen, level, flags);
}
int main()
{
    static const int currents[4] = { -1, 0, 1, 2 }, toucheds[3] = { -1, 1, 3 };
    for (unsigned long flags = 0; flags < 32 && g_fails < 20; ++flags) for (unsigned long level = 0; level < 4; ++level) for (int c = 0; c < 4; ++c) for (int n = 0; n < 24; ++n) for (int t = 0; t < 3; ++t) {
        State s; s.data = 2; s.target = (n + 2 * t + c) % 6; s.current = currents[c]; s.touched = toucheds[t]; s.file = n & 1; s.forced = (n >> 1) % 3; s.when = n % 3; s.texture = n % 4; s.resource = (n / 4) % 3; s.seen = (n / 12) & 1; Case(s, level, flags);
        if (c == 0) { s.data = 1; s.target = (n / 3 + t) % 6; s.forced = (n + t) % 3; Case(s, level, flags); s.data = 0; Case(s, level, flags); }
    }
    if (g_cases != 32 * 4 * (4 + 2) * 24 * 3) Fail("number of cases");
'''+end(a)
def assign(a):
    return top(a,'CGraphicFrame::operator=','''Expected from the code of Fable.exe: the old data lose one reference (the last one deletes them, as Release does), then the frame takes the pointer of the other frame and counts up. The
other frame stays. There is no test for the same frame: with one reference the data are deleted and then shared again.''')+FRAME+UNUSED+'''extern "C" FrameData** __fastcall Function(FrameData** frame, int, FrameData* const* other);
'''+alt('@Function@12',LEAF[a])+'''static void Run(const char* what, FrameData* old, FrameData* next, const char* log, unsigned long references, unsigned long count, unsigned long shared)
{
    FrameData* frames[3] = { &g_data[1], old, &g_data[1] }; FrameData* other = next; g_log[0] = 0;
    char* level = (char*)_alloca(16); FrameData** result = Function(&frames[1], 0, &other); if (level - (char*)_alloca(16) != 16) Fail("the stack moved");
    Want(what, log, references, count); if (result != &frames[1] || frames[0] != &g_data[1] || frames[1] != next || frames[2] != &g_data[1] || other != next || g_data[1].References != shared || g_blocks[1].Count != 1) Fail(what);
}
int main()
{
    Make(1, 5, 0x10, true, 1); Make(0, 2, 0x10, true, 1); Run("one of two references", &g_data[0], &g_data[1], "", 1, 1, 6); Run("the last one", &g_data[0], &g_data[1], "u0 d0 B0 F0 ", 0, 0, 7);
    Make(0, 1, 0x10, true, 2); Run("texture held by another", &g_data[0], &g_data[1], "u0 F0 ", 0, 1, 8); Make(0, 1, 0xEF, false, 5); Run("not initialised, no texture", &g_data[0], &g_data[1], "F0 ", 0, 5, 9);
    Make(0, 1, 0x10, true, 1); Run("no new data", &g_data[0], 0, "u0 d0 B0 F0 ", 0, 0, 9); Make(0, 3, 0x10, true, 1); Run("no old data", 0, &g_data[1], "", 3, 1, 10); Run("neither", 0, 0, "", 3, 1, 10);
    FrameData* self = &g_data[0]; Make(0, 2, 0x10, true, 1); if (Function(&self, 0, &self) != &self || self != &g_data[0]) Fail("the same frame"); Want("the same frame, two references", "", 2, 1);
    Make(0, 1, 0x10, true, 1); Function(&self, 0, &self); Want("the same frame, one reference", "u0 d0 B0 F0 ", 1, 0); if (self != &g_data[0]) Fail("the same frame, pointer");
'''+end(a)
def release(a):
    return top(a,'CGraphicFrameData::Release','''Expected from the code of Fable.exe: one reference goes. The last one runs Uninitialise when the bit IsInitialised is set, lets the texture go (count down; at zero its destroy function gets
the texture and the block is freed) and frees the frame data.''')+FRAME+UNUSED+'''extern "C" void __fastcall Function(FrameData* data);
'''+alt('@Function@4',LEAF[a])+'''static void Run(const char* what, const char* log, unsigned long references, unsigned long count)
{
    g_log[0] = 0;
'''+LEVEL%'Function(&g_data[0]);'+'''    Want(what, log, references, count); if (g_data[0].Memory != (void*)0x5A5A5A5A || g_data[0].Sizes[0] != 0x5A5A || g_data[0].Sizes[4] != 0x5A5A) Fail("other members");
}
int main()
{
'''+SEVEN+end(a)
def reset(a,what):
    return top(a,what,'''Expected from the code of Fable.exe: the held definition loses one reference; at zero its slot 1 runs (Delete), while the pointer still stands. Then the pointer takes the new object,
whose count stays as it is. Without a held definition only the pointer changes.''')+'''#include <cstdio>
#include <malloc.h>
struct Def { void** Table; unsigned long Count; unsigned long Tail; };
static Def g_a, g_b; static Def* g_pointers[3]; static int g_deleted, g_fails; static bool g_bad;
static void __fastcall Wrong(Def*) { g_bad = true; }
static void __fastcall Delete(Def* d) { ++g_deleted; if (d != &g_a || d->Count != 0 || g_pointers[1] != &g_a) g_bad = true; }
static void* g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Wrong };
extern "C" void __fastcall Function(Def** pointer, int, Def* object);
'''+alt('@Function@12',LEAF[a])+'''static void Run(const char* what, Def* old, unsigned long count, Def* next, unsigned long left, int deleted)
{
    g_a.Table = g_b.Table = g_table; g_a.Count = count; g_b.Count = 7; g_a.Tail = g_b.Tail = 0x5A; g_pointers[0] = g_pointers[2] = &g_b; g_pointers[1] = old; g_deleted = 0; g_bad = false;
    char* level = (char*)_alloca(16); Function(&g_pointers[1], 0, next); if (level - (char*)_alloca(16) != 16) g_bad = true;
    if (g_bad || g_deleted != deleted || g_pointers[1] != next || g_a.Count != left || g_b.Count != 7 || g_pointers[0] != &g_b || g_pointers[2] != &g_b || g_a.Table != g_table || g_a.Tail != 0x5A) { ++g_fails; printf("%s: count %lu, deleted %d\\n", what, g_a.Count, g_deleted); }
}
int main()
{
    Run("held by others too", &g_a, 3, &g_b, 2, 0); Run("the last reference", &g_a, 1, &g_b, 0, 1); Run("nothing held", 0, 3, &g_b, 3, 0); Run("nothing new", &g_a, 2, 0, 1, 0); Run("the last, nothing new", &g_a, 1, 0, 0, 1);
    Run("neither", 0, 3, 0, 3, 0); Run("the same object", &g_a, 2, &g_a, 1, 0); Run("the same object, the last reference", &g_a, 1, &g_a, 0, 1); Run("count below zero", &g_a, 0, &g_b, 0xFFFFFFFF, 0);
'''+end(a)
def ip(a,t):
    return top(a,'CIntelligentPointer<%s>::CIntelligentPointer(CIntelligentPointer<%s>&)'%(t,t),'''Expected from the code of Fable.exe: the base constructor of the new pointer, then the vtable of this class, then the item of the source goes into the new pointer; also a null item. The
source stays. The new pointer is returned.''')+'''#include <cstdio>
#include <cstring>
#include <malloc.h>
struct Pointer { const void* Table; void* Data; };
static Pointer g_new[3], g_source; static int g_item, g_fails; static void* g_give; static char g_log[80]; extern "C" const void* const Vtable[1];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
extern "C" void* __fastcall StubBase(Pointer* p) { Log(p == &g_new[1] ? "base " : "base-wrong "); p->Table = &g_fails; p->Data = 0; return p; }
extern "C" void* __fastcall StubGet(const Pointer* p) { Log(p == &g_source ? "get " : "get-wrong "); if (g_new[1].Table != Vtable) Log("vtable-late "); return g_give; }
extern "C" void __fastcall StubSet(Pointer* p, int, void* item) { Log(p == &g_new[1] ? "set " : "set-wrong "); p->Data = item; }
extern "C" void __fastcall StubEnd(Pointer*) { Log("destructor "); }
'''+alt('??0CBaseIntelligentPointer@@QAE@XZ','@StubBase@4')+alt('?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ','@StubGet@4')+alt('?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z','@StubSet@12')+alt('??1CBaseIntelligentPointer@@UAE@XZ','@StubEnd@4')+alt('_Vtable','??_7?$CIntelligentPointer@V%s@@@@6B@'%t)+'''extern "C" void* __fastcall Function(Pointer* self, int, Pointer* source);
'''+alt('@Function@12',LEAF[a])+'''int main()
{
    for (int run = 0; run < 2; ++run) {
        memset(g_new, 0x5A, sizeof g_new); g_source.Table = &g_item; g_source.Data = &g_log; g_give = run ? 0 : &g_item; g_log[0] = 0;
        char* level = (char*)_alloca(16); void* result = Function(&g_new[1], 0, &g_source); if (level - (char*)_alloca(16) != 16) Log("stack ");
        if (strcmp(g_log, "base get set ") || result != &g_new[1] || g_new[1].Table != Vtable || g_new[1].Data != g_give || g_source.Table != &g_item || g_source.Data != &g_log || g_new[0].Data != (void*)0x5A5A5A5A || g_new[2].Table != (void*)0x5A5A5A5A) { ++g_fails; printf("run %d: %s\\n", run, g_log); }
    }
'''+end(a)
def animset(a):
    return top(a,'the constructor of CMeshBankStateBlock::CAnimationStateBlock','''Expected from the code of Fable.exe: an empty set. The header node has 20 bytes: colour red, no parent, left and right are the node itself; the count is 0 and the block has 8 bytes.''')+'''#include <cstdio>
#include <malloc.h>
#include <cstring>
struct Node { bool Black; Node* Parent; Node* Left; Node* Right; void* Value; };
extern "C" void __fastcall StubString(void*) { printf("a string is destroyed\\n"); }
'''+alt('??1CCharString@@QAE@XZ','@StubString@4')+'''extern "C" void* __fastcall Function(void* self);
'''+alt('@Function@4',LEAF[a])+'''int main()
{
    int g_fails = 0;
    for (int run = 0; run < 3; ++run) {
        unsigned long words[4]; memset(words, 0x5A, sizeof words); void* dirty = malloc(20); memset(dirty, 0xFF, 20); free(dirty);   // the node comes from a block that was in use
        char* level = (char*)_alloca(16); void* result = Function(&words[1]); if (level - (char*)_alloca(16) != 16) ++g_fails;
        Node* n = (Node*)words[1]; if (result != &words[1] || words[0] != 0x5A5A5A5A || words[2] != 0 || words[3] != 0x5A5A5A5A || _msize(n) != 20 || n->Black || n->Parent || n->Left != n || n->Right != n) { ++g_fails; printf("run %d: count %lu, size %u\\n", run, words[2], (unsigned)_msize(n)); }
        free(n);
    }
'''+end(a)
def twofree(a,what,size,names):
    return top(a,what,'''Expected from the code of Fable.exe: the block at +0x0C goes back first, then the block at +0x00; a null pointer is not given back. Nothing else is read or changed.''')+'''#include <cstdio>
#include <cstring>
#include <malloc.h>
static char g_blocks[2][16]; static char g_log[20]; static bool g_on; static int g_fails;
extern "C" void __cdecl free(void* p)   // %s
{
    if (!g_on) return; int n = (int)strlen(g_log); if (n < 18) { g_log[n] = p == g_blocks[0] ? '1' : p == g_blocks[1] ? '2' : '?'; g_log[n + 1] = 0; }
}
void __cdecl operator delete(void*) { if (g_on) ++g_fails; }
extern "C" void __fastcall Function(void* self);
'''%names+alt('@Function@4',LEAF[a])+'''int main()
{
    static const char* const want[4] = { "", "1", "2", "21" };
    for (int run = 0; run < 4; ++run) {
        unsigned long words[%d], before[%d]; memset(words, 0x5A, sizeof words); words[1] = run & 1 ? (unsigned long)g_blocks[0] : 0; words[4] = run & 2 ? (unsigned long)g_blocks[1] : 0; memcpy(before, words, sizeof words); g_log[0] = 0;
        char* level = (char*)_alloca(16); g_on = true; Function(&words[1]); g_on = false; if (level - (char*)_alloca(16) != 16) ++g_fails;
        if (strcmp(g_log, want[run]) || memcmp(words, before, sizeof words)) { ++g_fails; printf("run %%d: %%s\\n", run, g_log); }
    }
'''%(size//4+2,size//4+2)+end(a)
def setstring(a):
    return top(a,'CCharString::SetString(const char*, long)','''Expected from the code of Fable.exe: a held block loses one reference and goes back with the last one, before the new text is read. A null or an empty text leaves the string without a block. Any other
text gives a new block with one reference, made from the first characters, or from the whole text when the length is -1.''')+'''#include <cstdio>
#include <cstring>
#include <malloc.h>
#pragma pack(push, 1)
struct Data { char* Text; unsigned long Length; unsigned long Size; unsigned char Fast; long References; };   // CCharStringData, 17 bytes
#pragma pack(pop)
static Data g_pool[8]; static char g_texts[8][16]; static int g_used, g_fails; static char g_log[160];
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static const char* Number(void* p) { static char s[8]; int i = (int)((Data*)p - g_pool); sprintf(s, "%d ", i); return i >= 0 && i < 8 && &g_pool[i] == p ? s : "? "; }
void* __cdecl operator new(unsigned int size) { Log(size == 17 ? "new " : "new-wrong "); if (g_used == 8) return 0; memset(&g_pool[g_used], 0x5A, 17); return &g_pool[g_used++]; }
void __cdecl operator delete(void* p) { Log("delete "); Log(Number(p)); ((Data*)p)->Text = 0; }
void __cdecl operator delete[](void* p) { for (int i = 0; i < 8; ++i) if (p == g_texts[i]) { Log("text "); g_texts[i][0] = '!'; return; } Log("text? "); }
static void Fill(Data* d, const char* text, unsigned long n) { int i = (int)(d - g_pool); d->Text = g_texts[i]; memcpy(d->Text, text, n); d->Text[n] = 0; d->Length = n; d->Size = 16; }
// the constructors of CBasicString<char>: the whole text, or (by SetString) the first characters
extern "C" void* __fastcall StubWhole(Data* d, int, const char* text) { Log("whole "); Fill(d, text, (unsigned long)strlen(text)); return d; }
extern "C" void __fastcall StubPart(Data* d, int, const char* text, unsigned long n) { Log("part "); Fill(d, text, n); }
'''+alt('??0?$CBasicString@D@@QAE@PBD@Z','@StubWhole@12')+alt('?SetString@?$CBasicString@D@@IAEXPBDK@Z','@StubPart@16')+'''long g_strings; char g_nullText[4];
'''+alt('?NoStrings@CCharString@@1JA','?g_strings@@3JA')+alt('?NullChar@CCharString@@1DB','?g_nullText@@3PADA')+'''extern "C" void __fastcall Function(Data** self, int, const char* text, long length);
'''+alt('@Function@16',LEAF[a])+'''static void Run(const char* what, Data*& string, const char* text, long length, const char* log, const char* want)
{
    Data* words[3] = { g_pool, string, g_pool }; g_log[0] = 0;
    char* level = (char*)_alloca(16); Function(&words[1], 0, text, length); if (level - (char*)_alloca(16) != 16) Log("stack "); string = words[1];
    bool good = want ? string && string->References == 1 && !strcmp(string->Text, want) && string->Length == strlen(want) : string == 0;
    if (!good || strcmp(g_log, log) || words[0] != g_pool || words[2] != g_pool || g_strings) { ++g_fails; printf("%s: %s\\n", what, g_log); }
}
int main()
{
    Data* s = 0; Run("first text", s, "abcdef", 3, "new part ", "abc"); Run("another text", s, "xyz", 2, "text delete 0 new part ", "xy"); Data* shared = s; if (s) s->References = 3;
    Run("shared block", s, "whole", -1, "new whole ", "whole"); if (shared->References != 2 || strcmp(shared->Text, "xy")) { ++g_fails; printf("shared block: %ld\\n", shared->References); }
    Run("empty text", s, "", 5, "text delete 2 ", 0); Run("empty text again", s, "", -1, "", 0); Run("no characters", s, "abc", 0, "new part ", ""); Run("null text", s, 0, 5, "text delete 3 ", 0); Run("null text again", s, 0, -1, "", 0);
'''+end(a)
def push(a):
    return top(a,'CArray<CLipSyncPhoneme>::push_back','''Expected from the code of Fable.exe: with room the element is copied to the end; without room the block grows to twice the number (1 for an empty one), the elements are copied, the old ones
destroyed and the old block is freed. The string of an element goes through its copy constructor. An element of the array itself may be given.''')+'''#include <cstdio>
#include <cstring>
#include <malloc.h>
struct Phoneme { long* Symbol; unsigned long Id; float Weight; };
struct Array { Phoneme* First; Phoneme* Last; Phoneme* End; };
static long g_symbols[3]; static int g_fails; static long g_wrong;
extern "C" void* __fastcall StubCopy(Phoneme* self, int, const Phoneme* other) { self->Symbol = other->Symbol; if (other->Symbol < g_symbols || other->Symbol >= g_symbols + 3) ++g_wrong; else ++*other->Symbol; return self; }
extern "C" void __fastcall StubDestroy(Phoneme* self) { if (self->Symbol < g_symbols || self->Symbol >= g_symbols + 3) ++g_wrong; else --*self->Symbol; self->Symbol = 0; }
'''+alt('??0CCharString@@QAE@ABV0@@Z','@StubCopy@12')+alt('??1CCharString@@QAE@XZ','@StubDestroy@4')+'''extern "C" void __fastcall Function(Array* self, int, const Phoneme* element);
'''+alt('@Function@12',LEAF[a])+'''int main()
{
    struct { unsigned long Front; Array A; unsigned long Back; } m = { 0x5A5A5A5A, { 0, 0, 0 }, 0x5A5A5A5A }; static const int room[9] = { 1, 2, 4, 4, 8, 8, 8, 8, 16 };
    for (int i = 0; i < 9; ++i) {
        Phoneme p = { &g_symbols[i % 3], 100 + i, i * 0.5f }; bool own = i == 2 || i == 5; if (own) p = m.A.First[0]; Phoneme* block = m.A.First; bool grows = m.A.Last == m.A.End;
        char* level = (char*)_alloca(16); Function(&m.A, 0, own ? &m.A.First[0] : &p); if (level - (char*)_alloca(16) != 16) ++g_fails;
        bool good = m.A.Last - m.A.First == i + 1 && m.A.End - m.A.First == room[i] && (grows || m.A.First == block) && m.Front == 0x5A5A5A5A && m.Back == 0x5A5A5A5A && _msize(m.A.First) == room[i] * sizeof(Phoneme);
        long held[3] = { 0, 0, 0 };
        for (int k = 0; k <= i; ++k) { int from = k == 2 || k == 5 ? 0 : k; if (m.A.First[k].Symbol != &g_symbols[from % 3] || m.A.First[k].Id != (unsigned long)(100 + from) || m.A.First[k].Weight != from * 0.5f) good = false; ++held[from % 3]; }
        for (int k = 0; k < 3; ++k) if (g_symbols[k] != held[k]) good = false;
        if (!good || g_wrong) { ++g_fails; printf("element %d: %d elements, room %d, strings %ld %ld %ld, wrong %ld\\n", i, (int)(m.A.Last - m.A.First), (int)(m.A.End - m.A.First), g_symbols[0], g_symbols[1], g_symbols[2], g_wrong); }
    }
'''+end(a)
def toint(a):
    return top(a,'C2DVector::ToC2DVectorI','''Expected from the code of Fable.exe: both parts cut off towards zero, whatever the rounding mode, into the hidden result, whose address is returned. The vector stays.''')+'''#include <cstdio>
#include <cstring>
#include <float.h>
#include <malloc.h>
extern "C" long* __fastcall Function(const float* self, int, long* result);
'''+alt('@Function@12',LEAF[a])+'''int main()
{
    int g_fails = 0; static const float in[6][2] = { { 3.75f, -2.25f }, { -0.99f, 0.99f }, { 0.0f, -7.0f }, { 2000000128.0f, -2000000128.0f }, { -2.5f, 2.5f }, { 16777215.0f, 1.5f } };
    static const long out[6][2] = { { 3, -2 }, { 0, 0 }, { 0, -7 }, { 2000000128, -2000000128 }, { -2, 2 }, { 16777215, 1 } }; static const unsigned int modes[4] = { _RC_NEAR, _RC_DOWN, _RC_UP, _RC_CHOP };
    for (int run = 0; run < 24; ++run) {
        float v[4] = { 9.0f, in[run % 6][0], in[run % 6][1], 9.0f }; long r[4] = { 77, 77, 77, 77 }; _controlfp(modes[run / 6], _MCW_RC);
        char* level = (char*)_alloca(16); long* result = Function(&v[1], 0, &r[1]); if (level - (char*)_alloca(16) != 16) ++g_fails; unsigned int mode = _controlfp(0, 0) & _MCW_RC; _controlfp(_RC_NEAR, _MCW_RC);
        if (result != &r[1] || r[0] != 77 || r[1] != out[run % 6][0] || r[2] != out[run % 6][1] || r[3] != 77 || v[1] != in[run % 6][0] || v[2] != in[run % 6][1] || mode != modes[run / 6]) { ++g_fails; printf("run %d: %ld %ld\\n", run, r[1], r[2]); }
    }
'''+end(a)
def tests():
    return {'0041c090':release('0041c090'),'0041c0e0':assign('0041c0e0'),'0041c150':forget('0041c150','CGraphicFrame::ReleaseData',1),'0041c700':forget('0041c700','CGraphicFrame::~CGraphicFrame',1),'00b2eec0':forget('00b2eec0','std::_Destroy(CGraphicFrame*)',0),
    '0041c260':getframe('0041c260','CGraphicInfoFrame::GetFrame',0),'009ff8d0':getframe('009ff8d0','CGraphicInfo::GetFrame',1),'0042fc66':reset('0042fc66','CDefPointer<const CFrontEndDef>::Reset'),'00655230':reset('00655230','CDefPointer<const CMeleeCombatAbilityDef>::Reset'),
    '00cd23da':reset('00cd23da','CDefPointer<const CScriptDef>::Reset'),'006a2ba0':ip('006a2ba0','CThing'),'006d4d10':ip('006d4d10','CThingAICreature'),'00a2d050':animset('00a2d050'),'007f3de0':twofree('007f3de0','NBBBMaths::CLinearSpline::~CLinearSpline',0x18,'1 = the control points, 2 = the processed points'),
    '0090ba20':twofree('0090ba20','LHNetworkLib::DatagrammPacket::~DatagrammPacket',0x28,'1 = the data, 2 = the server name'),'009a0880':setstring('009a0880'),'00a4ab10':push('00a4ab10'),'00c46ed0':toint('00c46ed0')}
