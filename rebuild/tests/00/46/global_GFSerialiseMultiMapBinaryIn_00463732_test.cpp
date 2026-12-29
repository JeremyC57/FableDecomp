// Behaviour test for 0x00463732 GFSerialiseMultiMapBinaryIn<long, CCharString>, linked with the row's own object: the multimap is cleared, the count is read, then for each
// entry the text (the stream's slot 6) and the long go in as a pair; the reads step through the chunk, or go to the overflow read when the chunk is too short.
#pragma comment(linker, "/alternatename:@Row@8=??$GFSerialiseMultiMapBinaryIn@JVCCharString@@U?$less@VCCharString@@@std@@@@YIXAAVCMemoryDataInputStream@@AAV?$multimap@VCCharString@@JU?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringNew@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z=@Overflow@16")
#pragma comment(linker, "/alternatename:?insert_equal@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@2@ABU?$pair@$$CBVCCharString@@J@2@@Z=@InsertEqual@16")
#pragma comment(linker, "/alternatename:?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ=@Clear@8")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct SNode; 
#pragma pack(push, 1)
struct SText { const char* Chars; unsigned long Length; unsigned long Room; unsigned char Fast; long Refs; };   // CCharStringData, 17 bytes
#pragma pack(pop)
struct SPair { SText* Key; long Value; };                                   // pair<const CCharString, long>
struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; SPair Item; };   // colour +0, parent +4, left +8, right +0x0c, value +0x10
struct STree { SNode* Header; unsigned long Count; long Less; };
static int g_line = 0;
#define NEED(x) if (!(x)) { if (!g_line) g_line = __LINE__; }
extern "C" void __cdecl Unexpected() { printf("FAIL a call that is not expected\n"); exit(1); }
static void Text(SText& t, const char* chars) { t.Chars = chars; t.Length = (unsigned long)strlen(chars); t.Refs = 1; }
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
static int Done(const char* pass) { if (g_line) { printf("FAIL line %d\n", g_line); return 1; } printf("%s\n", pass); return 0; }
static char g_log[4000]; static int g_live = 0;                             // the order of the calls, and the strings that are alive
static void Log(const char* what) { if (strlen(g_log) + strlen(what) < sizeof(g_log) - 2) strcat(g_log, what); }
static SText g_pool[400]; static int g_used = 0;
static SText* Make(const char* chars) { SText* t = &g_pool[g_used < 399 ? g_used++ : 399]; Text(*t, chars); return t; }
extern "C" SText** __fastcall StringNew(SText** self, int) { ++g_live; *self = 0; return self; }                                  // 0x0099E4B0
extern "C" SText** __fastcall StringText(SText** self, int, const char* chars, long length) { NEED(length == -1); ++g_live; *self = Make(chars); return self; }   // 0x0099EBF0
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }       // 0x0099EC30
extern "C" SText** __fastcall StringAssign(SText** self, int, SText* const* other) { *self = *other; return self; }               // 0x0099EFB0
extern "C" void __fastcall StringEnd(SText** self, int) { --g_live; *self = 0; }                                                 // 0x0099EAE0
static const char* Chars(SText* t) { return t ? t->Chars : "(none)"; }
static void Expect(const char* log, int line) { if (strcmp(g_log, log) != 0 && !g_line) { printf("log %s\nnot %s\n", g_log, log); g_line = line; } if (g_live != 0 && !g_line) { printf("live %d\n", g_live); g_line = line; } g_log[0] = 0; g_live = 0; }
struct SStream { void** Slots; unsigned long Position; long SourceLength; const char* Chunk; long ChunkPosition; long ChunkLength; void* Source; };   // 0x1c bytes
static SStream g_stream; static STree g_tree; static int g_text = 0;
extern "C" SText** __fastcall ReadText(SStream* self, int, SText** result)
{
    static const char* text[3] = { "one", "two", "three" };
    NEED(self == &g_stream && g_text < 3); Log("T"); ++g_live; *result = Make(text[g_text++ % 3]); return result;
}
extern "C" void __fastcall Overflow(SStream* self, int, void* buffer, long size)                           // 0x00993CA0
{
    NEED(self == &g_stream && size == 4); Log("O"); *(long*)buffer = 77;
}
extern "C" SNode** __fastcall InsertEqual(STree* tree, int, SNode** result, const SPair* v)                // 0x004636CF
{
    char line[80]; NEED(tree == &g_tree); sprintf(line, "(%s %ld)", Chars(v->Key), v->Value); Log(line); *result = 0; return result;
}
extern "C" void __fastcall Clear(STree* tree, int) { NEED(tree == &g_tree); Log("C"); }                    // 0x0043027A
extern "C" void __fastcall Row(SStream* stream, STree* tree);
static void Start(const long* data, long bytes, unsigned long position) { g_text = 0; g_stream.Position = position; g_stream.Chunk = (const char*)data; g_stream.ChunkLength = bytes; }
int main()
{
    static void* slots[9]; for (int i = 0; i < 9; ++i) slots[i] = (void*)Unexpected; slots[6] = (void*)ReadText; g_stream.Slots = slots;
    static const long three[4] = { 3, 10, -20, 30 };
    Start(three, 16, 100); Row(&g_stream, &g_tree); Expect("CT(one 10)T(two -20)T(three 30)", __LINE__);
    NEED(g_stream.Position == 116 && g_stream.Chunk == (const char*)(three + 4) && g_stream.ChunkLength == 0);
    static const long none[2] = { 0, 5 };
    Start(none, 8, 0); Row(&g_stream, &g_tree); Expect("C", __LINE__); NEED(g_stream.Position == 4 && g_stream.ChunkLength == 4);
    static const long minus[1] = { -1 };
    Start(minus, 4, 0); Row(&g_stream, &g_tree); Expect("C", __LINE__);
    static const long two[2] = { 2, 11 };                                   // the chunk ends before the second value
    Start(two, 11, 0); Row(&g_stream, &g_tree); Expect("CT(one 11)TO(two 77)", __LINE__); NEED(g_stream.Position == 8 && g_stream.ChunkLength == 3);
    return Done("00463732_TEST PASS");
}
