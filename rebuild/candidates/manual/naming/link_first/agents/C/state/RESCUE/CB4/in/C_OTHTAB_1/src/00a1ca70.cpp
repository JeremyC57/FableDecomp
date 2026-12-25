// CNavigatorAStar::CNavigatorAStar(CNavigatorManager& manager, const CNavigatorExternalInterface& iface) -- CNavigatorBase(manager, 3, iface), empty state map, unblocked nodes, empty open list and route, unknown last position
// Leaf: ??0CNavigatorAStar@@AAE@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A1CA70, 194 bytes, `ret 8`.
// Identity: Ego_r.pdb `??0CNavigatorAStar@@AAE@AAVCNavigatorManager@@ABVCNavigatorExternalInterface@@@Z` (private);
//   the vtable stored is CNavigatorAStar's 0x0129CCCC (rtti-vtables.tsv), the only caller is CNavigatorAStar::Create
//   0x00A1CBF0 (operator new 0xC4). The catalog label "_global::CNavigatorBase_ctor" names the base instead.
// Callees: CNavigatorBase::CNavigatorBase(CNavigatorManager&, unsigned long type = 3, const CNavigatorExternalInterface&)
//   0x00A47110, CNavBlockedQuadTreeNode::CNavBlockedQuadTreeNode(uchar, uchar) 0x00A768C0 (x3), malloc 0x00BFEA0E.
// Layout (retail STLport, 0xC4 bytes; PDB is 0xD4 with Dinkumware containers): States map +0x24 (12 bytes, node
//   0x28), three CNavBlockedQuadTreeNode +0x30/+0x40/+0x50, OpenList (CPriorityQueue = STLport vector, 12 bytes)
//   +0x60, GoalNode +0x6C, GoalPosition +0x70, NodeAskedToGetTo +0x78, PosAskedToGetTo +0x7C,
//   LastNavigableNodeVisited +0x88, Route (STLport list, 4 bytes, node 0x14) +0x8C, CullFront/CullBack +0x90/+0x94,
//   LastWayPointVisited +0x98, StringLeadPosition +0xA0, LastKnownNavPos +0xA8, LastKnownNavSpeed +0xB4,
//   LastKnownNavLayer +0xB8, then the eight bool/uchar flags +0xBC..+0xC3 (Initialised +0xBD).
// Shape: the init list in member order; the STLport map and list constructors are inlined (header node malloc'd,
//   colour red, root 0, leftmost/rightmost = header; list sentinel self-linked). Built without /EHsc, so no unwind.
//   The generated engine/CNavigatorBase.h is a flat POD (void* vftable) and cannot host a constructor; the model
//   keeps a local polymorphic base.
#define FABLE_RETAIL_VT_CNAVIGATORASTAR
#define FABLE_RETAIL_CNAVIGATORASTAR_CTOR_PASS23
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#include "engine/C3DVector.h"
#include "engine/CNavigatorAStar.h"

CNavigatorAStar::CNavigatorAStar(CNavigatorManager& manager, const CNavigatorExternalInterface& external_interface)
    : CNavigatorBase(manager, 3, external_interface)
    , BlockedStartNode(0, 0)
    , BlockedEndNode(0, 0)
    , BlockedNodeAskedToGetTo(0, 0)
    , LastNavigableNodeVisited(0)
    , LastKnownNavPos(-1.0f, -1.0f, -1.0f)
    , LastKnownNavSpeed(-1.0f)
    , LastKnownNavLayer(-1)
    , Initialised(false)
{
}
