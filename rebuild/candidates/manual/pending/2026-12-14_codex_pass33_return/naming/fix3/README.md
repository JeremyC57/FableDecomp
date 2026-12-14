# fix3: the fourth held5 NAME_FIXES line, 0x00643F13 and `g_framesPerSecond` at 0x01375550 (table-only)

held5/NAME_FIXES.tsv asked for landed caller 0x00643F13 to move from the stand-in `?g_framesPerSecond@@3JA` to
`?ConstantFPS@CMainGameComponent@@1JA` (data symbol at 0x01375550; the name is in FableWin and Ego_d).
- The row is already right at HEAD: its source reads the static through `GetConstantFPS()` ("Naming wave 18") and its object binds
  `?ConstantFPS@CMainGameComponent@@1JA` at 0x01375550 (HEAD object compiled and read with reloc_identity, RELOCATION_MATCH PASS).
- What is stale is the table: `?g_framesPerSecond@@3JA  01375550  00643f13` still names 0x00643F13 as its witness.
- Census of that line (143 landed rows that name the identifier, all compiled, 0 without an object): three landed rows still bind the
  stand-in: 0x0057CB7E, 0x0075AEC0, 0x008C6DB0 (`CENSUS.tsv`).
- `TABLE_CHANGES.tsv`: one `rewitness` of the line to 0x0057CB7E. apply_table --dry: misses 0, **multi-target after: 20**.
- `EXPECTED_MOVES.tsv`: header only (0x01375550 stays split_fixable with the same two spellings; dry run 0 status moves, 0 spelling moves).
Closing the address needs the three binders respelt (no Codex unit; ordinary T1 binder work).
