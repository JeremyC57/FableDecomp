// Links the row's object: the tree of map<ECombatAbilityDataType, ..>::lower_bound. Expected for trees of 0 to 9 nodes and every key between and beside them: the first node that is not less than the key, else the header.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void* __fastcall Row(const void* self, int, void** result, const long& key);
#pragma comment(linker, "/alternatename:@Row@16=?lower_bound@?$_Rb_tree@W4ECombatAbilityDataType@@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Select1st@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@U?$less@W4ECombatAbilityDataType@@@3@V?$allocator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@U?$_Nonconst_traits@U?$pair@$$CBW4ECombatAbilityDataType@@U?$pair@V?$CCountedPointer@VCCombatAbilityData@@@@VCCombatAbility@@@std@@@std@@@2@@2@ABW4ECombatAbilityDataType@@@Z")
struct Node { long Color; Node *Parent, *Left, *Right; long Key, Value; };
static Node g_nodes[9], g_header;
static Node* Build(int first, int last) { if (first >= last) return 0; int m = (first + last) / 2; Node* n = &g_nodes[m]; n->Key = 10 * m - 40; n->Left = Build(first, m); n->Right = Build(m + 1, last); return n; }
int main()
{
    struct { Node* Header; long Count; } map; int n, i; long key; void* found;
    for (n = 0; n <= 9; ++n) {
        std::memset(&g_header, 0x5A, sizeof g_header); g_header.Parent = Build(0, n); map.Header = &g_header; map.Count = n;
        for (key = -46; key < 60; ++key) {
            void* want = &g_header; for (i = n; i-- > 0; ) if (g_nodes[i].Key >= key) want = &g_nodes[i];
            found = 0; CHECK(Row(&map, 0, &found, key) == &found); CHECK(found == want);
        }
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00738d10_TEST PASS\n");
    return 0;
}
