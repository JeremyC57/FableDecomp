# Landing c32x_p1 (2026-12-11): CScriptDefinitionManager::PClass, its initializer / atexit pair 0x01224CD0 / 0x0122AEB0, and Codex row 0x00CD3F40 Set (in place)

Agent C32X (Codex pass 32 return), coordinator account A, landing group C32XF (session_kit run_template: land_check pre / land / post), with
in-place unit `c32x_s1` and new row `c32x_s1n` in one commit. Agent README: AGENT_README.md.

## Rows (in place; RESULTS.c32w is the agent's grade table)

| address | row | old leaf | new leaf | HEAD strict | new strict | test |
|---|---|---|---|---|---|---|
| 0x01224CD0 | CScriptDefinitionManager::`dynamic initializer for 'PClass'' | `g_CStatic_0122aeb0_0122aeb0` | `_$E1` | LEAF_MISMATCH | RELOCATION_MATCH | PASS |
| 0x0122AEB0 | CScriptDefinitionManager::`dynamic atexit destructor for 'PClass'' | `Release_0143e920` | `_$E2` | LEAF_MISMATCH | RELOCATION_MATCH | PASS |
| 0x00CD3F40 | CScriptDefinitionManager::Set (Codex row, replaces the old stand-in) | `?Set@CScriptDefinitionManager@@SIXPAV1@@Z` | same | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

The static at 0x0143E920 is `?PClass@CScriptDefinitionManager@@1V?$CCountedPointer@VCScriptDefinitionManager@@@@A` (Ego_d PUB32, one PDB
set). The table line `?g_pointer_0143e920@@3UCCountedPointerStatic@@A` is replaced by it (witness 0x00CD3F40), and the three rows spell it.

## Lander steps beyond run_template (prehook, after land_check pre)
- `rebuild/build_candidates.ps1`: the 0x00CD3F40 PassPattern `PASS_OPERATOR_NEW_VARIANT` -> `00cd3f40_TEST PASS` (the replaced test prints it).
- `rebuild/oracles/datum_witnesses.tsv`: + `0122aeb0 0143e920 ?PClass@... ad54a158...` (the row's `_$E2` binds the datum; reloc_identity).
- `rebuild/oracles/einit_thunks.tsv`: + `01224cd0 0122aeb0 26953a6e...` (push offset `_$E2` ; call `_atexit`, as 0x0121A2DC / 0x01228AF1).
  Both lines are keyed by the sha1 of the landed row files; the landed files carry those sha1s (checked after landing).

## Coordinator's checks (land_check reports)
- screen ($L/p1): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XF done; no T3 line, live lock or open claim names any of the 3 rows
- results: RESULTS.tsv has one header and one line per row (3)
- stale: orig/ equals HEAD (6 files); head/payload.json equals a fresh payload for all 3 rows
- stale: HEAD graded into headwd/ and pk_all run on all 3 HEAD objects (pk_head_<addr>.tsv)
- lander: 3 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 3 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 0 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 3 rows): rows with a missing pair 1 of 3; control 2 of 2 table lines reproduced (0 through a slot), 0 not
- (group) tracker against base.json: exactly the 4 expected moves; agree_pdb 34466, agree_std 5662

## Debt
- **Pair LNK2005 (static-pair rule):** 0x01224CD0 and 0x0122AEB0 both define PClass (VC7.1 emits a static's atexit destructor only in the
  defining TU), so the two objects collide on PClass when linked together, as the landed 0x0121A2DC / 0x01228AF1 pair (evidence/LINK_p1.txt).
- **0x00CD3F40 test** links the row object and specialises the out-of-line callee `CCountedPointer<CScriptDefinitionManager>::Reset`
  0x00CD43A0 to record the call (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## T3_PORT_QUEUE
- nf366 `0x0143E920 identity` closed (line removed): PClass has its data spelling and the landed code uses it.
- nf415 `0x00CD3F40 data`: the baked address is gone; the line stays for its other open datum (0x013B864F) with a dated note.
The line set aside for the land (nf415) was restored byte-identically before the edit (R47-2 / R58-2; group's aside.json).

## Bookkeeping
0x00CD3F40's pass 32 RESERVED.tsv line reads `landed`.
