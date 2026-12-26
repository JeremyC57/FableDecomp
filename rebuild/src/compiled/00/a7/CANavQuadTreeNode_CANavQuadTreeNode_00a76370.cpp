// CANavQuadTreeNode::CANavQuadTreeNode(const C2DVector&, unsigned char, unsigned char) -- base, vtable, position, level, layer, leaf, not blocked
// Naming (naming wave 24): ~CBaseClassNonCopyable 0x0099A300 is protected virtual (Ego_r.pdb / FableWin.pdb ??1CBaseClassNonCopyable@@MAE@XZ, engine/CBaseClassNonCopyable.h).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A76370, length 55 bytes (+ int3 padding).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0.
// Vtable 0x0129CBBC CANavQuadTreeNode (rtti-vtables.tsv). Members from engine/CANavQuadTreeNode.h:
// Position (C2DVector X, Y) +0x4, QuadTreeLevel +0xc, NavLayer +0xd, LeafNode +0xe, Blocked +0xf.
// Shape: base call, vtable, the position copied memberwise (ecx, edx: a user copy constructor;
// a POD copy schedules the level byte store before Position.Y), the two byte
// arguments, then LeafNode = true and Blocked = false, all in init-list order. `ret 0Ch`.
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).
// Leaf: ??0CANavQuadTreeNode@@QAE@ABVC2DVector@@EE@Z
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CNAVREGION
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_GENERATOR_CTOR
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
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
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_NAV_BUILD_LEAF_VTABLE_PASS30
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_NAV_LEAF_DTOR_PASS33
#include "engine/CAFile.h"
#include "engine/CNavRegion.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavNavigableLeafNode.h"

CANavQuadTreeNode::CANavQuadTreeNode(const C2DVector& pos, unsigned char quad_tree_level, unsigned char nav_layer)
    : Position(pos), QuadTreeLevel(quad_tree_level), NavLayer(nav_layer), LeafNode(true), Blocked(false)
{
}

CNavQuadTreeNode::CNavQuadTreeNode(const C2DVector& pos, unsigned char quad_tree_level, unsigned char nav_layer, CAFile& file)
    : CANavQuadTreeNode(pos, quad_tree_level, nav_layer), TLNode(0), TRNode(0), BLNode(0), BRNode(0)
{
    CANavQuadTreeNode* child0;
    CANavQuadTreeNode* child1;
    CANavQuadTreeNode* child2;
    CANavQuadTreeNode* child3;
    LeafNode = false;
    file.Read(&child0, 4, false); TLNode = child0;
    file.Read(&child1, 4, false); TRNode = child1;
    file.Read(&child2, 4, false); BLNode = child2;
    file.Read(&child3, 4, false); BRNode = child3;
}

inline void advance(std::list<CNavRegion>::const_iterator& it, long n)   // STLport's __advance for a bidirectional iterator
{
    if (n > 0)
        while (n--)
            ++it;
    else
        while (n++)
            --it;
}

CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(unsigned char quad_tree_level, unsigned char nav_layer)
    : CANavQuadTreeNode(C2DVector(-1.0f, -1.0f), quad_tree_level, nav_layer)
{
    Blocked = true;
}

CNavNavigableLeafNode::CNavNavigableLeafNode(const C2DVector& position, unsigned char level, unsigned char layer, CAFile& file, const std::list<CNavRegion>& regions, bool readPreferability)
    : CANavQuadTreeNode(position, level, layer), PRegion(0)
{
    long regionIndex;
    file.Read(&regionIndex, 4, 0);
    if (regionIndex > 0) {
        std::list<CNavRegion>::const_iterator it = regions.begin();
        advance(it, regionIndex - 1);
        PRegion = const_cast<CNavRegion*>(&*it);
    }
    if (readPreferability)
        file.Read(&PreferabilityCost, 1, 0);
    else
        PreferabilityCost = 0x40;
    unsigned long numNeighbours;
    file.Read(&numNeighbours, 4, 0);
    Neighbours.resize(numNeighbours, 0);
    for (unsigned long i = 0; i < numNeighbours; ++i) {
        long index;
        file.Read(&index, 4, 0);
        Neighbours.Start[i] = (const CANavQuadTreeNode*)index;
    }
}
