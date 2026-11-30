// Leaf: ?Is2DSceneRenderingEnabled@CEngine@@UAE_NXZ
// CEngine::Is2DSceneRenderingEnabled() -- bit 1 of the engine's scene filter flags (+0xB8)
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B24000, 12 bytes, CIEngine-part vtable 0x012A0F3C slot 79, `ret`.
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngine.h (declaration line 208, virtual, opt-in FABLE_RETAIL_CENGINE +
//   FABLE_RETAIL_CENGINE_OVERRIDES) in the form of its landed sibling Is3DSceneRenderingEnabled 0x00B23FC0; Ego_r.pdb / FableWin.pdb
//   ?Is2DSceneRenderingEnabled@CEngine@@UAE_NXZ. Second check: Ego_r's twin 0x009AE3D0 is the same four instructions reading
//   SceneFilterFlags (Ego_r +0xC0 = retail +0xB8, the known 8-byte CEngine shift). Was a row-local __fastcall stand-in
//   ?Is2DSceneRenderingEnabled@CEngine@@QAI_NPAX@Z with a dummy edx parameter. Fields by offset: flags_0xb8 -> SceneFilterFlags.
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngine.h"
bool CEngine::Is2DSceneRenderingEnabled()
{ return (this->SceneFilterFlags >> 1) & 1; }
