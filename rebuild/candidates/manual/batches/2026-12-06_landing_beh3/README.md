# BEH round three, first part: 12 Alloc factories (2026-12-06, Account A)

From BEH b7 / b8 (all RELOCATION_MATCH strict, tests passing): 0x00902BA2 CAIStateGroup_VersusScorpionKing::Alloc on the coordinator's
ruling (reuse FABLE_RETAIL_VERSUS_ENEMY_ACTIONS_PASS29 with C3DVector first; Update not redeclared), four dragon / guildmaster modes,
and seven modes whose ctor rows already define the PDB spelling. 3 add-only headers (unchanged since the agent's base); 17 includers
PASS (MATCH 3, RELOCATION_MATCH 14). Object check clean; every referenced ctor spelling equals the symbol its landed ctor row defines
(6 rows with only a leaf prefix were compiled to confirm). bindings_multi_check unchanged.

## Not landed from BEH round three (next steps)
- **Units u1 / u2 / u4** (32 ctor respells + their 32 Alloc rows) and **u3** (binder 0x00848730): respells of landed rows go through the
  naming lane (land_check) so reloc_bindings, self_symbols and the catalog move with them. BEH repackages them as land_scripted runs.
  u3 fails strict headers at HEAD too (SHARED_HEADER_AVAILABLE): it may land on non-regression (no strict pass lost).
- **b9 / b10** (16 level-script Allocs): form question. AUTH30 R2's in-class form is tied to FableWin's inline flag; all 70 landed
  level-script Allocs of the same shape are out of line. Decide per class from the FableWin inline flag before landing.
- Base ctor respells needed by the units: 0x00861E00 CModeStandBase (defines `CThing*`), 0x0073EAC0 CModeBase.
- Rule note: BEH ran one read-only `git log -1` in its worktree (reported by the agent); no further git use.
