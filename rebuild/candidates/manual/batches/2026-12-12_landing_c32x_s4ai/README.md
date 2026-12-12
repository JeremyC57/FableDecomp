# Landing c32x_s4ai (2026-12-12): in-place run s4ai of landing group C32XY

Agent C32X (Codex pass 32 regate), coordinator account A, landing group C32XY (land_cw.sh: session_kit/run_template.sh, land_check
pre / land / post). Agent README: AGENT_README.md.

## Rows (in place)

| address | new leaf | HEAD strict | new strict | new plain | test |
|---|---|---|---|---|---|
| 0x00C25730 | `??9C3DVector@@QBI_NABV0@@Z` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00C25790 | `?GetXY@CVector3@@QBE?AVC2DVector@@XZ` | MATCH | MATCH | MATCH | PASS |
| 0x00C2A470 | `?Invoke@CVtable_012b4178@@UAEXPAUCGridCursor@@@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C36B90 | `?GetCell@CGridCursor@@QBE?AUCVector3@@PAU2@@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C36D80 | `??0CGridFractionVisitor@@QAE@PAUCVector3@@@Z` | LEAF_MISMATCH(??0CVtable_012b51e0@@QAE@PAX@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C36DA0 | `??0CMaxValueVisitor@@QAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C36E00 | `?Begin@CGridCursor@@QAEXPAUCVector3@@@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C36EA0 | `?UpdateCell@CGridCursor@@QAEXJ@Z` | LEAF_MISMATCH(?ExecuteAttackSequence@CSequencePlayer_00c36ea0@@QAEXJ@Z) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C36FB0 | `?PostFraction@CGridCursor@@QAEXPAUCVector3@@@Z` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C37000 | `?GetMaxRadius@CGridCursor@@QAEMXZ` | LEAF_MISMATCH(?GetMaxValue@CVoiceSet@@QAEMXZ) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C37050 | `?UpdateRadius@CGridCursor@@QAEXXZ` | LEAF_MISMATCH(?UpdateFloatVariable@CScriptVar_00c37050@@QAEXXZ) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C37400 | `??1CGridFractionVisitor@@UAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C37410 | `??_GCGridFractionVisitor@@UAEPAXI@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C37430 | `??1CMaxValueVisitor@@UAE@XZ` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C37440 | `??_GCMaxValueVisitor@@UAEPAXI@Z` | HEADER_POLICY | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C463A0 | `??1CRegionSnapshot@@QAE@XZ` | LEAF_MISMATCH(?ReleaseMember_00c463a0@CClass_00c463a0@@QAEXXZ) | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x00C463B0 | `?GetCount@CRegionSnapshot@@QBEKXZ` | LEAF_MISMATCH(?DrawGetEnvironment@@YIHPBE@Z) | MATCH | MATCH | PASS |
| 0x00C463C0 | `?GetCellOffset@CRegionSnapshot@@QBEPBVC2DVector@@K@Z` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00C463E0 | `?GetCellFlag@CRegionSnapshot@@QBEJK@Z` | HEADER_POLICY | MATCH | MATCH | PASS |
| 0x00C46E70 | `?AddCellOffset@@YIPAUCGridCellKey@@PAU1@ABU1@PBVC2DVector@@@Z` | LEAF_MISMATCH(?CQuadric_operator_add_eq@@YIPAUCQuadric@@PAU1@00@Z) | MATCH | MATCH | PASS |
| 0x00C46EB0 | `?GetPositionImpl@CGridCellKey@@QBE?AVC3DVector@@XZ` | LEAF_MISMATCH(?Init@CTCGatherPointBuilding@@QAE?AUGPBOut@@XZ) | MATCH | MATCH | PASS |
| 0x01214534 | `Unwind@01214534` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x01214558 | `Unwind@01214558` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0121456A | `Unwind@0121456a` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x0121457C | `Unwind@0121457c` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |
| 0x01214584 | `Unwind@01214584` | RELOCATION_MATCH | RELOCATION_MATCH | RELOCATION_MATCH | PASS |

## Coordinator's checks (land_check reports)
- screen (/tmp/claude-0/s/998039617953/scratchpad/land/C32XY/s4ai): no oracle.tsv, no binaries, no file over 400 KB, no hex dumps
- holds: claim C32XY done; no T3 line, live lock or open claim names any of the 26 rows
- results: RESULTS.tsv has one header and one line per row (26)
- stale: orig/ equals HEAD (52 files); head/payload.json equals a fresh payload for all 26 rows
- stale: HEAD graded into headwd/ and pk_all run on all 26 HEAD objects (pk_head_<addr>.tsv)
- lander: 26 landed, 0 held; multi-target lines 20 -> 20
- pk_all --leaf on all 26 landed objects: each `# leaf` line names the row's self; 0 leaf-referenced NEQ outside RN564-2; 9 NEQ debt line(s), each also NEQ in HEAD's object (listed in UNEXPECTED.txt)
- re-witness (slot reader, 26 rows): rows with a missing pair 5 of 26; control 23 of 23 table lines reproduced (0 through a slot), 0 not
(group) tracker against base.json: exactly the 24 expected moves; agree_pdb 34508, agree_std 5691

## Notes (coordinator)
- 26 landed grid-cursor rows (owners, thin `??_G` rows, ctor / dtor stand-ins, and five Unwind rows) respelled to Codex pass 32's CGridCursor
  family. All 26 functions have HEAD's bytes (evidence/OBJCMP.txt); strict 26 / 26 (HEAD 12 / 26). 18 descriptive `style` lines, none over a
  PDB name. Codex's composed patches for libpk/CGridCursor.h, CGridCursorOwners.h and CAmbientEvent.h are byte-identical to HEAD, and no
  landed file includes them (evidence/HEADER_CHECK.tsv): no header ships.
- Catalog flags: CATALOG_FLAGS.tsv (6 lines, `/O2 /Oy /W3 /EHsc`, retail's grid-cursor code is EH-framed) applied in land_cw.sh's MIDHOOK.
  0x00C37050 and the five Unwind rows keep their HEAD form: `/EHsc` in the catalog only, no `// Flags:` line (as at HEAD).
- RESULTS: the agent's `new` column read `Unwind@<addr>` for the five Unwind rows; land_scripted's recheck compares it with the graded symbol
  (the parent's) and held them. The coordinator set `new` to the SELF_SYMBOLS symbol (RESULTS.orig.tsv keeps the agent's file).
- Tracker: s4ai alone also moves 0x00C371C0 standin -> agree_unverified (the agent simulated only s4ai + s4a together); the coordinator added
  that line to EXPECTED_MOVES and set s4a's to agree_unverified -> agree_descriptive. Exactly 24 moves, 0 new splits.
- Duplicate definitions (deflink, evidence/DEFLINK.txt): groups 9 -> 7. Ruling (coordinator): accepted as the included-TU pattern HEAD
  already has (an Unwind or thin row includes its parent's source; s3ai's 0x00A43FD0 likewise). The thin rows 0x00C37400 / 0x00C37410 now
  include the 0x00C36D80 ctor TU and 0x00C37430 / 0x00C37440 the 0x00C36DA0 one, so the `??0CGridFractionVisitor` and `??0CMaxValueVisitor`
  groups grow from 3 to 5 definers each, while HEAD's two thin-row groups (`??1T`, the CLandscapeBackgroundPatch vector deleting dtor) go.
- Open, not this run: NAME_FIXES.tsv (3 lines after the agent's correction: also 0x00C36C70 -> 0x00C463C0 and 0x00C466F0 -> 0x00C46E70; see HANDOFF). Landed 0x00C37130 (and its Unwind 0x01214599, which includes it) still spells 0x00C463A0
  `??1CVar_00c37050@@QAE@XZ` in code; no table line uses that spelling (reloc_bindings binds 0x00C463A0 only with witness 00c37050, now
  `??1CRegionSnapshot@@QAE@XZ`), so there is no split. It is queued as a small in-place run (00c37130 + 01214599). 0x00C46860 stays split
  (self `??1CVarState_00c37050`, table `??1CRegionMap`), as it was before this run.
- Re-witness derived 4 optional adds (derived_not_applied/); not applied.

## Debt (DEBT.tsv): 9 R-EHSTATIC lines
The four EH owners 0x00C36E00 / 0x00C36FB0 / 0x00C37000 / 0x00C37050 and their five Unwind rows: each `__ehhandler$` static reads NOADDR
in pk_all (gained by name over HEAD's old spelling). land_check's pk stage now applies R-EHSTATIC itself (commit 5bfd3b2095: DEBT line +
EQ in evidence/PK_<addr>_ehcheck.tsv): 9 debt notes (logs/UNEXPECTED.txt). The coordinator read the retail prologues: push 0x0121453C,
0x01214560, 0x01214572, 0x0121458F, each equal to the evidence address; the funclets 0x01214534 / 0x01214558 / 0x0121456A / 0x0121457C jmp
to 0x00C37390, 0x00C37400, 0x00C37430 and 0x00C46860.

## Debt
See DEBT.tsv.
