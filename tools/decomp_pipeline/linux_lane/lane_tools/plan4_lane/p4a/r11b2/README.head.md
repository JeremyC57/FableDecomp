# PLAN4 kit P4A_R11B2: R11b base-anchored signature rows, 17 selves respelt onto their two-PDB virtual signatures (18 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 14: the third kit of the R11b family. Each self is a C7 / F1 tier-C PDB-hint row
and the sole owner of an RTTI vftable slot whose meaning comes from the agree_pdb body of an RTTI BASE at the same slot (R11b test 3, base anchor).
Unlike P4A_R11B1 / R11B3 (letters only), these respells change parameter or return types (pointer -> reference, long -> bool / unsigned long,
struct -> class, QAE -> UAE / MAE / UBE). Rulings: R11b, R11c (not needed: base anchors), R11d items b and c.

- Gated on origin tip GATED_TIP (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B2_GATES_PASS` (run GATE_RUN).
- **Queue subject:** `land: R11b base-anchored signature corrections, 17 PDB-hint selves onto their two-PDB virtual signatures, 3 stand-in callee bindings dropped, 18 tracker moves (PLAN4 kit P4A_R11B2)`
- **Body:** `17 selves respelt in place onto their Ego_r + FableWin virtual signatures (row-local models only; one row moves onto the existing CTCBase.h retail-branch opt-in). Placement: R11b with a base anchor (an RTTI base's agree_pdb body at the same slot), proof table R11B_PROOF.tsv. Three binders now call their target's other landed spelling, and the stand-in lines leave reloc_bindings (0x005BC4D8 CViewport stand-in, 0x0072E4C0 CTCMessage* stand-in, 0x004BE4E0 PrepareForDraw pointer stand-in). 18 tracker moves: 17 agree_unverified -> agree_pdb, 0x0072E4C0 split_unknown -> agree_unverified. 4 T3 lines (0x0054E4F0, 0x0077C160, 0x007E1990, 0x008ED2B0).`

**Tracker moves: 18.** EXPECTED_MOVES.tsv equals the tracker dry run (`logs/TRACKER_DRY.txt`); step 8 checks it. No address gains a spelling.

| kind | rows | moves |
|---|---:|---:|
| R11b base-anchored signature respell (self only) | 14 | 14 |
| R11b base-anchored signature respell + binder callee onto the target's other landed spelling | 3 (0x0072DAC0, 0x0072E560, 0x0082D080) | 3 |
| callee target whose last stand-in spelling leaves (0x0072E4C0 split_unknown -> agree_unverified) | 0 rows | 1 |
| per kit (P4A_R11B2) | 17 selves | 18 |

Also in the dry run (no move): 0x005BC4D8 split_unknown 3 -> 2 spellings, 0x004BE4E0 split_fixable 4 -> 3 spellings.

## Placement evidence (`R11B_PROOF.tsv`, `proof.py` logic: $S/p4a/r11b2/proof.py)
Columns: address, class, vftable, slot, anchor kind, anchor address and symbol, the base whose slot anchors it and that base's slot body, every
RTTI base's slot body, the function-start check of every address used, both PDBs' virtual / access flags for the hint and the anchor, note.
- R11b test 1: each address sits in exactly one slot, of its own class's vftable, col 0.
- R11b test 2: every RTTI base has a different body in that slot, or no slot.
- R11b test 3: the anchor is an RTTI base's own body at the same slot, agree_pdb before the kit, outside the kit; the hint's mangled tail
  (parameters, return, this-qualifier) equals the anchor's (`[exact]` in r12/pass_kinds.tsv), access letter aside.
- R11b test 4: every row is tier C in the r11 proof tables (no contradicts line).
- R11d item b: the hint and the anchor are virtual in both Ego_r and FableWin (TPI method records, `pdb_virtual` column).
- R11d item c: every row, base and anchor address is a landed row or `_purecall` 0x00BFEA08.

## Rows (17 in place; no source renamed, no shared header changed)
The lane probe (`cmpall`, each row's own catalog flags) gives BYTES EQ 17 / 17 against HEAD; every other COMDAT the row objects share with HEAD is
byte-identical (non-leaf check, debug sections aside). The symbol diff is the respelt self only, plus the three callee relocations below.

| row | new self (Ego_r + FableWin) | was | class, vftable, slot | anchor (agree_pdb, RTTI base, same slot) | model change |
|---|---|---|---|---|---|
