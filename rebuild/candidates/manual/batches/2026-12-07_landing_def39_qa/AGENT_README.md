# runs/qa (DEF39 scope 1, landing def38's skipped respells): the globals 0x0137EE78 / 0x0137EE7C -- READY

The three landed rows that bound made-up names for the two quick-access globals now read the private class statics
`?ItemIndex@CInputProcessQuickAccessItems@@0JA` (0x0137EE78) and `?ButtonIndex@CInputProcessQuickAccessItems@@0JA` (0x0137EE7C): Ego_d PUB32
data names (one PDB: egod_carved_names.tsv), declared by engine/CInputProcessQuickAccessItems.h's existing `_PROCESS_PASS26` opt-in and already
emitted by the landed ProcessInput 0x0068E510 (landing def38 skipped its two derived adds as second spellings). Which is which: 0x0068E510's
object, and the uses (EE78 is the charging item slot, -2 the guild seal, sent with event 0x29; EE7C the slot's button, passed to
IsQuickAccessEventInQueue). All three witnesses are CInputProcessQuickAccessItems members, so the private access compiles.

| row | change | grade |
|---|---|---|
| 0x0068E3C0 CancelQuickAccessCharge (133) | full port: the landed 0x0068E510's shared-header model and its pick-any body (CGameEvent.h, CMainGameComponent.h, CThingPlayerCreature.h, ThingAlive.h); row-local CGameEvent / CMainGameComponent / CThingCreatureBase gone | strict RM PASS (HEAD: HEADER_POLICY) |
| 0x0068E450 Update (115) | in place on its existing shared-header model, + `_PROCESS_PASS26`; full-self Leaf | strict RM PASS (HEAD: strict-leaf LEAF_MISMATCH only) |
| 0x0068E4D0 Cleanup (64) | full port onto CInputProcessQuickAccessItems.h (`_INPUTPROCESS_VTABLE` + the two CAInputProcess macros it requires, `_UPDATE`, `_PROCESS_PASS26`), CInputProcessGameBase.h, CPlayer.h | strict RM PASS (HEAD: HEADER_POLICY) |

- No header change. Selves unchanged (all three already PDB spellings).
- **TABLE_CHANGES.tsv:** 4 deletes (the made-up `?g_QuickAccessChargeSlot@@3JA`, `?g_QuickAccessChargeButton@@3JA`,
  `?g_quickAccessChargeItem_0137ee78@@3JA`, `?g_quickAccessChargeSlot_0137ee7c@@3JA`, all witnessed by this run's rows) and 2 adds, one per
  (symbol, target) pair (ItemIndex witness 0x0068E3C0, ButtonIndex witness 0x0068E450): the table keeps one line per pair and apply_table refuses
  a duplicate, so the other in-run witnesses and landing def38's two skipped 0x0068E510 adds are not lines. apply_table --dry: 0 misses.
- `rebuild/oracles/data_vas.tsv` lines 0x0137EE78 / 0x0137EE7C still quote the made-up names in their evidence column (`bound ... (witness
  0068e4d0)`); the coordinator may refresh them.
- **Gates:** relsym 3 objects, 0 problems; pk_all no NEQ (0x0068E3C0 gains EQ / NOADDR pick-any copies of the shared inlines: IS_THING_ALIVE,
  CGameEvent::AddSLONG / SetPlayer, CThing::GetPlayerNumber / IsDead); ppcheck same x3; land_check pre PASS after the claim check.
- **EXPECTED_MOVES (trkrun):** 0x0137EE78 / 0x0137EE7C split_unknown -> agree_pdb (remeasured with the deduplicated lines, fw + qa together:
  runs/fw/evidence/TRACKER_MOVES_fw_qa_nohand.txt). land_check pre rerun: PASS after the claim check.
