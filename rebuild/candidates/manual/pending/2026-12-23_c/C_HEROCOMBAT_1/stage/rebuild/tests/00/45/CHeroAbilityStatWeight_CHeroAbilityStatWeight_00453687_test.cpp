// Behaviour test for 0x00453687 CHeroAbilityStatWeight::~CHeroAbilityStatWeight(): the compiler's own destructor only destroys the map StatWeights, so it frees every node and the
// header of that map, each once (Fable.exe: a jump to the tree destructor). Self-contained: the class and its map come from the shared headers.
#include <cstdio>
#include <cstdlib>
#include <new>
static void* g_live[16]; static int g_count = 0, g_unknown = 0;
static void* TestMalloc(size_t size) { void* block = std::malloc(size); g_live[g_count++] = block; return block; }
static void TestFree(void* block)
{
    for (int i = 0; i < g_count; ++i) if (g_live[i] == block) { g_live[i] = g_live[--g_count]; std::free(block); return; }
    ++g_unknown;
}
#define malloc TestMalloc
#define free TestFree
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER   // the class with its map member
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY
#include "engine/CHeroAbilityStatWeight.h"
// The tree stays valid without the balancing step 0x0042971D, only deeper.
template <> void std::_Rb_global<bool>::_Rebalance(_Rb_tree_node_base*, _Rb_tree_node_base*&) { }
#undef malloc
#undef free
static int Check(int entries)
{
    unsigned char memory[sizeof(CHeroAbilityStatWeight)];
    CHeroAbilityStatWeight* stats = new (memory) CHeroAbilityStatWeight;
    for (int i = 0; i < entries; ++i) stats->StatWeights[(EHeroTrainableStatType)i] = 2.5f;
    int before = g_count;                       // the header and one node for each entry
    stats->~CHeroAbilityStatWeight();
    return before == entries + 1 && g_count == 0 && g_unknown == 0;
}
int main()
{
    if (!Check(0) || !Check(1) || !Check(5)) { std::printf("00453687_TEST FAIL\n"); return 1; }
    std::printf("00453687_TEST PASS\n");
    return 0;
}
