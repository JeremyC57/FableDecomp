# Landing BEH67 uHV + uPC (2026-12-08): the Hover `??_G` chain, and 0x0073D9A0 / 0x0073FC10 / 0x0073FCB0 (BEH66's held uPS)

Two runs land 6 rows with 5 tracker moves; agree_pdb 34,133 → 34,138.

| record | rows | kind |
|---|---|---|
| this (uHV) | 0x00743D40 → `??1CModeHoverBase@NCreatureMode@@UAE@XZ` (FableWin, one PDB): the implicit virtual destructor on the typed CModeBase view, emitted by the NF542 emitter with a define-first use (RN67-1). 0x00744130 → `??_GCModeHoverNormal@NCreatureMode@@UAEPAXI@Z`, 0x007441A0 → `??_GCModeWalkInAllDirections@NCreatureMode@@UAEPAXI@Z`: thin rows on 0x00744040 / 0x00744160 | respell + port |
| `..._uPC` | 0x0073D9A0 → `?IsAllowingPlayerSpecialMovementMoves@CModeCarryingStandBase@NCreatureMode@@UBE_NXZ` (R522-7 port). 0x0073FC10 moves from the flat view to the typed view; every defined symbol hashes equal to HEAD's object. 0x0073FCB0 → thin `??_GCModeCarryingPlateStand@NCreatureMode@@UAEPAXI@Z`. This resolves RN66-5. New model fact: CModeCarryingStandBase has a protected pure `GetHoldingAnimIndex` at slot 12 (`_purecall` in retail), and vtgate2 reads 13 / 13 | port + respell |

Table changes. **For account B:** a new row calling an old spelling no longer binds.
- `?clear@?$list@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@QAEXXZ` → the STLport `?clear@?$_List_base@...` spelling (0x00742290).
- `?CModeHoverNormal_Destruct@@YIXPAX@Z` and `??1CEventContainer_00743d40@@QAE@XZ` (0x00743D40) are deleted.
- Added: `??1CModeHoverBase@NCreatureMode@@UAE@XZ` (0x00743D40) and `?OnDeactivate@CModeCarryingStandBase@NCreatureMode@@UAEXXZ` (0x008D8960).
- 10 derived vftable slot lines are applied (`DERIVED_TABLE_CHANGES_applied.tsv`). All are PDB spellings; the `??_E` lines and slotscreen
  CONFLICTs are not applied.

## Rulings (coordinator, after the advisor's review)
1. **RN67-1: yes, as debt, scoped to implicit members.** VC7.1 compiles an implicit destructor under the `inline_depth` in force at its first
   use. The NF542 emitter therefore needs a second helper, an unreferenced `inline` qualified-destructor use placed before the
   `inline_depth(0)` region. Without it the row is 43 v 111 bytes (`evidence/DIFFER_inline_depth_region_43v111.txt`). Both helpers are marked
   `Fidelity: scaffolding`. This is a new form, not an instance of R61-1, and applies only to implicit members: a user-defined inline ctor
   does not need it (uDC probe). DEBT line: `PRIORITY beh68`.
2. **RN67-2: waived (NF532-4 gate practice).** The rows' objects gain the pick-any `??_GCAnimFilterBase@@UAEPAXI@Z` (EQ_AMBIG: EQ 0x00834CD0).
   The coordinator recompiled all six landed rows: every copy is symeq 2bac4ed7ec7e, the same as HEAD's landed 0x0073FC10 object
   (`coordinator/SYMEQ_AnimFilterBase_G.txt`) and as BEH66 ruling 6. pk's 12 findings are this copy only; the witness stage then ran on its own.
3. **RN67-3: yes, as existing debt.** The link census gains one LNK2005 on `??1CModeBase@CTCCreatureModeManager@@UAE@XZ` (the INLINE_DTOR
   pick-any copy against 0x00739E20's strong row). HEAD's 0x008CC310 and 0x00863110 already produce the same pair. The re-port of 0x00739E20
   to the pick-any form is queued. The Option S owner pairs of the thin rows (`??0CModeHoverNormal`, `?Alloc@CModeWalkInAllDirections`,
   `??0CModeCarryingPlateStand`) are RN66-4's form, with s_unit_check OK on each unit (`agent_logs/s_unit_check.txt`).
4. **RN67-4: deferred.** A shared engine/NCreatureMode_CModeHoverBase.h would make strict grading flag the four row-local models, so it
   lands with their re-port (queued).

## Coordinator checks
- Synced with FullDecomp-B before the land; every row file and header equalled the agent's base.
- land_check (`session_kit/run_template.sh`, uHV + uPC):
  - pre PASS x2; land 3 + 3, 0 held; multi-target 21 → 21.
  - Tracker: exactly the 5 expected moves (0x00743D40, 0x00744130, 0x007441A0, 0x0073D9A0, 0x0073FCB0 → agree_pdb). No move at
    0x00742290 or 0x008D8960.
  - pk: ruling 2. Witness OK on both (control 2 / 2 each).
- Strict recheck of the six landed rows after the land: 5 RELOCATION_MATCH + 1 MATCH, all PASS (`coordinator/recheck_strict.log`).
- Derived lines: 0 tracker moves after applying the 10.
