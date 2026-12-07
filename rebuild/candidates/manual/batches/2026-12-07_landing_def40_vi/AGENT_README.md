# runs/vi (DEF40 scope 1): ~vector<NInventory::CItem> 0x005C1E30 -- HELD by T3 nf303 (ruling R40-2)

| row | old self | new self | grade |
|---|---|---|---|
| 0x005C1E30 (35) | `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` (made up) | `??1?$vector@VCItem@NInventory@@V?$allocator@VCItem@NInventory@@@std@@@std@@QAE@XZ` (FableWin.pdb, one PDB; the tracker's pdb_spelling; = the 0x005C2739 / 0x005BFD5E binder) | strict RM PASS (HEAD strict HEADER_POLICY) |

- The 0x005FA0E7 recipe: explicit instantiation on stlport/fable_containers.h (FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL +
  DESTROY_DISPATCH_FORCEINLINE), NInventory::CItem from engine/NInventory_CTCInventoryBase.h (`_CONFISCATED`, with the class's base define set
  so the header's class compiles). The __destroy_aux call binds `??$__destroy_aux@PAVCItem@NInventory@@@std@@...` at 0x005C18C6, already in the
  table (witness 0x005C1ECC). Graded with runs/ci before the split (evidence/combined_ci_vi_*.txt, GATES_combined_ci_vi.txt); ppcheck per run.
- **T3:** land_check holds the row: `nf303 0x005C1E30 port (census)` (every stand-in table line binds through a made-up scope). This run fixes
  the self only; the made-up binders of 0x005C1F03 / 0x005C281C and the five `??1CItemVector` rows stay (NAME_FIXES), so the nf303 work is not
  done and the run does not release it. Land with `--release-t3 nf303` only if the coordinator rules the self respell may go ahead of the line
  (R40-2); the line would then stay for the binders.
- Test: unchanged standalone mirror.
- **TABLE_CHANGES.tsv:** 1 delete, `?Consume_005c18c6@@YIXPAX0PAD@Z` (only this row emitted it).
- **relabel.tsv:** `std::vector<NInventory::CItem> ~vector`.
- Gates: relsym 0 problems; pk_all no new NEQ. Carrier census (173 rows naming NInventory::CItem / CCategory.h / the confiscated or all-items
  opt-ins, evidence/CENSUS.txt): 0x005BF9E3 and 0x00621A20 define different ~vector<NInventory::CItem> copies; both already read NEQ at
  0x005C1E30 in their HEAD objects (the table maps the spelling there), so this run adds no NEQ.
- **EXPECTED_MOVES (trkrun):** see EXPECTED_MOVES.tsv.
