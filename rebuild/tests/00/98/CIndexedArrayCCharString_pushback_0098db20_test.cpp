// Behaviour test for 0x0098DB20 CIndexedArray<CCharString>::push_back(const CCharString&), linked with the row's own object: the pair (name, index) goes to the map at
// +0x0c with the size before the append, then the string goes to the end of the array, or to _M_insert_overflow when the room is used up.
#pragma comment(linker, "/alternatename:@Row@12=?push_back@?$CIndexedArray@VCCharString@@@@QAEXABVCCharString@@@Z")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@Copy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@End@8")
#pragma comment(linker, "/alternatename:?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@J@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@J@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@J@2@@Z=@InsertUnique@16")
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@IAEXPAVCCharString@@ABV3@ABU__false_type@2@I_N@Z=@Overflow@28")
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
static int g_live = 0, g_maps = 0, g_overs = 0; static long g_index; static SText* g_key; static bool g_first;
struct SResult { SNode* Node; bool Inserted; };
struct SArray { SText** First; SText** Last; SText** End; STree Map; };
static SArray g_array;
extern "C" SText** __fastcall Copy(SText** self, int, SText* const* other) { ++g_live; *self = *other; return self; }
extern "C" void __fastcall End(SText** self, int) { --g_live; *self = 0; }
extern "C" SResult* __fastcall InsertUnique(STree* tree, int, SResult* result, const SPair* v)              // 0x00431606
{
    ++g_maps; NEED(tree == &g_array.Map && g_overs == 0); g_key = v->Key; g_index = v->Value; g_first = g_live == 1; result->Node = 0; result->Inserted = true; return result;
}
static SText** g_position; static SText* const* g_item; static unsigned int g_count; static bool g_atEnd;
extern "C" void __fastcall Overflow(SArray* self, int, SText** position, SText* const* x, const void*, unsigned int n, bool atEnd)   // 0x00433530
{
    ++g_overs; NEED(self == &g_array); g_position = position; g_item = x; g_count = n; g_atEnd = atEnd;
}
extern "C" void __fastcall Row(SArray* array, int, SText* const* item);
int main()
{
    static SText* room[4]; static SText text[3]; for (int i = 0; i < 3; ++i) Text(text[i], "abc" + i);
    g_array.First = g_array.Last = room; g_array.End = room + 2;
    for (int k = 0; k < 2; ++k) {
        SText* item = &text[k]; g_maps = g_overs = 0; g_live = 0;
        Row(&g_array, 0, &item);
        NEED(g_maps == 1 && g_overs == 0 && g_key == &text[k] && g_index == k && g_first && g_live == 1);   // the pair's copy is gone, the array's copy stays
        NEED(g_array.First == room && g_array.Last == room + k + 1 && g_array.End == room + 2 && room[k] == &text[k] && item == &text[k]);
    }
    SText* item = &text[2]; g_maps = g_overs = 0; g_live = 0;
    Row(&g_array, 0, &item);
    NEED(g_maps == 1 && g_overs == 1 && g_key == &text[2] && g_index == 2 && g_live == 0);
    NEED(g_position == room + 2 && g_item == &item && g_count == 1 && g_atEnd && g_array.Last == room + 2 && room[2] == 0);
    return Done("0098db20_TEST PASS");
}
