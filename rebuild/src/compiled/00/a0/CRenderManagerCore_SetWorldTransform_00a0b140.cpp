// CRenderManagerCore::SetWorldTransform(const CMatrix3x4& matrix) -- load a 3x4 matrix as the device world transform (matrix 0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0B140, length 151 bytes (+9 int3 padding).
// PDB: ?SetWorldTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z (catalog says SetViewTransform: the 0x100 = D3DTS_WORLD immediate and the PDB overload list say otherwise).
// Shape: the inlined private SetD3DMatrix(D3DMATRIX&, 16 floats) builds the 4x4 on the stack (the 12 matrix floats copied
// as dwords, the 0,0,0,1 column stored after the pushes), then IDirect3DDevice9::SetTransform (slot 44, +0xB0) on
// PD3DDevice (+0x3CF0).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   d3d9.h is not on the verifier include path, so the IDirect3DDevice9 vtable is declared locally
//   (COM methods are __stdcall with `this` pushed; unnamed slots are placeholders).
//   CMatrix3x4: three basis rows and the translation row, 3 floats each (48 bytes).
//   PDB: private ?SetD3DMatrix@CRenderManagerCore@@AAEXAAU_D3DMATRIX@@MMMMMMMMMMMMMMMM@Z, inlined here.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a0b140 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?SetWorldTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_WORLD_MATRIX_PASS33
#include "engine/CMatrix3x4.h"
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::SetWorldTransform(const CMatrix3x4& matrix)
{
    _D3DMATRIX transform;
    SetD3DMatrix(transform, matrix.E11, matrix.E12, matrix.E13, 0.0f,
                            matrix.E21, matrix.E22, matrix.E23, 0.0f,
                            matrix.E31, matrix.E32, matrix.E33, 0.0f,
                            matrix.E41, matrix.E42, matrix.E43, 1.0f);
    PD3DDevice->SetTransform(0x100 /* D3DTS_WORLD */, &transform);
}
