// CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine& engine, const std::set<long>* ids, bool flag, float amount) -- when texture morphs are enabled globally: refresh the morphs (virtual slot 28) and hand the mesh morph set's original texture morphs to the engine (slot 60) with the flag, amount and id set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CA7F0, length 59 bytes.
// Callees: this class's virtual slots 28 (+0x70, result unused) and 29 (+0x74, GetMeshTextureMorphs -- Ego_r.pdb
// `?GetMeshTextureMorphs@CTCRandomAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ`), the engine's virtual
// slot 60 (+0xf0). The global flag byte @ 0x0137573E (initialised 1). Ego_r.pdb: `?UploadTextureMorphsToEngine@CTCAppearanceMorphBase
// @@QAEXAAVCIEngine@@PBV?$set@J...@std@@_NM@Z` (`ret 10h`); CMeshMorphSet = CArray<CMeshMorphSetParts> MeshParts (12 bytes in
// retail) + CEngineTextureMorphSet OriginalMeshTextureMorphs +0x0c.
// Shape: the morph set is fetched before the engine and its vtable are loaded, then the arguments are pushed through esi:
// the texture-morph set is a NAMED REFERENCE local (`add eax,0Ch` before the last argument load). A pointer local to the
// morph set puts the `add` after the last push; the call inline in the argument list pushes everything first.
// engine/CIEngine.h is a flattened PDB POD (no virtuals), so the engine interface is modelled locally.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006ca7f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?UploadTextureMorphsToEngine@CTCAppearanceMorphBase@@QAEXAAVCIEngine@@PBV?$set@JU?$less@J@std@@V?$allocator@J@2@@std@@_NM@Z
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CIENGINE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CLOTHING_MANNEQUIN_DRAW
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CIEngine.h"

extern bool g_bTextureMorphsEnabled;

void CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine& engine,
    const std::set<long>* ids, bool flag, float amount)
{
    if (g_bTextureMorphsEnabled) {
        DoMorphUpdate();
        const CArray<CEngineTextureMorph>& morphs = GetMeshTextureMorphs()->OriginalMeshTextureMorphs.Morphs;
        engine.UpdateTextureMorphCache(morphs, flag, amount, ids);
    }
}
