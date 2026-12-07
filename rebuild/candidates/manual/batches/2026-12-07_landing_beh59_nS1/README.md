# Landing BEH59 (2026-12-07): 10 new CAIStateGroup tier-1 rows, with the 8 slot respells they need

Eight runs land: four slot-respell runs, then four new-row batches. **20 tier-1 rows are left** (30 at the start of BEH59).

| record | rows | kind |
|---|---|---|
| `..._rS1` | Slot rows to their PDB names (Ego_r + FableWin): 0x0094C850 (QAE → MAE, on the polymorphic retail base), 0x0092B3E0 (QAE → MAE), 0x00953FE0 (`long, long` → `long, EScriptAIPriority`). T3 nf423 / nf293 pulled for the land and restored unchanged | respell |
| this (nS1) | 0x009025C7 GameMaster, 0x00901DC5 SkillPractice (class declared in the row; no header), 0x00902777 MazeTutorialBattleTeleport (add-only VIRTUAL_MODEL opt-in, includer proof 6 / 6) | new x3 |
| `..._rS2` / `_nS2` | 0x0092BCB0 AvoidRegionExit and 0x00954CD0 UseShield IsRunnable leave their stand-in classes for the PDB members. New 0x00901E45 AvoidRegionExit, 0x009027BF UseShield | respell / new x2 |
| `..._rS3` / `_nS3` | 0x00970610 UseCoverBase::OnActivate to its PDB MAE name; 0x00902F71's dtor UAE → MAE (access only). New 0x0090272F MazeShieldedChase and the Cover Allocs 0x009033A4 / 0x009033E4 / 0x009034B5 (add-only `_CTOR_DECL` in CAIStateGroup_CreatureUseCoverBase.h, 14 static asserts pinned, includer proof 42 / 42) | respell / new x4 |
| `..._rS4` / `_nS4` | 0x0091E480 IsRunnableLeaf to its PDB MAE name; it is now strict-clean, where HEAD had LEAF_MISMATCH. T3 nf319 retired; nf322 / nF325 pulled and restored. New 0x009029A2 HoverAttackUnlessTargetIsFleeing | respell / new x1 |

## Rulings
1. **R59-1, accepted as debt (the advisor's Q50-1 framing): the Cover base ctor declaration.**
   - Both PDBs mark `CAIStateGroup_CreatureUseCoverBase`'s ctor compiler-generated.
   - The header's VIRTUAL_MODEL keeps the members as raw bytes, so without a declaration the implicit ctor inlines. Retail calls it out of line
     at 0x00902FB9.
   - The declaration makes the three Cover Allocs byte-exact. The wrong part is the member model, so a queue line re-ports it with real member
     types. The GoToPub / ApprenticeHero headers carry the same debt.
2. **Option S (R58-1) applies:** each class's implicit ctor against its landed ctor row and the base ctors, all in FableWin's
   ai_brain_tables.obj, with HEAD precedent (0x0090279B, 0x009029EA).
3. **T3 (R47-2 / R58-2):** nf319 is retired by exact content. nf423 / nf293 / nf322 / nF325 were pulled for the land and restored byte-identical
   (the queue diff is the one retired line).

## Coordinator checks
- The two headers are unchanged since the agent's worktree; the changes are add-only plus pinned static asserts.
- Respell runs (land_check):
  - pre PASS; land 3 / 2 / 2 / 1, 0 held.
  - pk OK. rS2's 2 NEQ copies are identical at HEAD.
  - Witness OK. rS1's one missing pair is 0x0094C850's made-up row-local `??_7CIntelligentPointerThing`, the same at HEAD.
- New rows (R56-2 recipe): `vland --land` strict RELOCATION_MATCH 3 + 2 + 4 + 1; self_symbols; table lines; objcheck9 0 bad; bindings
  multi-check unchanged.
- Derived lines:
  - 77 of the agents' 78 proposed slot lines applied. All are PDB spellings, with no new multi-target (`DERIVED_TABLE_CHANGES_applied.tsv`).
    Two of them name slot targets with no landed row yet:
    - 0x009552C0 `?Update@CAIStateGroup_MazeShieldedChase@@UAEXXZ`;
    - 0x00970DF0 `?GetCoverThingList@CAIStateGroup_CreatureUseCoverBase@@...`.
    The tracker moves both None → agree_pdb; they were added to the expected moves.
  - Skipped (`DERIVED_skipped_coordinator.tsv`):
    - ApprenticeHero InitStateGroup, which conflicts with the made-up `?M@S@@QAEXHH@Z` at 0x00929E80 (queued);
    - the respell runs' `??_E` / `?v0N@` / row-local `??_7` lines.
- Tracker: exactly 10 moves.
  - 7 slot rows → agree_pdb.
  - 0x00902F71 split_unknown → split_fixable.
  - 0x009552C0 / 0x00970DF0 → agree_pdb.
- agree_pdb is now 34,083.

## Tier-1 count: 20 left
- Held, 1: 0x00900D9E MinionLeaveRegion. Its slot row 0x0091E4B0 still differs from HEAD in one register choice.
- Not attempted, 19:
  - MinionKidGroupTag, MinionReactToNoise, BirdFlyToFood, CreatureGoUnderground, PerformAction, MeleeCombatNearby2, WorkAtSchool / TellStory.
  - The 4 base-model rows.
  - The 4 class-unit rows.
  - 0x00EE9450, 0x00CD4A60, 0x009D8690.
- The blocker map is in AGENT_NOTES.md.
