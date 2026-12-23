// std::_Rb_tree of map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >::_M_lower_bound(const key_type&) const -- STLport 4.6 _tree.c
// Leaf: ?_M_lower_bound@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@@std@@ABEPAU?$_Rb_tree_node@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@2@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2AC30, thiscall `ret 4`; returns the node pointer.
// Identity: map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> > = CMeshDataBank::LipSyncAnimations (Ego_r.pdb); called by its operator[] 0x00A2E290.
// Model: explicit instantiation of the shared stlport/fable_map.h member (form of landed 0x006BCEC0).
// Pick-any: the file also emits a 39-byte copy of ??MCCharString@@QBE_NABV0@@Z, the inline operator< of fable_string.h, expanded at every use here. Unreached; identical to the copy in 0x0042D131 at HEAD. One old line of reloc_bindings.tsv (caller 0x009E5120) has the name at 0x009E6530, which is CCharString::FastCompare.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_LOCAL_DETAIL_MESH_CTOR_PASS29
#define FABLE_RETAIL_C3DMESHINFO_RESET
#define FABLE_RETAIL_C3DMESHINFO_RTTI_DECLS
#define FABLE_RETAIL_MESH_BOOTSTRAP_BOUNDS_PASS28
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_C3DMESHINFO_DESTRUCTOR
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS       // with the next one: less<CCharString>::operator() comes out as its home 0x0042AAB3
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#include "fable_string.h"
#include "engine/CMeshDataBank.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template std::_Rb_tree_node<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > >* std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> >, std::_Select1st<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > > >::_M_lower_bound(CCharString const&) const;
