// CEnginePrimitiveRenderUtil::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor of the header class: the
//   destructor, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8B600, 30 bytes, thiscall, `ret 4`. Identity: slot 0 of vtable 0x012A3BD0, whose RTTI type
//   descriptor is .?AVCEnginePrimitiveRenderUtil@@ (rtti-vtables-full.tsv).
// Name (NF529, 2026-11-30, NF525 PORT_SCREEN port_onto_header candidate): Ego_d carved names ??_GCEnginePrimitiveRenderUtil@@UAEPAXI@Z; FableWin.pdb ??_ECEnginePrimitiveRenderUtil@@UAEPAXI@Z, the vftable slot spelling.
//   Was ?ScalarDeletingDestructor@CEnginePrimitiveRenderUtil@@QAEPAXI@Z on a row-local model; now the member VC7.1 emits for the shared
//   header class (engine/CEnginePrimitiveRenderUtil.h under the existing opt-in(s) FABLE_RETAIL_CRGBFLOATCOLOUR+FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS+FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_SETTEXTUREFACTOR+FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_MEMBERS+FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_DISPLAYMIRRORED+FABLE_RETAIL_CENGINEPRIMITIVERENDERER, defined row-side (R522-1); no header edit).
#define FABLE_RETAIL_CRGBFLOATCOLOUR
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_SETTEXTUREFACTOR
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_DISPLAYMIRRORED
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CIndexBuffer.h"
#include "engine/CTexture.h"
#include "engine/CVertexBufferWin32.h"
#include "engine/CVertexShader.h"
#include "engine/CPixelShader.h"
#include "engine/CRGBFloatColour.h"
#include "engine/C4DVector.h"
#include "engine/CEnginePrimitiveRenderUtil.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit this class's vftable and its scalar deleting destructor (the row's leaf).
// Internal to this TU (anonymous namespace, so no two rows define the same harness symbol); never called.
void EmitCEnginePrimitiveRenderUtilDeletingDestructor()
{
    delete new CEnginePrimitiveRenderUtil;
}
}
