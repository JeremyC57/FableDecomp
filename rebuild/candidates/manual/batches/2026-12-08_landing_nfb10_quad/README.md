# Landing nfb10 (2026-12-08): account B's Quadric name requests (acctB_b12ab8), the 0x00AD2580 split and the 0x00645CE9 recheck

Agent NFB10 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB10.md`), coordinator account A. Owner (2026-12-08, via B's log): naming changes
that block B's work come first.
- Landed: 13 rows in 3 records (`_quad` 11, `_find2580` 1, `_statbar2` 1). Nothing held.
- Tracker: exactly the 12 expected moves (agree_pdb 34,225, agree_std 5,559).
- Headers: no shared header changed and no opt-in added. The rows use existing B and STLport opt-ins.
- No B row was touched (0x00ACCBF0 / 0x00645853 / 0x0048E0A2 read only; none of the 13 addresses is in UNMATCHED_ROWS.tsv).
- Agent files: AGENT_* in this folder (B's answers in AGENT_B_ANSWERS.md); each run's README is its record's AGENT_README.md.

## Records
- **`_quad` (11 rows): B's six queue lines, plus five rows needed so every symbol 0x00ACCBF0 binds is its target's own self.**
  - 0x00AC7FC0 `?HasPairContraction@COptimisedVertex@QuadricOptimiserInternals@@QBE_NK@Z` (Ego_r + FableWin).
  - 0x00AD4A00 `??1CIndexList@QuadricOptimiserInternals@@QAE@XZ` and 0x00AD3900 `?Clear@CIndexList@QuadricOptimiserInternals@@QAEXXZ`
    (one PDB each: FableWin).
  - 0x00AC6F50 `?RemapIndex@COptimisedFace@QuadricOptimiserInternals@@QAEXKK@Z` and 0x00AC7940
    `?RemapIndex@CVertexPairContraction@QuadricOptimiserInternals@@QAEXKK@Z` (Ego_r + FableWin).
  - 0x00AD64C0: the 4-argument STLport map `operator[]`. 0x00AD25D0: the map<ul,CCR> tree const find. 0x00AD4CA0: that tree's erase(iterator)
    (it was mislabelled as the float-multimap erase, whose copy is 0x00AD3C30).
  - 0x00ACA450 UpdatePairContractions ported off the stand-in namespace X_00aca450 onto engine/QuadricOptimiserTypes.h and stlport/fable_map.h.
  - 0x00AD1FC0 and 0x00AC6E80: selves unchanged, ported onto the shared header.
  - reloc_bindings: 6 deletes, 3 adds (TABLE_CHANGES.tsv). The add `??4?$_Rb_tree@K...` -> 0x00AD6140 gives that address a third spelling: the
    object gate (evidence/OBJGATE_00ad6140.txt) shows the tree operator= copy byte- and relocation-identical to the row's leaf; the address is
    split_fixable before and after. Its self should become the tree spelling (AGENT_NAME_FIXES.tsv, queued as `PRIORITY nfb11`).
  - T3: `nf291 0x00ad64c0` (entry 73) is resolved and removed. `flatten2`'s shared-name cluster line (161 made-up `CTCCarryable_OnKill` rows) was
    keyed on 0x00AD3900, which left the cluster: the line is re-keyed on member 0x00450E92 with a note. T3_PULL.tsv is the agent's proposal.
- **`_find2580` (0x00AD2580): not a fold.** Retail has no identical-code folding here. 0x00AD2580 is the map<ul,CCR> tree's non-const find
  (every caller is non-const: 0x00AC8A30, B's 0x00ACCD57 / 0x00ACCD82, the wrapper 0x00AD2EE0); 0x00AD25D0 is the const find; FableWin has
  both. The set<ul> const find is the landed 0x00AD2790. The self is respelt to the spelling B binds. No fold_list line, no table change.
- **`_statbar2` (0x00645CE9 CStatBar::DrawStatBox):** `#pragma optimize("y", off)` removed. Retail's unbiased ebp frame is what VC7.1 emits
  under the row's `optimize("s", on)` alone; the row stays RELOCATION_MATCH (strict and non-strict). 0 tracker moves.

## For account B
- Every symbol 0x00ACCBF0 binds into A's rows is now its target's own self, so B can re-land 0x00ACCBF0.
- **R-NFB10-1:** B's same-TU strong copies of `??YCQuadric@...` (0x00AC6E80) and `?RemapIndex@COptimisedFace@...` (0x00AC6F50) now duplicate
  landed rows that sit on the shared header under the same spellings. The condition in B's README is met; forming the Option S unit or dropping
  the copies is B's row and the owner's call.

## Left open
- `PRIORITY nfb11`: 0x00AD6140's self (tree operator=, D-NFB10-2), 0x00AD7050's local-model binding (D-NFB10-3), and widening self_symbols'
  partial `leaf_given` for 0x00AD1FC0 / 0x00AC6E80 (F-NFB10-6).
- `PRIORITY nfb9b` (the four CSymbolMap dtor binders) was not attempted: each needs a full row port.
