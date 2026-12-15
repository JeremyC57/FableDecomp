// Behaviour model of `dynamic atexit destructor for 'CNavQuadTree::BlockedNode'' (row 0x0122AAD0, VC7.1 `_$E2` of the 0x012243D0 unit):
// the static node's destructor runs once, derived part first (the CANavQuadTreeNode vftable store), then the CBaseClassNonCopyable base.
// Self-contained model of the same class shape (the row object is the owner TU's; the leaf bytes and relocations are graded against retail).
#include <cstdio>
#include <new>
static int g_order = 0, g_nodeAt = 0, g_baseAt = 0;
class CBaseClassNonCopyable { public: virtual ~CBaseClassNonCopyable() { g_baseAt = ++g_order; } };
class CANavQuadTreeNode : public CBaseClassNonCopyable { public: ~CANavQuadTreeNode() { g_nodeAt = ++g_order; } };
class CNavBlockedQuadTreeNode : public CANavQuadTreeNode { };
static unsigned char g_storage[sizeof(CNavBlockedQuadTreeNode)];
static CNavBlockedQuadTreeNode* g_blocked;
static void AtExitDestructor() { g_blocked->CNavBlockedQuadTreeNode::~CNavBlockedQuadTreeNode(); }
int main()
{
    g_blocked = new (g_storage) CNavBlockedQuadTreeNode;
    AtExitDestructor();
    if (g_nodeAt == 1 && g_baseAt == 2) { std::printf("0122aad0_TEST PASS\n"); return 0; }
    std::printf("0122aad0_TEST FAIL\n");
    return 1;
}
