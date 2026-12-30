// std::vector::erase(iterator first, iterator last) -- (vector<QuadricOptimiserInternals::CUniqueVertex >) STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy each vacated element, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCUniqueVertex@QuadricOptimiserInternals@@V?$allocator@VCUniqueVertex@QuadricOptimiserInternals@@@std@@@std@@QAEPAVCUniqueVertex@QuadricOptimiserInternals@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD7C20, 76 bytes (+ int3 padding to 80), thiscall, `ret 8`, returns first.
// Identity (proven): vector<QuadricOptimiserInternals::CUniqueVertex >; evidence: its destructor callee 0x00AD4A70 destroys {dword, set +4, set +0x10} records -- Ego_r.pdb QuadricOptimiserInternals::CUniqueVertex {bool Exists; CIndexList VertexIndices; CIndexList FaceList} with 12-byte retail sets (0x1C) -- and is called by the COptimisedPrimitive constructor / destructor 0x00ACDB80 / 0x00AD84D0 on COptimisedPrimitive::UniqueVertices; the only caller is that vector's resize 0x00AD8090; __copy 0x00AD6FF0.
// Label: the manifest's "std::vector::_InsertFillBackward" is propagated across byte-identical bodies (family H009: seven rows that differ only in
//   the element stride and the call displacements; retail has no identical-code folding, so each address is one
//   instantiation); this is STLport 4.6 `vector::erase(iterator, iterator)` (28-byte elements: `add esi,1Ch`).
// Callees: std::__copy<QuadricOptimiserInternals::CUniqueVertex*, QuadricOptimiserInternals::CUniqueVertex*, int> @ 0x00AD6FF0 (`__fastcall`: last in ecx, finish in edx; first, the
//   `random_access_iterator_tag` reference -- homed in the dead `last` argument slot -- and `(int*)0` on the stack), then
//   QuadricOptimiserInternals::CUniqueVertex::~CUniqueVertex() @ 0x00AD4A70 per destroyed element (a direct thiscall: the element destructor is not virtual).
// Body: STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first, _TrivialAss()); _Destroy(__i, _M_finish);
//   _M_finish = __i; return __first;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)` and _Destroy = the __destroy_aux(__false_type) loop of `p->~T()`
//   (a non-virtual destructor). Model: engine/QuadricOptimiserTypes.h (the element with its two CIndexList sets, whose assignment
//   __copy expands) and the shared STLport vector.
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#include "engine/QuadricOptimiserTypes.h"
#include "stlport/fable_containers.h"

typedef QuadricOptimiserInternals::CUniqueVertex _Elem;
template std::vector<_Elem>::iterator std::vector<_Elem>::erase(std::vector<_Elem>::iterator, std::vector<_Elem>::iterator);
