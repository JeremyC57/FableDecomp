// std::vector<QuadricOptimiserInternals::COptimisedFace>::_M_fill_insert(pointer pos, size_type n, const value_type& x) -- STLport 4.6 vector.c fill insert of n copies of x at pos for the 72-byte COptimisedFace element: in place (copy the tail up, copy_backward, fill) when capacity allows, else _M_insert_overflow
// Leaf: ?_M_fill_insert@?$vector@VCOptimisedFace@QuadricOptimiserInternals@@V?$allocator@VCOptimisedFace@QuadricOptimiserInternals@@@std@@@std@@QAEXPAVCOptimisedFace@QuadricOptimiserInternals@@IABV34@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD54F0, thiscall `ret 0Ch`.
// Identity: element COptimisedFace (Ego_r.pdb, 72 bytes; out-of-line implicit copy ctor 0x00AD0100); spelt as its callers
//   COptimisedPrimitive::COptimisedPrimitive 0x00ACDB80 and 0x00AD6860 bind it on the shared headers.
// Callees (out of line, __fastcall through the headers' existing opt-ins): __uninitialized_copy 0x00AD1990, __copy_backward_ptrs
//   0x00AD19C0 (its random-access __copy_backward inline), fill 0x00AD04A0, uninitialized_fill_n 0x00AD1A00, _M_insert_overflow 0x00AD4100.
// Layout: engine/QuadricOptimiserTypes.h COptimisedFace (FABLE_RETAIL_QUADRIC_COPTIMISEDFACE) and stlport/fable_containers.h, with the
//   includes / opt-ins of the landed caller 0x00ACDB80 plus the per-helper fastcall opt-ins (no // Flags change).
#define FABLE_RETAIL_STLP_PASS22_COPY_BACKWARD_FASTCALL
#define FABLE_RETAIL_STLP_FILL_FASTCALL
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_THEME_FILL_HELPERS_PASS30
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK_FINDNEXTSUBCHUNKOFTYPE
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK
#define FABLE_RETAIL_C3DMESHFILEPRIMITIVECHUNK_ACCESSORS
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_PEEKVERTEX
#define FABLE_RETAIL_C3DMESHFILEUNIQUEVERTICESCHUNK
#define FABLE_RETAIL_C3DMESHFILEUNIQUEVERTICESCHUNK_GETUNIQUEVERTEXINDEX
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_ACCESSORS
#define FABLE_RETAIL_C3DMESHFILETRIANGLESCHUNK_PEEKTRIANGLE
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK_ACCESSORS
#define FABLE_RETAIL_C3DVERTEXBLEND2_GETTERS
#define FABLE_RETAIL_QUADRIC_CUNIQUEVERTEX
#define FABLE_RETAIL_QUADRIC_COPTIMISEDVERTEX_GROUPS
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDFACE_CTOR
#define FABLE_RETAIL_QUADRIC_COPTIMISEDEDGE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE
#define FABLE_RETAIL_QUADRIC_COPTIMISEDPRIMITIVE_CTOR
#include "engine/CArray.h"
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/C3DMeshFilePrimitiveChunk.h"
#include "engine/C3DMeshFileVerticesChunk.h"
#include "engine/C3DMeshFileUniqueVerticesChunk.h"
#include "engine/C3DMeshFileTrianglesChunk.h"
#include "engine/C3DMeshFileGroupChunk.h"
#include "engine/QuadricOptimiserTypes.h"
#include "engine/COptimisedPrimitive.h"

template void std::vector<QuadricOptimiserInternals::COptimisedFace, std::allocator<QuadricOptimiserInternals::COptimisedFace> >::_M_fill_insert(QuadricOptimiserInternals::COptimisedFace*, unsigned int, const QuadricOptimiserInternals::COptimisedFace&);
