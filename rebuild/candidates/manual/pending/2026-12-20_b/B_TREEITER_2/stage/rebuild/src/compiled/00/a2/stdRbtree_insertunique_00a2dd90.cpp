// std map<CCharString, CArray<CMeshDataBank::CLipSyncEntry>> tree -- STLport 4.6 _tree.c insert_unique(const value_type&)
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@@std@@QAE?AU?$pair@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@2@@std@@_N@2@ABU?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2DD90.
// Identity: calls the iterator operator-- 0x00A2A550; type as in the row of that iterator
// Model: the shared stlport/fable_map.h and the element type's shared header; the explicit instantiation emits the member as its own COMDAT.
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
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
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#include "fable_string.h"
#include "engine/CMeshDataBank.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template std::pair<std::_Rb_tree_iterator<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> >, std::_Nonconst_traits<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > > >, bool> std::_Rb_tree<CCharString, std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> >, std::_Select1st<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > >, std::less<CCharString >, std::allocator<std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> > > >::insert_unique(const std::pair<CCharString const, CArray<CMeshDataBank::CLipSyncEntry> >&);
