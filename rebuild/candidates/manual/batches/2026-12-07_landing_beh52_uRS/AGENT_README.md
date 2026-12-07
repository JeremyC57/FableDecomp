# BEH52 run uRS: the two stand-in `_Retail` selves (2 rows)

| row | what |
|---|---|
| 0x00907670 | CCombatSequence_TrollOpeningGroundPound::OnStart: self_symbols.tsv re-key `?OnStart@CCombatSequence_TrollOpeningGroundPound_Retail@@UAEXXZ` -> `?OnStart@CCombatSequence_TrollOpeningGroundPound@@UAEXXZ` (Ego_r + FableWin); row-local CWorld / CMainGameComponent -> engine/CWorld.h + engine/CMainGameComponent.h. |
| 0x00908DA0 | CCombatSequence_BattleCharge::IsValid: self_symbols.tsv re-key `?IsValid@CCombatSequence_BattleCharge_Retail@@UAE_NXZ` -> `?IsValid@CCombatSequence_BattleCharge@@UBE_NXZ` (Ego_r + FableWin); row-local CMainGameComponent -> engine/CMainGameComponent.h (`_WORLDFRAME`, as the landed 0x00909070). |

Why: landing beh51 skipped two derived vftable slot lines (`DERIVED_skipped_conflict.txt`) because these addresses "have" the `_Retail`
spellings. Both rows' `// Leaf:` has been the PDB spelling since HP7 (2026-11-29), and the tracker already reads them agree_pdb; only
rebuild/oracles/self_symbols.tsv still carries the pre-HP7 stand-in selves (GOTCHAS: self_symbols.tsv lags landings). Landing this run
writes the PDB selves there (apply_records from SELF_SYMBOLS.tsv), so the two derived lines can be re-derived without a conflict. While the
rows were open, their row-local engine models were swapped for the shared headers (bytes unchanged, now strict headers).

Table: none. relabel: none. T3_PULL: none. EXPECTED_MOVES: none (both already agree_pdb).

## Gates
- vland strict headers + strict leaf (logs/vland_strict.log): RELOCATION_MATCH + test PASS on both. No RELOC_IDENTITY.
- pk_all (PK_post.tsv): EQ 0 / NEQ 0 / NOADDR 1 and 0 / 0 / 2, the same as HEAD (land_check's fresh HEAD pk).
- vtgate2: the two row objects emit no vftable (GATE2 OK). On the vftable emitters, the landed uCS factories 0x008B5B50 / 0x008B6350
  (HEAD objects), GATE2 OK, and also with VTG_EXTRA=SELF_SYMBOLS.tsv (logs/vtgate2_extra.txt). No header changed (no hdrcheck2 needed).
- Slot-line simulation: slotscreen.py (the tool that printed landing beh51's CONFLICT lines; it reads self_symbols.tsv + reloc_bindings.tsv) on the
  two derived add lines: HEAD 2 CONFLICT / 0 ok; with this run's SELF_SYMBOLS applied 0 CONFLICT / 2 ok.
- Relocation symbols (logs/relocs.txt): GetFrame / GetCurrentWorldFrame (DEF), ConstantFPS / PMainGameComponent (bound data), __ftol2, literals: all bound (HEAD's were not dumped; RELOCATION_MATCH holds).
- Callers (evidence/callers_scan.txt): no E8/E9 site; the only references are the vftable slots 0x01279800 / 0x0127A1EC (the derived lines).
- Tracker simulation: no move; multi-target 22 -> 22.
- land_check pre: stock stops at exactly `holds: no claim line starts with 'BEH52'`; the no-claim diagnostic copy PASSes.
