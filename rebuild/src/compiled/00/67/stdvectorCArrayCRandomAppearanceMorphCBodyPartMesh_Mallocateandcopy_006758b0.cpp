// std::vector::_M_allocate_and_copy for CArray<CRandomAppearanceMorph::CBodyPartMesh> -- STLport 4.6
// Leaf: ??$_M_allocate_and_copy@PBV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@@?$vector@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@V?$allocator@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@@std@@@std@@IAEPAV?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@IPBV2@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006758B0, 78 bytes, thiscall `ret 0Ch`, returns the new block.
// Identity (proven): reloc_bindings ?_M_allocate_and_copy@?$vector@V?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@V?$allocator@...@std@@@std@@QAEPAV?$CArray@...@@IPBV3@0@Z (12-byte stride); the element copy ctor 0x00675230 carries only the stand-in ??0CElement12_00675230@@; caller vector::operator= 0x00675980.
// Callees: malloc 0x00BFEA0E (`n ? malloc(n * 0xC) : 0`), the element copy constructor (behind the placement-new null test).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32   // CArray's copy constructor is declared only: the element copy 0x00675230 stays a call and no copy of it is emitted
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22   // protected member, as in _vector.h
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
template CArray<CRandomAppearanceMorph::CBodyPartMesh>* std::vector<CArray<CRandomAppearanceMorph::CBodyPartMesh> >::_M_allocate_and_copy(unsigned int, const CArray<CRandomAppearanceMorph::CBodyPartMesh>*, const CArray<CRandomAppearanceMorph::CBodyPartMesh>*);
