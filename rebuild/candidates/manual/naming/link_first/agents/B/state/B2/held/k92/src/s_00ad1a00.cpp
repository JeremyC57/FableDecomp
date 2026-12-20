// std::uninitialized_fill_n(COptimisedFace* first, unsigned int n, const COptimisedFace& x) -- STLport 4.6 _uninitialized.h: placement-copy n copies of x from first (72-byte elements, copy ctor 0x00AD0100), return the advanced pointer
// Leaf: ??$uninitialized_fill_n@PAVCOptimisedFace@QuadricOptimiserInternals@@IV12@@std@@YIPAVCOptimisedFace@QuadricOptimiserInternals@@PAV12@IABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD1A00, 42 bytes, `__fastcall` (first in ecx, n in edx, `ret 4`).
// Identity: spelt as its caller vector<COptimisedFace>::_M_fill_insert 0x00AD54F0 binds it on the shared headers (was the
//   generated stand-in UninitFillN_CElement72_00ad0100_00ad1a00); element engine/QuadricOptimiserTypes.h COptimisedFace (Ego_r.pdb).
// Layout: as 0x00AD54F0 (same includes / opt-ins; FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE keeps it the out-of-line __fastcall COMDAT).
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

template QuadricOptimiserInternals::COptimisedFace* std::uninitialized_fill_n(QuadricOptimiserInternals::COptimisedFace*, unsigned int, const QuadricOptimiserInternals::COptimisedFace&);
