// Behaviour test of 0x009FF8D0, CGraphicInfo::GetFrame, run on the row's own object.
// Expected from the code of Fable.exe, for every combination of flags, levels and states. A loaded frame is touched unless flag 8 is set: once in each frame of the bank, or when a level is asked
// for that is not coarser than the touched one; the managed texture and, when the level is loaded, the frame data go to the end of their list, each once per frame of the list. A finer level
// than the loaded one starts loading; the frame is still handed out unless flag 16 is set and a file is being read. Without a loaded frame loading starts; without frame data they are made first,
// unless flag 4 is set. Then only flag 1 and a forced load give a frame. The frame that is handed out shares the data, and the old data of the target lose one reference; the last one deletes them, as Release does.
#include <cstdio>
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
#pragma comment(linker, "/alternatename:?Uninitialise@CGraphicFrameData@@QAEXXZ=@StubUninitialise@4")
static void Make(int i, unsigned long references, unsigned char flags, bool block, unsigned long count)
{
    memset(&g_data[i], 0x5A, sizeof(FrameData)); g_data[i].References = references; g_data[i].Flags = flags; g_data[i].Texture = block ? &g_textures[i] : 0; g_data[i].Info = block ? &g_blocks[i] : 0;
    g_blocks[i].Count = count; g_blocks[i].Destroy = Destroy; g_blocks[i].Texture = &g_textures[i]; g_log[0] = 0;
}
static void Fail(const char* what) { ++g_fails; printf("%s: log %s, references %lu %lu, blocks %lu %lu\n", what, g_log, g_data[0].References, g_data[1].References, g_blocks[0].Count, g_blocks[1].Count); }
static void Want(const char* what, const char* log, unsigned long references, unsigned long count) { if (strcmp(g_log, log) || g_data[0].References != references || g_blocks[0].Count != count) Fail(what); }
struct Resource { void** Table; unsigned long Count; struct List* Owner; Resource* Previous; Resource* Next; unsigned long Size; unsigned long LastUsed; };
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
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@AAEXXZ=@StubRemove@4")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@AAEXPAV1@0@Z=@StubInsert@16")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z=@StubForced@12")
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=@StubMake@12")
#pragma comment(linker, "/alternatename:?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z=@StubBegin@16")
extern "C" bool __fastcall Function(Graphic* graphic, int, FrameData** frame, unsigned long index, unsigned long level, unsigned long flags);
#pragma comment(linker, "/alternatename:@Function@24=?GetFrame@CGraphicInfo@@QBE_NAAVCGraphicFrame@@KKK@Z")
static char g_want[400]; static void W(const char* text) { strcat(g_want, text); }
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
    char* stack = (char*)_alloca(16); bool got = Function(&g_graphic, 0, &frames[1], 1, level, flags); if (stack - (char*)_alloca(16) != 16) Fail("the stack moved");
    if (got != want || strcmp(g_log, g_want) || frames[0] != &g_data[1] || frames[2] != &g_data[1] || frames[1] != (want ? shared : before) || g_data[1].References != shares) Fail("result");
    if (g_data[0].References != (unsigned long)((s.target == 5 ? 2 : 1) - (want && before == &g_data[0])) || g_blocks[0].Count != (unsigned long)((s.target == 3 ? 2 : 1) - (want && (s.target == 1 || s.target == 3)))) Fail("old data of the target");
    if (g_infos[1].Data != (s.data || (flags & 4) ? s.data ? &g_old : 0 : &g_new) || g_infos[0].Data || g_infos[2].Data || g_old.Base.Count != 2 || g_old.Current != s.current || g_old.Loading != 7) Fail("frame data");
    for (int b = 0; b < 32; ++b) if (g_graphic.Header[b]) { Fail("header of the graphic"); break; }   // never written
    if (g_old.TouchedFrame != (unsigned long)(touch ? 33 : s.seen ? 33 : 32) || g_old.Touched != (touch && (unsigned long)(long)(signed char)s.touched > level ? (signed char)level : (signed char)s.touched)) Fail("touched");
    if (g_texture.LastUsed != (unsigned long)(touch && s.texture == 2 ? 70 : s.texture == 3 ? 70 : 69)) Fail("texture, last used");
    if (g_old.Base.LastUsed != (unsigned long)(touch && s.resource == 1 && level <= (unsigned long)(long)(signed char)s.current ? 70 : s.resource == 2 ? 70 : 69)) Fail("frame data, last used");
    if (g_fails != fails) printf("  want %d %s; data %d target %d current %d touched %d file %d forced %d when %d texture %d resource %d seen %d level %lu flags %lu\n", want, g_want, s.data, s.target, s.current, s.touched, s.file, s.forced, s.when, s.texture, s.resource, s.seen, level, flags);
}
int main()
{
    static const int currents[4] = { -1, 0, 1, 2 }, toucheds[3] = { -1, 1, 3 };
    for (unsigned long flags = 0; flags < 32 && g_fails < 20; ++flags) for (unsigned long level = 0; level < 4; ++level) for (int c = 0; c < 4; ++c) for (int n = 0; n < 24; ++n) for (int t = 0; t < 3; ++t) {
        State s; s.data = 2; s.target = (n + 2 * t + c) % 6; s.current = currents[c]; s.touched = toucheds[t]; s.file = n & 1; s.forced = (n >> 1) % 3; s.when = n % 3; s.texture = n % 4; s.resource = (n / 4) % 3; s.seen = (n / 12) & 1; Case(s, level, flags);
        if (c == 0) { s.data = 1; s.target = (n / 3 + t) % 6; s.forced = (n + t) % 3; Case(s, level, flags); s.data = 0; Case(s, level, flags); }
    }
    if (g_cases != 32 * 4 * (4 + 2) * 24 * 3) Fail("number of cases");
    printf(g_fails ? "009ff8d0_TEST FAIL\n" : "009ff8d0_TEST PASS\n"); return g_fails ? 1 : 0;
}
