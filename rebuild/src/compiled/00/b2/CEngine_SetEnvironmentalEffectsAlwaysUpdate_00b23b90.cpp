// Leaf: ?SetEnvironmentalEffectsAlwaysUpdate@CEngine@@UAEX_N@Z
// Header route (NF319, 2026-11-23): defined on the real class of engine/CEngine.h (was ?SetEnvironmentalEffectsAlwaysUpdate@CEngine_Methods@@QAEX_N@Z); the retail RTTI vftable
//   placement (ghidra_out/labels_rtti_port.tsv) names this PDB member at this address;
//   declared there under FABLE_RETAIL_CENGINE + FABLE_RETAIL_CENGINE_OVERRIDES (switches landed rows define). Bytes unchanged.
#define FABLE_RETAIL_CIENGINE_RENDER
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
// CEngine_Methods::SetEnvironmentalEffectsAlwaysUpdate @ 0x00b23b90
// mov al,[esp+4]; mov ecx,ds:g_obj; mov [ecx+0x650],al; ret 4
// Store the bool flag into a field of a globally-held object.
#define FABLE_RETAIL_CENGINEENVIRONMENT
#define FABLE_RETAIL_CENGINEENVIRONMENT_WIND
#define FABLE_RETAIL_CENGINEENVIRONMENT_ALWAYSUPDATE_SET
#include "engine/CEngine.h"  // retyped onto the PDB layout; byte parity re-verified
#include "rebuild_abi.h"
#include "engine/CEngineEnvironment.h"
namespace NEngineInternal { extern CEngineEnvironment* GPEngineEnvironment; }   // 0x01436E48 (Ego_r.pdb, FableWin.pdb)
void CEngine::SetEnvironmentalEffectsAlwaysUpdate(bool on) {
    NEngineInternal::GPEngineEnvironment->SetEnvironmentalEffectsAlwaysUpdate(on);
}