// CEnginePrimitiveRenderer::UpdateStaticMeshAlpha(const CEnginePrimitiveHandle& handle, long alpha) -- hand a static mesh's new alpha to the static-mesh manager
// Leaf: ?UpdateStaticMeshAlpha@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B31FF0, 11 bytes: mov ecx,[ecx+280h] ; jmp 0x00B9D650.
// Name (LF3 link-first, 2026-12-19): Ego_r.pdb + FableWin.pdb ?UpdateStaticMeshAlpha@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitiveHandle@@J@Z
//   (public), declared by the shared header; the landed caller 0x00BFAD90 binds this spelling here. The callee is the base-class member
//   ?UpdateStaticMeshAlpha@CEnginePrimitiveManagerStaticMeshesBase@@QAEXABVCEnginePrimitiveHandle@@J@Z (Ego_r.pdb + FableWin.pdb, retail
//   0x00B9D650) reached through StaticMeshManager (+0x280, CCountedPointer<CEnginePrimitiveManagerStaticMeshes>, Data first).
//   Was the shared stand-in ?Run@T@@QAEXXZ (89 rows, a strong duplicate).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_MEMBERS
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_UPDATESTATICMESHALPHA
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerStaticMeshes.h"

void CEnginePrimitiveRenderer::UpdateStaticMeshAlpha(const CEnginePrimitiveHandle& handle, long alpha)
{
    StaticMeshManager->UpdateStaticMeshAlpha(handle, alpha);
}
