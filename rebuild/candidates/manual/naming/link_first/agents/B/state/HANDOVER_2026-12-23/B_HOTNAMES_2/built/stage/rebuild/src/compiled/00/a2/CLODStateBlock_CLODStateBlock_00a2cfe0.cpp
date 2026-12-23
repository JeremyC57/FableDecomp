// CLODStateBlock::~CLODStateBlock() -- release the counted bounding-box range, then destroy the bone-LOD map (clear the tree, free its header)
// Leaf: ??1CLODStateBlock@CMeshBankStateBlock@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2CFE0, length 100 bytes (padded to 112).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Label correction: the catalog "_Dest_val<..., std::pair<unsigned long, CCountedPointer<CFaction>>>" is propagated.
// The only caller is ~CMeshBankStateBlock @ 0x00A2D710 (slot 0 of vtable 0x0129CE7C is its deleting destructor
// 0x00A2D770), which runs this on its member at +0x14 between the set<CCharString> at +0x28 and the CBankStateBlock base.
// Ego_r.pdb CMeshBankStateBlock: State +4, LODState (CLODStateBlock) +0x14, AnimationState +0x2c (PDB offsets of the
// 12-byte retail trees: set at +0x28); CLODStateBlock = BoneLODs (map<CCharString, long>) +0, MinXYZRange
// (CCountedPointer<C3DBoundingBox>) +0x10 in the PDB, +0x0c with the 12-byte retail map.
// Callees: map<CCharString, long>::_M_erase(node) @ 0x0043020A, the count block's destroy (+4, object at +8 in ecx),
//          operator delete @ 0x00BFE9BC (count block), free @ 0x00BFEA14 (tree header).
// Shape: an empty user destructor out of line (the owner calls it); members die in reverse order: the counted pointer
// (inline release, both words nulled), then the STLport tree (inline clear(): erase from the root, leftmost / root /
// rightmost reset, count zeroed; then the header freed). One zero register (edi) serves every test and store.
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAEXXZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x004304E0's copy; a shared header emits it.
// Pick-any: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@J@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@J@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@J@std@@@3@@std@@QAE@XZ -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x004304E0's copy; a shared header emits it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY                  // 0x0043020A
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_NAMES_DTOR
#define FABLE_RETAIL_CMESHBANKSTATEBLOCK
#define FABLE_RETAIL_STLP_MAP
#include "engine/CMeshBankStateBlock.h"

extern template class std::_Rb_tree<CCharString, std::pair<const CCharString, long>, std::_Select1st<std::pair<const CCharString, long> >, std::less<CCharString>, std::allocator<std::pair<const CCharString, long> > >;

CMeshBankStateBlock::CLODStateBlock::~CLODStateBlock()
{
}
