# Kit P1_DECL_UPM_1: 4 CUserProfileManager rows each stop defining their own strong copies of the other three GetMax<Kind>Detail accessors (declaration edit, 12 copies, 0 tracker moves)

Gated at 21d93e7749: `KIT_P1_DECL_UPM_1_GATES_PASS`, 51 s (`logs/P1_DECL_UPM_1.log`). Built by pipeline5 `pl_decl.sh` with the review fixes (respell_batch `build --decl`, naming_batch/decl_check.py). The CUserProfileManager half of the rejected P1_DECL_F_2. Gate step 7b (owner link): LNK2005/LNK1169 lines 16 at HEAD, 4 with the kit; the 4 left are `CUserProfileManager::GetConfigOptionsDefaultsDef`, not part of this kit.

Rows proven: 4; lines left: 0 (LEFT.tsv); predicted moves: 0; tracker check: matches (0 moves).

**Declaration edits (owner 2026-12-18, strong local copies rule 1).** 4 copy rows (12 copies) delete their own strong copy and use the shared declaration. Per row: the leaf is byte- and relocation-identical (LEAFEQ.tsv); the rest of the object is unchanged apart from the deleted copies (decl_check.rest_equal); the home object defines the symbol and links with the row without LNK2005 or an unresolved symbol (rule b, no /FORCE:MULTIPLE); the census reference calls the home or the copy is comdat_cmp IDENTICAL (rule c, DECL.tsv columns); no Option S row includes the source and no emitter booking names it (rule d).

strong duplicates cleared: 4 (symbols whose every DECL.tsv copy proved; the planner must list every non-home definer of a symbol: this build cannot see rows outside DECL.tsv)

Each of the four rows (004084b0 GetMaxEffectsDetail, 004085a0 GetMaxMeshDetail, 00408500 GetMaxTextureDetail, 00408550 GetMaxShadowDetail) is the home of one accessor and carried strong copies (selection 1) of the other three; all 12 copies are comdat_cmp IDENTICAL to their homes (`logs/checks/comdat_*.txt`), and the HEAD scan of the link-blocker chunk finds no other definer of the four symbols. Row + home links: `logs/checks/lnk_*.log`.

**Addresses taken.** None claimed (no rename, no move). Rows 004084b0 00408500 00408550 004085a0: no producer owns them, none in hp_samples/active.txt.

## Landing
- Queue subject: `land: 4 CUserProfileManager rows drop their strong copies of each other's GetMax<Kind>Detail accessors and use the declarations, leaves unchanged, 4 strong duplicates cleared, 0 tracker moves (pipeline kit P1_DECL_UPM_1)`
- Body: `Declaration edit (owner 2026-12-18, strong local copies rule 1): each row's leaf is byte- and relocation-identical (gate 7d) and the rest of its object is unchanged apart from pick-any COMDATs only the deleted copies used; every home defines its accessor (selection 1) and links with each row without a new LNK2005 (the two clashes left in those links are GetConfigOptionsDefaultsDef, outside this kit and present at HEAD); gate 7b owner link LNK2005 lines 16 -> 4 (the 4 left: GetConfigOptionsDefaultsDef).`
