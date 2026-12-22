// public: __thiscall CMatrix4x4::CMatrix4x4(void)
// Leaf: ??0CMatrix4x4@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00987700; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00A5CB90 (CMatrix4x4::AlignedTransformTransposedAssumeW) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ?M@C00987700@@QAEPAU1@XZ.
// Model: the caller 0x00A5CB90's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   a scaffolding helper that emits the header inline member as a pick-any COMDAT (rule 3 inline + scaffolding helper home, the
//   0x0041C780 form; tinst3 helper form; generated at a6a7b45aa9).
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDTRANSFORMTRANSPOSEDASSUMEW
#include "engine/CMatrix4x4.h"
#define FABLE_RETAIL_MATRIX_ALIGNED_TRANSPOSE_MEMBER_PASS33
#include "engine/CMatrix4x4AlignedTransformTransposedAssumeW.h"
namespace {
template<class T> struct MatrixTransform {
    typedef void (T::*Transform)(const C4DVector*, C4DVector*, unsigned long, float) const;
    static Transform Member() { return &T::AlignedTransformTransposedAssumeW; }
};
}

#include <new>
namespace {
// Fidelity: scaffolding, not retail (rule 3 inline + scaffolding helper, the 0x0041C780 form): emits the header inline
//   body of CMatrix4x4 as a pick-any COMDAT; internal to this TU (hashed name), never called.
#pragma inline_depth(0)
void AutoEmit_00987700(void* where)
{
    new (where) CMatrix4x4();
}
#pragma inline_depth()
}
