// Behaviour test for 0x005F82D9 RBTree_Iterator_SetToMaxNode_005f82d9(void** iterator), linked with the row's own object (the test only declares the function): the iterator goes to
// the node before it in a red-black tree of STLport 4.6 (_Rb_tree_base_iterator::_M_decrement) and its own address comes back.
#include <stdio.h>
void** __fastcall RBTree_Iterator_SetToMaxNode_005f82d9(void** iterator);                            // the row

struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; };   // _Rb_tree_node_base: colour +0, parent +4, left +8, right +0x0c
static int g_bad = 0;
static SNode* Back(SNode* from)
{
    void* node[3] = { (void*)0x11, from, (void*)0x22 };                   // the words round the iterator stay as they are
    void** result = RBTree_Iterator_SetToMaxNode_005f82d9(&node[1]);
    if (result != &node[1] || node[0] != (void*)0x11 || node[2] != (void*)0x22) g_bad |= 1;
    return (SNode*)node[1];
}
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
int main()
{
    static SNode h, n[9];                                                 // n[1] .. n[8] in the order of the tree
    Put(n[4], true, &h, &n[2], &n[8]);                                    // the root
    Put(n[2], false, &n[4], &n[1], &n[3]);
    Put(n[1], true, &n[2], 0, 0);
    Put(n[3], true, &n[2], 0, 0);
    Put(n[8], true, &n[4], &n[6], 0);
    Put(n[6], false, &n[8], &n[5], &n[7]);
    Put(n[5], true, &n[6], 0, 0);                                         // from here two steps up
    Put(n[7], false, &n[6], 0, 0);                                        // a red leaf under a right link
    Put(h, false, &n[4], &n[1], &n[8]);                                   // the header is red and is its parent's parent
    SNode* at = &h;
    for (int i = 8; i >= 1; --i) {
        at = Back(at);
        if (at != &n[i]) { g_bad |= 2; break; }
    }
    static SNode h1, only;                                                // a tree of one node
    Put(only, true, &h1, 0, 0); Put(h1, false, &only, &only, &only);
    if (Back(&h1) != &only) g_bad |= 4;
    n[4].Black = true; h.Right = &n[3];                                   // the step back from the header reads the header's right link
    if (Back(&h) != &n[3]) g_bad |= 8;
    if (g_bad) { printf("FAIL %d\n", g_bad); return 1; }
    printf("RBTREEMAX_005f82d9_PASS\n");
    return 0;
}
