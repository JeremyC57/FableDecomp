# run mtdb (agent DEF68, 2026-12-09): 0x009D8630 MicroThreadInfo::MarkAsDead and 0x009D85F0 MicroThreadInfo scalar deleting destructor take their PDB selves

Rows staged by DEF67 (`pending/2026-12-09_def67_held/staged/mtdb`), taken unchanged and graded for real on the landed 0x009D8710 unit (run mtd is at HEAD).
HAND_TABLE_CHANGES is empty. No header change, no test change, no T3 line, no descriptive line. Neither row is in UNMATCHED_ROWS.tsv or an acctB rows.txt (grep).

| row | old self | new self | what |
|---|---|---|---|
| 0x009D8630 | `?vfunc_0@CClass_009d8630@@UAEXXZ` (generated stand-in) | `?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ` | thin row: includes the 0x009D8710 unit, whose object emits the COMDAT |
| 0x009D85F0 | `??_GMicroThreadInfo@@UAEPAXI@Z` (stand-in class) | `??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z` | thin row, same unit |

## Names (read in ghidra_out, 2026-12-09)
- 0x009D8630: Ego_r `egor_obj_functions.tsv` lib_microthread.obj S_GPROC32 0x00B2B960 (5 bytes) and FableWin `fablewin_obj_functions.tsv` 0x02F6C990,
  both `?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ`. Two PDBs. vtgate2: slot 0 of the retail vftables 0x0129B928 and 0x0129B938.
- 0x009D85F0: Ego_r S_GPROC32 0x00B2B930 (31 bytes) and FableWin S_GPROC32 0x02F6D5B0, both `??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z` (the publics of
  both list the `??_E` form at the same addresses). Two PDBs. vtgate2: slot 2 of the retail vftable 0x0129B928, `??_G` bytes EQ (31).

## Tables
- SELF_SYMBOLS: 2 lines. relabel.tsv: 2 lines (catalog `_unattributed::vfunc_0` and `MicroThreadInfo::ScalarDeletingDestructor` -> MicroThread::MicroThreadInfo).
- TABLE_CHANGES: 1 delete + 1 add.
  - delete `??_7MicroThreadInfo@@6B@ 0129b928` witness 009d85f0 (the stand-in vftable spelling; the PDB spelling is already bound there, witness 009d88d0).
  - add `?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ 009d8630` witness 009d85f0: the derived slot line (mtd record's DERIVED_NOT_APPLIED line 2,
    here with an in-run witness as this run's derive proposed it).
- LEFT OUT, on purpose: the two `??_E` alias slot lines the derive still proposes (evidence/witness/derive/SLOT_TABLE_CHANGES_1.tsv):
  `??_EMicroThreadInfo@MicroThread@@MAEPAXI@Z 009d85f0` and `??_EMicroThreadDetails@MicroThread@@UAEPAXI@Z 009d88b0`. No precedent for an `??_E` line
  beside a `??_G` self (brief; def67_mtd record).

## Gates
- Grades: HEAD strict LEAF_MISMATCH on both rows -> new and after: 0x009D8630 MATCH PASS, 0x009D85F0 RELOCATION_MATCH PASS, strict and non-strict.
  0x009D85F0 keeps a cosmetic WARN STANDIN_LEAF from the catalog name until relabel.tsv is applied.
- Tests: unchanged and PASS. They model the old stand-in classes, so their PASS is not coverage of the thin rows (same as 0x009D88B0 in run mtd).
- relsym: HEAD 1 problem -> after 0 problems. pk (main tables + run): each object 3 EQ + 12 NOADDR, 0 NEQ. postsim 0 holds. purity genuine. passchk 0 bad.
  ppcheck 2 same / 0 DIFF.
- vtgate2 / vtmi: GATE2 OK on both new objects once the run's SELF_SYMBOLS are applied (evidence/VTGATE2.txt). The plain rest.sh line reads BAD only
  because it uses the worktree self_symbols, which still hold the two stand-in selves this run respells. This clears F-DEF67-1.
- land_check pre: stops at the claim stage as designed; rest PASS. Witness: 1 table line, 1 reproduced (slot); 0 rows with a missing pair.
- Each thin object carries a strong copy of CreateMicroThread (pk EQ at 0x009D8710), as 0x009D88B0 does (F-DEF67-3, uJB precedent).

## Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv
009d85f0 agree_std -> agree_pdb; 009d8630 standin -> agree_pdb; 0129b928 split_fixable -> agree_pdb.
0x009D8710 stays split_fixable (the made-up global-namespace CreateMicroThread line of witness 00a44740; DEF67 debt).
