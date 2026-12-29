// Behaviour test for 0x004FE630 CWorldMap::GetNavigationSectionOffsetInFile, linked with the row's own object: the section table is read name length, name, offset; the first
// named section that stands in the set ends the search; a section "NULL" or "" is what comes back when there is none, the last one of several; else ("", -1).
#pragma comment(linker, "/alternatename:@Row@20=?GetNavigationSectionOffsetInFile@CWorldMap@@IBE?AU?$pair@VCCharString@@J@std@@AAVCAFile@@ABV?$set@VCCharString@@U?$less@VCCharString@@@std@@V?$allocator@VCCharString@@@3@@3@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StringNew@8")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@StringText@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@StringAssign@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?LoadFromFile@CCharString@@QAEXAAVCAFile@@PAVCASuspendableProcess@@J@Z=@LoadFromFile@20")
#pragma comment(linker, "/alternatename:?ReadVar@CAFile@@QAEXAAHPAVCASuspendableProcess@@@Z=@ReadVar@16")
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
struct SSection { const char* Name; int Offset; };
static const SSection* g_table; static int g_count, g_at, g_step; static int g_file;
extern "C" void __fastcall ReadVar(void* file, int, int* value, void* process)                              // 0x00516180
{
    NEED(file == &g_file && process == 0);
    if (g_step == 0) { *value = g_count; g_step = 1; }
    else if (g_step == 1) { NEED(g_at < g_count); *value = (int)strlen(g_table[g_at].Name); g_step = 2; }
    else { NEED(g_step == 3); *value = g_table[g_at++].Offset; g_step = 1; }
}
extern "C" void __fastcall LoadFromFile(SText** self, int, void* file, void* process, long length)          // 0x0099F2E0
{
    NEED(file == &g_file && process == 0 && *self == 0 && g_step == 2 && length == (long)strlen(g_table[g_at].Name)); g_step = 3; *self = Make(g_table[g_at].Name);
}
extern "C" SPair* __fastcall Row(void* map, int, SPair* result, void* file, const STree* sections);
static SText* g_keys[3]; struct SSetNode { bool Black; SSetNode* Parent; SSetNode* Left; SSetNode* Right; SText* Key; };
static STree g_set;
static void Try(const SSection* table, int count, const char* name, long offset, int read, int line)
{
    SPair r = { 0, 0 }; g_table = table; g_count = count; g_at = g_step = 0;
    if (Row(0, 0, &r, &g_file, &g_set) != &r || strcmp(Chars(r.Key), name) != 0 || r.Value != offset || g_at != read || g_live != 1) { if (!g_line) { printf("%s %ld read %d live %d\n", Chars(r.Key), r.Value, g_at, g_live); g_line = line; } }
    g_live = 0; g_used = 10;
}
int main()
{
    static SSetNode h, n[3]; const char* names[3] = { "Beta", "Delta", "Kappa" };                          // the set
    for (int i = 0; i < 3; ++i) { n[i].Black = true; n[i].Key = Make(names[i]); n[i].Parent = &n[1]; }
    n[1].Parent = &h; n[1].Left = &n[0]; n[1].Right = &n[2]; h.Parent = &n[1]; h.Left = &n[0]; h.Right = &n[2]; g_set.Header = (SNode*)&h; g_set.Count = 3; g_used = 10;
    static const SSection a[5] = { { "Alpha", 1 }, { "NULL", 2 }, { "Kappa", 3 }, { "Beta", 4 }, { "NULL", 5 } };
    Try(a, 5, "Kappa", 3, 3, __LINE__);                                     // the first of the set, and no further
    Try(a, 2, "NULL", 2, 2, __LINE__);
    Try(a, 1, "", -1, 1, __LINE__);
    Try(a, 0, "", -1, 0, __LINE__);
    Try(a + 3, 2, "Beta", 4, 1, __LINE__);
    static const SSection b[4] = { { "NULL", 7 }, { "", 8 }, { "Zeta", 9 }, { "Delt", 10 } };
    Try(b, 4, "", 8, 4, __LINE__);                                          // the last unnamed one
    Try(b, 1, "NULL", 7, 1, __LINE__);
    static const SSection c[2] = { { "NULL", 7 }, { "Delta", 0 } };
    Try(c, 2, "Delta", 0, 2, __LINE__);                                     // offset 0 is an offset
    static const SSection d[2] = { { "Delta", -1 }, { "NULL", 6 } };
    Try(d, 2, "", -1, 1, __LINE__);                                         // a found section with offset -1 counts as none
    return Done("004fe630_TEST PASS");
}
