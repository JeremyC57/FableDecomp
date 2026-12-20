# B_CPTRRESET_1: C3DQuadricBasedMeshOptimiser::BeginOptimisation holds the CCountedPointer<COptimisedMesh> it fills, so its Reset call spells the PDB Reset<COptimisedMesh> of row 0x00AA4460, which becomes the pick-any home of that template member

Account B link-first kit (B3, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_CPTRRESET_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at ad98352e96. Gated at ad98352e96: `KIT_B_CPTRRESET_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00AA4460 already carried its FableWin.pdb spelling
`?Reset@?$CCountedPointer@VCOptimisedMesh@QuadricOptimiserInternals@@@@QAEXPAVCOptimisedMesh@QuadricOptimiserInternals@@@Z`, but its only
caller, BeginOptimisation 0x00AA4210, kept a `CCountedPointer<C3DOptimisedMeshBase>` local and a `static_cast` for Initialise, so it
called and emitted a pick-any `Reset<C3DOptimisedMeshBase>` (a spelling in no PDB) and resolved to its own copy (group 2 split_fixable,
W_nonrow_copy_pickany).

**Rows (2).**
- Binder 0x00AA4210 (in band, not on B_LIST): the local becomes `CCountedPointer<COptimisedMesh>` (`mesh->Initialise(params)`; the return
  goes through the converting ctor CCountedPointer<C3DOptimisedMeshBase>(const CCountedPointer<COptimisedMesh>&), which FableWin.pdb
  names). Plus the landed opt-in FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY (NF222): DeleteData<COptimisedMesh> has a strong home
  0x00AA4310, so the TU must not emit a pick-any copy. RELOCATION_MATCH before and after; LEAFEQ: the only relocation that changes is the
  Reset call (HAND.tsv pair, target 0x00AA4460).
- Self 0x00AA4460 (spelling unchanged): from a strong explicit specialization to an explicit instantiation of engine/CCountedPointer.h's
  in-class Reset under the caller's opt-ins and includes (+ DELETEDATA_DECL_ONLY, as at HEAD): pick-any like retail's template COMDAT, so
  the caller's copy and the row are one COMDAT. RELOCATION_MATCH; 3 / 3 shared pick-any COMDATs comdat_cmp IDENTICAL to the caller's
  (Reset, ReleaseData<COptimisedMesh>, CCPPointerInfo ctor). A template explicit instantiation from a shared header (not rule 3).
  HAND.tsv identity line.

**Names.** grep -F in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv: Reset<COptimisedMesh> in FableWin
(proven); Reset<C3DOptimisedMeshBase> in none. No DESCRIPTIVE line.

**Old spellings (A rule 2657).** The deleted caller spelling Reset<C3DOptimisedMeshBase> had one binder (0x00AA4210, respelt);
TABLE_CHANGES deletes its table line and adds the PDB one. The self spelling is unchanged.

**Headers.** None changed.

**Tests.** 0x00AA4210's behaviour test links the row object alone; with DELETEDATA_DECL_ONLY the row references
CCountedPointer<COptimisedMesh>::DeleteData, so the test explicitly instantiates the header's body for its link (one line, test only).

**Link items cleared (group 2 wrong binding).** 0x00AA4460 (split_fixable -> agree_pdb).

**Home changes.** 0x00AA4460 strong -> pick-any home of its template instance (the caller's copy IDENTICAL, stays).

**Rows touched that are in band, not on B_LIST / out of band.** 0x00AA4210 (binder, above; in no pause file). Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv (1): 0x00AA4460 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: BeginOptimisation holds CCountedPointer<COptimisedMesh>, so Reset binds the PDB Reset<COptimisedMesh> row 0x00AA4460 (now its pick-any home), 2 rows, 1 tracker move`
- Body: `Link-first group 2 (account B, B3): the caller 0x00AA4210 kept a CCountedPointer<C3DOptimisedMeshBase> and emitted its own Reset<C3DOptimisedMeshBase> (no PDB). It now holds CCountedPointer<COptimisedMesh> (FableWin names the converting ctor used by the return), leaf bytes unchanged except the Reset call's spelling; row 0x00AA4460 becomes an explicit instantiation of the shared header member (pick-any, comdat_cmp IDENTICAL to the caller's copy). Built at ad98352e96.`
