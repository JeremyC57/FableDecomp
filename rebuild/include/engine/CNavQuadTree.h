#ifndef FABLE_ENGINE_CNAVQUADTREE_H
#define FABLE_ENGINE_CNAVQUADTREE_H
#ifdef FABLE_RETAIL_NAV_QUAD_TREE_STATIC_ACCESS_PASS32
// The navigation binders that use only static members need no CNavQuadTree object layout.
// Both PDBs identify the private BlockedNode, the public fastcall accessor and the two static methods below.
#ifdef FABLE_RETAIL_CNAVQUADTREE_ISACTIONPOINT_ONE
class C2DVector;
#endif
class CNavBlockedQuadTreeNode;
class CNavQuadTree {
private:
    static CNavBlockedQuadTreeNode BlockedNode;
public:
    static CNavBlockedQuadTreeNode* __fastcall GetBlockedNode() { return &BlockedNode; }
    static float __fastcall GetSmallestNodeSize();
    static void __fastcall SetBlockedNode(float, float, long, long);
#ifdef FABLE_RETAIL_CNAVQUADTREE_ISACTIONPOINT_ONE
public:
    bool IsActionPoint(C2DVector const&) const;
#endif
};
#elif defined(FABLE_RETAIL_CNAVQUADTREE)
// Retail opt-in (2026-11-03, chunk 736 rows 0x00A78E20 IsAreaClear / 0x00A7A0A0 SetUpRegions): the polymorphic retail class.
// RTTI .?AVCNavQuadTree@@ : CBaseClassNonCopyable, vtable 0x0129DE64; sizeof 0x88 (ctor 0x00A7A760, `new(0x88)` at 0x00A15748).
// Members: Ego_r.pdb names in PDB order at STLport sizes. MapPos sits at +7 because C2DVector is byte-packed in retail
// (FABLE_RETAIL_C2DVECTOR; IsAreaClear reads `fsub [edi+7]` / `[edi+0Bh]`, MapWidth +0x10). NavigationLayers elements are
// 0x28 bytes (`lea ecx,[eax+eax*4] ; [edx+ecx*8+0Ch]`): Nodes +0, LineLists +0xC, SwitchableLineLists +0x18 (16-byte entries,
// list at +8). Methods: Ego_r.pdb spellings (IsAreaClear QBE, IsAreaBlockedByLines ABE, SetUpRegions AAE, GetNodeAt QBE,
// LoadFromFile QAE); the static BlockedNode is ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A (private; Ego_r dynamic
// initializer; 0x013D2D2C).
#ifndef FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#endif
#ifndef FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF
#endif
#ifndef FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#endif
#include <stddef.h>
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/C2DLineF.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CCountedPointer.h"
#include "engine/CBaseClassNonCopyable.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavRegion.h"
#include "engine/CNavigationPosition.h"
class CNavBlockedQuadTreeNode;
class CNavConnectorNode;
class CAFile;
class C2DBoxI;
class CASuspendableProcess;
class CNavigationTransitionPoint {                                       // Ego_r.pdb: Position +0, Layer1 +8, Layer2 +0xC
public:
#ifdef FABLE_RETAIL_CWORLDMAP_NAVIGATION_AREA_UPDATE_PASS31
    // FableWin public constructor and the 16-byte values appended in retail.
    CNavigationTransitionPoint() {}
    CNavigationTransitionPoint(const C2DVector& pos, long first, long second)
        : Position(pos), Layer1(first), Layer2(second) {}
#endif
    C2DVector Position;
    long      Layer1;
    long      Layer2;
};
class CNavQuadTree : public CBaseClassNonCopyable {
public:
    class CNavigationLayer {                                             // Ego_r.pdb CNavQuadTree::CNavigationLayer, 0x28 in retail
    public:
        CArray<CANavQuadTreeNode*> Nodes;                                                    // +0x00
        std::vector<std::list<C2DLineF> > LineLists;                                         // +0x0c
        CVectorMap<unsigned __int64, std::list<C2DLineF> > SwitchableLineLists;              // +0x18
    };
    bool          Initialised;                                           // +0x04
    bool          Activated;                                             // +0x05
    bool          Initialising;                                          // +0x06
    C2DVector     MapPos;                                                // +0x07
    float         MapWidth;                                              // +0x10
    float         MapHeight;                                             // +0x14
    long          MapIndex;                                              // +0x18
    std::vector<CNavigationLayer> NavigationLayers;                      // +0x1c
    std::vector<CNavigationTransitionPoint> TransitionPoints;            // +0x28
    std::vector<unsigned char> TopologyWeights;                          // +0x34
    CVectorMap<unsigned __int64, CANavQuadTreeNode*> SwitchableNodes;    // +0x40
    std::vector<CNavigationPosition> ActionPoints;                       // +0x50
    std::vector<C2DBoxF> DetailedAreas;                                  // +0x5c
    std::vector<CNavigationPosition> RegionSeeds;                        // +0x68
    std::list<CNavRegion> Regions;                                       // +0x74
    CVectorMap<long, CCountedPointer<CNavConnectorNode> > ConnectorNodes;   // +0x78
private:
    // 0x013D2D2C ?BlockedNode@CNavQuadTree@@0VCNavBlockedQuadTreeNode@@A: private static. Ego_r and FableWin type records give LF_STMEMBER
    // access private in CNavQuadTree's field list (advisor kit r07 STMEMBER.txt), Ego_d PUB32 spells it @0. Members of CNavQuadTree use it
    // directly; everything else goes through the PDB accessor GetBlockedNode() below (no friend).
    static CNavBlockedQuadTreeNode BlockedNode;
public:
    // FableWin.pdb ?GetBlockedNode@CNavQuadTree@@SIPAVCNavBlockedQuadTreeNode@@XZ (static __fastcall; FableWin GetNodeAt calls it at
    // 0x03293E91), inline in retail. Was the hand3c opt-in FABLE_RETAIL_CNAVQUADTREE_GETBLOCKEDNODE (still accepted, now a no-op).
    static CNavBlockedQuadTreeNode* __fastcall GetBlockedNode() { return &BlockedNode; }
#ifdef FABLE_RETAIL_NAV_ACTIVATE_MAP_PASS30
    bool IsActivated() const { return Activated; }
    void Activate();
    void LinkToNeighbouringMaps(const class CNavigatorManager&);
#endif
#ifdef FABLE_RETAIL_CNAVQUADTREE_SMALLESTNODESIZE
    // Nested opt-in (chunk 857, row 0x00A1C010 CNavigatorAStar::CullWayPoints): Ego_r.pdb ?GetSmallestNodeSize@CNavQuadTree@@SIMXZ,
    // retail 0x00A76320 (static __fastcall, `fld 0.5 ; ret`; landed siblings 0x00A15140 / 0x00A472F0 bind the same spelling; called
    // with no `this` at 0x00A1C1E9 / 0x00A1C58A).
    static float __fastcall GetSmallestNodeSize();                       // 0x00A76320
#endif
#ifdef FABLE_RETAIL_CNAVQUADTREE_SETBLOCKEDNODE
    // NF41 opt-in (2026-11-16, row 0x00A76340): Ego_r.pdb ?SetBlockedNode@CNavQuadTree@@SIXMMJJ@Z (static __fastcall: the floats on
    // the stack, layer in ecx, level in edx); it fills the static BlockedNode (Position +4, QuadTreeLevel +0xC, NavLayer +0xD).
    // The landed callers 0x00A15140 / 0x00A472F0 already bind this spelling. Declaration only.
    static void __fastcall SetBlockedNode(float x, float y, long navLayer, long level);   // 0x00A76340
#endif
#ifdef FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
    const std::vector<C2DBoxF>& GetDetailedAreas() const { return DetailedAreas; }
    bool IsAreaAllSamePreferability(const CANavQuadTreeNode* node) const;
#endif
#ifdef FABLE_RETAIL_NAV_AREA_INITIALISE_PASS30
    void Initialise(const class CNavigationAreaInit& init);
    unsigned long GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const;
private:
    void CalculateNeighbours(std::vector<CANavQuadTreeNode*>&) const;
    void InitialiseLines(std::vector<std::list<C2DLineF> >&,const std::vector<C2DLineF>&) const;
    bool IsActionPointReachable(const CNavigationPosition&) const;
public:
#endif
    virtual ~CNavQuadTree();                                             // slot 0
    const CANavQuadTreeNode* GetNodeAt(const C2DVector& pos, long layer) const;          // 0x00A770B0
    unsigned char GetPreferabilityCostForNode(const CANavQuadTreeNode* node) const;   // 0x00A76E00 (chunk 747; Ego_r QBEEPBV..)
    bool IsAreaClear(const CANavQuadTreeNode* node, bool& switchable, std::vector<unsigned __int64>& ids) const;  // 0x00A78E20
    bool LoadFromFile(CAFile& file, long mapIndex, const C2DBoxI& area, CASuspendableProcess& process);           // 0x00A7AF60
#ifdef FABLE_RETAIL_CNAVQUADTREE_SAVETOFILE
    // Nested opt-in (chunk Q22, row 0x00A78B20): Ego_r.pdb / FableWin.pdb ?SaveToFile@CNavQuadTree@@QBEXAAVCAFile@@@Z.
    void SaveToFile(CAFile& file) const;                                 // 0x00A78B20
#endif
private:
#ifdef FABLE_RETAIL_CNAVQUADTREE_CLEARNODES
    // NF61 opt-in (round 7, row 0x00A7A7F0 ~CNavQuadTree): Ego_r.pdb ?ClearNodes@CNavQuadTree@@AAEXXZ (private), out of line at
    // 0x00A792E0 (the destructor's first call). Declaration only.
    void ClearNodes();                                                   // 0x00A792E0
#endif
    bool IsAreaBlockedByLines(const C2DBoxF& area, const std::vector<const std::list<C2DLineF>*>& lineLists) const;  // 0x00A76F30
#ifdef FABLE_RETAIL_CNAVQUADTREE_UPDATELINES
    // Opt-in (hand3c3, row 0x00A781A0): Ego_r.pdb / Ego_d.pdb ?UpdateLines@CNavQuadTree@@ABEXAAV?$vector@V?$list@VC2DLineF@@..@std@@..@std@@
    // ABV?$vector@VC2DLineF@@..@3@ABVC2DBoxI@@@Z (private const; Ego_d parameters line_lists, lines, update_area). Declaration only.
    void UpdateLines(std::vector<std::list<C2DLineF> >& line_lists, const std::vector<C2DLineF>& lines, const C2DBoxI& update_area) const;   // 0x00A781A0
#endif
#ifdef FABLE_RETAIL_CNAVQUADTREE_CONNECTMAPEDGES
    // hand3c2 opt-in (rows 0x00A793D0 / 0x00A79680): Ego_r.pdb / FableWin.pdb ?ConnectHorizantalMapEdge@CNavQuadTree@@AAEXMMABVCNavigatorManager@@@Z
    // and ?ConnectVerticalMapEdge@CNavQuadTree@@AAEXMMABVCNavigatorManager@@@Z (private, the PDB spelling "Horizantal"); parameter names
    // Ego_d.pdb. Declarations only.
    void ConnectHorizantalMapEdge(float this_map_y, float adjacent_map_y, const class CNavigatorManager& nav_manager);   // 0x00A793D0
    void ConnectVerticalMapEdge(float this_map_x, float adjacent_map_x, const class CNavigatorManager& nav_manager);     // 0x00A79680
#endif
    void SetUpRegions(long mapIndex);                                    // 0x00A7A0A0
#ifdef FABLE_RETAIL_CNAVQUADTREE_JOINNAVIGATIONLAYERS
    // NF161 opt-in (q4782, row 0x00A77480): Ego_r.pdb 0x00BBD2C0 / FableWin.pdb 0x03291790 ?JoinNavigationLayers@CNavQuadTree@@AAEXXZ (private).
    // Declaration only.
    void JoinNavigationLayers();                                         // 0x00A77480
#endif
#ifdef FABLE_RETAIL_CNAVQUADTREE_VERIFYTRANSITIONPOINTS
    // NF161 opt-in (q4782, row 0x00A77500): Ego_r.pdb 0x00BBD380 / FableWin.pdb 0x03291A20 ?VerifyTransitionPoints@CNavQuadTree@@ABEXXZ
    // (private const; Ego_r donor order JoinNavigationLayers / VerifyTransitionPoints = retail 0x00A77480 / 0x00A77500). Declaration only.
    void VerifyTransitionPoints() const;                                 // 0x00A77500
#endif
#ifdef FABLE_RETAIL_CNAVQUADTREE_ISACTIONPOINT_ONE
public:
    bool IsActionPoint(C2DVector const&) const;
#endif
};
FABLE_STATIC_ASSERT_AT(89, sizeof(CNavQuadTree) == 0x88);
FABLE_STATIC_ASSERT_AT(90, offsetof(CNavQuadTree, MapPos) == 0x7);
FABLE_STATIC_ASSERT_AT(91, offsetof(CNavQuadTree, MapWidth) == 0x10);
FABLE_STATIC_ASSERT_AT(92, offsetof(CNavQuadTree, NavigationLayers) == 0x1c);
FABLE_STATIC_ASSERT_AT(93, offsetof(CNavQuadTree, TopologyWeights) == 0x34);
FABLE_STATIC_ASSERT_AT(94, offsetof(CNavQuadTree, RegionSeeds) == 0x68);
FABLE_STATIC_ASSERT_AT(95, offsetof(CNavQuadTree, Regions) == 0x74);
FABLE_STATIC_ASSERT_AT(96, sizeof(CNavQuadTree::CNavigationLayer) == 0x28);
#else // FABLE_RETAIL_CNAVQUADTREE: the generated flattened layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CNavQuadTree = 0xb0.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CNavQuadTree = 0x88.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CNavQuadTree {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    bool          Initialised;                               // +0x04
    bool          Activated;                                 // +0x05
    bool          Initialising;                              // +0x06
    unsigned char MapPos[0x9];                               // +0x07 C2DVector
    float         MapWidth;                                  // +0x10
    float         MapHeight;                                 // +0x14
    long          MapIndex;                                  // +0x18
    unsigned char NavigationLayers[0xc];                     // +0x1c vector<CNavQuadTree::CNavigationLayer,std::allocator<CNavQuadTree::CNavigationLayer>_>
    unsigned char TransitionPoints[0xc];                     // +0x28 vector<CNavigationTransitionPoint,std::allocator<CNavigationTransitionPoint>_>
    unsigned char TopologyWeights[0xc];                      // +0x34 vector<unsigned_char,std::allocator<unsigned_char>_>
    unsigned char SwitchableNodes[0x10];                     // +0x40 CVectorMap<unsigned___int64,CANavQuadTreeNode_*,CKeyPairCompareLess<unsigned___int64,CANavQuadTreeNode_*>_>
    unsigned char ActionPoints[0xc];                         // +0x50 vector<CNavigationPosition,std::allocator<CNavigationPosition>_>
    unsigned char DetailedAreas[0xc];                        // +0x5c vector<C2DBoxF,std::allocator<C2DBoxF>_>
    unsigned char RegionSeeds[0xc];                          // +0x68 vector<CNavigationPosition,std::allocator<CNavigationPosition>_>
    unsigned char Regions[0x4];                              // +0x74 list<CNavRegion,std::allocator<CNavRegion>_>
    unsigned char ConnectorNodes[0x10];                      // +0x78 CVectorMap<long,CCountedPointer<CNavConnectorNode>,CKeyPairCompareLess<long,CCountedPointer<CNavConnectorNode>_>_>
#ifdef FABLE_RETAIL_CNAVQUADTREE_ISACTIONPOINT_ONE
public:
    bool IsActionPoint(C2DVector const&) const;
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(130, sizeof(CNavQuadTree) == 0x88);
FABLE_STATIC_ASSERT_AT(131, offsetof(CNavQuadTree, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(132, offsetof(CNavQuadTree, Initialised) == 0x4);
FABLE_STATIC_ASSERT_AT(133, offsetof(CNavQuadTree, Activated) == 0x5);
FABLE_STATIC_ASSERT_AT(134, offsetof(CNavQuadTree, Initialising) == 0x6);
FABLE_STATIC_ASSERT_AT(135, offsetof(CNavQuadTree, MapPos) == 0x7);
FABLE_STATIC_ASSERT_AT(136, offsetof(CNavQuadTree, MapWidth) == 0x10);
FABLE_STATIC_ASSERT_AT(137, offsetof(CNavQuadTree, MapHeight) == 0x14);
FABLE_STATIC_ASSERT_AT(138, offsetof(CNavQuadTree, MapIndex) == 0x18);
FABLE_STATIC_ASSERT_AT(139, offsetof(CNavQuadTree, NavigationLayers) == 0x1c);
FABLE_STATIC_ASSERT_AT(140, offsetof(CNavQuadTree, TransitionPoints) == 0x28);
FABLE_STATIC_ASSERT_AT(141, offsetof(CNavQuadTree, TopologyWeights) == 0x34);
FABLE_STATIC_ASSERT_AT(142, offsetof(CNavQuadTree, SwitchableNodes) == 0x40);
FABLE_STATIC_ASSERT_AT(143, offsetof(CNavQuadTree, ActionPoints) == 0x50);
FABLE_STATIC_ASSERT_AT(144, offsetof(CNavQuadTree, DetailedAreas) == 0x5c);
FABLE_STATIC_ASSERT_AT(145, offsetof(CNavQuadTree, RegionSeeds) == 0x68);
FABLE_STATIC_ASSERT_AT(146, offsetof(CNavQuadTree, Regions) == 0x74);
FABLE_STATIC_ASSERT_AT(147, offsetof(CNavQuadTree, ConnectorNodes) == 0x78);

#endif // FABLE_RETAIL_CNAVQUADTREE
#endif // FABLE_ENGINE_CNAVQUADTREE_H
