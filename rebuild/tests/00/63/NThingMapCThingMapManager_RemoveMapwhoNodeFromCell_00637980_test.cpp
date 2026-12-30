// Behaviour test for 0x00637980: NThingMap::CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell&, CMapwhoNode&) -- takes the node out of the chain of the cell and clears its three pointers
// Chains of 1 to 4 nodes, every node; a node that the cell does not start with; the first word of the node stays.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static void Dirty() { static unsigned int seed; unsigned char waste[4096]; seed = seed * 69069 + 1; memset(waste, seed >> 16 & 1 ? 0 : 0xA5, sizeof waste); }      // what lies on the stack before the call: 0xA5 or 0
static char* Here() { char here; return &here; }                                                                                     // the height of the stack
extern "C" void __fastcall Function(void* self, void*, void* cell, void* node);
#pragma comment(linker, "/alternatename:@Function@16=?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@IAEXAAVCThingMapCell@2@AAVCMapwhoNode@2@@Z")
struct Node { long word; Node *next, *previous; void* cell; };
int main()
{
    char* const level = Here();
    long manager = 0; for (int count = 1; count <= 4; ++count) for (int at = 0; at < count; ++at) for (int foreign = 0; foreign < 2; ++foreign) { Node node[4]; Node* cell[2]; int i; Node strange; cell[0] = foreign ? &strange : &node[0]; cell[1] = &strange;
        for (i = 0; i < count; ++i) { node[i].word = i + 1; node[i].next = i + 1 < count ? &node[i + 1] : 0; node[i].previous = i ? &node[i - 1] : 0; node[i].cell = cell; }
        (Dirty(), Function(&manager, 0, cell, &node[at])); Node* first = at ? &node[0] : count > 1 ? &node[1] : 0; CHECK(cell[0] == (foreign ? &strange : first) && cell[1] == &strange && node[at].word == at + 1 && !node[at].next && !node[at].previous && !node[at].cell);
        for (i = 0; i < count; ++i) if (i != at) { int n = i + 1 == at ? i + 2 : i + 1, p = i - 1 == at ? i - 2 : i - 1; CHECK(node[i].next == (n < count ? &node[n] : 0) && node[i].previous == (p >= 0 ? &node[p] : 0) && node[i].cell == cell && node[i].word == i + 1); }
    }
    CHECK(Here() == level);
    printf(g_fails ? "00637980_TEST FAIL\n" : "00637980_TEST PASS\n");
    return g_fails ? 1 : 0;
}
