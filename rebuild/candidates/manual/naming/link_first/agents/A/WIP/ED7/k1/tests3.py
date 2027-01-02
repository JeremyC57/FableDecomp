"""tests3.py : the new tests of 0041ac20, 0042ebb6 and 00cbeeb0"""
import glob,os
from tests import alt,end,top
SPRITE=top('0041ac20','NUISystem::CSprite::GetDataFromDef','''Expected from the code of Fable.exe: angle, width, height (cut off towards zero) and the sprite flag come from the definition; the graphic index comes from the first state of a definition
that is asked for again, or is 0 without states. With a graphic the size is taken from the bank (frame 0), its first frame is asked to load level 0 with flag 16, and the frame is
fetched with flag 1 and let go. Every counted pointer goes back: definition, bank, frame.''')+'''#include <cstdio>
#include <cstring>
#include <malloc.h>
static char g_log[600]; static int g_fails;
static void Log(const char* text) { if (strlen(g_log) + strlen(text) < sizeof g_log) strcat(g_log, text); }
static void Logn(const char* text, unsigned long a, unsigned long b) { char s[60]; sprintf(s, "%s%lu/%lu ", text, a, b); Log(s); }
struct Def { void** Table; unsigned long Count; unsigned char Pad08[0x38]; unsigned char* First; unsigned char* Last; unsigned char* End; unsigned char Pad4c[0x0c]; float Height, Width; unsigned char Pad60[0x58]; float Angle; unsigned char PadBc[0x168]; long Flag; };
struct FrameData { unsigned long References; void* Memory; void* Texture; void* Info; unsigned short Sizes[5]; unsigned char Flags; };
struct Resource { void** Table; unsigned long Count; struct List* Owner; Resource* Previous; Resource* Next; unsigned long Size; unsigned long LastUsed; };
struct List { unsigned long First; Resource Head; unsigned long Number; long Used, Limit; unsigned long CurrentFrame; };
struct Loaded { Resource Base; FrameData* Frame; unsigned long Table1; Resource* Texture; unsigned long Table2; Resource* LoadingTexture; void* File[2]; signed char Current, Loading, Touched, Pad; unsigned long TouchedFrame; const void* Info; };
struct InfoFrame { void* Table; unsigned long Number; Loaded* Data; struct Graphic* Owner; };
struct Graphic { unsigned char Header[0x20]; void* Bank; long Index; InfoFrame* Frames; };
struct Block { unsigned long Count; void (__fastcall* Destroy)(void*); void* Data; };
struct Manager { unsigned char Pad[0x10]; void* Bank; Block* Info; };
static Def g_defs[2]; static int g_asked; static unsigned char g_states[3 * 0x7c], g_other[0x7c]; static FrameData g_data; static Loaded g_old, g_new; static InfoFrame g_frames[2]; static Graphic g_graphics[3];
static unsigned char g_bank[0x30c]; static Block g_block, g_textureBlock; static List g_list; static Resource g_texture, g_last; static Manager g_manager; static int g_forced; static unsigned char g_sprite[0x190]; static unsigned long g_width, g_height;
static void __fastcall Bad(void*) { Log("wrong-slot "); }
static void** __fastcall StubDef(void* self, int, void** result) { Def* d = &g_defs[g_asked != 0]; Log(self == g_sprite + 4 ? "def " : "def-wrong "); ++g_asked; ++d->Count; *result = d; return result; }
static void __fastcall StubDelete(Def* d) { Logn("delete-def ", d == &g_defs[1], d->Count); }
static unsigned long __fastcall StubWidth(void* self, int, unsigned long graphic, unsigned long frame) { Logn(self == g_bank ? "width " : "width-wrong ", graphic, frame); return g_width; }
static unsigned long __fastcall StubHeight(void* self, int, unsigned long graphic, unsigned long frame) { Logn(self == g_bank ? "height " : "height-wrong ", graphic, frame); return g_height; }
static void __fastcall StubDestroy(void* data) { Log(data == g_bank ? "destroy-bank " : data == &g_texture ? "destroy-texture " : "destroy-wrong "); }
void* __cdecl operator new(unsigned int size) { Log(size == 0x44 ? "new " : "new-wrong "); return &g_new; }
void __cdecl operator delete(void* p) { Log(p == &g_data ? g_data.Texture || g_data.Info ? "free-data-wrong " : "free-data " : p == &g_block ? "free-block " : p == &g_textureBlock ? "free-texture-block " : "free-wrong "); }
extern "C" Manager* __fastcall StubInstance() { return &g_manager; }
extern "C" void __fastcall StubLoadInfo(InfoFrame* f, int, unsigned long level, unsigned long flags) { Logn(f == &g_frames[0] ? "ask " : "ask-wrong ", level, flags); }
extern "C" void __fastcall StubLoad(Loaded* d, int, unsigned long level, unsigned long flags) { Logn(d == &g_old ? "load-old " : d == &g_new ? "load-new " : "load-wrong ", level, flags); }
extern "C" void* __fastcall StubMake(Loaded* d, int, const void* info) { Log(info == &g_frames[0] ? "make " : "make-wrong "); return d; }
extern "C" bool __fastcall StubForced(InfoFrame* f, int, unsigned long flags) { Logn(f == &g_frames[0] ? "forced " : "forced-wrong ", 0, flags); if (g_forced & 1) f->Data->Frame = &g_data; return g_forced == 1 || g_forced == 2; }   // 3: a frame, but the load says no
extern "C" void __fastcall StubUninitialise(FrameData* d) { Log(d == &g_data ? "uninitialise " : "uninitialise-wrong "); }
static const char* Who(Resource* r) { return r == &g_texture ? "texture " : r == &g_old.Base ? "old " : "wrong "; }
extern "C" void __fastcall StubRemove(Resource* r) { Log("remove-"); Log(Who(r)); }
extern "C" void __fastcall StubInsert(Resource* r, int, Resource* previous, Resource* next) { Log(previous == &g_last && next == &g_list.Head ? "insert-" : "insert-wrong-"); Log(Who(r)); }
'''+alt('?GetInstance@CManager@NUISystem@@SIPAV12@XZ','@StubInstance@0')+alt('?BeginLoading@CGraphicInfoFrame@@QBEXKK@Z','@StubLoadInfo@16')+alt('?BeginLoading@CFrameData@CGraphicInfoFrame@@QAEXKK@Z','@StubLoad@16')+alt('??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z','@StubMake@12')+alt('?InternalGetFrameForcedLoading@CGraphicInfoFrame@@ABE_NK@Z','@StubForced@12')+alt('?Uninitialise@CGraphicFrameData@@QAEXXZ','@StubUninitialise@4')+alt('?ListRemove@CResource@@AAEXXZ','@StubRemove@4')+alt('?ListInsert@CResource@@AAEXPAV1@0@Z','@StubInsert@16')+'''extern "C" void __fastcall Function(void* sprite);
'''+alt('@Function@4','?GetDataFromDef@CSprite@NUISystem@@QAEXXZ')+'''static void* g_spriteTable[149]; static void* g_defTable[6]; static void* g_bankTable[25];
static char g_want[600]; static void W(const char* text) { strcat(g_want, text); }
static void Wn(const char* text, unsigned long a, unsigned long b) { char s[60]; sprintf(s, "%s%lu/%lu ", text, a, b); W(s); }
// loaded: 0 no frame data, 1 a loaded frame, 2 frame data without a frame. texture: 0 none, 1 in no list, 2 touched already, 3 to be
// touched. resource: 0 in no list, 1 to be touched, 2 touched already. block: references of the block of the texture; the data are not initialised when it has 2
struct State { int states; unsigned long index; int loaded, forced; unsigned long held; int counted, texture, resource, current, touched, block; };
static void Run(const State& s)
{
    int i; memset(g_sprite, 0x5A, sizeof g_sprite); *(void***)(g_sprite + 4) = g_spriteTable; memset(g_defs, 0, sizeof g_defs); g_asked = 0; g_log[0] = 0; g_forced = s.forced;
    for (i = 0; i < 149; ++i) g_spriteTable[i] = (void*)Bad; g_spriteTable[108] = (void*)StubDef; for (i = 0; i < 6; ++i) g_defTable[i] = (void*)Bad; g_defTable[1] = (void*)StubDelete;
    for (i = 0; i < 25; ++i) g_bankTable[i] = (void*)Bad; g_bankTable[21] = (void*)StubWidth; g_bankTable[22] = (void*)StubHeight;
    for (i = 0; i < 2; ++i) { g_defs[i].Table = g_defTable; g_defs[i].Count = s.held; g_defs[i].Flag = 7 + i; g_defs[i].Angle = 1.5f + i; g_defs[i].Width = 32.9f + i; g_defs[i].Height = 16.7f + i; }
    memset(g_states, 0x11, sizeof g_states); memset(g_other, 0x22, sizeof g_other); g_defs[0].First = g_defs[0].End = g_other; g_defs[0].Last = g_other + s.states * 0x7c; g_defs[1].First = g_states; g_defs[1].Last = g_states + 3 * 0x7c; *(unsigned long*)(g_states + 0x3c) = s.index;
    memset(g_bank, 0, sizeof g_bank); *(void***)g_bank = g_bankTable; *(Graphic**)(g_bank + 0x1e0) = g_graphics; *(Graphic**)(g_bank + 0x1e4) = g_graphics + 3; *(Graphic**)(g_bank + 0x1e8) = g_graphics; *(unsigned long*)(g_bank + 0x194) = 33;
    memset(g_graphics, 0, sizeof g_graphics); memset(g_frames, 0, sizeof g_frames); for (i = 0; i < 3; ++i) { g_graphics[i].Bank = g_bank; g_graphics[i].Frames = i == 2 ? g_frames : g_frames + 1; } g_frames[0].Owner = g_frames[1].Owner = &g_graphics[2];
    memset(&g_list, 0, sizeof g_list); g_list.CurrentFrame = 70; g_list.Head.Previous = &g_last; memset(&g_texture, 0, sizeof g_texture); g_texture.Owner = s.texture > 1 ? &g_list : 0; g_texture.LastUsed = s.texture == 2 ? 70 : 69;
    memset(&g_old, 0, sizeof g_old); memset(&g_new, 0, sizeof g_new); g_old.Base.Count = 1; g_old.Base.Owner = s.resource ? &g_list : 0; g_old.Base.LastUsed = s.resource == 2 ? 70 : 69; g_old.Texture = s.texture ? &g_texture : 0;
    g_old.Frame = s.loaded == 1 ? &g_data : 0; g_old.Current = (signed char)s.current; g_old.Loading = 7; g_old.Touched = (signed char)s.touched; g_frames[0].Data = s.loaded ? &g_old : 0;
    unsigned long data = s.held ? 4 : 0; memset(&g_data, 0, sizeof g_data); g_data.References = data; g_data.Flags = s.block == 2 ? 0xEF : 0x10; g_data.Texture = s.block ? &g_texture : 0; g_data.Info = s.block ? &g_textureBlock : 0;
    g_textureBlock.Count = s.block; g_textureBlock.Destroy = StubDestroy; g_textureBlock.Data = &g_texture;
    g_block.Count = s.held ? 1 : 0; g_block.Destroy = StubDestroy; g_block.Data = g_bank; g_manager.Bank = g_bank; g_manager.Info = s.counted ? &g_block : 0; memset(g_manager.Pad, 0x5A, 0x10);
    bool given = false, graphic = s.states && s.index; const char* bank = s.held || !s.counted ? "" : "destroy-bank free-block "; g_want[0] = 0; W("def ");
    if (s.states) { W("def "); if (!s.held) W("delete-def 1/0 "); }
    if (graphic) {
        Wn("width ", s.index, 0); W(bank); Wn("height ", s.index, 0); W(bank); W(bank); W("ask 0/16 ");
        if (s.loaded == 1) { if (s.texture == 3) W("remove-texture insert-texture "); if (s.resource == 1) W("remove-old insert-old "); if (s.current) W("load-old 0/1 "); given = true; }
        else { W(s.loaded ? "load-old 0/1 forced 0/1 " : "new make load-new 0/1 forced 0/1 "); given = s.forced == 1; }
        if (given && !s.held) { if (s.block != 2) W("uninitialise "); if (s.block == 1) W("destroy-texture free-texture-block "); W("free-data "); }
    }
    if (!s.held) W("delete-def 0/0 ");
    char* level = (char*)_alloca(16); Function(g_sprite + 4); if (level - (char*)_alloca(16) != 16) Log("stack ");
    unsigned char want[0x190]; memset(want, 0x5A, sizeof want); *(void***)(want + 4) = g_spriteTable; *(float*)(want + 4 + 0x164) = 1.5f; *(unsigned long*)(want + 4 + 0x168) = 32; *(unsigned long*)(want + 4 + 0x16c) = 16; *(long*)(want + 4 + 0x174) = 7; *(unsigned long*)(want + 4 + 0x178) = s.states ? s.index : 0;
    if (graphic) { *(float*)(want + 4 + 0xcc) = (float)(double)g_width; *(float*)(want + 4 + 0xd0) = (float)(double)g_height; }
    bool touch = graphic && s.loaded == 1, same = !memcmp(want, g_sprite, sizeof want);
    bool good = !strcmp(g_log, g_want) && same && g_defs[0].Count == s.held && g_defs[1].Count == s.held && g_data.References == data && g_block.Count == (unsigned long)(s.held ? 1 : 0) && g_textureBlock.Count == (unsigned long)(s.block - (given && !s.held && s.block ? 1 : 0));
    good = good && g_old.TouchedFrame == (unsigned long)(touch ? 33 : 0) && g_old.Touched == (touch ? 0 : s.touched) && g_old.Current == s.current && g_old.Loading == 7 && g_old.Base.Count == 1 && g_texture.LastUsed == (unsigned long)((touch && s.texture == 3) || s.texture == 2 ? 70 : 69) && g_old.Base.LastUsed == (unsigned long)((touch && s.resource == 1) || s.resource == 2 ? 70 : 69);
    good = good && g_frames[0].Data == (s.loaded ? &g_old : graphic ? &g_new : 0) && g_frames[1].Data == 0;
    if (!good && ++g_fails < 20) printf("states %d index %lu loaded %d forced %d held %lu counted %d texture %d resource %d current %d touched %d block %d:\\n  %s\\n  want %s, sprite %d\\n", s.states, s.index, s.loaded, s.forced, s.held, s.counted, s.texture, s.resource, s.current, s.touched, s.block, g_log, g_want, same);
}
int main()
{
    int n = 0; static const int levels[3] = { -1, 0, 2 }; State s;
    for (s.held = 0; s.held < 3; s.held += 2) for (s.states = 0; s.states < 3; ++s.states) for (s.index = 0; s.index < 3; s.index += 2) for (s.loaded = 0; s.loaded < 3; ++s.loaded) for (s.forced = 0; s.forced < 4; ++s.forced) for (s.block = 0; s.block < 3; ++s.block) for (int k = 0; k < 36; ++k, ++n) {
        s.texture = k % 4; s.resource = k / 4 % 3; s.current = levels[k / 12]; s.touched = levels[(k + n / 36) % 3]; s.counted = (k + n / 108) % 2; g_width = n % 5 ? 23 : 3000000000ul; g_height = n % 7 ? 45 : 4000000000ul; Run(s);
    }
    if (n != 2 * 3 * 2 * 3 * 4 * 3 * 36) { ++g_fails; printf("number of cases %d\\n", n); }
'''+end('0041ac20')
CB=top('00cbeeb0','ResetGlobalScriptDef','''Expected from the code of Fable.exe: the definition held by the global pointer loses one reference; at zero its slot 1 runs (Delete), while the pointer still stands. Then the pointer is 0.
Without a definition nothing happens.''')+'''#include <cstdio>
#include <malloc.h>
struct Def { void** Table; unsigned long Count; unsigned long Tail; };
static Def g_def; extern "C" Def* g_pointers[3]; Def* g_pointers[3]; static int g_deleted, g_fails; static bool g_bad;
'''+alt('?pGlobalScriptDef@@3V?$CDefPointer@$$CBVCScriptDef@@@@A','_g_pointers')+'''static void __fastcall Wrong(Def*) { g_bad = true; }
static void __fastcall Delete(Def* d) { ++g_deleted; if (d != &g_def || d->Count != 0 || g_pointers[0] != &g_def) g_bad = true; }
static void* g_table[4] = { (void*)Wrong, (void*)Delete, (void*)Wrong, (void*)Wrong };
extern "C" void __fastcall Function(int, int);   // the two registers hold something else than the definition
'''+alt('@Function@8','?ResetGlobalScriptDef@@YIXXZ')+'''static void Run(const char* what, Def* held, unsigned long count, unsigned long left, int deleted)
{
    g_def.Table = g_table; g_def.Count = count; g_def.Tail = 0x5A; g_pointers[0] = held; g_pointers[1] = g_pointers[2] = &g_def; g_deleted = 0; g_bad = false;
    char* level = (char*)_alloca(16); Function(77, 77); if (level - (char*)_alloca(16) != 16) g_bad = true;
    if (g_bad || g_deleted != deleted || g_pointers[0] != 0 || g_pointers[1] != &g_def || g_def.Count != left || g_def.Tail != 0x5A || g_def.Table != g_table) { ++g_fails; printf("%s: count %lu, deleted %d\\n", what, g_def.Count, g_deleted); }
}
int main()
{
    Run("held by others too", &g_def, 3, 2, 0); Run("the last reference", &g_def, 1, 0, 1); Run("nothing held", 0, 3, 3, 0); Run("count below zero", &g_def, 0, 0xFFFFFFFF, 0);
'''+end('00cbeeb0')
def shutdown(W):
    t=open(glob.glob(W+'rebuild/tests/00/42/*_0042ebb6_test.cpp')[0]).read()
    def r(a,b):
        nonlocal t; assert t.count(a)==1,a[:60]; t=t.replace(a,b)
    i=t.index('void CNewFrontendGameComponent::Shutdown()'); j=t.index('static char g_log[512];'); t=t[:i]+t[j:]
    r("CNewFrontendGameComponent::Shutdown, the row's body under\n// the row's defines, on","CNewFrontendGameComponent::Shutdown, run on the\n// row's own object; the classes come from")
    r('#define FABLE_RETAIL_CDEFPOINTER_RESET\n',''); r('extern CDisplayManager* GPDisplayManager;\n\n','')
    c='@CNewFrontendGameComponent@@'
    r('static char g_log[512];','// `#define private public` changes the letter for the access in the symbols; these lines join them to the ones of the row.\n'+alt('?Shutdown'+c+'QAEXXZ','?Shutdown'+c+'AAEXXZ')+''.join(alt('?%s'%n+c+'AAEXXZ','?%s'%n+c+'QAEXXZ') for n in('CleanUpInterfaces','ReleaseXMVCode'))+alt('?m_pNewFrontendGameComponent'+c+'0PAV1@A','?m_pNewFrontendGameComponent'+c+'2PAV1@A')+'static char g_log[512];')
    r('Log(CNewFrontendGameComponent::Get() ? "SceneBAD" : "Scene")','Log(this != g_comp || CNewFrontendGameComponent::Get() ? "SceneBAD" : "Scene")'); r('{ Log("XMV"); }','{ Log(this == g_comp ? "XMV" : "XMVBAD"); }')
    r('static int g_fails = 0;\n','static int g_fails = 0, g_returned = 0;\n#include <setjmp.h>\nstatic void Check(bool ok, const char* what);\nstatic void CallShutdown()   // the registers that a function has to leave as they were: the first five words of the buffer are ebp, ebx, edi, esi, esp\n{\n    jmp_buf before, after; setjmp(before); g_comp->Shutdown(); setjmp(after); Check(memcmp(before, after, 5 * sizeof before[0]) == 0, "registers of the caller"); ++g_returned;\n}\n'); assert t.count('        g_comp->Shutdown();')==3; t=t.replace('        g_comp->Shutdown();','        CallShutdown();'); r('    printf(g_fails ?','    Check(g_returned == 3, "every call came back");\n    printf(g_fails ?')
    r('struct TestDef : CDefPointeeBase {\n    void Delete() const { Log("DefDelete"); }\n};','struct TestDef : CDefPointeeBase {\n    void Delete() const { Log(g_comp->m_pFrontEndDef.Object == this && IVRefCount == 0 ? "DefDelete" : "DefDeleteBAD"); }   // before the pointer is cleared\n};')
    return t
def tests3(W): return {'0041ac20':SPRITE,'0042ebb6':shutdown(W),'00cbeeb0':CB}
