# runs/pP3 (agent BEH39, 2026-12-07): pool Alloc 0x00902E75 CAIStateGroup_VersusRockTroll::Alloc (new row) + one add-only header opt-in -- READY (batch form: `batches/p3/`)

| address | change | grade |
|---|---|---|
| 0x00902E75 | `?Alloc@CAIStateGroup_VersusRockTroll@@SIPAVCAIStateGroupBase@@XZ` (Ego_r + FableWin): 0x20, inline R1 implicit ctor (`call ??0CAIStateGroup_VersusEnemyBase 0x009013FA`, vftable 0x0128D21C) | RELOCATION_MATCH PASS, strict headers + strict leaf, first attempt |

- Why now: BEH8's hold (slot 10 0x00962B80 OnReplace stand-in) is gone (respelt since); slot 1 0x008FCEC0 is the PDB Initialise (split by made-up binders only).
- Header (BEH set, add-only; HEADERS/): CAIStateGroup_VersusRockTroll.h `_R1_DECLS` = slot 11 `?IsRunnable@CAIStateGroup_VersusRockTroll@@MAE_NXZ` (landed 0x00962C10) and the static Alloc.
  The base uses existing VersusEnemyBase opt-ins only (RTTI_DECLS slot 8 MBE GetStateGroupType, ONACTIVATE slot 2, ONREPLACE slot 10, PASS29 slot 14 IsStillRunnable).
- Gates: vland no WARN / no RELOC_IDENTITY; relocation-symbol check OK (operator new, VersusEnemyBase ctor, own vftable: existing binding lines); vtgate2 GATE2 OK; pk_all EQ=3 NEQ=0;
  ppcheck 0 ctor declarations (R1); hdrcheck2 default `=same` (no pre-existing macro); includer proof 1/1 SAME (0x00962D50).
- New row: NEWFILES.tsv; land_check pre n/a (no orig/); EXPECTED_MOVES none, inferred (not simulated): agree_pdb by binding already and the self equals the bound spelling; trksim2 did not register the new row (landed stayed n in its shadow).
- Derived `??_E` slot lines: not derived (slotderive / slotscreen not run; the emitted tables' slot 0 is `??_E<Class>`, which vtgate2 compared as ??_G bytes EQ); any such line would be a derived `??_E` line, never applied.
- Base check: every header these rows include is unchanged in /home/user/FableDecomp (read-only cmp); no pool row is landed in main.
