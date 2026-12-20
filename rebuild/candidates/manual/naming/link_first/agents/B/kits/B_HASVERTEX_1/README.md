# B_HASVERTEX_1: row 0x00AC7990 takes its PDB name CVertexPairContraction::HasVertex on the shared header and becomes the Option S owner of its retail compiland with ContainsAllVertices 0x00AC7A90 (thin row)

Account B link-first kit (B3, group 2: wrong binding, split_fixable). Built with `respell_batch.py prep / build --headers` (hand row
edits; `logs/B_HASVERTEX_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`). Built at fb1d716968. Gated at 4294e9d769: `KIT_B_HASVERTEX_1_GATES_PASS` (`logs/land_check.log`).

**Problem.** Row 0x00AC7990 (72 bytes) was landed as `?Contains@CPairList_00ac7990@@QAE_NPAX@Z` over a local model. Its PDB spelling
`?HasVertex@CVertexPairContraction@QuadricOptimiserInternals@@QAE_NK@Z` was defined strongly in the TU of its only caller
ContainsAllVertices 0x00AC7A90 (a local model, `#pragma auto_inline(off)` stand-in), so the caller resolved to that copy (group 2 split_fixable).

**Why a unit, not a header body (finding).** Retail 0x00AC7A90 calls HasVertex with ecx never reloaded. VC7.1 does that only against a
same-TU NON-inline body: with the body as a header `inline` + `__declspec(noinline)` opt-in (the B_TREEAREA_1 form) the caller keeps
`this` in ebx and reloads ecx (DIFFER 109v104), also when a scaffold makes the inline body compile first. A pick-any body can be replaced
at link time, so the compiler does not trust its register use. Retail had both in one compiland: both PDBs list them in one object
(Ego_r 0x00C603D0 RemapIndex, 0x00C60420 HasVertex, ..., 0x00C609F0 ContainsAllVertices, 0x00C61090 CleanUp; FableWin contiguous
0x034C1E80 / 0x034C1F10 / 0x034C1F90 / 0x034C2450). So the fix is an Option S unit of home + caller (EXTRA_RULES "Same-object inlined member
settled by unit membership", 2026-12-16), the owner the lowest address (a newly authored owner).

**Rows (2).**
- Owner 0x00AC7990: respelt to the PDB name on engine/QuadricOptimiserTypes.h (no local model; the landed RemapIndex 0x00AC7940's
  opt-ins plus FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27, 34 landed users, so the set walk's _Rb_global<bool>::_M_increment copy
  is the size-built 0x004292C0). It defines HasVertex (strong, as retail) and then ContainsAllVertices, in retail order. MATCH (was MATCH),
  0 NEQ.
- Thin row 0x00AC7A90 (in band, not on B_LIST): `#include` of the owner's file, no code of its own (OPTION_S.tsv). Leaf RELOCATION_MATCH
  (was RELOCATION_MATCH), 0 NEQ. HAND identity line (leaf callee spelling unchanged). Its local model (CArray / set node / iterator
  stand-ins) is gone.

**Names.** grep -F in ghidra_out/egor_pdb_names.tsv / fablewin_pdb_names.tsv / egod_carved_names.tsv: HasVertex and ContainsAllVertices in
Ego_r and FableWin (proven). The catalog already names both so. No DESCRIPTIVE line.

**Old spellings (A rule 2657).** `?Contains@CPairList_00ac7990@@QAE_NPAX@Z` had no binder at HEAD (bind index).

**Includers (advisor 2026-12-16).** No landed source or test includes either file. ComputeContraction 0x00AC92C0 binds ContainsAllVertices
(declaration in its own model), unchanged.

**Headers.** engine/QuadricOptimiserTypes.h: one default-off opt-in FABLE_RETAIL_QUADRIC_CVERTEXPAIRCONTRACTION_HASVERTEX declaring
HasVertex and ContainsAllVertices in CVertexPairContraction (declarations only). No includer defines it except the kit rows (gate 4b).

**Tests.** Unchanged (both are self-contained behaviour copies).

**Link items cleared (group 2 wrong binding).** 0x00AC7990 (split_fixable -> agree_pdb).

**Home changes.** HasVertex: the strong same-TU definition in 0x00AC7A90's object -> the one unit (owner 0x00AC7990, thin 0x00AC7A90;
one object per TU in a link). Option S form: REVIEW.

**Rows touched that are in band, not on B_LIST / out of band.** 0x00AC7A90 (thin row, above; in no pause file). Nothing out of band.

**Moves.** EXPECTED_MOVES.tsv (1): 0x00AC7990 split_fixable -> agree_pdb.

**Left.** 0 lines.

## Landing
- Queue subject: `land: CVertexPairContraction::HasVertex takes its PDB name on row 0x00AC7990, which becomes the Option S owner of its compiland with ContainsAllVertices 0x00AC7A90, 2 rows, 1 tracker move`
- Body: `Link-first group 2 (account B, B3): row 0x00AC7990 was a stand-in on a local model while ContainsAllVertices 0x00AC7A90 defined the PDB HasVertex strongly in its own TU. Retail's caller keeps ecx across the call, which VC7.1 does only against a same-TU non-inline body, and both PDBs put the two in one object: the owner row now holds both bodies on engine/QuadricOptimiserTypes.h (one declaration opt-in) and 0x00AC7A90 is a thin row; both leaves unchanged. Built at fb1d716968.`
