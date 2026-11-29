class CLandscapeBackgroundTreeNode { public:};
// Leaf: ?SetLifeTime@CTCFlashOnHit@@QAEXJ@Z
// Header port (HP7, 2026-11-29; item 2, gen_port.py): the row's local model `CLandscapeBackgroundSubNodeSplitBranch` replaced by the shared header
//   engine/CTCFlashOnHit.h (declaration line 10); defined on the real class in
//   the Ego_r.pdb / FableWin.pdb spelling. Was ?OnPostParentRelocation@CLandscapeBackgroundSubNodeSplitBranch@@QAEXPAVCLandscapeBackgroundTreeNode@@@Z. Fields by offset: parent -> LifeTime, relocatedParent -> Timer.
#include "engine/CTCFlashOnHit.h"
void CTCFlashOnHit::SetLifeTime(long node)
{
    Timer = node;
    LifeTime = node;
}