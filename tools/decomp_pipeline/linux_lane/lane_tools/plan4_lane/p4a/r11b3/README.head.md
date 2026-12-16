# PLAN4 kit P4A_R11B3: R11b's sibling / derived / TPI-anchored letters-only rows, plus the CDrawAbilityButtonsPC name swap (18 tracker moves, 2 name corrections)

Staged and gated; nothing is landed. This is PLAN4 agent A, round 12, and the second kit of the R11b family. Each self is a C7 / F1 tier-C PDB-hint
row and the sole owner of an RTTI vftable slot.
- For 15 rows, the slot's meaning comes from an agree_pdb override in a SIBLING class (a common base's slot, R11c) or a DERIVED class (R11c).
- For 3 rows, the slot's meaning comes from the PDBs' own TPI introducing-virtual slot (R11d).
- Two landed PC rows trade their swapped names (R11d item 1).
Rulings: R11b (bee34836b9), R11c (34559f751c), R11d.

- Gated on origin tip 37be1ba698 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B3_GATES_PASS` (run 5).
- **Queue subject:** `land: R11b sibling / derived / TPI-anchored letters-only name corrections and the CDrawAbilityButtonsPC Button / Position swap, 20 selves, 18 tracker moves (PLAN4 kit P4A_R11B3)`
- **Body:** `18 selves respelt in place onto their two-PDB virtual / access / const spellings (row-local models only), one binder (0x008E0780) and one reloc_bindings line follow 0x008DB460; 0x006579E0 / 0x00657AC0 trade the swapped GetAbilityButtonMapping / GetAbilityPositionMapping names (both PDBs' TPI: Button slot 5, Position slot 6). 18 tracker moves agree_unverified -> agree_pdb, 2 name corrections (agree_pdb -> agree_pdb). Placement: R11b + R11c (sibling / derived anchor) or R11d (TPI), proof table R11B_PROOF.tsv.`

**Tracker moves: 18**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker at step 8; the dry run is in `logs/TRACKER_DRY.txt`.
No address gains a spelling. The two swapped PC rows stay agree_pdb, so they are 0 moves and are counted as name corrections.

| kind | rows | moves |
|---|---:|---:|
| R11b + R11c sibling anchor (agree_pdb override of a common base's slot; base at offset 0, col 0) | 13 | 13 |
| R11b + R11c derived anchor | 2 (0x006B13D0; 0x008DB460 with binder 0x008E0780) | 2 |
| R11b + R11d TPI anchor (introducing slot equal in Ego_r and FableWin, plus a zero-shift witness) | 3 (0x00541230, 0x00B05A90, 0x00B18720) | 3 |
| R11d item 1 swap (0x006579E0 <-> 0x00657AC0) | 2 | 0 (name corrections) |
| per kit (P4A_R11B3) | 20 selves + 1 binder | 18 |

## Placement evidence (`R11B_PROOF.tsv`)
The proof table has these columns: address, class, vftable, slot, anchor kind, anchor address and symbol, common base and its slot body, the RTTI
bases' slot bodies, the reality check of every address, both PDBs' TPI slots, and the TPI witness.
- R11b tests 1, 2 and 4 hold for every row. The address sits in exactly one slot, in its own class's vftable and its derivatives, col 0. Every RTTI
  base has a different body or no slot. The r11 proof tables list every row as tier C, one line, no conflict.
- R11c, for sibling and derived anchors:
  1. Slot N exists in the common base's own vftable (`_purecall` 0x00BFEA08 in 9 of them).
  2. Base at offset 0, col 0.
  3. The R11c calibration (1,006 families with two or more agree_pdb bodies) shows no unexplained disagreement in these families. 0x008DB240's
     common base body 0x0073AC50 is the split_fixable CModeBase::FrameUpdate, whose binders spell `BaseFrameUpdate`: same method, a known split.
  4. No anchor was placed by R11b, and every anchor is outside the kit.
- R11d item 2: every row, base, common-base and anchor address is a landed row or `_purecall`. The bogus CTCBase "slot 28" (0x00646E45, the
  string "End") is dropped.
- R11d item 3: every anchor name is virtual in both PDBs.
- R11d item 4, the TPI rows: the hint's method is introduced at slot N with the same N in Ego_r.pdb and FableWin.pdb. The witness is an agree_pdb
  row not placed by R11b, in the same col-0 chain at slot >= N, whose TPI slot equals its retail slot. No witness at or below N is shifted.
  The TPI slots come from `tools/decomp_pipeline/linux_lane/lane_tools/plan4_lane/p4a/vft1/pdb/` (the extracted TPI streams), and the
  values are copied into the proof table.
- The swap: both PDBs' TPI introduce CDrawAbilityButtons::GetAbilityButtonMapping at slot 5 (offset 20) and GetAbilityPositionMapping at slot 6
  (offset 24). The retail base bodies agree: 0x0064D593 Button at slot 5, 0x0064D5E1 Position at slot 6. Both PDBs' object order is Button, then
  Position. So PC slot 5 0x006579E0 is GetAbilityButtonMapping and slot 6 0x00657AC0 is GetAbilityPositionMapping. The old names were a guess
  from the returned values.

## Rows (20 selves + 1 binder in place; no source renamed, no shared header changed)
The lane probe `cmpall` gives BYTES EQ 21 / 21 against HEAD; the symbol diff is the respelt self only. The binder 0x008E0780's only change is the
callee relocation `?FrameUpdate@CModeDragonHover@NCreatureMode@@QAEXXZ -> ...UAEXXZ` (LEAFEQ map).

