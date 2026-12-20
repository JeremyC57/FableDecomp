// std::map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >::~map() -- STLport 4.6 container destructor: the member tree's ~_Rb_tree inline (clear(): _M_erase 0x00A2DC20 on the root
//   when the tree holds nodes, header reset, count zeroed; then the header node freed, free 0x00BFEA14)
// Leaf: ??1?$map@VCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@4@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2E240, 66-byte shape, speed TU; unreferenced (no call or address reference in Fable.exe; /OPT:NOREF).
// Identity (B1b, B_RTREEDTOR_19, ruling R-B1-2): map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > (CMeshDataBank::LipSyncAnimations, Ego_r.pdb), whose tree's _M_erase is the proven callee 0x00A2DC20. Byte-identical twin
//   of 0x00A2E1B0. Order: the twin 0x00A2E1B0 is placed by its witness (it directly follows this tree's insert_unique 0x00A2DEF0; A log 2657), so this body is the container destructor (spelling in FableWin.pdb's name set: no descriptive line, A log 2643;
//   the order doubt is on the twin's line).
// Form: STLport's map has no user-declared destructor; the header's existing opt-in declares it and this row supplies the same empty body (the
//   member tree's destructor does the work), explicitly instantiated so VC7.1 emits the out-of-line copy retail keeps.
// Was the stand-in ??1CRetailTree_erase00a2dc20@@QAE@XZ over a local node model, shared with 0x00A2E1B0 (group-1 collision).
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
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

template <class K, class V, class Compare, class A>
std::map<K, V, Compare, A>::~map()
{
}

template std::map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >::~map();

