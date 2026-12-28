// std::vector::operator=(const vector<CArray<CRandomAppearanceMorph::CBodyPartMesh> >& x) -- STLport copy assignment of the body-part mesh tables: reallocate and copy when x outgrows the capacity, else assign over the live prefix and destroy or copy-construct the rest
// Leaf: ??4?$vector@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@V?$allocator@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@@std@@@std@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00675980, 312 bytes (310 without padding), thiscall `ret 4`, returns `*this`.
//   Caller: CRandomAppearanceMorph::operator= 0x00675B60 (landed; BodyParts +0x00, a CArray<CArray<CBodyPartMesh> >).
// Callees (out of line in this TU): vector::_M_allocate_and_copy(n, first, last) 0x006758B0 (thiscall),
//   __destroy_aux(first, last, const __false_type&) 0x00675850 (`__fastcall`; _M_clear's and the shrink path's _Destroy),
//   free 0x00BFEA14 (deallocate), __copy(.., const random_access_iterator_tag&, int*) 0x00675790 (behind
//   __copy_ptrs(.., __false_type)), __uninitialized_copy(.., const __false_type&) 0x00675820.
// Label correction: the catalog "Vector_Assign_12byte_StringPair" -- the 12-byte element is a CArray (retail STLport
//   vector) of CRandomAppearanceMorph::CBodyPartMesh, not a string pair.
// Shape: STLport 4.6 operator= of the shared header on the real element type; _M_allocate_and_copy stays out of line, _M_clear is expanded (the
//   __destroy_aux call + the null-tested free); `x._M_start + size()` is the signed divide by 12 rescaled with `lea`; the visible __fastcall
//   helper bodies never touch their tags, so VC7.1 homes x._M_finish and the empty tags in x's dead argument slot, as retail.
// Copies: with the shared CRandomAppearanceMorph the element destructor is the implicit one, so __destroy_aux 0x00675850 frees the texture morph block
//   of every mesh (it was a row-local CArray that freed only its own block). The element assignment 0x006755E0 and the element copy 0x00675230 are
//   called, so both are declared only.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // protected member, as in _vector.h
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26            // 0x00675820
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL                         // 0x00675850
#define FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"

typedef CRandomAppearanceMorph::CBodyPartMesh CBodyPartMesh;
typedef CArray<CBodyPartMesh> CBodyPartMeshArray;

template<> CBodyPartMeshArray::CArray(const CBodyPartMeshArray&);                                  // 0x00675230
namespace std {
template<> vector<CBodyPartMesh>& vector<CBodyPartMesh>::operator=(const vector<CBodyPartMesh>&);  // 0x006755E0
}

template std::vector<CBodyPartMeshArray>& std::vector<CBodyPartMeshArray>::operator=(const std::vector<CBodyPartMeshArray>&);
