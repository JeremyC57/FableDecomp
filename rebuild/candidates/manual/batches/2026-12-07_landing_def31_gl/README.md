# Landing DEF31 (2026-12-07): gl (CMenuEntry::GLastInputTime unit) and dm (CTCInventory::DeleteMenuComponents)

| record | rows | kind |
|---|---|---|
| this (gl) | 0x013B8AA0 respelt from the made-up `?g_MenuTimer@@3NA` to Ego_d's `?GLastInputTime@CMenuEntry@NUISystem@@1NA` (protected static, one PDB set; landing def30 ruling): ProcessEvent 0x0053D200 in place, GoForward 0x0053D720 and GoBackwards 0x0053DDD0 full ports (relabel `vfunc_156` -> GoBackwards, new test); add-only NUISystem_CMenuEntry.h `FABLE_RETAIL_CMENUENTRY_GLASTINPUTTIME`; 1 add, 3 deletes (`g_MenuTimer`, `LastMenuTime_013b8aa0`, `MenuStack_013b8a98`) | port x2 + rename x1 |
| `..._def31_dm` | 0x00587A41 CTCInventory::DeleteMenuComponents full port (the landed ClosePCInventory 0x00587847 form, with five STLport opt-ins landed 0x005ACEDA already uses); 4 deletes of made-up spellings only it emitted, incl. `g_ListRegistry` | port |

## Rulings
- **R31-1 granted:** the dm row defines the empty `CTCInventory::ClosePCSkillsMenu()`. Ego_r's `tc_inventory.obj` holds ClosePCSkillsMenu as a 1-byte
  function in the same object as DeleteMenuComponents, so a same-TU definition is retail's structure, and it is the only form that keeps
  retail's empty `case 1` (a bare `break` folds into default; an inline definition emits a 1-byte pick-any copy). The definition has no
  retail address of its own (pk lists it as a note).
- **HEADER_REQUESTS:** engine/CTCHeroExperience.h and engine/CTCInGameMenu.h are granted to DEF32 (add-only; in neither lane's set; no BEH
  brief names them). engine/CWorld.h stays with the BEH lane while BEH38 runs; the CWorld rows wait.

## Coordinator checks
Header base unchanged since the agent's worktree (0cc2789260); hdrcheck2 `=same`, 50 includers identical (gl). land_check pre PASS x2; land
3 + 1, 0 held. pk: gl's three findings are GoBackwards' gained `list<CList*>` pick-any copies (erase 34 v 32 at 0x0053C7B9, size 24 v 16 at
0x0042B707, pop_front 22 v 22 at 0x0053C7D9) and dm's one the gained `?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z` (12 v 58 at 0x004118C0), none
leaf-referenced; the coordinator's symeq on the landed objects (gl evidence/SYMEQ_coord.txt) gives the hashes f62983f7a061 / 1cd40df356d1 /
dc953c47b02c and 0f0dfb026ae6, equal to the copies the landed CSlider::ProcessEvent 0x0054AC90 and ClosePCInventory 0x00587847 objects carry
(the agents' SYMEQ_LISTCOPIES.txt / SYMEQ_HASTC.txt): NF532-4 identity waiver. Witness OK x2, no derived lines. Tracker exactly the 2 expected
moves (0x013B8AA0 to agree_pdb, 0x004855A3 to agree_std); agree_pdb 33,709.

## Open (`PRIORITY def32`)
~CTCHeroExperience 0x006DB7E0 (CTCHeroExperience.h); GForceProcessing 0x013B8AA8 to protected (binder 0x0041E6D3); the unused
`extern double g_MenuTimer;` in NUISystem_CMenuEntry.h; campaign run 4 (0x0047E07F on CTCInGameMenu.h) and run 5 (0x0056BE00 / 0x00625ED0);
0x0062A180 and the CWorld rows (after BEH38).
