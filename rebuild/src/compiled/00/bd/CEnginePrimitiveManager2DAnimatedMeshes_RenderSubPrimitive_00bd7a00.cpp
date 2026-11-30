// CEnginePrimitiveManager2DAnimatedMeshes::RenderSubPrimitive(CEngineSubPrimitiveBase& sub, ERenderPassType pass) -- when bit 0 of the
//   sub-primitive's render flags (+4) is set, render it through the base pass 1 first; then the base render for the requested pass
// Leaf: ?RenderSubPrimitive@CEnginePrimitiveManager2DAnimatedMeshes@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BD7A00, length 38 bytes, vtable slot 5, `ret 8`.
// Callees: CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive @ 0x00BD7110 twice (non-virtual base calls).
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEnginePrimitiveManager2DAnimatedMeshes.h (declaration line 18, virtual,
//   slot 5) over engine/CEnginePrimitiveManagerAnimatedMeshesBase.h (RenderSubPrimitive line 28 = 0x00BD7110) and engine/CEngineRenderEnums.h
//   (ERenderPassType, RENDER_PASS_Z_WRITE = 1); Ego_r.pdb / FableWin.pdb
//   ?RenderSubPrimitive@CEnginePrimitiveManager2DAnimatedMeshes@@UAEXAAVCEngineSubPrimitiveBase@@W4ERenderPassType@@@Z. Second check (NF542-2):
//   Ego_r's twin 0x00A8CAA0 calls CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive twice at the same points (FableWin's
//   0x02E85470 reads the flags through the inline CEngineSubPrimitiveBase::PeekRenderFlags first). Was the row-local non-virtual
//   ?RenderSubPrimitive@CEnginePrimitiveManager2DAnimatedMeshes@@QAEXAAVCEngineSubPrimitiveBase@@J@Z over a local base.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_PEEKRENDERFLAGS
#include "engine/CEngineRenderEnums.h"
#include "engine/CEngineSubPrimitiveBase.h"
#include "engine/CEnginePrimitiveManager2DAnimatedMeshes.h"

void CEnginePrimitiveManager2DAnimatedMeshes::RenderSubPrimitive(CEngineSubPrimitiveBase& sub_primitive, ERenderPassType pass)
{
    if (sub_primitive.PeekRenderFlags() & 1)
        CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive(sub_primitive, RENDER_PASS_Z_WRITE);
    CEnginePrimitiveManagerAnimatedMeshesBase::RenderSubPrimitive(sub_primitive, pass);
}
