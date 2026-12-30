// Behaviour test for 0x00CD2410 std::_Rb_tree_iterator<std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase>, ..>::operator++(), linked with the row's own object: the iterator goes to the node after it in a red-black tree
// of STLport 4.6 (_Rb_tree_base_iterator::_M_increment); its own address comes back.
#pragma comment(linker, "/alternatename:@Row@8=??E?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@2@@std@@QAEAAU01@XZ")
#include <stdio.h>
extern "C" void** __fastcall Row(void** iterator, int);                      // the row; edx is free

struct SNode { bool Black; SNode* Parent; SNode* Left; SNode* Right; };   // _Rb_tree_node_base: colour +0, parent +4, left +8, right +0x0c
static int g_bad = 0;
static SNode* Next(SNode* from)
{
    void* node[3] = { (void*)0x11, from, (void*)0x22 };                   // the words round the iterator stay as they are
    void** result = Row(&node[1], 0x33);
    if (result != &node[1]) g_bad |= 1;
    if (node[0] != (void*)0x11 || node[2] != (void*)0x22) g_bad |= 1;
    return (SNode*)node[1];
}
static void Put(SNode& n, bool black, SNode* parent, SNode* left, SNode* right) { n.Black = black; n.Parent = parent; n.Left = left; n.Right = right; }
int main()
{
    static SNode h, n[10];                                                // n[1] .. n[9] in the order of the tree
    Put(n[2], true, &h, &n[1], &n[8]);                                    // the root
    Put(n[1], true, &n[2], 0, 0);
    Put(n[8], false, &n[2], &n[5], &n[9]);
    Put(n[9], true, &n[8], 0, 0);
    Put(n[5], true, &n[8], &n[4], &n[6]);
    Put(n[4], true, &n[5], &n[3], 0);                                     // from n[2] three links down: right, left, left, left
    Put(n[3], false, &n[4], 0, 0);
    Put(n[6], true, &n[5], 0, &n[7]);
    Put(n[7], false, &n[6], 0, 0);                                        // from here three steps up
    Put(h, false, &n[2], &n[1], &n[9]);                                   // the header: root, first, last
    SNode* at = &n[1];
    for (int i = 2; i <= 9; ++i) {
        at = Next(at);
        if (at != &n[i]) { g_bad |= 2; break; }
    }
    if (Next(&n[9]) != &h) g_bad |= 4;                                    // the last node goes to the header
    static SNode h1, only, h2, root, low;
    Put(only, true, &h1, 0, 0); Put(h1, false, &only, &only, &only);      // a tree of one node: the climb ends at the header
    if (Next(&only) != &h1) g_bad |= 8;
    Put(root, true, &h2, &low, 0); Put(low, false, &root, 0, 0); Put(h2, false, &root, &low, &root);   // the root is the last node
    if (Next(&low) != &root || Next(&root) != &h2) g_bad |= 16;
    if (g_bad) { printf("FAIL %d\n", g_bad); return 1; }
    printf("00cd2410_TEST PASS\n");
    return 0;
}
