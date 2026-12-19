// NScript::CQ_GuildTrainingScript::CSpeedFriend::Alloc -- entity-script factory: new CSpeedFriend(parent, data, me) handed to a fresh CCountedPointer<CEntityScriptBase>
// Leaf: ?Alloc@CSpeedFriend@CQ_GuildTrainingScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D407C0, 145 bytes, static __fastcall (result ecx, parent edx, data and me on the stack, `ret 8`).
// Identity: Ego_r.pdb ?Alloc@CSpeedFriend@CQ_GuildTrainingScript@NScript@@SI?AV?$CCountedPointer@VCEntityScriptBase@@@@AAV23@PAVCScriptDataBase@@ABVCScriptThing@@@Z; bound by the landed CQ_GuildTrainingScript::Main ("SpeedFriend" binding); in the full-link probe's 109 unresolved symbols.
// Shape: the family-pass Alloc (as the landed CFinalMaze::Alloc 0x00D62270): operator new 0x1C (sizeof CSpeedFriend), the PDB ctor
//   (FableWin.pdb ??0, no retail body: expanded here, defined inline below) storing CEntityScriptBase then vtable 0x012CDF28, ParentClass +0x14
//   and PMasterData +0x18; the 12-byte count block {1, CCountedPointer<CEntityScriptBase>::DeleteData 0x00CDEE00, object}.
//   New manifest row (missing-code round, kit MC3_ENTITY_1); shared header engine/CQ_GuildTrainingScript.h.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_MAIN
#define FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SPEEDFRIEND
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CQ_GuildTrainingScript.h"
inline NScript::CQ_GuildTrainingScript::CSpeedFriend::CSpeedFriend(CQ_GuildTrainingScript& parent, CScriptDataBase* data, const CScriptThing& me)
    : CEntityScriptBase(*parent.Game, me), ParentClass(&parent)
{
    PMasterData = (CQ_SunnyvaleMasterData*)data;
}
CCountedPointer<CEntityScriptBase> FABLE_FASTCALL NScript::CQ_GuildTrainingScript::CSpeedFriend::Alloc(CQ_GuildTrainingScript& parent, CScriptDataBase* data, const CScriptThing& me)
{
    return CCountedPointer<CEntityScriptBase>(new CSpeedFriend(parent, data, me));
}
