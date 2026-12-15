// CTCEntityEvents::GetEvent(TEvent** out, const TFilter& filter) const [TEvent = NEntityEvents::CEventShotStruck, TFilter = NEntityEvents::CEventFilter_None] -- the newest CEventShotStruck event (type 0x27) (no filter)
// Leaf: ??$GetEvent@VCEventShotStruck@NEntityEvents@@VCEventFilter_None@2@@CTCEntityEvents@@QBE_NPAPAVCEventShotStruck@NEntityEvents@@ABVCEventFilter_None@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008AC7A0, 126 bytes (`ret 8`, bool in al).
// Callees: GetType (vtable slot 1), the count block DeleteFunc, operator delete 0x00BFE9BC.
// Label: the catalog says CEventHitBy, but the type test is 0x27, CEventShotStruck (GetType 0x007BEB10).
// Identity: Ego_r.pdb / FableWin.pdb ??$GetEvent@VCEventShotStruck@NEntityEvents@@VCEventFilter_None@2@@CTCEntityEvents@@QBE_N..@Z, the
//   public const member template (engine/CTCEntityEvents.h opt-in FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL).
// TU (PLAN3 o08): both PDBs list this instance in game_script_interface_actions.obj with its only caller
//   CGameScriptInterface::EntityGetShotStrikePos 0x0089DF70 (Ego_r 0x008EA220 / 0x008DC8A0, FableWin 0x02ACC460 / 0x02A9AA40), so the
//   instance is produced by that translation unit, included below with no code of its own (the Option S thin-row pattern, as
//   0x00968040); the event-list model and the body moved there. The unit's copy is the one this row grades.
#include "../src/compiled/00/89/CGameScriptInterface_EntityGetShotStrikePos_0089df70.cpp"
