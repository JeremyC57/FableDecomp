# P5C_TOOLS_FS2: the one-PDB file-static table (agent C, PLAN5 round 1)

A tools kit for the coordinator's ruling of 2026-12-17: where Ego_r and FableWin disagree on a static's scope, follow FableWin (Fable.exe
is the PC TLC build), and note it as one PDB. It has no rows and no tracker moves of its own.

## Files (copy to the same paths from `files/`)

- `tools/decomp_pipeline/naming/file_statics_scan.py`: P5C_TOOLS_FS's scanner, with one new option, `--one-pdb PATH`.
  - It writes the names that only one PDB lists at module scope in 2 or more modules (the other lists them in fewer, or not at module scope).
  - The columns are those of `file_statics.tsv` plus `pdb` (`egor` / `fablewin`): the PDB whose module list `modules` is.
  - `file_statics.tsv` is unchanged: the same command reproduces the landed table byte for byte.
- `rebuild/oracles/file_statics_one_pdb.tsv` (73 KB, 46 names, all `fablewin`). It was made with:
  `python3 tools/decomp_pipeline/naming/file_statics_scan.py -p --one-pdb rebuild/oracles/file_statics_one_pdb.tsv <Ego_r.pdb> <FableWin.pdb>`

## Measured

- **Data statics, 5 names:**
  - `mult_to_stay_off_table`: FableWin 2 modules, `tc_tavern_game_card_base.obj` and `tc_tavern_game_card_blackjack.obj`; Ego_r 0. The rule covers 01383c94 and 0138927c with `_mult_to_stay_off_table`.
  - `divisor`, `exp_power`, `read_number`, `DISTANCE_TO_CHECK_FOR_FINISHED_NAVIGATION`.
- **Initializer records, 41 lines:** `X$initializer$` data and the `` `dynamic initializer for 'X'' `` S_LPROC32 procs, which FableWin lists at module scope and Ego_r does not. No landed symbol is spelt like these, so the rule can ignore them.
- **Correction to P5C_TOOLS_FS's README.** It says all 3 `mult_to_stay_off_table` records are function-local statics, but that holds for Ego_r only. FableWin has:
  - module scope in `tc_tavern_game_card_base.obj` (0138927c) and `tc_tavern_game_card_blackjack.obj` (01383c94);
  - an S_BLOCK32 inside `CTCTavernGameCardBlackjack::DealCard` for the third (01383c98).

  So 01383c98 becomes the block-scoped local in DealCard, a later lane C respell.

## Test

Two runs give byte-identical outputs, and `file_statics.tsv` is identical to the landed one.
