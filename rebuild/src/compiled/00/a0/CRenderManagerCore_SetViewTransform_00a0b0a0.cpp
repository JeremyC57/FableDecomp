// CRenderManagerCore::SetViewTransform(const CMatrix3x4&) -- hand the view matrix to Direct3D
// Leaf: ?SetViewTransform@CRenderManagerCore@@QAEXABVCMatrix3x4@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A0B0A0. Name: FableWin.pdb and Ego_r.pdb.
// Its twin is SetWorldTransform 0x00A0B140.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_WORLD_MATRIX_PASS33
#include "engine/CMatrix3x4.h"
#include "engine/CRenderManagerCore.h"
void CRenderManagerCore::SetViewTransform(const CMatrix3x4& matrix)
{
    _D3DMATRIX transform;
    SetD3DMatrix(transform, matrix.E11, matrix.E12, matrix.E13, 0.0f,
                            matrix.E21, matrix.E22, matrix.E23, 0.0f,
                            matrix.E31, matrix.E32, matrix.E33, 0.0f,
                            matrix.E41, matrix.E42, matrix.E43, 1.0f);
    PD3DDevice->SetTransform(2 /* D3DTS_VIEW */, &transform);
}
