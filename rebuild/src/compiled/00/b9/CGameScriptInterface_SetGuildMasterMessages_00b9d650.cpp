// CEnginePrimitiveManagerStaticMeshesBase::UpdateStaticMeshAlpha(const CEnginePrimitiveHandle& handle, long alpha) -- store the alpha byte
// in the handle's internal primitive (Alpha, +0x27)
// Leaf: ?UpdateStaticMeshAlpha@CEnginePrimitiveManagerStaticMeshesBase@@QAEXABVCEnginePrimitiveHandle@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B9D650, 17 bytes: mov eax,[esp+4] ; mov ecx,[eax+4] ; mov dl,[esp+8] ; mov [ecx+27h],dl ;
//   ret 8 (`this` unused).
// Name (LF3 link-first, 2026-12-19, kit LF3_RENDER_2): Ego_r.pdb + FableWin.pdb
//   ?UpdateStaticMeshAlpha@CEnginePrimitiveManagerStaticMeshesBase@@QAEXABVCEnginePrimitiveHandle@@J@Z (public), the tail-jump target of
//   CEnginePrimitiveRenderer::UpdateStaticMeshAlpha 0x00B31FF0. Was the address-local stand-in `S::M(A*, char)` (catalog label
//   CGameScriptInterface::SetGuildMasterMessages, propagated). Declared by the guarded opt-in
//   FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_UPDATESTATICMESHALPHA; the primitive is the shared CEngineInternalPrimitiveBase.
//   The handle is the shared engine/CEnginePrimitiveHandle.h class (Data +4, the internal primitive behind the persistent base;
//   FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA accessor; FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS: the derived primitive class, Alpha +0x27).
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_UPDATESTATICMESHALPHA
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DATA
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_CLASS
#include "engine/CEnginePrimitiveManagerStaticMeshesBase.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CEngineInternalPrimitiveBase.h"

void CEnginePrimitiveManagerStaticMeshesBase::UpdateStaticMeshAlpha(const CEnginePrimitiveHandle& handle, long alpha)
{
    static_cast<CEngineInternalPrimitiveBase&>(handle.GetData()).Alpha = (unsigned char)alpha;
}
