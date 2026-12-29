// Behaviour test for 0x009E6A70 std::__find_if over pair<CCharString, CSymbolMap::CSymbolInfo> with CPred_HasGroupName, linked with the row's own object: the first entry
// whose group name equals the predicate's, for every length from 0 to 9 and every place, else the end; the predicate, passed by value, ends once.
#pragma comment(linker, "/alternatename:@Row@16=??$__find_if@PAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@std@@VCPred_HasGroupName@@@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@0@PAU10@0VCPred_HasGroupName@@ABUrandom_access_iterator_tag@0@@Z")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@End@8")
// Never called here: the rest of what the object names.
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=_Unexpected")
#pragma comment(linker, "/alternatename:?remove_copy_if@std@@YIPAU?$pair@VCCharString@@VCSymbolInfo@CSymbolMap@@@1@PAU21@00VCPred_HasGroupName@@@Z=_Unexpected")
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
static int g_ends = 0; static SText* g_ended = 0;
extern "C" void __fastcall End(SText** self, int) { ++g_ends; g_ended = *self; }                            // 0x0099EAE0
extern "C" SEntry* __fastcall Row(SEntry* first, SEntry* last, SText* name, const void* tag);
static SEntry e[10];
static void Find(int from, int count, SText* name, int at)
{
    char tag = 0; g_ends = 0; g_ended = (SText*)1;
    NEED(Row(e + from, e + from + count, name, &tag) == e + from + at && g_ends == 1 && g_ended == name);
}
int main()
{
    SText key, same, shorter, longer, other, empty;
    Text(key, "GROUP"); Text(same, "GROUP"); Text(shorter, "GROU"); Text(longer, "GROUPS"); Text(other, "GROUQ"); Text(empty, "");
    SText* wrong[5] = { &shorter, &longer, &other, 0, &empty };
    for (int i = 0; i < 10; ++i) { e[i].Name = &same; e[i].EntryName = &same; e[i].GroupName = wrong[i % 5]; }   // the other two strings are not asked
    for (int count = 0; count < 10; ++count) {
        Find(0, count, &key, count);                                        // not there
        for (int at = 0; at < count; ++at) {
            e[at].GroupName = &same; Find(0, count, &key, at);              // equal text in another block
            e[at].GroupName = &key; Find(0, count, &key, at);               // the same block
            if (at + 1 < count) { SText* old = e[at + 1].GroupName; e[at + 1].GroupName = &key; Find(0, count, &key, at); e[at + 1].GroupName = old; }   // the first one counts
            e[at].GroupName = wrong[at % 5];
        }
    }
    Find(0, 8, 0, 3);                                                       // a name without text data equals an entry without
    Find(4, 3, 0, 3);
    SText fake; Text(fake, "GROUP"); fake.Length = 6; e[2].GroupName = &fake;   // another length: not equal, whatever the text says
    Find(0, 5, &key, 5);
    return Done("009e6a70_TEST PASS");
}
