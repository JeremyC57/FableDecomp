// std::_Construct<QuadricOptimiserInternals::COptimisedSubMesh, QuadricOptimiserInternals::COptimisedSubMesh>(p, value) -- STLport 4.6 placement copy-construction of an optimised sub-mesh (primitive pointer array + bone array)
// Leaf: ??$_Construct@VCOptimisedSubMesh@QuadricOptimiserInternals@@V12@@std@@YIXPAVCOptimisedSubMesh@QuadricOptimiserInternals@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AD75D0, 31 bytes (`__fastcall`: p in ecx, the value in edx; `ret`).
// Identity: STLport 4.6 _construct.h _Construct(p, v) = `new (p) T(v)` over QuadricOptimiserInternals::COptimisedSubMesh: the placement-new
//   null test, then the implicit copy constructor: CArray<CCountedPointer<COptimisedPrimitive> > Primitives (the vector copy constructor
//   0x00AD26D0) on +0 and CArray<COptimisedBone> Bones (the vector copy constructor 0x00AD2730) on +0xC (engine/COptimisedSubMesh.h,
//   retail 0x18 bytes; Ego_r.pdb Primitives +0 / Bones +16 with its 16-byte vector). FableWin.pdb carries the construct helper for this
//   element (??$_Construct@VCOptimisedSubMesh@QuadricOptimiserInternals@@ABV12@@std@@YIXPAVCOptimisedSubMesh@QuadricOptimiserInternals@@ABV12@@Z,
//   its Dinkumware-era <T, const T&> template arguments); the STLport instance is spelled as the landed _Construct rows (<T, T>, the
//   0x00ADC310 / 0x007AE0C0 recipe). Its TU-mate is vector<COptimisedSubMesh>::_M_insert_overflow 0x00AD83D0. The catalog's
//   _Cons_val<allocator<pair<CCharString const, CArray<unsigned long> > > > label is propagated from the byte-identical shape and wrong:
//   the two member copies it calls are the PDB-named vector copy constructors of COptimisedSubMesh's two arrays.
// wfr3 C10 (2026-12-02): moved off the July row-local First / Second models (`?ConsValPairCCharStringCArray@@YIXPAD0@Z`, binding the stand-ins
//   ?Copy@First@@QAEXPAX@Z (0x00AD26D0) and ?Copy@Second@@QAEXPAX@Z (0x00AD2730)) onto engine/COptimisedSubMesh.h
//   (FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22), engine/CArray.h and stlport/fable_containers.h (FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL); explicit
//   instantiation. The vector copy constructor is declaration-only, so the copies bind
//   ??0?$vector@V?$CCountedPointer@VCOptimisedPrimitive@QuadricOptimiserInternals@@@@V?$allocator@V?$CCountedPointer@VCOptimisedPrimitive@QuadricOptimiserInternals@@@@@std@@@std@@QAE@ABV01@@Z
//   and ??0?$vector@VCOptimisedBone@QuadricOptimiserInternals@@V?$allocator@VCOptimisedBone@QuadricOptimiserInternals@@@std@@@std@@QAE@ABV01@@Z.
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_COPTIMISEDSUBMESH_PASS22
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/COptimisedSubMesh.h"
namespace std {
template void __fastcall _Construct<QuadricOptimiserInternals::COptimisedSubMesh, QuadricOptimiserInternals::COptimisedSubMesh>(QuadricOptimiserInternals::COptimisedSubMesh*, const QuadricOptimiserInternals::COptimisedSubMesh&);
}
