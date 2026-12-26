// Leaf: ?SetEffectQuality@CEngineWaterRenderer@@UAE_NABVCEngineVideoOptionsDef@@@Z
// CEngineWaterRenderer::SetEffectQuality(const CEngineVideoOptionsDef& def) -- enable high-end water only when the options ask for water reflection and the hardware supports it; always reports true
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6D6A0, length 48 bytes. Slot 13 of the class table 0x012A3364.
// Callees: none. Shape: both flags are tested through a byte register (`mov dl,[eax+70h] ; test dl,dl` / `mov al,[ecx+275h] ; test al,al`);
// the conjunction is materialised as a full-register 0/1 (`mov eax,1` / `xor eax,eax`: a bool-typed `&&` result stored to the member),
// the store of al is tail-duplicated into both paths, and `return true` only needs `mov al,1` on the zero path.
// Layout: engine/CEngineWaterRenderer.h (HighendWaterEnabled +0x274, HighendWaterSupported +0x275) and engine/CEngineVideoOptionsDef.h
//   (EnableWaterReflection +0x70, the PDBs' member name).
#define FABLE_RETAIL_CENGINEVIDEOOPTIONSDEF_PASS22_FIELDS
#define FABLE_RETAIL_CENGINEWATERRENDERER
#include "engine/CEngineVideoOptionsDef.h"
#include "engine/CEngineWaterRenderer.h"

bool CEngineWaterRenderer::SetEffectQuality(const CEngineVideoOptionsDef& def)
{
    HighendWaterEnabled = def.EnableWaterReflection && HighendWaterSupported;
    return true;
}
