// Links the row's object: the tree of map<unsigned long, TSpeechGroupInfo>, clear(): with nodes it gives them back from the root on and leaves an empty tree, without nodes it changes nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { if (++g_bad < 20) std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
template <class T> static T& At(const void* base, int offset) { return *(T*)((char*)base + offset); }
extern "C" void __cdecl Unexpected() { std::printf("unexpected call\n"); std::exit(1); }
extern "C" { long Blank[256]; }
extern "C" void __fastcall Row(void* self);
#pragma comment(linker, "/alternatename:@Row@4=?clear@?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@QAEXXZ")
struct Node { long Color; Node *Parent, *Left, *Right; long Value[4]; };
static Node* g_root; static void* g_self; static int g_erased;
#pragma comment(linker, "/alternatename:?_M_erase@?$_Rb_tree@KU?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@U?$_Select1st@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@std@@AAEXPAU?$_Rb_tree_node@U?$pair@$$CBKVTSpeechGroupInfo@CombatDialogueManager@@@std@@@2@@Z=@Erase@12")
extern "C" void __fastcall Erase(void* self, int, Node* node) { CHECK(self == g_self && node == g_root); ++g_erased; }
int main()
{
    struct { Node* Header; long Count; long Rest; } map; static Node nodes[3]; long count; int i;
    for (count = 0; count < 4; ++count) {
        Node* header = (Node*)std::malloc(sizeof(Node)); std::memset(header, 0x33, sizeof(Node)); header->Parent = g_root = &nodes[1]; header->Left = &nodes[0]; header->Right = &nodes[2];
        map.Header = header; map.Count = count; map.Rest = 0x77; g_self = &map; g_erased = 0;
        Row(&map);
        CHECK(g_erased == (count != 0)); CHECK(map.Count == 0); CHECK(map.Rest == 0x77); CHECK(map.Header == header);
        if (count) { CHECK(header->Parent == 0 && header->Left == header && header->Right == header); } else CHECK(header->Parent == &nodes[1] && header->Left == &nodes[0] && header->Right == &nodes[2]);
        CHECK(header->Color == 0x33333333); for (i = 0; i < 4; ++i) CHECK(header->Value[i] == 0x33333333);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS_006f0a20\n");
    return 0;
}
