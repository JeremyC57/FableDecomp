// Test (wfm4 NAVQT; R-WFM4-1): the row's own code on the real classes. It compiles against the engine headers the row uses, with the
// row's opt-ins; the row text after its includes (the placement helper) is pasted verbatim below, and the constructor under test is
// engine/CNavQuadTreeNode.h's inline one, the body this row's object emits at 0x00A7A570. The externals it calls are instrumented
// stubs: CBaseClassNonCopyable::CBaseClassNonCopyable() (0x0099A2F0) and CNavQuadTreeNode::Initialise (0x00A79B30). The checks are
// behavioural: call order (base constructor first, Initialise last and once), the state Initialise sees (position, level, layer,
// LeafNode / Blocked, four null children, the derived vtable already installed: a virtual call reaches CNavQuadTreeNode's slot),
// argument identity (the tree, the type and the id vector are passed by reference, and what Initialise writes reaches the caller).
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#include <new>
#include "engine/CNavQuadTreeNode.h"
#include <stdio.h>

// ---- row text (verbatim) ----
namespace {
// Fidelity: scaffolding, not retail (GOTCHAS nf86 / nf88; the 0x004538EB form): a placement construction through the header's inline
//   constructor, so this object emits the constructor out of line as a pick-any COMDAT. Internal to this TU (hashed name); never called.
void ReferenceNavQuadTreeNodeCtor(void* where, const C2DVector& pos, const CNavQuadTree& quad_tree, ENavQuadTreeNodeType& type_node_should_be,
                                  std::vector<unsigned __int64>& unique_ids_blocking)
{
    new (where) CNavQuadTreeNode(pos, 0, 0, quad_tree, type_node_should_be, unique_ids_blocking);
}
}
// ---- end of row text ----

static int g_step, g_baseCtorStep, g_initStep, g_initCalls, g_baseCtorCalls;
static const void* g_baseCtorThis;
struct Seen {
    const CNavQuadTreeNode* self; const CNavQuadTree* tree; ENavQuadTreeNodeType* type; std::vector<unsigned __int64>* ids;
    float x, y; unsigned char level, layer; bool leaf, blocked; const CANavQuadTreeNode* child[4]; long nodeTypeViaVtable;
};
static Seen g_seen;
static ENavQuadTreeNodeType g_writeType;
static unsigned __int64 g_writeId;

CBaseClass::CBaseClass() {}
CBaseClass::~CBaseClass() {}
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_baseCtorCalls; g_baseCtorStep = ++g_step; g_baseCtorThis = this; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() {}

void CNavQuadTreeNode::Initialise(const CNavQuadTree& quad_tree, ENavQuadTreeNodeType& type_node_should_be,
                                  std::vector<unsigned __int64>& unique_ids_blocking)
{
    ++g_initCalls; g_initStep = ++g_step;
    g_seen.self = this; g_seen.tree = &quad_tree; g_seen.type = &type_node_should_be; g_seen.ids = &unique_ids_blocking;
    g_seen.x = Position.X; g_seen.y = Position.Y; g_seen.level = QuadTreeLevel; g_seen.layer = NavLayer;
    g_seen.leaf = LeafNode; g_seen.blocked = Blocked;
    g_seen.child[0] = TLNode; g_seen.child[1] = TRNode; g_seen.child[2] = BLNode; g_seen.child[3] = BRNode;
    g_seen.nodeTypeViaVtable = (long)GetNodeType();            // CNavQuadTreeNode's slot (below) only if its vtable is installed
    type_node_should_be = g_writeType;
    unique_ids_blocking.push_back(g_writeId);
}
CNavQuadTreeNode::~CNavQuadTreeNode() {}
ENavQuadTreeNodeType CNavQuadTreeNode::GetNodeType() const { return NAV_QUAD_TREE_SWITCHABLE_NODE; }
bool CNavQuadTreeNode::HasNeighbours() const { return 0; }
long CNavQuadTreeNode::GetRegionID() const { return 0; }
const CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() const { return 0; }
CSmallVector<const CANavQuadTreeNode*, 8>* CANavQuadTreeNode::GetNeighbours() { return 0; }
bool CANavQuadTreeNode::IsNeighbourOf(const CANavQuadTreeNode*) const { return 0; }
const CNavRegion* CANavQuadTreeNode::GetRegion() const { return 0; }
unsigned char CANavQuadTreeNode::GetPreferabilityCost() const { return 0; }
bool CANavQuadTreeNode::IsSwitchable() const { return 0; }
bool CANavQuadTreeNode::IsSwitchableOn(unsigned __int64) const { return 0; }
void CANavQuadTreeNode::SetUpNeighboursWithLeaf(enum ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CANavQuadTreeNode::SetUpNeighbours(enum ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CANavQuadTreeNode::CalculateChildrenNeighbours() { }
void CANavQuadTreeNode::RemoveNeighbours() { }
const CANavQuadTreeNode* CNavQuadTreeNode::GetLeafNodeAt(const C2DVector&) const { return 0; }
bool CNavQuadTreeNode::MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavQuadTreeNode::AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&) { return 0; }
bool CNavQuadTreeNode::RemoveRegionZero() { return 0; }
unsigned long CNavQuadTreeNode::GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const { return 0; }
void CNavQuadTreeNode::SetUpNeighboursWithLeaf(ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CNavQuadTreeNode::SetUpNeighbours(ENavQuadTreeNeighbours, CANavQuadTreeNode*) { }
void CNavQuadTreeNode::CalculateChildrenNeighbours() { }
void CNavQuadTreeNode::RemoveNeighbours() { }
void CNavQuadTreeNode::AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const { }
void CNavQuadTreeNode::SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const { }
void CNavQuadTreeNode::ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&) { }

static int fails;
static void expect(bool ok, const char* what, int k) { if (!ok) { ++fails; printf("FAIL case %d: %s\n", k, what); } }

// One construction through `make`; checks everything the constructor promises.
static void run(int k, bool viaRow, float x, float y, unsigned char level, unsigned char layer)
{
    static double storage[sizeof(CNavQuadTreeNode) / sizeof(double) + 1];
    unsigned char* raw = (unsigned char*)storage;
    for (unsigned i = 0; i < sizeof(CNavQuadTreeNode); ++i) raw[i] = 0xCD;          // the constructor must overwrite every field
    static char treeStorage[0x88];                                                    // sizeof(CNavQuadTree); only its address is used
    const CNavQuadTree& tree = *reinterpret_cast<const CNavQuadTree*>(treeStorage + k % 4);
    ENavQuadTreeNodeType type = NAV_QUAD_TREE_NON_LEAF_NODE;
    std::vector<unsigned __int64> ids;
    ids.push_back(7);
    g_step = g_baseCtorStep = g_initStep = g_initCalls = g_baseCtorCalls = 0; g_baseCtorThis = 0;
    g_writeType = (ENavQuadTreeNodeType)(k % 4); g_writeId = 0x100000000ULL * (k + 1) + 3;
    C2DVector pos(x, y);
    CNavQuadTreeNode* n;
    if (viaRow) { ReferenceNavQuadTreeNodeCtor(storage, pos, tree, type, ids); n = (CNavQuadTreeNode*)storage; }
    else n = new (storage) CNavQuadTreeNode(pos, level, layer, tree, type, ids);
    expect(g_baseCtorCalls == 1 && g_baseCtorThis == n, "base constructor once, on this", k);
    expect(g_initCalls == 1 && g_baseCtorStep == 1 && g_initStep == 2, "base constructor first, then Initialise once", k);
    expect(g_seen.self == n && g_seen.tree == &tree && g_seen.type == &type && g_seen.ids == &ids, "Initialise gets this, tree, type, ids by reference", k);
    expect(g_seen.x == x && g_seen.y == y && g_seen.level == level && g_seen.layer == layer, "position, level, layer set before Initialise", k);
    expect(g_seen.leaf == true && g_seen.blocked == false, "LeafNode = true, Blocked = false before Initialise", k);
    expect(!g_seen.child[0] && !g_seen.child[1] && !g_seen.child[2] && !g_seen.child[3], "four null children before Initialise", k);
    expect(g_seen.nodeTypeViaVtable == NAV_QUAD_TREE_SWITCHABLE_NODE, "derived vtable installed before Initialise", k);
    expect(type == g_writeType && ids.size() == 2 && ids[0] == 7 && ids[1] == g_writeId, "Initialise's results reach the caller", k);
    expect(n->GetPosition().X == x && n->GetPosition().Y == y && n->GetNodeType() == NAV_QUAD_TREE_SWITCHABLE_NODE, "position and dynamic type after construction", k);
    expect(!n->TLNode && !n->TRNode && !n->BLNode && !n->BRNode, "children still null after construction (stub adds none)", k);
}

int main()
{
    run(0, true, 0.0f, 0.0f, 0, 0);                         // the row's own helper (level 0, layer 0)
    run(1, true, -12.5f, 1024.25f, 0, 0);
    const float xs[3] = { 3.5f, -700.0f, 65536.0f }, ys[3] = { 9.0f, 0.125f, -42.75f };
    int k = 2;
    for (int i = 0; i < 3; ++i)
        for (int level = 0; level < 7; level += 2)
            for (int layer = 0; layer < 3; ++layer)
                run(k++, false, xs[i], ys[(i + level) % 3], (unsigned char)level, (unsigned char)(layer * 3 + 1));
    if (fails) { printf("00a7a570_TEST FAIL (%d)\n", fails); return 1; }
    printf("00a7a570_TEST PASS (%d constructions)\n", k);
    return 0;
}
