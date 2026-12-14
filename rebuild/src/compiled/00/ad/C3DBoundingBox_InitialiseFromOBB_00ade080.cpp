// Flags: /O2 /Oy /W3
// C3DBoundingBox::InitialiseFromOBB -- this box becomes the axis-aligned bounds of `src` transformed by `transform`: the centre and
// the four half diagonals (x, y, z), (x, -y, z), (-x, y, z), (-x, -y, z) are transformed and the eight corners centre +/- diagonal
// bound the result. SIMD arm (GEnableSIMD): a transposed 4x4 copy of the matrix transforms the aligned centre and diagonals, then
// the hand SSE block takes the per-lane extents. x87 arm: CMatrix3x4 transforms and C3DVector LimitUpper / LimitLower.
// Leaf: ?InitialiseFromOBB@C3DBoundingBox@@QAEXABV1@ABVCMatrix3x4@@@Z (Ego_r.pdb, FableWin.pdb, Ego_d; caller witness 0x00B9DB80)
// Retail: 0x00ADE080, 2735 bytes, thiscall, `ret 8` (ends 0x00ADEB2F), `push ebp ; mov ebp,esp ; and esp,-16` frame.
// Retail-asm-helper: GF_SSE_BOX_INITIALISE_FROM_OBB (shared engine/C3DBoundingBoxOBBSSE.h)
// Retail-asm: 0x00ADE330 `mov [esp+24h],eax` + 0x00ADE334 `mov eax,[esp+24h]` (diag_ptr homed and reloaded, nothing between) ..
//   0x00ADE338 `movaps xmm2,[esp+40h]` .. `addps xmm4,xmm3` / `subps xmm5,xmm3` / `minps xmm0,xmm5` / `maxps xmm1,xmm5` ..
//   0x00ADE3B1 `movaps [esp+60h],xmm1`: the inline-asm block of this function (Ego_r.pdb S_FRAMEPROC `has inline asm`; the same 40
//   instructions in FableWin.exe 0x03313973). Evidence and attempts: the header and pending/2026-12-14_pass33_rows/g09/README.md.
// Global: GEnableSIMD 0x013D2880 (the landed spelling of 0x00BF7BC0 / 0x00A5CEE0). Matrix call: 0x00A5CB90
//   CMatrix4x4::AlignedTransformTransposedAssumeW (two-pointer owner); the in-place one-pointer wrapper expands into the centre
//   transform at 0x00ADE211 (FABLE_RETAIL_CMATRIX4X4_OBB_INPLACE_PASS32).
#define FABLE_RETAIL_CMATRIX4X4
#define FABLE_RETAIL_CMATRIX4X4_FROMMATRIX3X4
#define FABLE_RETAIL_CMATRIX4X4_OBB_INPLACE_PASS32
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_C4DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_OBB
#define FABLE_RETAIL_CMATRIX4X4_ALIGNEDTRANSFORMTRANSPOSEDASSUMEW
#define FABLE_RETAIL_CMATRIX4X4_INITIALISETRANSPOSED
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_LTR
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#include "engine/C3DBoundingBox.h"
#include "engine/CMatrix3x4.h"
#include "engine/CMatrix4x4.h"
#include "engine/C3DBoundingBoxOBBSSE.h"
extern bool GEnableSIMD;   // 0x013D2880

void C3DBoundingBox::InitialiseFromOBB(const C3DBoundingBox& src, const CMatrix3x4& transform)
{
    if (GEnableSIMD) {
        GF_SSE_OBB_ALIGN16 C4DVector center(src.GetCenter(),0.0f);
        GF_SSE_OBB_ALIGN16 C4DVector diag[4];
        GF_SSE_OBB_ALIGN16 C4DVector min_coord;
        GF_SSE_OBB_ALIGN16 C4DVector max_coord;
        GF_SSE_OBB_ALIGN16 CMatrix4x4 sse_transform;
        diag[0] = src.GetDiagonal();
        diag[1].Initialise(diag[0].X,-diag[0].Y,diag[0].Z,0.0f);
        diag[2].Initialise(-diag[0].X,diag[0].Y,diag[0].Z,0.0f);
        diag[3].Initialise(-diag[0].X,-diag[0].Y,diag[0].Z,0.0f);
        sse_transform.InitialiseTransposed(transform);
        sse_transform.TransformTransposedAssumeW(center, 1.0f);
        sse_transform.AlignedTransformTransposedAssumeW(diag, 4, 0.0f);
        C4DVector* diag_ptr = diag;
        GF_SSE_BOX_INITIALISE_FROM_OBB(center, diag_ptr, min_coord, max_coord);
        MinCoord = min_coord.ToC3DVector();
        MaxCoord = max_coord.ToC3DVector();
        return;
    }
    C3DVector diag1 = src.GetDiagonal();
    C3DVector diag2(diag1.X, -diag1.Y, diag1.Z);
    C3DVector diag3(-diag1.X, diag1.Y, diag1.Z);
    C3DVector diag4(-diag1.X, -diag1.Y, diag1.Z);
    transform.TransformVector(diag1);
    transform.TransformVector(diag2);
    transform.TransformVector(diag3);
    transform.TransformVector(diag4);
    C3DVector center = src.GetCenter();
    transform.TransformPoint(center);

    MaxCoord = center + diag1;
    MinCoord = MaxCoord;
    MinCoord.LimitUpper(center - diag1);
    MaxCoord.LimitLower(center - diag1);
    MinCoord.LimitUpper(center + diag2);
    MaxCoord.LimitLower(center + diag2);
    MinCoord.LimitUpper(center - diag2);
    MaxCoord.LimitLower(center - diag2);
    MinCoord.LimitUpper(center + diag3);
    MaxCoord.LimitLower(center + diag3);
    MinCoord.LimitUpper(center - diag3);
    MaxCoord.LimitLower(center - diag3);
    MinCoord.LimitUpper(center + diag4);
    MaxCoord.LimitLower(center + diag4);
    MinCoord.LimitUpper(center - diag4);
    MaxCoord.LimitLower(center - diag4);
}
