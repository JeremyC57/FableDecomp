# STATE NE4
2026-12-23 01:04 UTC: started. Base 7b8a205111. Reading; first task NUMBER_SYMBOL gate patch.
- Main, 2026-12-23: NE3_SAL_MIXER_1 (and 0x00C4C8B0) went to GEN6 with GEN_SDK_3; do not touch the GameCODA mixer rows; GEN6 says which rows of NE3.txt it takes.
  Order: number-symbol patch, NE3_PLAIN_ADDR_1 with 0x012240A0, AMBIENT_1, 0x00A68060 / 0x00A68250, EVENT_UPDATE_1, ITEM_TABLE_1 and 2.
- Number-symbol patch: DONE, number_symbol/number_symbol.patch, handed to main. 29 tests, 31 mutations caught, real row 0x00581995 accepted, step 7d run by hand on it.
- Found: FABLE_EXE has spaces in its path here; land_check 7d splits $LEQ at spaces, so --site would break. Fix: link own_leq/exe.
- Main read number_symbol.patch: good; the grade check in 7d is what was meant. It goes in after one whole gate run with it (after the census), together with B's lmap_goto patch.
- Class tables (0x00C1FEA0, 0x00C1FEF0): new acceptance, main asks the OWNER. May be prepared as its own small patch, NOT in use, no kits on it before main says so. Conditions: the symbol is a ??_7 the
  object defines; one address in reloc_bindings.tsv, equal to the number; every slot proven by vtgate2 with verdict OK for that table and address (no VT_ACCEPT line, no "vftable not found"); every byte
  outside the slots equals the exe's; the table ends where retail's ends; a failing test per condition.
- NE3_PLAIN_ADDR_1 goes on without these two rows. Claim CONFIRMED by main: 18 rows plus 0x00C1FEA0, 0x00C1FEF0 stand in p7_inflight/NE3.txt.
- Names: 0x0088FC40 / 0x0088FC50 are CGameScriptInterface slots 885 / 889, const map& getters (both PDBs, engine/CGameScriptInterface.h has the declarations).
