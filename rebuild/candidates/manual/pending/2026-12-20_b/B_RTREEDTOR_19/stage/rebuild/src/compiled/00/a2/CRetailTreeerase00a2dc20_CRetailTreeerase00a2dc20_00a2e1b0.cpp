// std::_Rb_tree<...>::~_Rb_tree() of the map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > tree -- STLport 4.6 _tree.h destructor: clear() inline (when the tree holds nodes,
//   _M_erase 0x00A2DC20 on the root, then the header's left / parent / right reset and the count zeroed), then the inline _Rb_tree_base destructor
//   frees the header node (free 0x00BFEA14)
// Leaf: ??1?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2E1B0, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_19, ruling R-B1-2; witness per A log 2657): the tree type is the proven callee's: 0x00A2DC20 is STLport _M_erase of map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > (CMeshDataBank::LipSyncAnimations, Ego_r.pdb; see that
//   row). Retail holds two byte-identical bodies over that callee, 0x00A2E1B0 and 0x00A2E240 (no identical-code folding): the tree's destructor and the
//   container's (which holds the tree as its member _M_t and inlines this whole body).
// Order (R-B1-2 step 2): (a) PDB name sets: FableWin.pdb (a Dinkumware build) holds the ~map spelling (the same mangled name as STLport's container destructor)
//   but no STLport ??1?$_Rb_tree, and its addresses do not order retail's; (b) $MAP has no name at either address; (c) retail neighbours
//   (c) retail neighbours: 0x00A2E1B0 directly follows 0x00A2DEF0, the insert_unique of exactly this _Rb_tree instantiation (a non-stand-in name), and no other container over this tree exists (PDB name sets: map only; census: map / _Rb_tree only).
//   That is A's positive witness (rule log 2657, tree-dtor twin placed by the tree's own member run): lower = ~_Rb_tree. 0x00A2E240 follows the stand-in
//   ctor 0x00A2E200 and precedes map::operator[] 0x00A2E290 (container member), consistent with ~map.
//   Best-evidence name (descriptive_names.tsv line).
// Was the stand-in ??1CRetailTree_erase00a2dc20@@QAE@XZ over a local node model, shared with 0x00A2E240 (group-1 collision).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CARRAY_PUSHBACK_VALUE_DECL_PASS27
#define FABLE_RETAIL_CARRAY_AT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAINPUTSTREAM_ORIGINAL_READ_SCOPE
#define FABLE_RETAIL_STLP_MAP
#include "fable_string.h"
#include "engine/CMeshDataBank.h"

template std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> >, std::_Select1st<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > >, std::less<CCharString>, std::allocator<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > > >::~_Rb_tree();

