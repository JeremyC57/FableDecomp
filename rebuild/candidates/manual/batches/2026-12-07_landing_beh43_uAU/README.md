# Landing BEH43 (2026-12-07): uAU (CModeBase::AnimUpdate), uAF (CAnimFilterOfGroup selves), uMS2 (CModeSummonerSummon `??_G` / `??1`), uBV (Balverine ctors + AI-state callers)

Landing order uAU, uAF, uMS2, uBV.

| record | rows | kind |
|---|---|---|
| this (uAU) | 0x00739E40 CModeBase slot 2: made-up `?AnimUpdate@CModeBase@@QAEXH@Z` -> `?AnimUpdate@CModeBase@CTCCreatureModeManager@@UAEXAAVCAnimateThing@@@Z` (FableWin only: one PDB, used as proven) | port |
| `..._beh43_uAF` | 0x0073E940 -> `??RCAnimFilterOfGroup@@UBE_NABVCAnimationEntry@@@Z` (its old descriptive_names line removed, catalog relabelled `operator()`); 0x0073E9A0 -> `?Clone@CAnimFilterOfGroup@@UBEPAVCAnimFilterBase@@XZ` (Ego_r + FableWin) | port |
| `..._beh43_uMS2` | 0x008CC310 `??_G` / 0x008CC330 `??1` CModeSummonerSummon (BEH42's held rows) on the new `FABLE_RETAIL_CMODEBASE_INLINE_DTOR` opt-in in engine/CTCCreatureModeManager.h; deletes `?CModeSummonerSummon_dtor@@YIXPAUCModeSummonerSummon@@@Z` | port |
| `..._beh43_uBV` | 0x008CCB80 / 0x008CCD30 Balverine ctors to the PDB reference forms (add-only `_CTOR` opt-ins); callers 0x0094F640 `?Update@CAIStateGroup_BalverineCornered@@MAEXXZ` / 0x0094F730 `?Update@CAIStateGroup_BalverineJumpAtFleeingEnemy@@MAEXXZ`; deletes the three pointer-form ctor lines (ending 0x008CCC70's split state, BEH42 ruling 6) and the made-up CCorneredMethods / CJumpAtFleeingMethods members | port |

## Rulings
1. **The `??1` recipe accepted:** a qualified call to the implicit destructor. 0x008CC330 then emits no base vtables.
2. **BEH42 ruling 4 covers `??_7CAnimFilterBase` slot 2** as listed debt. Retail 0x0041CCE4 is a /Os copy, which no header reproduces. uMS2
   pk's seven findings are all EQ_AMBIG with an equal-length EQ target, so they count as EQ (R-WFB1-AMBIG; `UNEXPECTED_pk.txt`). uMS2's
   witness ran alone.
3. **`FABLE_RETAIL_CMODEBASE_INLINE_DTOR` accepted** in preference to debt. Retail inlines `~CModeBase` in the `??_G`, and the opt-in
   reproduces it byte for byte. hdrcheck2 is `=same` for every existing macro, and all 394 includers preprocess the same.

## Coordinator checks
Header bases unchanged since the agent's worktree (d41ac7cc2d). land_check pre PASS x4; land 1 + 2 + 2 + 4, 0 held. pk 0 NEQ on uAU / uAF /
uBV. Witness OK.

Derived lines applied (`DERIVED_TABLE_CHANGES_applied.tsv`); each binds an address to its own landed self, and the `??_E` / CONFLICT lines
were skipped:
- uBV: 2 self bindings and 12 slot lines.
- uMS2: 1 self binding and 4 slot lines.

Tracker shows exactly the 10 expected moves before and after the derived lines, all to agree_pdb (0x00739E40, 0x0073E940, 0x0073E9A0,
0x008CC310, 0x008CC330, 0x008CCB80, 0x008CCC70, 0x008CCD30, 0x0094F640, 0x0094F730). agree_pdb is now 33,746.

## Open (`PRIORITY beh44`)
- The CCombatSequence OnCreate pass (20 rows).
- 0x008CCD70 with the DropInFromSky ctor 0x008CCC10 (made-up `N_008ccc10` binder).
- The 0x00C26240 catalog-name lead.
- 0x009624D0, 0x0096FCD0 / 0x0096FF10.
- The public `FinishAction@CCombatActionBase` callers.
- SetKiller + OnDie.
- The pool (57).
- The CModeStandBase `??_E` CONFLICT at 0x00863110 (made-up self).
