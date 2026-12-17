# P5C_TOOLS_FS: the PDB file-static table (agent C, PLAN5 round 1)

A tools kit for the coordinator's FILE_STATIC tracker rule (2026-12-17). It has no rows and no tracker moves on its own.

## Files (copy to the same paths from `files/`)

- `tools/decomp_pipeline/naming/file_statics_scan.py`: the scanner. It reads the DBI module list and each module's symbol stream of
  Ego_r.pdb and FableWin.pdb (paths from args or `EGOR_PDB` / `FABLEWIN_PDB`). It keeps module-scope S_LDATA32 records (file statics) and, with `-p`,
  S_LPROC32 records (static functions). A record inside a procedure, block or thunk scope (a function-local static) is left out.
  It writes names and module counts only, never PDB bytes.
- `rebuild/oracles/file_statics.tsv` (75 KB, 144 names): `name  egor_modules  fablewin_modules  modules`. Every name both PDBs list
  in 2 or more modules; `modules` is the sorted list of module basenames both PDBs give. It was made with:
  `python3 tools/decomp_pipeline/naming/file_statics_scan.py -p <Ego_r.pdb> <FableWin.pdb>` (2 s). Without `-p`: 126 names.

## Measured

- **Both PDBs agree:** 143 of 144 names have the same module count in Ego_r and FableWin, and one differs by one module (`$S1`: 27 / 28).
- **Compiler names are in the table:** it includes 5 compiler names (`$E1`, `$S1`, `$S2`, ...) and 14 `X$initializer$` names. A rule that keys on
  the C name `_X` should match the bare name column.
- **The ruling-1 names (P5C_EP_1 FINDINGS):**

  | name | modules (both PDBs) | retail datums |
  |---|---|---|
  | `WATER_MESH_VERT_SPAN_SINE` | 32 | 26 |
  | `WATER_MESH_VERT_SPAN_COSINE` | 32 | 26 |
  | `MAX_ALLOWED_Z_CHANGE_FOR_RUSH_MOVE` | 2 (`tc_assassin_rush.obj`, `tc_battle_charge.obj`) | 2 |

- **`mult_to_stay_off_table` is not a file static.** All 3 records are function-local statics:
  - one in `CTCTavernGameCardBase::DealCards` (`tc_tavern_game_card_base.obj`);
  - one in `CTCTavernGameCardBlackjack::DealCards` and one in `CTCTavernGameCardBlackjack::DealCard` (`tc_tavern_game_card_blackjack.obj`).

  They are not in the table, and their landed C spelling `_mult_to_stay_off_table` (01383c94, 01383c98, 0138927c) is wrong in shape. The retail name is the function-local mangling (`?mult_to_stay_off_table@?1??DealCards@...`), which is a lane C respell, not the FILE_STATIC rule.

## Test

Run it twice and compare the outputs (byte-identical). It ran in 2 s on the lane copies of the PDBs, which are not committed.
