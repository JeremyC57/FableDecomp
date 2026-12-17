# PLAN4 kit P4A_R11B5: R11b + R11c sibling-anchored signature rows, 19 selves respelt onto their two-PDB virtual signatures (19 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 14: the fourth kit of the R11b family. Each self is a C7 / F1 tier-C PDB-hint row and
the sole owner of an RTTI vftable slot. The slot's meaning comes from an agree_pdb override in a SIBLING class at the same slot of a common base
(R11c). As in P4A_R11B2, the respells change parameter or return types (pointer -> reference, struct -> class return, long -> bool / float,
non-const -> const). Rulings: R11b, R11c, R11d items b and c.

- Gated on origin tip GATED_TIP (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B5_GATES_PASS` (run GATE_RUN).
- **Queue subject:** `land: R11b sibling-anchored signature corrections, 19 PDB-hint selves onto their two-PDB virtual signatures, 19 tracker moves (PLAN4 kit P4A_R11B5)`
- **Body:** `19 selves respelt in place onto their Ego_r + FableWin virtual signatures (row-local models only; one row moves onto the existing CTCBase.h retail-branch opt-in). Placement: R11b + R11c (a sibling class's agree_pdb override at the same slot of a common base at offset 0, col 0; calibration clean), proof table R11B_PROOF.tsv. No table line besides the 19 self_symbols replacements. 19 tracker moves agree_unverified -> agree_pdb. 1 T3 line (0x00B06060).`

**Tracker moves: 19**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker dry run (`logs/TRACKER_DRY.txt`). No address
gains a spelling.

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| R11b + R11c sibling-anchored signature (pass_kinds `signature`, anchor `sibling/...`) | 20 | 19 | 0 | 1 (0x00B06060: base call through the split 0x00B21630) |

## Placement evidence (`R11B_PROOF.tsv`; logic $S/p4a/r11b5/proof.py)
- R11b tests 1, 2 and 4 as in P4A_R11B2 (one slot, own class, col 0; every RTTI base differs at the slot; tier C, no contradicts).
- R11c 1: slot N exists in the common base's own vftable (`_purecall` 0x00BFEA08 in 16 rows; CTCBase bodies 0x006868D0 / 0x00686910;
  NUISystem::CUIInterface's 0x00530260).
- R11c 2: the common base is at offset 0 in the hint's class and in the anchor's class (`rtti_bases.tsv` @0), and the anchor sits at the same
  slot at col 0.
- R11c 3: the R11d calibration (r12/CALIB.tsv) shows `agree` for every family these rows touch that has two or more agree_pdb bodies
  (CActionEventBase 1 and 3, CTCBase 12 and 16, CPSCBase 15 / 18 / 20, NShape::CShape 4, CLocalDetailPrimitiveBase 8, CUIInterface 2); the 7
  WriteBinary rows' family (CPSCBase slot 16) has one agree_pdb body, the anchor 0x00AFEE00, so nothing can disagree.
- R11c 4: no anchor was placed by R11b, and every anchor is outside the kit.
- R11d item b: hint and anchor names are virtual in both PDBs. R11d item c: every row, base, common-base and anchor address is a landed row
  or `_purecall`.

## Rows (19 in place; no source renamed, no shared header changed)
The lane probe (`cmpall`, each row's catalog flags) gives BYTES EQ 19 / 19 against HEAD; every COMDAT shared with HEAD is identical; the symbol
diff is the respelt self only (no callee relocation changes).

| row | new self (Ego_r + FableWin) | was | class, vftable, slot | common base / its slot body | anchor | model change |
|---|---|---|---|---|---|---|
