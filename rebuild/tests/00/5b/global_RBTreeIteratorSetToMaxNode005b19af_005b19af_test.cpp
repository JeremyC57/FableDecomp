// Behaviour test for 0x005B19AF: operator-- of a tree iterator
// It links the row's own object. Expected from the code of Fable.exe: the iterator goes to the node before it, from the end to the last one, and comes back itself. The object has _M_decrement of its own, equal to 0x004294E2.
#include <stdio.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; if (g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Node { bool black; Node* parent; Node* left; Node* right; };
static Node g_head, g_n[7];                                                         // nodes 0 to 6 in the order of the keys, 3 on top, 1 and 5 below it
static void Set(int i, bool black, Node* parent, Node* left, Node* right) { g_n[i].black = black; g_n[i].parent = parent; g_n[i].left = left; g_n[i].right = right; }
extern "C" void* __fastcall Function(void* iterator);
#pragma comment(linker, "/alternatename:@Function@4=??F?$_Rb_tree_iterator@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@U?$_Nonconst_traits@U?$pair@QAVCComponent@NUISystem@@U?$pair@VCWideString@@J@std@@@std@@@2@@std@@QAEAAU01@XZ")
int main()
{
    g_head.black = false; g_head.parent = &g_n[3]; g_head.left = &g_n[0]; g_head.right = &g_n[6];
    Set(3, true, &g_head, &g_n[1], &g_n[5]); Set(1, false, &g_n[3], &g_n[0], &g_n[2]); Set(5, false, &g_n[3], &g_n[4], &g_n[6]);
    Set(0, true, &g_n[1], 0, 0); Set(2, true, &g_n[1], 0, 0); Set(4, true, &g_n[5], 0, 0); Set(6, true, &g_n[5], 0, 0);
    void* memory[3] = { (void*)0x11111111, &g_head, (void*)0x22222222 };
    for (int i = 6; i >= 0; --i)
    {
        CHECK(Function(&memory[1]) == &memory[1]); CHECK(memory[1] == &g_n[i]);
        CHECK(memory[0] == (void*)0x11111111 && memory[2] == (void*)0x22222222);
    }
    printf(g_fails ? "005b19af_TEST FAIL\n" : "RBTREEMAX_005b19af_PASS\n");
    return g_fails ? 1 : 0;
}
