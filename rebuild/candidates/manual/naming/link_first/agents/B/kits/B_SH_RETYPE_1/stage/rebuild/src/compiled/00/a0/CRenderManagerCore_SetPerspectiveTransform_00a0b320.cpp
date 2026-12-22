// CRenderManagerCore::SetPerspectiveTransform(float nearPlane, float farPlane, float nearDepth, float farDepth) -- build a W-friendly perspective projection mapping [nearPlane, farPlane] onto [nearDepth, farDepth] and load it as the device projection
// Leaf: ?SetPerspectiveTransform@CRenderManagerCore@@QAEXMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A0B320, length 186 bytes (`ret 10h`).
// PDB: ?SetPerspectiveTransform@CRenderManagerCore@@QAEXMMMM@Z (the parameter names are descriptive: depth = _33 + _43 / z
// gives nearDepth at z = nearPlane and farDepth at z = farPlane).
// Callees: IDirect3DDevice9::SetTransform (slot 44, +0xB0) with D3DTS_PROJECTION (3) on PD3DDevice (+0x3cf0).
// Shape: the four-float overload of the landed sixteen-float SetPerspectiveTransform 0x00A0B3E0: the inlined private
// SetD3DMatrix(D3DMATRIX&, 16 floats) fills a stack D3DMATRIX whose constant entries are immediate stores scheduled
// between the x87 ops; _43 = (nearDepth - farDepth) * nearPlane * farPlane / (farPlane - nearPlane) is a named float
// local kept on the FPU stack for _33 = nearDepth - _43 / nearPlane, _34 = 1.
// Model: the shared headers; define set and SetD3DMatrix (private inline member) of the landed sibling 0x00A0B140.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_WORLD_MATRIX_PASS33
#include "engine/CMatrix3x4.h"
#include "engine/CRenderManagerCore.h"

void CRenderManagerCore::SetPerspectiveTransform(float nearPlane, float farPlane, float nearDepth, float farDepth)
{
    float depthOffset = (nearDepth - farDepth) * nearPlane * farPlane / (farPlane - nearPlane);
    _D3DMATRIX d3dMatrix;
    SetD3DMatrix(d3dMatrix, 1.0f, 0.0f, 0.0f, 0.0f,
                            0.0f, 1.0f, 0.0f, 0.0f,
                            0.0f, 0.0f, nearDepth - depthOffset / nearPlane, 1.0f,
                            0.0f, 0.0f, depthOffset, 0.0f);
    PD3DDevice->SetTransform(3 /* D3DTS_PROJECTION */, &d3dMatrix);
}
