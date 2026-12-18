#ifndef FABLE_ENGINE_CNAVSWITCHABLELEAFNODE_H
#define FABLE_ENGINE_CNAVSWITCHABLELEAFNODE_H
#ifdef FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
// Retail opt-in (chunk 2054, row 0x00A7AF60 CNavQuadTree::LoadFromFile): RTTI .?AVCNavSwitchableLeafNode@@ : CNavNavigableLeafNode,
// vtable 0x0129DE04, sizeof 0x30 (`push 30h ; call operator new` at 0x00A7B55F). Members: Ego_r.pdb UniqueIDsOpen +0x20
// (CVectorMap<unsigned __int64, bool>). Methods: Ego_r.pdb ??0CNavSwitchableLeafNode@@QAE@ABVC2DVector@@EEAAVCAFile@@ABV?$list@
// VCNavRegion@@..@std@@_N@Z (0x00A79A30) and ?SetAsBlocked@CNavSwitchableLeafNode@@QAEX_K_N@Z (0x00A78800).
#ifndef FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#endif
#include "engine/CNavNavigableLeafNode.h"
#include "engine/CVectorMap.h"
class CNavSwitchableLeafNode : public CNavNavigableLeafNode {
public:
#ifdef FABLE_RETAIL_NAVQUADTREE_BUILD_PASS30
public:
    virtual bool HasNeighbours() const;
public:
    virtual long GetRegionID() const;
public:
    virtual ENavQuadTreeNodeType GetNodeType() const;
protected:
    virtual bool MakeRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);
protected:
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(const CNavRegion*, std::list<CANavQuadTreeNode*>&);
protected:
    virtual bool RemoveRegionZero();
protected:
    virtual unsigned long GetMemoryUsage(unsigned long&, unsigned long&, unsigned long&, unsigned long&) const;
protected:
    virtual void SaveToFile(CAFile&, const std::map<const CANavQuadTreeNode*, long>&, bool, const C2DVector&) const;
public:
#endif
    CNavSwitchableLeafNode(const C2DVector& position, unsigned char quadTreeLevel, unsigned char navLayer, CAFile& file,
                           const std::list<CNavRegion>& regions, bool readPreferability);          // 0x00A79A30
#ifdef FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_GENERATOR_CTOR
    // NF76 opt-in (row 0x00A79930): Ego_r.pdb ??0CNavSwitchableLeafNode@@QAE@ABVC2DVector@@EEEABV?$vector@_KV?$allocator@_K@std@@@std@@@Z
    // (the generator ctor; needs the CANAVQUADTREENODE / CNAVNAVIGABLELEAFNODE GENERATOR_CTOR opt-ins). Declaration only.
    CNavSwitchableLeafNode(const C2DVector& pos, unsigned char quad_tree_level, unsigned char nav_layer, unsigned char preferability_cost,
                           const std::vector<unsigned __int64>& unique_ids);                    // 0x00A79930
#endif
    void SetAsBlocked(unsigned __int64 uniqueID, bool blocked);                  // 0x00A78800
#ifdef FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_SETASBLOCKED
    // Re-port opt-in (audit h3c2b, 2026-11-20, rows 0x00A78800 SetAsBlocked / 0x00A773E0 IsEveryUniqueIDOpen): the two private members
    // SetAsBlocked calls. Ego_r.pdb ?IsEveryUniqueIDOpen@CNavSwitchableLeafNode@@ABE_NXZ (0x00A773E0) and
    // ?Unlock@CNavSwitchableLeafNode@@AAEXPBVCNavRegion@@@Z (0x00A77420; Ego_d.pdb parameter pregion). Declarations only.
private:
    bool IsEveryUniqueIDOpen() const;                                            // 0x00A773E0
    void Unlock(const CNavRegion* pregion);                                      // 0x00A77420
public:
#endif
    CVectorMap<unsigned __int64, bool> UniqueIDsOpen;                            // +0x20
#ifdef FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00A75C10: ?GetPreferabilityCost@CNavSwitchableLeafNode@@UBEEXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual unsigned char GetPreferabilityCost() const;
    // 0x00A76530: ?HasNeighbours@CNavSwitchableLeafNode@@UBE_NXZ (Ego_r.pdb + FableWin.pdb)
    virtual bool HasNeighbours() const;
    // 0x00A84E00: ?GetNodeType@CNavSwitchableLeafNode@@UBE?AW4ENavQuadTreeNodeType@@XZ (FableWin.pdb)
    virtual ENavQuadTreeNodeType GetNodeType() const;
    // 0x00A84E10: ?IsSwitchable@CNavSwitchableLeafNode@@UBE_NXZ (FableWin.pdb)
    virtual bool IsSwitchable() const;
    // 0x00A84E30: ?RemoveRegionZero@CNavSwitchableLeafNode@@MAE_NXZ (FableWin.pdb)
protected:
    virtual bool RemoveRegionZero();
public:
#endif
#ifdef FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_SELFROWS_PL_A2_1
    // autoport opt-in (add-only, off by default): retail declarations this header lacks (Ego_r.pdb / FableWin.pdb spellings).
    // row 0x00A75C00: ?GetRegion@CNavSwitchableLeafNode@@UBEPBVCNavRegion@@XZ
public:
    virtual class CNavRegion const * GetRegion() const;
    // row 0x00A84E20: ?AddNavigableNodeNeighbouringSwitchableNodeToRegion@CNavSwitchableLeafNode@@MAE_NPBVCNavRegion@@AAV?$list@PAVCANavQuadTreeNode@@V?$allocator@PAVCANavQuadTreeNode@@@std@@@std@@@Z
protected:
    virtual bool AddNavigableNodeNeighbouringSwitchableNodeToRegion(class CNavRegion const * region, class std::list<class CANavQuadTreeNode *, class std::allocator<class CANavQuadTreeNode *> > & a1);
#endif
};
FABLE_STATIC_ASSERT_AT(20, sizeof(CNavSwitchableLeafNode) == 0x30);
#else // flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CNavSwitchableLeafNode = 0x34.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CNavSwitchableLeafNode = 0x30.
// Retail evidence: 2 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
class CNavSwitchableLeafNode {
public:
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x3];                            // +0x0c
    unsigned char m_disabled;                                // +0x0f retail-only unsigned char (previous header)
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char _pad_0x14[0x4];                            // +0x14
    unsigned char f_18;                                      // +0x18 retail-only unsigned char (CNavSwitchableLeafNode_HasNeighbours_00a76530.cpp)
    unsigned char _pad_0x19[0x3];                            // +0x19
    unsigned char b1c;                                       // +0x1c retail-only unsigned char (previous header)
    unsigned char _pad_0x1d[0x3];                            // +0x1d
    unsigned char UniqueIDsOpen[0x10];                       // +0x20 CVectorMap<unsigned___int64,bool,CKeyPairCompareLess<unsigned___int64,bool>_>
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(49, sizeof(CNavSwitchableLeafNode) == 0x30);
FABLE_STATIC_ASSERT_AT(50, offsetof(CNavSwitchableLeafNode, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(51, offsetof(CNavSwitchableLeafNode, m_disabled) == 0xf);
FABLE_STATIC_ASSERT_AT(52, offsetof(CNavSwitchableLeafNode, f_18) == 0x18);
FABLE_STATIC_ASSERT_AT(53, offsetof(CNavSwitchableLeafNode, b1c) == 0x1c);
FABLE_STATIC_ASSERT_AT(54, offsetof(CNavSwitchableLeafNode, UniqueIDsOpen) == 0x20);

#endif // retail opt-in
#endif // FABLE_ENGINE_CNAVSWITCHABLELEAFNODE_H
