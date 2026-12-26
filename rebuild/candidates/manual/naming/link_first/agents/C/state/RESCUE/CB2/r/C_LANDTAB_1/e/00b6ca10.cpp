// CEngineLandscapeRenderer::PeekSceneFilterFlags() const -- the landscape is filtered by flag 1 of a scene
// Leaf: ?PeekSceneFilterFlags@CEngineLandscapeRenderer@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B6CA10, slot 10 of the class table 0x012A2B54.
// Identity: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_VIRTUALS
#include "engine/CEngineLandscapeRenderer.h"

unsigned long CEngineLandscapeRenderer::PeekSceneFilterFlags() const
{
    return 1;
}
