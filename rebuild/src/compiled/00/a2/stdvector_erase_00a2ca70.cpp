// std::vector::erase(iterator first, iterator last) -- (vector<CPhysicsMeshInfo >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, run each vacated element's virtual destructor, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCPhysicsMeshInfo@@V?$allocator@VCPhysicsMeshInfo@@@std@@@std@@QAEPAVCPhysicsMeshInfo@@PAV3@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A2CA70, 77 bytes, thiscall, `ret 8`, returns first.
// Identity: vector<CPhysicsMeshInfo > -- proven; evidence: CMeshDataBank_Close 0x00A26900 erases Ego_r.pdb CMeshDataBank::PhysicsMeshInfoBuffer (CArray<CPhysicsMeshInfo>) and the landed push_back 0x00A2D190 (vectorCPhysicsMeshInfo_pushback) calls it; 16-byte elements = Ego_r.pdb sizeof(CPhysicsMeshInfo); RTTI vtable 0x0129CD50 .?AVCPhysicsMeshInfo@@.
// Label: the manifest's "vector_erase_with_move" is propagated across byte-identical bodies; this is STLport 4.6
//   `vector::erase(iterator, iterator)` (16-byte elements: `add esi,10h`).
// Callees: std::__copy<CPhysicsMeshInfo*, CPhysicsMeshInfo*, int> @ 0x00A2BC00 (`__fastcall`: last in ecx, finish in edx; first, the
//   `random_access_iterator_tag` reference and `(int*)0` on the stack; retail homes the empty tag in the LIVE `first`
//   slot, which VC7.1 does only when it sees that the __copy body never touches the tag: the body is that of stlport/fable_containers.h), then CPhysicsMeshInfo's virtual destructor (vtable slot 0, `push 0 ; call [edx]`) per destroyed element.
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` and _Destroy = the __destroy_aux(__false_type) loop of `p->~T()`.
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_INITIALISEENTRY_PASS27
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#include "engine/CMeshDataBank.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CPhysicsMeshInfo.h"

template CPhysicsMeshInfo* std::vector<CPhysicsMeshInfo>::erase(CPhysicsMeshInfo*, CPhysicsMeshInfo*);
