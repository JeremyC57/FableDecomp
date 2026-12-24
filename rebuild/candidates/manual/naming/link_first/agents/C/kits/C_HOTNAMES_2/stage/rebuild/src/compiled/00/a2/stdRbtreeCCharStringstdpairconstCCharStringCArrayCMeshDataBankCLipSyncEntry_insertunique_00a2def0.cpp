// std::_Rb_tree<CCharString, std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry>>, ...>::insert_unique(iterator position, const value_type& v) -- STLport 4.6 hinted unique insert over CCharString keys: the begin / end / interior hint cases, falling back on the unhinted insert_unique when the hint does not bracket v
// Leaf: ?insert_unique@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@U?$_Nonconst_traits@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@2@@2@U32@ABU?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00a2def0, 668 bytes, thiscall, iterator result through the hidden pointer, `ret 0Ch`.
// Identity (proven): its callers are the landed map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >::operator[] 0x00A2E290 (Ego_r.pdb CMeshDataBank::LipSyncAnimations; family L043's CArray<CLipSyncEntry>::push_back runs on its result) and the map's insert 0x00A2E1A4; bound only as ?insert_unique@?$map@VCCharString@@V?$vector@VCLipSyncEntry@CMeshDataBank@@@std@@... (vector for the CArray, a map stand-in for the tree member).
// Callees (this instantiation): insert_unique(v) 0x00A2DD90, _M_insert 0x00A2DC90, iterator operator++ 0x00A290E0 / operator--
//   0x00A2A550 (out of line); shared: CBasicString<char>::operator< 0x00429950 and less<CCharString>::operator() 0x0042AAB3.
// Model: the shared STLport body (stlport/fable_map.h) over fable_string.h and engine/CMeshDataBank.h, in the form of the landed
//   0x009D4380. VC7.1 expands the key compare at five sites and calls less<CCharString>::operator() at the other three.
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
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#define FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY
#define FABLE_RETAIL_STLP_TREE_DEC_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_INC_OUTOFLINE
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CCHARSTRING_FORCEINLINE_LESS
#define FABLE_RETAIL_STLP_LESS_CCHARSTRING_SIZE_BODY   // 0x0042AAB3 is compiled for size
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CMeshDataBank.h"

typedef std::pair<const CCharString, CArray<CMeshDataBank::CLipSyncEntry> > TValue;   // CMeshDataBank::LipSyncAnimations (Ego_r.pdb)
typedef std::_Rb_tree<CCharString, TValue, std::_Select1st<TValue>, std::less<CCharString>, std::allocator<TValue> > TTree;
template TTree::iterator TTree::insert_unique(TTree::iterator, const TValue&);
