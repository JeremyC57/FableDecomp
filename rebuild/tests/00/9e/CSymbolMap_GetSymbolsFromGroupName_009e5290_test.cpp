// Behaviour test for 0x009E5290 CSymbolMap::GetSymbolsFromGroupName, linked with the row's own object: every record whose group name equals the given one goes to the end of
// the array, in the order of the map; a full array grows through _M_insert_overflow; the answer is true when there was one.
#pragma comment(linker, "/alternatename:@Row@16=?GetSymbolsFromGroupName@CSymbolMap@@QBE_NABVCCharString@@AAV?$CArray@VCSymbolInfo@CSymbolMap@@@@@Z")
#pragma comment(linker, "/alternatename:?Compare@?$CBasicString@D@@KIJPBD0@Z=@Compare@8")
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
struct SRecord { SText* Name; SInfo Info; };                                                                // pair<CCharString, CSymbolInfo>, 16 bytes
struct SArray { SInfo* First; SInfo* Last; SInfo* End; };
struct SMap { int Pad; SRecord* First; SRecord* Last; SRecord* End; };
extern "C" long __fastcall Compare(const char* a, const char* b) { return strcmp(a, b); }                  // 0x00411570
static SArray g_array; static SInfo g_info[8]; static int g_grown; static long g_grownVal; static SText* g_grownEntry;
extern "C" void __fastcall Overflow(SArray* self, int, SInfo* position, const SInfo* x, const void* tag, unsigned int count, bool atEnd)   // 0x009E76F0
{
    NEED(self == &g_array && position == g_array.Last && g_array.Last == g_array.End && tag != 0 && count == 1 && atEnd);
    ++g_grown; g_grownVal = x->Val; g_grownEntry = x->Entry; NEED(x->Group != 0);
}
extern "C" bool __fastcall Row(const SMap* self, int, SText* const* group, SArray* symbols);
static SRecord r[7]; static SText name, entry[7];
static void Try(int first, int last, int room, SText* group, const char* found, int line)
{
    SMap map = { 0x55, r + first, r + last, r + 7 }; memset(g_info, 0x55, sizeof(g_info)); g_live = 0; g_grown = 0; g_grownVal = 0; g_grownEntry = 0;
    g_array.First = g_info; g_array.Last = g_info + 1; g_array.End = g_info + 1 + room; int all = (int)strlen(found), put = all < room ? all : room;
    bool ok = Row(&map, 0, &group, &g_array) == (all != 0);
    ok = ok && g_array.First == g_info && g_array.Last == g_info + 1 + put && g_array.End == g_info + 1 + room && g_live == 2 * put && g_grown == all - put;
    for (int i = 0; i < put; ++i) { int k = found[i] - '0'; ok = ok && g_info[1 + i].Group == r[k].Info.Group && g_info[1 + i].Entry == &entry[k] && g_info[1 + i].Val == 100 + k; }
    if (all > put) ok = ok && g_grownVal == 100 + (found[all - 1] - '0') && g_grownEntry == &entry[found[all - 1] - '0'];
    ok = ok && g_info[0].Val == 0x55555555 && g_info[1 + put].Val == 0x55555555;
    if (!ok && !g_line) g_line = line;
}
int main()
{
    SText group, same, other, shorter, fake, nobody;
    Text(name, "GROUP"); Text(group, "GROUP"); Text(same, "GROUP"); Text(other, "GROUQ"); Text(shorter, "GROU"); Text(fake, "GROUP"); fake.Length = 6; Text(nobody, "X");
    SText* groups[7] = { &other, &group, &same, 0, &shorter, &same, &fake };
    for (int i = 0; i < 7; ++i) { Text(entry[i], "ENTRY"); r[i].Name = &name; r[i].Info.Group = groups[i]; r[i].Info.Entry = &entry[i]; r[i].Info.Val = 100 + i; }
    Try(0, 7, 6, &group, "125", __LINE__); Try(0, 5, 6, &same, "12", __LINE__); Try(2, 7, 6, &group, "25", __LINE__); Try(3, 4, 6, &group, "", __LINE__);
    Try(0, 0, 6, &group, "", __LINE__); Try(0, 7, 6, &nobody, "", __LINE__); Try(0, 7, 6, &shorter, "4", __LINE__);
    Try(0, 7, 6, 0, "3", __LINE__);                                                                         // no text data equals no text data
    Try(0, 7, 2, &group, "125", __LINE__); Try(0, 7, 0, &group, "125", __LINE__); Try(0, 2, 0, &group, "1", __LINE__);   // no room any more
    return Done("009e5290_TEST PASS");
}
