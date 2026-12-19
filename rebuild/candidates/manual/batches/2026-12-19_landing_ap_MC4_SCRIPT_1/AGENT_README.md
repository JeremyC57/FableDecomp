# MC4_SCRIPT_1: script-side missing functions (missing-code kit)

Eleven functions that a vtable or member pointer references had no manifest row. Each now has a row and a byte-matching source.

| Address | Row | Grade (local) | Name source |
|---|---|---|---|
| 0x00CDD440 | NScript::CQ_SunnyvaleMasterScript::vcall{8} `??_9@$B7AE` (Option S thin row of 0x00CDD380) | MATCH | compiler-generated |
| 0x00CDF130 | NScript::CIsThingAlive::Clone (Option S thin row of 0x00D01630) | RELOCATION_MATCH | Ego_r |
| 0x00CE10A0 | CActiveEntityScriptBase::OnInterrupted | MATCH | Ego_r |
| 0x00D04760 | CEntityScriptBinding<NScript::CQ_BanditCampBossBattleScript>::GetEntityScriptName | MATCH | FableWin (one PDB) |
| 0x00D2C130 | CEntityScriptBinding<NScript::CQ_EndGameFocalSitesScript>::GetEntityScriptName | MATCH | FableWin (one PDB) |
| 0x00F21660 / 0x00F216C0 / 0x00F21720 / 0x00F21780 | NScript::CQ_ArenaScript::CRoth / CFlick / CNeedle / CShadow::OnPersist | RELOCATION_MATCH | FableWin (one PDB) |
| 0x00F217E0 / 0x00F21830 | NScript::CQ_ArenaScript::CArenaCellDoorGuard / CArenaCellDoorGuard2::OnPersist | RELOCATION_MATCH | FableWin (one PDB) |

## Notes
- No header changes; every row uses existing shared headers and opt-ins (the landed neighbours' defines).
- Thin row (OPTION_S.tsv): 0x00CDD440's parent is 0x00CDD380 (CQ_SunnyvaleMasterScript::RegisterMain, which takes &Main); retail placed the kept COMDAT right after that TU's CSpawnedFunc<CQ_SunnyvaleMasterScript>::SuspendableProcess 0x00CDD430.
  PK_DEBT.tsv: the thin row's object is its parent's, so it carries the parent's unreached ??1CSpawnedFuncBase copy (NEQ to 0x00CDD4C0, the same
  copy as landed 0x00CDD380's object; every RegisterMain TU 0x00CDD5F0 / 0x00CDDBF0 / 0x00CDE380 emits the same one).
- 0x00CDF130 is a thin row too, of the landed CGate1GuardOuter::Main 0x00D01630. Clone is an inline virtual (engine/CIsThingAlive.h PASS27), and
  174 landed objects emit it pick-any, so a strong row definition clashed at the strong-definition pre-check. The parent's Clone, operator()
  0x00CDF120 and ??_G 0x00CDF160 copies are EQ to retail. PK_DEBT: the parent's ??_GCScriptGameResourceObjectMovieBase copy. VT_ACCEPT records the
  vtgate2 verdict (no-RTTI NScript tables read OK by vtnortti, RETAIL_LONGER artifacts, and the PK_DEBT ??_G).

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MC4_SCRIPT_1, eleven script functions get byte-matching rows: predicate Clone, entity-script slots, arena OnPersist and a vcall thunk (missing-code kit MC4_SCRIPT_1)`
- Body: `Eleven functions that vtables or member pointers reference had no row: CIsThingAlive::Clone, CActiveEntityScriptBase::OnInterrupted, two CEntityScriptBinding<T>::GetEntityScriptName instantiations, six CQ_ArenaScript character OnPersist overrides and the ICF-folded vcall{8} thunk. All are plain C++ on existing shared headers, with tests; the thunk and Clone are Option S thin rows (the thunk of its retail TU, Clone of a landed TU that emits its pick-any copy). Names come from Ego_r or FableWin (one PDB); the thunk is compiler-generated.`
