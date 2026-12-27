// CNavQuadTreeNode::~CNavQuadTreeNode() -- delete each child node (TL, TR, BR, BL) unless it is the shared blocked node, clearing each pointer, then ~CANavQuadTreeNode
// Leaf: ??1CNavQuadTreeNode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A75C20, 123 bytes, tail jump to ~CBaseClassNonCopyable.
// Identity (proven): first store = vtable 0x0129DCD4, RTTI `.?AVCNavQuadTreeNode@@` (CNavQuadTreeNode : CANavQuadTreeNode :
//   CBaseClassNonCopyable : CBaseClass); the sole caller 0x00A7D903 is the scalar deleting dtor 0x00A7D900, slot 0 of that vtable.
//   Ego_r.pdb ??1CNavQuadTreeNode@@UAE@XZ. The second store 0x0129CBBC is CANavQuadTreeNode's vtable (its inline user dtor, as in
//   the landed ~CNavigatorAStar 0x00A1CB40).
// Callees: each child's scalar deleting destructor (slot 0, flag 1: `delete`), ~CBaseClassNonCopyable 0x0099A300 (tail jump).
// Data: CNavQuadTree::BlockedNode 0x013D2D2C (Ego_r.pdb static member, the shared blocked node; established spelling
//   ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A).
// Layout: engine/CNavQuadTreeNode.h offsets (flattened: vptr word, base bytes padded), so a local model: TLNode +0x10, TRNode
//   +0x14, BLNode +0x18, BRNode +0x1C; CANavQuadTreeNode Position +0x04 .. Blocked +0x0F (Ego_r.pdb). engine/CNavQuadTree.h
//   (flattened) does not declare the static BlockedNode, so CNavQuadTree is a one-member local model; engine/CANavQuadTreeNode.h
//   is flattened too (the landed ~CNavigatorAStar models it the same way).
// Shape: `if (p && p != &BlockedNode) delete p; p = 0;` in the order TL, TR, BR, BL (the null test comes first, unlike the
//   out-of-line SetTLNode family 0x00A75CA0, which tests the blocked node first -- so the setters are not what the dtor runs).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ORIGINAL_ACCESS
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE_GETLEAF_PASS26
#define FABLE_RETAIL_CNAVQUADTREENODE_RTTI_DECLS
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavQuadTree.h"

CNavQuadTreeNode::~CNavQuadTreeNode()
{
    if (TLNode && TLNode != CNavQuadTree::GetBlockedNode())
        delete TLNode;
    TLNode = 0;
    if (TRNode && TRNode != CNavQuadTree::GetBlockedNode())
        delete TRNode;
    TRNode = 0;
    if (BRNode && BRNode != CNavQuadTree::GetBlockedNode())
        delete BRNode;
    BRNode = 0;
    if (BLNode && BLNode != CNavQuadTree::GetBlockedNode())
        delete BLNode;
    BLNode = 0;
}