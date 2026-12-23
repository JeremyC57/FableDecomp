// std::map::operator[](const CCharString& k) -- STLport subscript of map<CCharString, vector<CMeshDataBank::CLipSyncEntry> >: lower_bound, insert (k, empty vector) when absent, return the mapped vector
// Leaf: ??A?$map@VCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@V?$CArray@VCLipSyncEntry@CMeshDataBank@@@@@std@@@4@@std@@QAEAAV?$CArray@VCLipSyncEntry@CMeshDataBank@@@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A2E290, 224 bytes, __fastcall `ret 4`.
// Identity: only caller CMeshDataBank::InitialiseEntry (0x00A27BC8); Ego_r.pdb CMeshDataBank::LipSyncA is a map<CCharString,
//   CArray<CMeshDataBank::CLipSyncEntry> > (later build); in TLC the mapped value is a 12-byte STLport vector of the 8-byte
//   CLipSyncEntry {CCharString PhonemeName; unsigned long AnimationIndex;} (copy ctor 0x00A2B970 -> uninitialized_copy
//   0x00A2A3C0 copies the string then the index).
// Callees: _M_lower_bound @ 0x00A2AC30 (node pointer in eax), CBasicString<char>::operator< @ 0x00429950, CCharString copy
//   ctor @ 0x0099EC30 / dtor @ 0x0099EAE0, vector<CLipSyncEntry> copy ctor @ 0x00A2B970, _Rb_tree::insert_unique(iterator,
//   const value_type&) @ 0x00A2DEF0 (result through the dead `k` slot), free @ 0x00BFEA14.
// Shape: STLport 4.6 map::operator[] verbatim. The default vector is three zero stores and its destructor folds away;
//   the value_type temporary's ~vector destroys [start, finish) (stride 8, ~CLipSyncEntry is the string's dtor) and
//   frees the null-tested start, then the key dies.
//   Same-TU stand-in (accepted precedent 0x0075D2B0): the vector copy constructor's body sits in this TU under
//   auto_inline(off); seeing that it only reads its argument lets VC7.1 fold the default temporary's ~vector, as
//   retail's whole-program knowledge did (retail's copy ctor calls an out-of-line __uninitialized_copy 0x00A2A3C0).
#define FABLE_RETAIL_STLP_VECTOR_COPY_OUTOFLINE                   // 0x00A2B970, the body stays visible
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY                          // 0x00A2A3C0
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
#include "fable_string.h"
#include "engine/CMeshDataBank.h"
#include "stlport/fable_map.h"
#include "stlport/fable_containers.h"
template CArray<CMeshDataBank::CLipSyncEntry>& std::map<CCharString, CArray<CMeshDataBank::CLipSyncEntry> >::operator[](const CCharString&);
