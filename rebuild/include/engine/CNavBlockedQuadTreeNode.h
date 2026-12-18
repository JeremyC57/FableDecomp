#ifndef FABLE_ENGINE_CNAVBLOCKEDQUADTREENODE_H
#define FABLE_ENGINE_CNAVBLOCKEDQUADTREENODE_H
#ifdef FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
// Retail opt-in (2026-11-03, chunk 721 row 0x00A1CEB0): RTTI .?AVCNavBlockedQuadTreeNode@@ : CANavQuadTreeNode, vtable 0x0129DD3C,
// sizeof 0x10 (no members of its own). Ego_r ??0CNavBlockedQuadTreeNode@@QAE@EE@Z 0x00A768C0 (CNavigatorAStar's ctor builds three)
// and the user ??4CNavBlockedQuadTreeNode@@QAEABV0@ABV0@@Z 0x00A76240 (landed: skips self-assignment, copies +4..+0xd).
#ifndef FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE
#endif
#include "engine/CANavQuadTreeNode.h"
class CNavBlockedQuadTreeNode : public CANavQuadTreeNode {
public:
#ifdef FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
public:
    virtual bool HasNeighbours() const;
public:
    virtual long GetRegionID() const;
public:
    virtual ENavQuadTreeNodeType GetNodeType() const;
protected:
    virtual const CANavQuadTreeNode* GetLeafNodeAt(const C2DVector&) const;
protected:
#ifndef FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_RTTI_DECLS
    virtual bool MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);
#endif
protected:
#ifndef FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_RTTI_DECLS
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);
#endif
protected:
    virtual bool RemoveRegionZero();
protected:
    virtual unsigned long GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const;
protected:
    virtual void AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const;
protected:
    virtual void SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const;
protected:
    virtual void ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&);
public:
#endif
#ifdef FABLE_RETAIL_NAV_NODETYPE_ORIGINAL_POLYMORPHISM_PASS23
    // Both original PDBs: concrete override; native129dd3c+18 ->00a7d940 returns2.
    virtual ENavQuadTreeNodeType GetNodeType()const;
#endif
#ifdef FABLE_RETAIL_NAV_WIDTH_NODE_DTOR_PASS30
    // Concrete final overrides of the pure slots in the 0x0129CBBC base table.
    virtual bool HasNeighbours() const;
    virtual long GetRegionID() const;
protected:
    virtual const CANavQuadTreeNode* GetLeafNodeAt(const C2DVector&) const;
    virtual bool MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);
    virtual bool RemoveRegionZero();
    virtual unsigned long GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const;
    virtual void AddToIndexTable(long&, std::map<const CANavQuadTreeNode*, long>&) const;
    virtual void SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const;
    virtual void ConvertIndexesToPointers(const std::map<long, CANavQuadTreeNode*>&);
public:
#endif
    CNavBlockedQuadTreeNode(unsigned char, unsigned char);                               // 0x00A768C0
    const CNavBlockedQuadTreeNode& operator=(const CNavBlockedQuadTreeNode&);            // 0x00A76240
#ifdef FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_COPY
    // Nested opt-in (chunk 784, row 0x00A15890): Ego_r.pdb ??0CNavBlockedQuadTreeNode@@QAE@ABV0@@Z, out of line at 0x00A76900 (landed);
    // CNavigatorManager::OutputWorld copies the static blocked node GetNextNeighbour hands back (`push node ; call 0x00A76900`).
    CNavBlockedQuadTreeNode(const CNavBlockedQuadTreeNode&);                             // 0x00A76900
#endif
#ifdef FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_RTTI_DECLS
    // Opt-in (NF323, 2026-11-24, NF320 Q3): declarations only, no layout change. Each is the member the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the FableWin.pdb spelling (protected: `M`); each overrides the
    // CANavQuadTreeNode virtual at the same slot (no new slot).
    // 0x00A7D950 vtable 0x0129DD3C slot 12: ?MakeRegion@CNavBlockedQuadTreeNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
    // 0x00A7D960 vtable 0x0129DD3C slot 13: ?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavBlockedQuadTreeNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
protected:
    virtual bool MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);                                   // 0x00A7D950
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);   // 0x00A7D960
public:
#endif
#ifdef FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE_SELFROWS_AP_NBQ_1
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x00A7D920: ?HasNeighbours@CNavBlockedQuadTreeNode@@UBE_NXZ
public:
    virtual bool HasNeighbours() const;
    // row 0x00A7D930: ?GetRegionID@CNavBlockedQuadTreeNode@@UBEJXZ
public:
    virtual long GetRegionID() const;
    // row 0x00A7D940: ?GetNodeType@CNavBlockedQuadTreeNode@@UBE?AW4ENavQuadTreeNodeType@@XZ
public:
    virtual enum ENavQuadTreeNodeType GetNodeType() const;
    // row 0x00A7D970: ?RemoveRegionZero@CNavBlockedQuadTreeNode@@MAE_NXZ
protected:
    virtual bool RemoveRegionZero();
#endif
};
FABLE_STATIC_ASSERT_AT(21, sizeof(CNavBlockedQuadTreeNode) == 0x10);
#else // flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CNavBlockedQuadTreeNode = 0x10.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CNavBlockedQuadTreeNode {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _base_0x04[0xc];                           // +0x04 flattened base-class subobject(s)
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(39, sizeof(CNavBlockedQuadTreeNode) == 0x10);
FABLE_STATIC_ASSERT_AT(40, offsetof(CNavBlockedQuadTreeNode, __vftable) == 0x0);

#endif // FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#endif // FABLE_ENGINE_CNAVBLOCKEDQUADTREENODE_H
