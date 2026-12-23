// CEngineOcclusionManager::GetResult(unsigned long handle, bool wait) -- the PC build has no occlusion queries: the visible pixel count is always 0
// Leaf: ?GetResult@CEngineOcclusionManager@@QAEKK_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B8D0B0, 5 bytes (`xor eax,eax ; ret 8`).
// Identity: Ego_r.pdb (0x00A347C0) and FableWin.pdb (0x02DC6540) list the name. The callers 0x00B2F8E0, 0x00B6E260 and 0x00BE79D0 call it
//   on the global NEngineInternal::GPOcclusionManager with a query handle and `true`. It stands between StartOcclusionTest 0x00B8D090,
//   EndOcclusionTest 0x00B8D0A0 and RenderOcclusionBox 0x00B8D420, in the order and at the distance the PDB gives.
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_GETRESULT
#include "engine/CEngineOcclusionManager.h"

unsigned long CEngineOcclusionManager::GetResult(unsigned long, bool)
{
    return 0;
}
