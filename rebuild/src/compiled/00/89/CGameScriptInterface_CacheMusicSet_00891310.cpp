// Leaf: ?CacheMusicSet@CGameScriptInterface@@UBEXW4EMusicSetType@@@Z
// NF558 (2026-11-30, callee NAME_FIX R499-2): retail `mov ecx,[ecx+4] ; mov ecx,[ecx+6Ch] ; jmp 0x006BD890`: the world's music manager
//   (CWorld PMusicManager +0x6C, the inline FableWin.pdb ?GetMusicManager@CWorld@@QAEAAVCMusicManager@@XZ of engine/CWorld.h
//   FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI) and CMusicManager::CacheMusicSet(long) (engine/CMusicManager.h), as Ego_r 0x008CE090
//   (jmp ?CacheMusicSet@CMusicManager@@QAEXJ@Z) and FableWin 0x02AACD80 (GetMusicManager, then CacheMusicSet) do. Was the row-local
//   stand-ins CWorld::target_006C / CMusicTarget::CacheMusicSet(EMusicSetType).
#define FABLE_RETAIL_NSCRIPT   // alias route: engine/CGameScriptInterface.h declares CacheMusicSet under this class-model switch
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_QUESTCOMPLETIONUI
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CGameScriptInterface.h"  // retyped onto the PDB layout; byte parity re-verified
#include "engine/CWorld.h"
#include "engine/CMusicManager.h"

void CGameScriptInterface::CacheMusicSet(EMusicSetType t) const
{
    World->GetMusicManager().CacheMusicSet(t);
}
