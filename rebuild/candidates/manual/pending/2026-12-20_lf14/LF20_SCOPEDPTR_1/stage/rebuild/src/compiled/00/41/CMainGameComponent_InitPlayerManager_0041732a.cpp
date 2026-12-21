// CMainGameComponent::InitPlayerManager() -- create the player manager for this game component and hand it to PPlayerManager
// Leaf: ?InitPlayerManager@CMainGameComponent@@IAEXXZ
// Retail: Fable.exe @ 0x0041732A, 48 bytes; Ego_r.pdb ?InitPlayerManager@CMainGameComponent@@IAEXXZ (protected); caller
// 0x004186E4. Body: operator new(0x2c) (0x00BFEA1A); when it succeeds, CPlayerManager::CPlayerManager(CMainGameComponent&,
// const CGameDefinitionManager&) (0x0044A3B0; Ego_r.pdb ??0CPlayerManager@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@@Z)
// with the definition manager from CGameDefinitionManager::Get (0x0044C6B0, evaluated first); then
// boost::scoped_ptr<CPlayerManager>::reset (0x004193A0, FableWin.pdb ?reset@?$scoped_ptr@VCPlayerManager@@@boost@@QAEXPAVCPlayerManager@@@Z:
// store the new pointer, virtual-delete the old one) on PPlayerManager (+0x1c).
// Layout: Ego_r.pdb CMainGameComponent PPlayerManager boost::scoped_ptr<CPlayerManager> +0x1c (engine/CMainGameComponent.h, NF275 opt-in).
// Opt: size TU (unaligned entry, `pop ecx` after the cdecl operator new); no EH frame around the new-expression.
// Shared headers (LF20_SCOPEDPTR_1): was a row-local CMainGameComponent / CPlayerManager / global-namespace scoped_ptr model whose
// reset bound the unresolved ?reset@?$scoped_ptr@VCPlayerManager@@@@QAEXPAVCPlayerManager@@@Z; now boost::scoped_ptr's out-of-line
// reset (declaration form FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30, as 0x0041735a InitWorld).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CPLAYERMANAGER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CTOR
#define FABLE_RETAIL_CDISKFILEWIN32
#include "engine/CMainGameComponent.h"
#include "engine/CPlayerManager.h"
#include "engine/CGameDefinitionManager.h"
#pragma optimize("s", on)

void CMainGameComponent::InitPlayerManager()
{
    PPlayerManager.reset(new CPlayerManager(*this, CGameDefinitionManager::Get()));
}
