// Behaviour test for 0x009E7380 std::remove_if over pair<CCharString, CSymbolMap::CSymbolInfo> with CPred_HasGroupName, linked with the row's own object: without a match the end comes
// back; else remove_copy_if gets the range behind the first match, the match as the place to write to, and the predicate. Every copy of the predicate ends, and so does the argument.
#pragma comment(linker, "/alternatename:@Row@12=??$remove_if@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@VCPred_HasGroupName@@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@0VCPred_HasGroupName@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
#pragma comment(linker, "/alternatename:?remove_copy_if@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@1@PAU21@00VCPred_HasGroupName@@@Z=@RemoveCopyIf@16")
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
struct SEntry { SText* Name; SText* GroupName; SText* EntryName; long Val; };                               // 16 bytes
static int g_copies, g_ends, g_calls; static SText* g_key; static SEntry *g_first, *g_last, *g_result; static SEntry g_answer;
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_copies; NEED(*other == g_key); *self = *other; return self; }   // 0x0099EC30
extern "C" void __fastcall StringEnd(SText** self, int) { ++g_ends; NEED(*self == g_key); }                 // 0x0099EAE0
extern "C" SEntry* __fastcall RemoveCopyIf(SEntry* first, SEntry* last, SEntry* result, SText* name)        // 0x009E6990: it ends its predicate
{
    ++g_calls; ++g_ends; NEED(name == g_key); g_first = first; g_last = last; g_result = result; return &g_answer;
}
extern "C" SEntry* __fastcall Row(SEntry* first, SEntry* last, SText* name);
static SEntry e[10];
static void Try(int from, int count, SText* name, int at)                                                   // at: the first match, count when there is none
{
    g_copies = g_ends = g_calls = 0; g_key = name; g_first = g_last = g_result = 0;
    SEntry* r = Row(e + from, e + from + count, name);
    if (at == count) { NEED(r == e + from + count && g_calls == 0); }
    else NEED(r == &g_answer && g_calls == 1 && g_first == e + from + at + 1 && g_last == e + from + count && g_result == e + from + at);
    NEED(g_ends == g_copies + 1 && g_copies >= 2);
}
int main()
{
    SText key, same, other, shorter; Text(key, "GROUP"); Text(same, "GROUP"); Text(other, "GROUQ"); Text(shorter, "GROU");
    for (int i = 0; i < 10; ++i) { e[i].Name = &same; e[i].EntryName = &same; e[i].GroupName = i % 2 ? &other : &shorter; }
    for (int count = 0; count < 10; ++count) {
        Try(0, count, &key, count);
        for (int at = 0; at < count; ++at) {
            SText* old = e[at].GroupName; e[at].GroupName = &same; Try(0, count, &key, at);
            if (at + 2 < count) { SText* old2 = e[at + 2].GroupName; e[at + 2].GroupName = &key; Try(0, count, &key, at); e[at + 2].GroupName = old2; }
            e[at].GroupName = old;
        }
    }
    e[6].GroupName = 0; Try(3, 6, 0, 3); Try(0, 6, 0, 6);                                                    // a name without text data
    return Done("009e7380_TEST PASS");
}
