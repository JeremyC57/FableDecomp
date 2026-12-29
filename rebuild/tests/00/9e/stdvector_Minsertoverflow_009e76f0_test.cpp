// Behaviour test for 0x009E76F0 std::vector<CSymbolMap::CSymbolInfo>::_M_insert_overflow, linked with the row's own object: the new block has room for the old records and the larger of
// their number and the count; the records before the place, the new ones, and (when not at the end) the records behind it are copied, then the old ones end.
#pragma comment(linker, "/alternatename:@Row@28=?_M_insert_overflow@?$vector@VCSymbolInfo@CSymbolMap@@V?$allocator@VCSymbolInfo@CSymbolMap@@@std@@@std@@IAEXPAVCSymbolInfo@CSymbolMap@@ABV34@ABU__false_type@2@I_N@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StringCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StringEnd@8")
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
struct SInfo { SText* Group; SText* Entry; long Val; };                                                     // CSymbolInfo, 12 bytes
struct SArray { SInfo* First; SInfo* Last; SInfo* End; unsigned long Behind; };
static int g_copies, g_ends; static int g_alive[64]; static SText t[64];                                    // strings alive for each text
extern "C" SText** __fastcall StringCopy(SText** self, int, SText* const* other) { ++g_copies; ++g_alive[*other - t]; *self = *other; return self; }   // 0x0099EC30
extern "C" void __fastcall StringEnd(SText** self, int) { ++g_ends; --g_alive[*self - t]; }                // 0x0099EAE0
extern "C" void __fastcall Row(SArray* self, int, SInfo* position, const SInfo* value, const void* tag, unsigned int count, bool atEnd);
static void Try(int used, int at, int count, bool atEnd)
{
    char tag = 0; SArray v; v.Behind = 0x55; v.First = used ? (SInfo*)malloc(used * sizeof(SInfo)) : 0; v.Last = v.End = v.First + used;
    memset(g_alive, 0, sizeof(g_alive)); g_copies = g_ends = 0; int i;
    for (i = 0; i < used; ++i) { v.First[i].Group = &t[2 * i]; v.First[i].Entry = &t[2 * i + 1]; v.First[i].Val = 100 + i; g_alive[2 * i] = g_alive[2 * i + 1] = 1; }
    SInfo x; x.Group = &t[60]; x.Entry = &t[61]; x.Val = 7;
    Row(&v, 0, v.First + at, &x, &tag, count, atEnd);
    int behind = atEnd ? 0 : used - at, all = at + count + behind;
    NEED(v.Last - v.First == all && v.End - v.First == used + (used > count ? used : count) && v.Behind == 0x55);
    NEED(g_copies == 2 * all && g_ends == 2 * used && g_alive[60] == count && g_alive[61] == count && x.Val == 7);
    for (i = 0; i < all; ++i) {
        if (i >= at && i < at + count) { NEED(v.First[i].Group == &t[60] && v.First[i].Entry == &t[61] && v.First[i].Val == 7); }
        else { int k = i < at ? i : i - count; NEED(v.First[i].Group == &t[2 * k] && v.First[i].Entry == &t[2 * k + 1] && v.First[i].Val == 100 + k && g_alive[2 * k] == 1 && g_alive[2 * k + 1] == 1); }
    }
    free(v.First);
}
int main()
{
    for (int i = 0; i < 64; ++i) Text(t[i], "x");
    for (int used = 0; used <= 6; ++used) for (int count = 0; count <= 8; ++count) {
        if (used + count == 0) continue;
        Try(used, used, count, true);
        for (int at = 0; at <= used; ++at) Try(used, at, count, false);
    }
    Try(20, 20, 1, true); Try(20, 3, 1, false); Try(5, 2, 1, true);                                          // told that it is the end: what stands behind is not copied
    return Done("009e76f0_TEST PASS");
}
