// Leaf: ?OnRegistedZSortingPatchRelocation@CEngineLandscapeRenderer@@QAEXJPAVCLandscapeBackgroundPatch@@@Z
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?OnRegistedZSortingPatchRelocation@CEngineLandscapeRenderer@@QAEXJPAVCLandscapeBackgroundPatch@@@Z
//   (long index, the patch pointer), the spelling the landed 0x00BE5D80 binds here; engine/CEngineLandscapeRenderer.h declares no such
//   member, so the row-local model is respelled (was the made-up ?OnReg@CEngineLandscapeRenderer@@QAEXIPAX@Z).
#include "rebuild_abi.h"
// CEngineLandscapeRenderer::OnRegistedZSortingPatchRelocation @ 0x00b67780
// eax=[ecx+0x5e4]; [eax+idx*8]=val; ret 8
class CLandscapeBackgroundPatch;
struct Slot8 { CLandscapeBackgroundPatch *a; void *b; };
class CEngineLandscapeRenderer { public: char pad[0x5e4]; Slot8 *m_arr; void OnRegistedZSortingPatchRelocation(long idx, CLandscapeBackgroundPatch *val); };
void CEngineLandscapeRenderer::OnRegistedZSortingPatchRelocation(long idx, CLandscapeBackgroundPatch *val)
{
    m_arr[idx].a = val;
}