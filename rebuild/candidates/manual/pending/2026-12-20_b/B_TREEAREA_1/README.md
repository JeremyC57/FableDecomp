# B_TREEAREA_1: GetTreeAreaWithSizeGreaterThanOrEqualTo gets one shared header body, so row 0x00A64C10 (respelt to its PDB name) and Allocate 0x00A659C0 carry one identical pick-any copy instead of Allocate's strong same-TU definition

Account B link-first kit (B3, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_TREEAREA_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at ad98352e96: `KIT_B_TREEAREA_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00A64C10 (retail best-fit walk of the free-area tree, 55 bytes) was landed as
`?AllocateMemoryFromExistingChunks@CMemoryAllocatorVariableSize@@QAEPAUSVarChunk_00a64c10@@J@Z` over a local chunk model (the manifest
label, which belongs to 0x00A656E0). Its PDB spelling
`?GetTreeAreaWithSizeGreaterThanOrEqualTo@CMemoryAllocatorVariableSize@@IBEPAVCMemoryArea@1@J@Z` was defined strongly in the TU of
Allocate 0x00A659C0, so both callers (0x00A656E0, 0x00A659C0) resolved to that copy (group 2 split_fixable).

**Rows (2).**
- Self 0x00A64C10: respelt to the PDB name; now the shared header body (below) under Allocate's opt-ins, plus the nf86 scaffolding (an
  anonymous-namespace caller, `// Fidelity: scaffolding, not retail`) so the object emits it as a pick-any COMDAT. MATCH (was MATCH).
  No local model.
- Binder 0x00A659C0 (in band, not on B_LIST): its strong same-TU definition is replaced by the header opt-in
  FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_TREEAREA_BODY. Same body text, now `inline` + `__declspec(noinline)`: leaf RELOCATION_MATCH
  before and after; its emitted copy is byte- and relocation-identical to the row's (llvm-objdump -dr diff empty; 6b in the gate). Note:
  the body must stay in this TU. With a declaration only, Allocate's leaf is DIFFER(140v140) (VC7.1 register choice follows the same-TU
  callee). HAND.tsv identity line (leaf spelling unchanged).

**Names.** grep -F in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv: GetTreeAreaWithSizeGreaterThanOrEqualTo
in Ego_r and FableWin (proven). The catalog (auto-re-candidates) already names 0x00A64C10 so. No DESCRIPTIVE line.

**Old spellings (A rule 2657).** The old self spelling (over SVarChunk_00a64c10) had no binder at HEAD (bind index, grep of rebuild/).

**Headers.** engine/CMemoryAllocatorVariableSize.h: one default-off opt-in (TREEAREA_BODY, needs ..._ALLOCATE) adding the out-of-class
inline body after the class. No includer defines it except the two rows here (gate 4b).

**Tests.** Unchanged (0x00A64C10's test is self-contained; 0x00A659C0's links as before).

**Link items cleared (group 2 wrong binding).** 0x00A64C10 (split_fixable -> agree_pdb).

**Home changes.** 0x00A64C10 strong (wrong spelling) -> pick-any home of GetTreeAreaWithSizeGreaterThanOrEqualTo; 0x00A659C0's strong
copy -> identical pick-any copy.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00A659C0 (binder, above; in no pause file). Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv (1): 0x00A64C10 split_fixable -> agree_pdb.

**Left.** 0 lines. Not in scope: bind.tsv also lists 0x00A659C0 as a binder of AllocateMemoryFromExistingChunks 0x00A656E0 (pick-any copy
of the header inline); untouched here.

## Landing
- Queue subject: `land: CMemoryAllocatorVariableSize::GetTreeAreaWithSizeGreaterThanOrEqualTo takes its PDB name on row 0x00A64C10 and one shared header body, 2 rows, 1 tracker move`
- Body: `Link-first group 2 (account B, B3): row 0x00A64C10 was the manifest's AllocateMemoryFromExistingChunks over a local model while Allocate 0x00A659C0 defined the PDB GetTreeAreaWithSizeGreaterThanOrEqualTo strongly. One default-off header opt-in now holds the body (inline, noinline); the row (respelt, nf86 scaffolding) and Allocate emit identical pick-any copies, both leaves unchanged. Built at ad98352e96.`
