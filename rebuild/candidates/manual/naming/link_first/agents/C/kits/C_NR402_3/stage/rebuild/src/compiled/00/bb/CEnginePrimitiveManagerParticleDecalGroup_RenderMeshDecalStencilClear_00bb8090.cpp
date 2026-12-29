// CEnginePrimitiveManagerParticleDecalGroup::RenderMeshDecalStencilClear(const C3DVector& minimum, const C3DVector& maximum) -- apply the stencil-clear vertex and pixel shaders, set nine render states, build the eight corners of the box and draw them as twelve indexed triangles after the shader manager's PrepareForRender(0)
// Leaf: ?RenderMeshDecalStencilClear@CEnginePrimitiveManagerParticleDecalGroup@@AAEXABVC3DVector@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BB8090, length 1408 bytes, `ret 8`.
// Callees: CShaderRenderManager::ApplyVertexShader @ 0x00988020, ApplyPixelShader @ 0x00988140, the inline PrepareForRender of
//   engine/CShaderRenderManager.h (SetVSConstants @ 0x0098B930, UpdatePixelShader @ 0x00988A20, UpdatePixelShaderConstants
//   @ 0x00989BF0, UpdateAmbient @ 0x00989760, UpdateFogColour @ 0x009897C0, UpdateLightGlobals @ 0x0098A760, ResetWorldTransform
//   @ 0x00988290, UpdateCombinedProjectionTransform @ 0x00988A50), CRenderManagerCore::DrawAsIndexedTris @ 0x00A0AF40 with the
//   box index table @ 0x0139B488. The render states go through the inline setters of engine/CRenderStateManager.h.
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERPARTICLEDECALGROUP
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CPIXELSHADER
#define FABLE_RETAIL_CINDEXBUFFER
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGERCORE_DRAWASINDEXEDTRIS_USER
#define FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_STENCIL_INLINE
#define FABLE_RETAIL_CRENDERSTATEMANAGER_DISPLACEMENT_INLINE
#include "fable_compiler.h"
#include "engine/CEnginePrimitiveManagerParticleDecalGroup.h"
#include "engine/C3DVector.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"

namespace NEngineInternal { extern CRenderManager* GPRenderManager; }   // 0x01436E18
extern unsigned short g_boxTriangleIndices[];        // 0x0139B488

void CEnginePrimitiveManagerParticleDecalGroup::RenderMeshDecalStencilClear(const C3DVector& minimum, const C3DVector& maximum)
{
    NEngineInternal::GPShaderRenderManager->ApplyVertexShader(MeshDecalStencilClearVertexShader, false);
    NEngineInternal::GPShaderRenderManager->ApplyPixelShader(MeshDecalStencilClearPixelShader);
    NEngineInternal::GPRenderManager->SetStencilOpPass(STENCIL_OP_MODE_ZERO);
    NEngineInternal::GPRenderManager->SetStencilOpZFail(STENCIL_OP_MODE_ZERO);
    NEngineInternal::GPRenderManager->SetStencilOpFail(STENCIL_OP_MODE_ZERO);
    NEngineInternal::GPRenderManager->SetStencilFunc(STENCIL_FUNC_ALWAYS);
    NEngineInternal::GPRenderManager->SetColourWriteEnable(false);
    NEngineInternal::GPRenderManager->SetZBufferEnable(false);
    NEngineInternal::GPRenderManager->SetAlphaBlendEnable(false);
    NEngineInternal::GPRenderManager->SetAlphaTestEnable(false);
    NEngineInternal::GPRenderManager->SetPolyShadeMode(POLY_SHADE_FLAT);
    float corners[8][3];   // with C3DVector corners[8] and the same assignments three bytes differ (0x00BB83C2: other registers)
    corners[0][0] = minimum.X;
    corners[0][1] = maximum.Y;
    corners[0][2] = maximum.Z;
    corners[1][0] = maximum.X;
    corners[1][1] = maximum.Y;
    corners[1][2] = maximum.Z;
    corners[2][0] = minimum.X;
    corners[2][1] = minimum.Y;
    corners[2][2] = maximum.Z;
    corners[3][0] = maximum.X;
    corners[3][1] = minimum.Y;
    corners[3][2] = maximum.Z;
    corners[4][0] = minimum.X;
    corners[4][1] = maximum.Y;
    corners[4][2] = minimum.Z;
    corners[5][0] = maximum.X;
    corners[5][1] = maximum.Y;
    corners[5][2] = minimum.Z;
    corners[6][0] = minimum.X;
    corners[6][1] = minimum.Y;
    corners[6][2] = minimum.Z;
    corners[7][0] = maximum.X;
    corners[7][1] = minimum.Y;
    corners[7][2] = minimum.Z;
    NEngineInternal::GPShaderRenderManager->PrepareForRender(0);
    NEngineInternal::GPRenderManager->DrawAsIndexedTris(corners, sizeof(corners[0]), 8, g_boxTriangleIndices, 12);
}
