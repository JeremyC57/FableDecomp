// CNavigatorAStar::~CNavigatorAStar() -- take this navigator out of its manager's route-calculation queue, then destroy the way-point Route, the OpenList heap, the three blocked quad-tree nodes and the A* States map, then ~CNavigatorBase
// Leaf: ??1CNavigatorAStar@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A1CB40, 164 bytes. Sole caller: the ??_G 0x00A224D0 (slot 0 of the CNavigatorAStar
//   vtable 0x0129CCCC).
// Identity: first store = vtable 0x0129CCCC (RTTI .?AVCNavigatorAStar@@ : CNavigatorBase : CClass : CBaseObject : CBaseClass),
//   whose slot 0 ??_G is the only caller; Ego_r.pdb ??1CNavigatorAStar@@UAE@XZ (user-declared virtual: the store stays).
// Callees: CNavigatorQueueManager::RemoveNavigatorFromQueue(const CNavigatorBase&) 0x00A155C0 (Ego_r.pdb 0x00B82AB0, FableWin.pdb
//   0x031C9A70); std::_List_base<CNavWayPoint>::~_List_base 0x00A214C0 (kept out of line by VC7.1, as retail);
//   CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 (three times: the inline ~CANavQuadTreeNode of each blocked node);
//   free 0x00BFEA14; the States tree's _M_erase 0x00A21640; ~CNavigatorBase 0x00A47180 (tail jump).
// Shape: the body is a call of CNavigatorQueueManager::RemoveNavigatorFromQueue(const CNavigatorBase&) reached through CNavigatorManager::GetNavigatorQueueManager() (FableWin.pdb) on NavigationManager +0x1C (the
//   queue at manager +0x2C). Members then die in reverse order: Route +0x8C (call), OpenList's heap vector +0x60 (free),
//   BlockedNodeAskedToGetTo +0x50 / BlockedEndNode +0x40 / BlockedStartNode +0x30 (CNavBlockedQuadTreeNode has no dtor of
//   its own -- no vtable store of its own -- so the user inline ~CANavQuadTreeNode stores 0x0129CBBC and calls the base
//   dtor), States +0x24 (STLport _Rb_tree::clear + header free).
// Layout (Ego_r.pdb less the Dinkumware container growth; engine/CNavigatorBase.h / CNavigatorManager.h agree): CNavigatorBase
//   PInterface +0x14, OnRoute +0x18, Interrupted +0x19, NavigationManager +0x1C, SteeringAgent +0x20; CNavigatorAStar States
//   +0x24 .. CullBack +0x94 (members after CullBack are not touched).
// Header debt: engine/CNavigatorBase.h, CClass.h, CNavBlockedQuadTreeNode.h, CANavQuadTreeNode.h and CNavigatorManager.h are
//   flattened (vptr words, opaque containers), so the chain is modelled locally with the PDB names; CBaseObject and
//   CBaseClassNonCopyable come from the retail headers. STLport 4.6 text (stl/_tree.h, _list.h/_list.c, _vector.h) in
//   namespace std, reduced to the members this destructor instantiates.
// ---- vector (stl/_vector.h)
// ---- list (stl/_list.h, stl/_list.c)
// ---- tree (stl/_tree.h)
#define FABLE_RETAIL_VT_CNAVIGATORASTAR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CNAVIGATORMANAGER
#define FABLE_RETAIL_CNAVIGATORMANAGER_QUEUE_PASS23
#define FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL
#define FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30
#define FABLE_RETAIL_CANAVQUADTREENODE_GENERATOR_CTOR
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#include "engine/C3DVector.h"
#include "stlport/fable_map.h"
#include "engine/CNavigatorAStar.h"

CNavigatorAStar::~CNavigatorAStar()
{
    NavigationManager->GetNavigatorQueueManager().RemoveNavigatorFromQueue(*this);
}
