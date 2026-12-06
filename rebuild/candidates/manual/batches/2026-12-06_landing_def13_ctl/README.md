# Landing DEF13 (2026-12-06): seven runs, 13 rows: the ParentDefClassBase debt settled, R1 thin rows, def13 respells, IsAbleToSneak

| record | rows | kind |
|---|---|---|
| this (ctl) | 0x00432180 CControlsDef::Alloc onto CParentDefClassBase.h (no ctor declared: both PDBs mark it compiler-generated, R1); 0x00430430 `??0CControlsDef@@QAE@XZ` R1 thin row; 0x00430480 `??_GCControlsDef@@UAEPAXI@Z` (was the made-up `?ScalarDeletingDestructor@CControlsDef@@...`) thin row | port + 2 thin |
| `..._tbdG` | 0x00677360 `??_GCThingBaseDef@@UAEPAXI@Z` (was the made-up `?CThingBaseDef_CompositeScalarDeletingDestructor@@...`) thin row of 0x006772D0 | thin |
| `..._fe` | 0x00431DF0 `??0CFrontEndDef@@QAE@XZ` R1 thin row of CFrontEndDef::Alloc 0x00433080 | thin |
| `..._blur` | owner 0x0067C520 + 0x0067C4D0 + 0x0067D610 (respelt to Ego_r `std::vector<CBlurredAttitudesDef>::resize(unsigned)`); TABLE_CHANGES deletes the made-up `?resize@CBlurredAttitudesDefVector@@...` at 0x0067CDD0 | owner-TU port |
| `..._orm` | 0x00679560 `??0COpinionReactionManagerDef@@QAE@XZ` + add-only CReactionFrequencyTraitsArray.h `_CTOR`, COpinionReactionManagerDef.h `_DTOR_DECL` | port |
| `..._d13` | 0x00434110 `?GetSizeofClass@CEngineVideoOptionsDef@@UAEKXZ`, 0x006314B0 `?GetSizeofClass@CUIDef@NUISystem@@UAEKXZ`, 0x00631510 `??_GCUIDef@NUISystem@@UAEPAXI@Z` (thin row of 0x0062FE60) | respell / port |
| `..._stl` | 0x00746EB0 `?IsAbleToSneak@CTCStealth@@QBE_NXZ` (Ego_r + FableWin: the CTCStealth TU opens here, between GetStabPosOnThing and GetPositionToMoveToForStabOn in both PDBs; its callers are the stealth-TC sneaking functions) | respell |

Coordinator checks: header bases unchanged since the agent's worktree (3e0ee609b4); orm's two header diffs remove nothing but turn one size
assert into `FABLE_STATIC_ASSERT_AT(15, ...)` at its old line, and add only inside new `#ifdef`s nothing in the repo defines; DEF13's
includer proof 3 + 3 rows, 0 differ, hdrcheck2 `=same`. land_check pre PASS x7 at HEAD f52cc32f33; land 13, 0 held; TABLE_CHANGES delete 1
(blur); relabel ctl / tbdG / d13 / stl. Tracker over the round exactly the 8 expected moves (agree_pdb 33,467, agree_std 5,464). pk PASS on
five runs; blur and orm see rulings 1-2; witness OK on all seven. Table lines applied (9, SLOT_HAND_TABLE_CHANGES_applied.tsv): the CBlurredAttitudesDef
and COpinionReactionManagerDef GetSizeofClass / Copy / Transfer slots, `??1CControlsDef` 0x004304A0, `??1CUIDef@NUISystem` 0x006301A0, the
0x0067CDD0 resize binding. `??_E` lines skipped (weak alias of `??_G`). With these rows every `??1` / `??_G` CParentDefClassBase copy in
the landed def rows equals 0x00430300 / 0x004303F0: the `PRIORITY def13 (debt)` line, every `PRIORITY def14` line and the def13 respells close.

## Rulings on RULINGS_NEEDED.tsv
1. **blur's gained `??4CDefClassBase` copy (0x00431F10, 102 B v 77 B) is waived (NF532-4).** It is not reachable from the leaf and is
   symeq-identical (9a72e75e50a5, 37 instructions) to the copy the landed std::__copy row 0x0067C7E0 already emits (evidence: SYMEQ.txt,
   CENSUS.tsv in `..._blur`). It is existing debt on that address; no single-TU form gives both retail forms.
2. **orm's two `?clear` map copies are waived (NF532-4).** Symeq-identical (0553e1ab9cc8 / 8ac65f869704) to the landed
   ~COpinionReactionManagerDef 0x00678460's copies (`..._orm` CENSUS_MAPS.tsv).
3. **CBlurredAttitudesDef's declared ctor stays for now.** Both PDBs mark it implicit (R1), but removing it from CBlurredAttitudesDef.h
   changes every includer; the next DEF agent may add an add-only opt-in that hides the declaration for rows that prove they need the
   implicit form, with the includer proof (`PRIORITY def15`).
4. **0x0067CDD0's STLport spelling stands as agree_std, no descriptive line.** It is the library's own template spelling (the tracker's
   agree_std class), not a guess; descriptive lines are for SDK / layout / style names.
5. **`FABLE_RETAIL_CFRONTENDDEF_CTOR_DECL` stays for now** (unused after fe; removing it shifts lines in a header with line-based asserts).
   Queued for a clean-up with pinned asserts (`PRIORITY def15`).

Follow-ups (`PRIORITY def15`): 0x0067D6B0 still binds the made-up `?resize@?@VCBlurredAttitudesDef@@@@QAEXJ@Z` at 0x0067D610
(NAME_FIXES 1: port off its row-local stand-in); 0x00431E40 (landed `??_GCFrontEndDef`) emits a pre-existing 11-instruction
`??0CFrontEndDef` copy NEQ to retail (make it an Option S thin row of 0x00433080); orm's slot conflicts: 0x0067C3B0 is bound as the made-up
`?COpinionReactionManagerDef_GetSizeofClass@@YIHXZ` and 0x0067C570 as `?ScalarDeletingDestructor@COpinionReactionManagerDef@@...`.
Held / not reached: HELD.tsv (0x0062AA70 / 0x0062AB00 bind the stl spelling when authored; 0x0062CBB0; 0x00404C70 + DXUT ImeUi; 0x0062A180;
0x013B8A98 / 0x013B8AAC; the rest of the R1 follow-up).

Worktree HEAD at hand-back 3e0ee609b4; landed on f52cc32f33.
