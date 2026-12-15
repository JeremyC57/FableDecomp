// Behaviour test for 0x00A75B40 CNavNavigableLeafNode::GetLeafNodeAt(const C2DVector&) const (advisor kit r11): the row unit is included (no
// pasted copy). A leaf returns itself for any position. The member is protected, so a test-local derived class reaches it.
#include <cstdio>
#include "../src/compiled/00/a7/CNavNavigableLeafNode_GetLeafNodeAt_00a75b40.cpp"
struct LeafProbe : CNavNavigableLeafNode {
    static const CANavQuadTreeNode* At(const CNavNavigableLeafNode* leaf, const C2DVector& p) { return static_cast<const LeafProbe*>(leaf)->CNavNavigableLeafNode::GetLeafNodeAt(p); }
};
int main()
{
    static double a[sizeof(CNavNavigableLeafNode) / sizeof(double) + 1], b[sizeof(CNavNavigableLeafNode) / sizeof(double) + 1];
    const CNavNavigableLeafNode* x = (const CNavNavigableLeafNode*)a; const CNavNavigableLeafNode* y = (const CNavNavigableLeafNode*)b;
    C2DVector p0, p1; p0.X = 0; p0.Y = 0; p1.X = 1e6f; p1.Y = -3.5f;
    if (LeafProbe::At(x, p0) == x && LeafProbe::At(x, p1) == x && LeafProbe::At(y, p1) == y) { std::printf("AUTO_TINY_00a75b40_TEST PASS\n"); return 0; }
    std::printf("AUTO_TINY_00a75b40_TEST FAIL\n");
    return 1;
}
