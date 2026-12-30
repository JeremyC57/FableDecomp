// Behaviour test for 0x005BBC4E, operator[] of map<EClothingSuitPart, bool>, linked with the row's object: an absent key gets a node with the flag false, a present key gives its own flag.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
struct Node { char Colour; Node* Parent; Node* Left; Node* Right; int Key; char Flag; };
struct Map { Node* Header; unsigned long Count; long Compare; };
extern "C" char* __fastcall Subscript(Map* map, int, const int* key);
#pragma comment(linker, "/alternatename:@Subscript@12=??A?$map@W4EClothingSuitPart@@_NU?$less@W4EClothingSuitPart@@@std@@V?$allocator@U?$pair@$$CBW4EClothingSuitPart@@_N@std@@@3@@std@@QAEAA_NABW4EClothingSuitPart@@@Z")
static int g_Balanced;                                                    // the balancing is not this row's: every node is black, the tree keeps the shape of its insertions
extern "C" void __cdecl Balance(Node* node, Node*&) { node->Colour = 1; ++g_Balanced; }
#pragma comment(linker, "/alternatename:?_Rebalance@?$_Rb_global@_N@std@@SAXPAU_Rb_tree_node_base@2@AAPAU32@@Z=_Balance")
static int Walk(const Node* n, int* keys, int count) { if (!n) return count; count = Walk(n->Left, keys, count); keys[count++] = n->Key; return Walk(n->Right, keys, count); }

int main()
{
    static const int order[] = { 10, 30, 20, -5, 25, 15, 40, -7, 12, 0, 31 };   // empty tree, behind the last, between two, before the first
    Node header; Map map = { &header, 0, 0 }; int i, j, keys[16]; const int count = sizeof order / sizeof order[0];
    void* dirty[32]; for (i = 0; i < 32; ++i) { dirty[i] = malloc(sizeof(Node)); memset(dirty[i], 0xCD, sizeof(Node)); }
    for (i = 0; i < 32; ++i) free(dirty[i]);                              // new nodes get used memory
    memset(&header, 0, sizeof header); header.Left = header.Right = &header; header.Key = -1000;
    for (i = 0; i < count; ++i) {
        char* flag = Subscript(&map, 0, &order[i]);
        const Node* node = (const Node*)(flag - 20);
        CHECK(*flag == 0 && node->Key == order[i] && map.Count == (unsigned long)i + 1 && g_Balanced == i + 1);
        CHECK(Subscript(&map, 0, &order[i]) == flag && map.Count == (unsigned long)i + 1);      // now it is there
        *flag = (char)(i & 1);
        CHECK(Walk(header.Parent, keys, 0) == i + 1);
        for (j = 0; j < i; ++j) CHECK(keys[j] < keys[j + 1]);
        CHECK(header.Left->Key == keys[0] && header.Right->Key == keys[i]);
    }
    for (i = 0; i < count; ++i) CHECK(*Subscript(&map, 0, &order[i]) == (i & 1));
    CHECK(map.Count == (unsigned long)count);
    puts("005bbc4e_TEST PASS");
    return 0;
}
