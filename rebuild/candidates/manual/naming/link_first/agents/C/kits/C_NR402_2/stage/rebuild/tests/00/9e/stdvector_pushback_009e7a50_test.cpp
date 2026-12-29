// Behaviour test for 0x009E7A50 std::vector<CSymbolMap::CSymbolInfo>::push_back, linked with the row's own object: a record goes to the end while there is room, else
// _M_insert_overflow gets it.
#pragma comment(linker, "/alternatename:@Row@12=?push_back@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@QAEXABVCSymbolInfo@CSymbolMap@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@IAEXPAVCSymbolInfo@CSymbolMap@@ABV34@ABU__false_type@2@I_N@Z=@Overflow@28")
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
struct SInfo { SText* Group; SText* Entry; long Val; };                                                     // CSymbolInfo, 12 bytes
struct SArray { SInfo* First; SInfo* Last; SInfo* End; unsigned long Behind; };
static SArray v; static SInfo g_info[5]; static SInfo x; static int g_grown;
extern "C" void __fastcall Overflow(SArray* self, int, SInfo* position, const SInfo* value, const void* tag, unsigned int count, bool atEnd)   // 0x009E76F0
{
    NEED(self == &v && position == v.Last && v.Last == v.End && value == &x && tag != 0 && count == 1 && atEnd); ++g_grown;
}
extern "C" void __fastcall Row(SArray* self, int, const SInfo* value);
int main()
{
    static SText group, entry; Text(group, "GROUP"); Text(entry, "ENTRY"); x.Group = &group; x.Entry = &entry; x.Val = 77;
    for (int used = 0; used <= 4; ++used) for (int room = used; room <= 4; ++room) {
        memset(g_info, 0x55, sizeof(g_info)); g_live = 0; g_grown = 0; v.First = g_info; v.Last = g_info + used; v.End = g_info + room; v.Behind = 0x55;
        Row(&v, 0, &x);
        bool put = used < room; NEED(v.First == g_info && v.Last == g_info + used + put && v.End == g_info + room && v.Behind == 0x55 && g_grown == !put && g_live == 2 * put);
        for (int i = 0; i < 5; ++i) if (put && i == used) { NEED(g_info[i].Group == &group && g_info[i].Entry == &entry && g_info[i].Val == 77); } else NEED(g_info[i].Val == 0x55555555 && g_info[i].Group == (SText*)0x55555555);
    }
    NEED(x.Group == &group && x.Entry == &entry && x.Val == 77);
    return Done("009e7a50_TEST PASS");
}
