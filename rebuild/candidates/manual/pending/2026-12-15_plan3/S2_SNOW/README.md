# Plan 3 kit S2_SNOW: the three SnowTroll binders call GetSubDef<CSnowTrollDef> by its PDB name on the shared def headers

Staged and gated; nothing landed. The S2_SUBDEF-2 hold, released once tools02f normalised anonymous-namespace hashes in LEAFEQ and the table.
- 3 landed rows change (0x00961AB0, 0x00961B90, 0x00961FB0, all at or above 0x00840000), sources only; selves unchanged; tests untouched.
- No shared header change, no new self. `reloc_bindings.tsv`: 1 delete (the shared stand-in line `?GetSubDef@CDefClassBase@@QBE_NPAUCDefPointerSnowTroll@@@Z`).
- 1 tracker move: 0x008C7A70 split_fixable -> agree_pdb.
- No K02 / K02b / n13 / N1 row or address.
- Gated on origin/FullDecomp from two root paths (`logs/land_check.log`, `logs/land_check_path2.log`); both end with `KIT_S2_SNOW_GATES_PASS`.

The device and proof are S2_SUBDEF's (FINDINGS S2_SNOW-1): the def side alone moves onto the witness 0x00961CA0's opt-ins, and the gained
GetSubDef<CSnowTrollDef> pick-any copy equals the home's (182 B, 7a7af8dbc644 in home, witness and binders).

## Gates
regrade 3 / 3 RELOCATION_MATCH with test PASS (strict leaf; HDR_AS_HEAD for the landed local CThing models); residual census 0; LEAFEQ 3 / 3
(normalised leaves); pk_all 0 NEQ gained; 6b 0 clashes; owner link (7b, with 0x008C7A70, 0x00961CA0, 0x008D7630): HEAD 3 LNK2005 lines, kit 0;
tracker 1 move == EXPECTED_MOVES.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SNOW \
      "land: the three SnowTroll binders call GetSubDef<CSnowTrollDef> by its PDB name on the shared def headers, dropping their stand-in bodies (PLAN3 kit S2_SNOW)" \
      "PLAN3 N2 S2_SNOW: 3 callee respells (LEAFEQ 3 / 3, normalised ?A0x leaves), 1 tracker move to agree_pdb, 1 table delete."
