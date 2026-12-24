// NScript::CQ_HeroSoulsArenaScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- script factory: `new CQ_HeroSoulsArenaScript(data, game)` with the constructor inlined
// Leaf: ?Alloc@CQ_HeroSoulsArenaScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D80BA0, 92 bytes, static __fastcall (data in ecx, game in edx). PDB (Ego_r.pdb):
// ?Alloc@CQ_HeroSoulsArenaScript@NScript@@SIPAVCScriptBase@@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z.
// Callees: operator new 0x00BFEA1A (0x68 bytes), CScriptBase::CScriptBase 0x00CB8110, pDSTGame (0x0143E8F8)
// ->RegisterTimer for the GuardChatTimer member. Vtable 0x012D3994.
// Inline constructor: CLevelScriptBase<CQ_SunnyvaleMasterData> stores Game +0x40 and the data +0x44, then GuardChatTimer (+0x58)
// and the empty Rounds vector (+0x5C..+0x64). CreatureCount, the seven bools and ArenaLevelReached stay uninitialised.
// NF556 (2026-11-30): header port onto engine/CQ_HeroSoulsArenaScript.h, the shape of the landed sibling Alloc 0x00D664D0 (the class's
// constructor defined inline in the row TU; the opt-ins and includes of the landed ??_G row 0x00D80C00, the same retail TU); CTimer's constructor is the
// retail inline body (pDSTGame->RegisterTimer()).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CHeroSoulsRoundDef.h"
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CQ_HeroSoulsArenaScript.h"
#include "engine/CGameScriptInterfaceBase.h"
extern CGameScriptInterfaceBase* pDSTGame;   // 0x0143E8F8
inline CTimer::CTimer() : TimerIndex(pDSTGame->RegisterTimer()) { }
inline NScript::CQ_HeroSoulsArenaScript::CQ_HeroSoulsArenaScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CLevelScriptBase<CQ_SunnyvaleMasterData>(data, game)
{
}
CScriptBase* FABLE_FASTCALL NScript::CQ_HeroSoulsArenaScript::Alloc(CScriptDataBase* data, CGameScriptInterfaceBase& game)
{
    return new CQ_HeroSoulsArenaScript(data, game);
}
