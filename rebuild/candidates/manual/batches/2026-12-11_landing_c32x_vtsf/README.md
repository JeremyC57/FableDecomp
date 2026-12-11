# Landing c32x_vtsf (2026-12-11): name the CSpawnedFuncBase slot owners 0x00CDD410 / 0x00CDD420 (unit VTSF)

Agent C32X, coordinator account A, landing group C32XC (session_kit run_template: land_check pre / land / post). Lands in the same commit as
`batches/2026-12-11_landing_c32x_d67890`, whose vftable check (R-VT-NORTTI) needs these names. Agent README: AGENT_README.md.

| address | old self | new self | plain HEAD -> new | strict HEAD -> new | test |
|---|---|---|---|---|---|
| 0x00CDD410 | `?Hook@T@@QAEXXZ` (stand-in; manifest `_gapscan sub_00cdd410`) | `?OnPredicateFail@CSpawnedFuncBase@@UAEXXZ` | MATCH -> MATCH | LEAF_MISMATCH -> MATCH | PASS |
| 0x00CDD420 | `?Hook@T@@QAEXXZ` (stand-in; manifest `_gapscan sub_00cdd420`) | `?OnInterrupted@CSpawnedFuncBase@@UAEXXZ` | MATCH -> MATCH | LEAF_MISMATCH -> MATCH | PASS |

Each is an empty virtual (`ret`) on the shared retail class in engine/CSpawnedFuncBase.h. Tests unchanged.

## Name evidence
- Both names are in FableWin.pdb (one PDB set: proven, no descriptive line).
- Which is which: retail's CSpawnedFuncBase vftable 0x012C2F9C has 0x00CDD410 in slot 5 and 0x00CDD420 in slot 6. The derived classes' landed
  OnPredicateFail / OnInterrupted overrides sit in the same slots (CHTE_AssaultGuard 0x012D2250 / 0x012D2254; CWillWhisper OnPredicateFail
  0x012D1F74). FableWin's own address order (OnPredicateFail first) agrees. engine/CSpawnedFuncBase.h still calls this slot order
  "probable"; the header is unchanged here.
- Nothing landed defines either function; no table change.

## Coordinator's checks (land_check reports)
- holds: claim C32XC done; no T3 line, live lock or open claim names any of the 2 rows
- results: RESULTS.tsv has one header and one line per row (2)
- stale: orig/ equals HEAD (4 files); head/payload.json equals a fresh payload for all 2 rows
- stale: HEAD graded into headwd/ and pk_all run on all 2 HEAD objects (pk_head_<addr>.tsv)
- lander: 2 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 2 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 2 rows): rows with a missing pair 0 of 2; control 0 of 0 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 2 expected moves; agree_pdb 34454, agree_std 5659
- Tracker: the run's expected moves came from the agent's simulation without the catalog rename (standin -> catalog_standin). The relabel
  (functions.tsv, build_candidates.ps1 Module, auto-re-candidates.tsv name) applies the agent's CATALOG_CHANGES `auto_re_name` lines
  (CATALOG_CHANGES.agent.tsv), so the moves are the agent's TRACKER_SIM_with_catalog: 0x00CDD410 / 0x00CDD420 standin -> agree_pdb.
  Re-run with those expected: PASS (logs/tracker_rerun.md).
