// Behaviour test for 0x00A7F2B0 CNavNavigableLeafNode::GetNodeType() const (advisor kit r11): the row unit is included (no pasted copy). A
// navigable leaf reports NAV_NODE_NAVIGABLE (1), whatever its storage holds.
#include <cstdio>
#include <cstring>
#include "../src/compiled/00/a7/CNavNavigableLeafNode_GetNodeType_00a7f2b0.cpp"
int main()
{
    static double a[sizeof(CNavNavigableLeafNode) / sizeof(double) + 1];
    std::memset(a, 0xEE, sizeof a);
    const CNavNavigableLeafNode* x = (const CNavNavigableLeafNode*)a;
    if (x->CNavNavigableLeafNode::GetNodeType() == NAV_NODE_NAVIGABLE && NAV_NODE_NAVIGABLE == 1) { std::printf("AUTO_TINY_00a7f2b0_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_00a7f2b0_TEST FAIL\n");
    return 1;
}
