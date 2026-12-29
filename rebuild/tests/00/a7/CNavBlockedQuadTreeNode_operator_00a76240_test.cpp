// Behaviour test for 0x00A76240 CNavBlockedQuadTreeNode::operator=(const CNavBlockedQuadTreeNode&), linked with the row object.
#include <cstdio>
class CNavBlockedQuadTreeNode { public: const CNavBlockedQuadTreeNode& operator=(const CNavBlockedQuadTreeNode& other); };   // the row

int main()
{
    unsigned char a[24], b[24]; int i; for (i = 0; i < 24; ++i) { a[i] = (unsigned char)(100 + i); b[i] = (unsigned char)(200 + i); }
    CNavBlockedQuadTreeNode* to = (CNavBlockedQuadTreeNode*)a; const CNavBlockedQuadTreeNode* from = (const CNavBlockedQuadTreeNode*)b;
    bool ok = &(*to = *from) == to;
    for (i = 0; i < 24; ++i) ok &= a[i] == (i >= 4 && i < 14 ? 200 + i : 100 + i) && b[i] == 200 + i;   // position, level and layer; not the table
    ok &= &(*to = *to) == to && a[4] == 204 && a[13] == 213;
    std::printf(ok ? "00a76240_TEST PASS\n" : "00a76240_TEST FAIL\n");
    return ok ? 0 : 1;
}
