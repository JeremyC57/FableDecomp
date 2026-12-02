# NEW 0x005458A0 NUISystem::CSpellContainer::AssignSpell: gates (round 2, under COORDINATOR_RULING R-WM4SPELL-1 / -2)

Every grade below was taken at the current HEAD, after the wfr3 landings. No landing was in progress at any grade; the final regrade is
stamped in `evidence/vland_final.txt`.

NEW was graded on top of the unit: `FABLE_HDR_OVERLAY=UNITS/SPELL/HEADERS/rebuild/include`, i.e. HEAD plus HEADERS_SPELL.diff. The unit
has no co-row. Round-1 evidence is in `evidence/round1/` and `evidence/link/round1/`.

| gate | result |
|---|---|
| vland non-strict | RELOCATION_MATCH PASS (621 B), test PASS |
| vland strict (`LANDVERIFY_STRICT_HEADERS/LEAF/RELOCS=1`) | RELOCATION_MATCH PASS (`evidence/vland_final.txt`) |
| test (R-WFM4-1) | PASS, 22 cases on the real engine classes. The row text is pasted verbatim, opt-ins included. Three body mutations each FAIL (rc 1). On HEAD headers the test does not link: LNK2019 on both CDeletion constructors (`evidence/test_runs.txt`) |
| purity | genuine: row, test, and both unit headers (`evidence/purity.txt`) |
| name_gate `--test` | **NAME_GATE PASS** (`evidence/name_gate.txt`), identical to round 1. Self agree_pdb; every callee OK |
| pk_all `--leaf` | `# leaf` names the self, source_a=yes. 19 EQ, 28 NOADDR (all `leafref n, reach n`), 1 NEQ: the booked copy below (`evidence/pk_005458a0.tsv`) |
| pickany_vs_retail (nf355) | 17 EQ, 1 NEQ `0x0042ABCA` LEAF-REFERENCED, the same copy (`evidence/pickany_vs_retail.txt`) |
| final object v round 1 | 49 / 49 external symbols RAW_EQUAL to c0, the round-1 row compiled directly (`evidence/probes/SUMMARY.tsv`, k3: the final row on the final unit headers) |
| definer link | A (23 landed definers rebuilt on HEAD + the final unit headers, all PASS (`evidence/link/ext_objects_grades.txt`), then + NEW): **added 0**. Planted control C (NEW, then + 0x0042BED4): added 1, as `evidence/link/EXPECT.txt` said before the run |
| tracker dry run | Expectations written first (`evidence/tracker_EXPECTED_written_at.txt`): no move except NEW's own new record. Result: exactly that, 0x005458A0 None -> agree_pdb 1 y (absent from the base, so land_check counts it as a move: `NEW/EXPECTED_MOVES.tsv` lists it), 0 other moves, 0 new splits; agree_pdb 32,941 -> 32,942 (`evidence/tracker_moves.txt`) |
| table | all 9 relocation pairs are already in reloc_bindings.tsv. No TABLE_CHANGES / HAND_TABLE_CHANGES; `apply_table --dry` has nothing to apply; multi-target unchanged |
| T3 | `../T3_PULL.tsv` re-grepped: lines 576, 2617, 2618 (0x00429C15 / 0x00429C53), all pull_and_restore. No line names 0x005458A0, 0x0042ABCA or 0x00545B10 |
| names | no DESCRIPTIVE line; CATALOG `NUISystem::CSpellContainer / AssignSpell` |
| header usage (R-WM4SPELL-2) | no CDeletion member body and no std specialization in the row text; both moved to UNITS/SPELL opt-ins. The row-end `optimize("s", on)` covers end-of-TU instances only (probe h2) |
| includer closure (unit) | `../UNITS/SPELL/README.md`: census 0 / 0 for both macros; equiv_check 0 DIFF over the full 21,767-row text closure (planted control 906 / 1,162, as stated first); hdrcheck all `=same` (5 + 242); objeq sample 11 / 11 RAW_EQUAL (equal-length overlay paths) |
| locks | none taken: no landed row is edited |

## R-WM4SPELL-1: the four 2026-11-24 conditions, on the FINAL object
1. **Same copy already landed.**
   - The comparison is symcmp between a fresh HEAD 0x00545B10 object (vland recheck, RELOCATION_MATCH, HEAD headers) and NEW's strict
     object. It gives `RAW_EQUAL Any 62 2` for
     `??1?$_List_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@QAE@XZ`.
   - Bytes, relocations and COMDAT selection are all equal.
   - 0x00545B10 rebuilt on the unit headers emits the same copy, RAW_EQUAL to NEW's. Its whole object is 42 / 42 RAW_EQUAL to the
     repo-header build (`evidence/cond1_copy_v_00545b10.txt`).
2. **No fix on record.**
   - Round 1 probes g6..g25 and AUTH30 g1..g5 are in NOTES.md and `evidence/probes/`.
   - Round 2 adds h1 / h2 / h3 / k1 (sources and pk outputs in `evidence/probes/`, SUMMARY.tsv). Dropping the specialization makes the
     leaf call ~CDeletion (h1). Dropping the end-of-TU size pragma gives 12 more NEQ copies (h2).
3. **Nothing else.**
   - Every other leaf-referenced copy is EQ under both checkers: 0x00429C15, 0x0042B4C3, 0x0042CD84.
   - Every other addressed copy is EQ too.
4. **Booked.**
   - The row's `// Pick-any:` line names the copy, its sizes, owner 0x0042ABCA and witness 0x00545B10.
   - FOLLOWUPS F-WM4SPELL-1 gives the exact T3_PORT_QUEUE line to add, listing 0x00545B10 and 0x005458A0 as emitters.
   - The copy has a DEBT line.

## Definer link detail (`evidence/link/`)
- The 23 ext objects are the 19 landed definers, plus 0x00545B10, 0x00627BE0, 0x00628000 and 0x005A887D. They were rebuilt now on HEAD
  plus the final unit headers (`evidence/link/ext_objects_grades.txt`: all 23 MATCH / RELOCATION_MATCH PASS).
- Set 0 has 16 duplicate lines (18 in round 1). The difference is the response-file order: the objects are now in address order, and the
  linker names the first definer it saw. The symbols are the same eight in both rounds:
  - `??0?$_List_base<CComponent*>(const allocator&)`;
  - the two CDeletion constructors;
  - DeleteData;
  - the four CTCQuickAccessMenu functions shared by 0x00627BE0 / 0x00628000.
- Set 1 adds NEW and adds no duplicate (`added by set 1: 0`).
