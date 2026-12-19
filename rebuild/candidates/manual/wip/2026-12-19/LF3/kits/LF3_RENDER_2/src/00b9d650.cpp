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
//   CEnginePrimitiveHandle has no shared header: the data-only view (RTTI vtable 0x0122F598, Data at +4) the landed
//   0x00B991D0 / 0x00BAA780 use.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERSTATICMESHESBASE_UPDATESTATICMESHALPHA
#include "engine/CEnginePrimitiveManagerStaticMeshesBase.h"
#include "engine/CEngineInternalPrimitiveBase.h"

class CEnginePrimitiveHandle { public:
    void*                         vptr;          // +0x00
    CEngineInternalPrimitiveBase* Data;          // +0x04 (CIVCountedPointer object)
};

void CEnginePrimitiveManagerStaticMeshesBase::UpdateStaticMeshAlpha(const CEnginePrimitiveHandle& handle, long alpha)
{
    handle.Data->Alpha = (unsigned char)alpha;
}
