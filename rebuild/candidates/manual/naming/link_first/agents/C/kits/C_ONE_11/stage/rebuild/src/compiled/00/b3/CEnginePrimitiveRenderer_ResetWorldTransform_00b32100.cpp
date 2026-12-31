// Leaf: ?ResetWorldTransform@CEnginePrimitiveRenderer@@AAEXXZ
// CEnginePrimitiveRenderer::ResetWorldTransform() -- hands an identity matrix to the shader render manager's and the render core's world transform
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B32100, length 133 bytes.
// Signature from Ego_r.pdb: ?ResetWorldTransform@CEnginePrimitiveRenderer@@AAEXXZ (private, `this` unused, plain `ret`).
// Callees: 0x009881F0 CShaderRenderManager::SetWorldTransform(const CMatrix3x4&) on the global manager @ 0x01436E14,
// 0x00A0B140 CRenderManagerCore::SetWorldTransform(const CMatrix3x4&) on the global render core @ 0x01436E18
// (catalogued as SetViewTransform; the PDB has both setters with this signature on CRenderManagerCore, and the
// method reset here is the world transform).
// Shape: one 0x30-byte identity matrix local built by the inline default constructor -- the landed SetIdentity
// chained assignment (0x00B09F90): nine zero stores in descending address order, then the 1.0f diagonal from
// ZAxis.Z down to XAxis.X. The first manager pointer is loaded before the argument is formed (the global is read
// into ecx first, then `lea eax ; push eax`), the second after (`lea ecx ; push ecx ; mov ecx,[global]`):
// VC schedules the first global load early because the matrix stores are independent of it.
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_PRERENDERLAYER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_POSTRENDERLAYER_ONE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_RENDERSETTINGS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_SILHOUETTES
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CSHADERRENDERMANAGER_GETSHADERSENABLED_INLINE
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_ENABLEFOG
#define FABLE_RETAIL_CRENDERSTATEMANAGER_OUTLINE_INLINE
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_C4DVECTOR
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_SETIDENTITY
#include "engine/CEngineLightingManager.h"
#include "engine/CRenderManager.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CEnginePrimitiveRenderer.h"
namespace NEngineInternal { extern CRenderManager* GPRenderManager; }              // 0x01436E18
namespace NEngineInternal { extern CShaderRenderManager* GPShaderRenderManager; }  // 0x01436E14
namespace NEngineInternal { extern CEngineLightingManager* GPLightingManager; }    // 0x01436E9C

void CEnginePrimitiveRenderer::ResetWorldTransform()
{
    CMatrix3x4 identity;
    identity.SetIdentity();
    NEngineInternal::GPShaderRenderManager->SetWorldTransform(identity);
    NEngineInternal::GPRenderManager->SetWorldTransform(identity);
}
