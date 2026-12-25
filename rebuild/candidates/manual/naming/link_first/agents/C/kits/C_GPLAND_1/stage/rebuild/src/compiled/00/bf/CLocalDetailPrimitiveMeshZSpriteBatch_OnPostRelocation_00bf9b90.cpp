// CLocalDetailPrimitiveMeshZSpriteBatch::OnPostRelocation() -- after this batch moved, re-register it as the owner of its two landscape-memory blocks (+0x3c then +0x38) through the engine's landscape memory manager (0x01436EA8 -> +0x6b0, 0x00BD9AB0 with (block, this))
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BF9B90, length 48 bytes.
// Leaf: ?OnPostRelocation@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXXZ
// Callees: 0x00BD9AB0 (manager member, `ret 8`). The chunk label (vfunc_7) is the slot; the body mirrors CLandscapeLayerMesh::OnPostRelocation @ 0x00BFDD70. Shape: the manager in edi, `this` in esi, `ret`.
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_SETVIRTUALBLOCKMOVABLERESOURCE
#include "engine/CEngineLandscapeMemoryManager.h"
// Name-fix pass (2026-11-12, NF29): the engine global 0x01436EA8 is g_pLandscapeRenderer (descriptive, CEngineLandscapeRenderer*, MemoryManager
//   +0x6B0: engine/CEngineLandscapeRenderer.h), the spelling of the landed landscape rows; was SEngine_01436ea8 / g_pEngine_01436ea8.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_ONPOSTRELOCATION
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"

void CLocalDetailPrimitiveMeshZSpriteBatch::OnPostRelocation()
{
    CEngineLandscapeMemoryManager* manager = NEngineInternal::GPLandscapeRenderer->MemoryManager;
    manager->SetVirtualBlockMovableResource(ZSpriteEntries, this);
    manager->SetVirtualBlockMovableResource(Objects, this);
}