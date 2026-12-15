// Behaviour test for 0x00A7F290 CNavNavigableLeafNode::GetNeighbours() const (advisor kit r11): the row unit is included (no pasted copy). The
// non-virtual call on leaf-shaped storage must return the Neighbours member's address (+0x14), for two different leaves.
#include <stdio.h>
#include "../src/compiled/00/a7/CNavNavigableLeafNode_GetNeighbours_00a7f290.cpp"
int main()
{
    static double a[sizeof(CNavNavigableLeafNode) / sizeof(double) + 1], b[sizeof(CNavNavigableLeafNode) / sizeof(double) + 1];
    const CNavNavigableLeafNode* x = (const CNavNavigableLeafNode*)a; const CNavNavigableLeafNode* y = (const CNavNavigableLeafNode*)b;
    int ok = x->CNavNavigableLeafNode::GetNeighbours() == &x->Neighbours && (char*)&x->Neighbours == (char*)a + 0x14
          && y->CNavNavigableLeafNode::GetNeighbours() == &y->Neighbours && ReferenceGetNeighbours(*x) == &x->Neighbours;
    printf(ok ? "OK_00a7f290\n" : "FAIL_00a7f290\n");
    return ok ? 0 : 1;
}
