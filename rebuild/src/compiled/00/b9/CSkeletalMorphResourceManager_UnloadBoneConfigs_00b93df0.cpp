// CEngineScene::ResetRenderLists() -- clears the bone-config tree (STLport _Rb_tree::clear inlined: erase from the root, header links reset, count zeroed) and resets the three-word record at +0x38 to a default-constructed one
// Leaf: ?ResetStats@CEngineScene@@QAEXXZ
// Cleanup: the token respell names this row's local class model CEngineScene, which has a shared header (engine/CEngineScene.h);
//   owner decision b8b2bf130d 'allow, mark for cleanup', listed in LOCAL_MODEL_CLEANUP.tsv. Port onto the shared header later.
// Name fix (PB1, kit PB1_TOKRESP_2): self respelt by token rename from ?UnloadBoneConfigs@CSkeletalMorphResourceManager@@QAEXXZ to
//   ?ResetRenderLists@CEngineScene@@QAEXXZ, the spelling the landed caller 0x00B32820 binds here.
//   ?UnloadBoneConfigs@CSkeletalMorphResourceManager@@QAEXXZ is proven at 0x006C35E0 (agree_pdb), so here it is a propagated label; the
//   symbol map has only a CAND ?ResetStats@CEngineScene@@QAEXXZ. Neither is proven here: the cheaper edit takes the caller-bound spelling
//   (candidates: ResetRenderLists / ResetStats on CEngineScene). Rename-only: the object is bit-identical apart from the symbol name.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B93DF0, length 73 bytes.
// Callees: _Rb_tree<...>::_M_erase(_Rb_tree_node*) @ 0x00B95EE0 (`__fastcall` on the tree, the root pushed).
// Layout: the old label's class (Ego_r CSkeletalMorphResourceManager, 20 bytes, a CachedMorphs map at +4) does not match the
// retail body, and CEngineScene's PDB layout is not claimed here; members are at the retail offsets: an STLport map {header node, node count, comparator} at +0x2c
// (node base: colour +0, parent +4, left +8, right +0xc) and a three-word record at +0x38.
// Shape: `if (_M_node_count != 0)` with the tree's address in esi, the header re-read for every link store
// (leftmost = header, root = 0, rightmost = header), then the record assigned from a default-constructed temporary:
// its three members are separate zero values (`xor eax,eax` / `xor ecx,ecx` / `xor edx,edx`) stored through the
// member's address (`add edi,38h`).
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY   // map<EEngineRenderLayer, CEngineSceneRenderStats>::_M_erase is the row 0x00B95EE0: only declared here
#define FABLE_RETAIL_CENGINESCENE_UPDATESTATS
#define FABLE_RETAIL_CENGINESCENE_RESETSTATS_ONE
#include "engine/CEngineScene.h"

void CEngineScene::ResetStats()
{
    RenderStats.clear();
    UpdateStats = CEngineSceneUpdateStats();
}
