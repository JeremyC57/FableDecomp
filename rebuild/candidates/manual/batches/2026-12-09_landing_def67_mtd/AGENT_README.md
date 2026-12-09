# run mtd (agent DEF67, 2026-12-09): 0x009D88B0 MicroThreadDetails scalar deleting destructor (PRIORITY beh63 line) + its owner unit 0x009D8710 CreateMicroThread

READ FIRST: vtgate2 / vtmi say GATE2 BAD for both new objects. The same BAD lines are on the HEAD object of 0x009D8710 (already landed that way); they are
name conflicts with two other landed rows, not introduced here:
- slot 0 of both vftables: 0x009D8630, emitted `?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ`, landed self `?vfunc_0@CClass_009d8630@@UAEXXZ` (generated stand-in);
- slot 2 of ??_7MicroThreadInfo: 0x009D85F0, emitted `??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z`, landed self `??_GMicroThreadInfo@@UAEPAXI@Z` (stand-in class).
This run removes the byte half of the second one (HEAD's unit emitted a ??_GMicroThreadInfo that called an undefined ??1: bytes NEQ; now the inline empty
destructor gives retail's 31 bytes). The two respells are run mtdb, staged in $A/staged/mtdb/rows (thin rows on this unit); they can only be graded once this
run is in the worktree, because they include the new 0x009D8710 source. 0x009D88B0 moved HEAD OK -> new BAD only because its HEAD object emitted no vftable.
HAND_TABLE_CHANGES is empty. The derive's SLOT_TABLE_CHANGES_1.tsv (evidence/witness/derive) proposes three slot add lines, none taken in this run:
two name 0x009D8630 / 0x009D85F0 (other spellings; they belong to mtdb); the third, `??_EMicroThreadDetails@MicroThread@@UAEPAXI@Z 009d88b0` witness 009d8710,
targets this run's own row and is LEFT OPEN: I did not know whether slot lines take the ??_E alias beside a ??_G self, and did not regate. Coordinator's call.
Neither row is in UNMATCHED_ROWS.tsv or in a batches/*_landing_acctB_* file (grep, 2026-12-09).

TABLE_CHANGES: 1 delete + 2 adds. No header change, no test change. 2 rows. relabel.tsv: 1 line (0x009D88B0). No T3 line, no descriptive line.

| row | old self | new self | what |
|---|---|---|---|
| 0x009D8710 | `?CreateMicroThread@MicroThread@@YIPAVMicroThreadInfo@1@P6AXPAX@Z0@Z` | `?CreateMicroThread@MicroThread@@YIPAVMicroThreadInfo@1@Q6AXPAX@ZQAX@Z` | const parameters (PDB spelling), `// Leaf:` line added, inline MarkAsDead / ~MicroThreadInfo in the local model, const unsigned char* insert arguments |
| 0x009D88B0 | `?MicroThreadDetails_scalar_deleting_destructor@@YIPAXPAUMicroThreadDetails@@HI@Z` | `??_GMicroThreadDetails@MicroThread@@UAEPAXI@Z` | thin row: includes the 0x009D8710 unit, whose object emits the COMDAT (the BEH66 uJB 0x008E3700 form) |

Grades: 0x009D8710 HEAD strict LEAF_MISMATCH (no Leaf line) -> RELOCATION_MATCH PASS; 0x009D88B0 HEAD LEAF_MISMATCH -> RELOCATION_MATCH PASS (cosmetic WARN
STANDIN_LEAF from the catalog name; relabel.tsv corrects it). Behaviour tests unchanged and PASS; the 0x009D88B0 test carries its own model of the old free stand-in, so its PASS is not coverage of the thin row.
pk: each object 1 EQ + 14 NOADDR (main tables + run); postsim 0 holds; land_check rest PASS; purity genuine; passchk 0 bad; witness 0 rows with a missing pair.
relsym against the worktree tables shows 1 problem (the PBE _M_range_insert spelling is not yet bound from 009d8710); 0 problems with the run's table lines.
The thin row's object carries a second strong copy of CreateMicroThread (same as the uJB precedent).

## Names
- 0x009D8710: Ego_r.pdb 0x00B2BAE0 and FableWin.pdb 0x02F6D3B0 `?CreateMicroThread@MicroThread@@YIPAVMicroThreadInfo@1@Q6AXPAX@ZQAX@Z`. Two PDBs.
- 0x009D88B0: FableWin.pdb `??_GMicroThreadDetails@MicroThread@@UAEPAXI@Z` (0x02F6D620) + slot 2 of the retail vftable 0x0129B938; Ego_r lists the ??_E form
  (0x00B2BC10). Correction after the row comment was written: Ego_r.pdb's S_GPROC32 record (ghidra_out/egor_obj_functions.tsv, lib_microthread.obj, 0x00B2BC10) also carries the ??_G spelling, so it is a two-PDB name; the row comment still says FableWin + Ego_r ??_E (true, understated).
- Callee 0x009B3630: the landed self `??$_M_range_insert@PBE@...@QAEXPAEPBE1ABUforward_iterator_tag@1@@Z`; the row passed unsigned char* and so bound the PAE
  instantiation. Same bytes with const unsigned char*.
- Callee 0x009D88D0: landed self `??1MicroThreadDetails@MicroThread@@UAE@XZ`, add line witnessed by 009d88b0.

## Left at these addresses
- 0x009D8710: the made-up `?CreateMicroThread@@YIPAUMicroThreadInfo@@P6AXPAX@Z0@Z` line of witness 00a44740 stays (not my row), so the tracker ends split_fixable.

## Tracker (main, fresh before)
009b3630 split_unknown -> agree_std; 009d8710 split_unknown -> split_fixable; 009d88b0 agree_unverified -> agree_pdb.
