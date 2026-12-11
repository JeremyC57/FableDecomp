#define FABLE_RETAIL_NAV_QUAD_TREE_BLOCKED_NODE_ACCESS_PASS32
#define FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE
// `dynamic atexit destructor for 'CNavQuadTree::BlockedNode'' -- the implicit ~CNavBlockedQuadTreeNode on the static node: the inline
// ~CANavQuadTreeNode (its vftable store), then ~CBaseClassNonCopyable 0x0099A300 as the tail jump
// Leaf: ?Cons_val_std_allocator_std_pair_EHeroMorphType_CParticleMorphs_CEntry_std_pair_EHeroMorphType_CParticleMorphs_CEntry_std_pair_enum_EHeroMorphType_class_CParticleMorphs_CEntry_const@@YIXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0122AAD0, registered with atexit by the dynamic initializer 0x012243D0.
// wfb1 (2026-12-01): was AutoTinyFieldTarget::Invoke on a stand-in object with the vftable typed in as a number; now the destructor of
// the header's CNavQuadTree::BlockedNode (0x013D2D2C, the spelling the initializer row 0x012243D0 binds). The self is still the
// propagated-label stand-in (the compiler's own atexit function has a TU-local name; NAME_FIXES land0311g).
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS   // slots 16..22: the ??_7CANavQuadTreeNode@@6B@ this TU emits has retail's 23 slots (16 without it)
#include "stlport/fable_map.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"
void __fastcall Cons_val_std_allocator_std_pair_EHeroMorphType_CParticleMorphs_CEntry_std_pair_EHeroMorphType_CParticleMorphs_CEntry_std_pair_enum_EHeroMorphType_class_CParticleMorphs_CEntry_const()
{
    CNavQuadTree::GetBlockedNode()->CNavBlockedQuadTreeNode::~CNavBlockedQuadTreeNode();
}
