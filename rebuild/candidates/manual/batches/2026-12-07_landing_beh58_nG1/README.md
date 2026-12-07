# Landing BEH58 (2026-12-07): 7 new tier-1 rows, with the slot and ctor respells they need

Six runs land: 7 new tier-1 rows, plus the respells of 1 slot row and 4 ctors that those rows depend on. **30 tier-1 rows are left** (37 at the
start of BEH58).

| record | rows | kind |
|---|---|---|
| `..._rG1` | 0x0090CB80 slot 5 `IsStillValid` respelt from the made-up UAE form to the PDB `?IsStillValid@CAIStateGroup_MinionGossip@@MBE_NXZ` (Ego_r + FableWin). Row-local const / protected / `mutable` out-pointers (R57-3 narrow). Deletes the unreproduced made-up `?GetPItem@CBaseIntelligentPointer@@QBEPAVCThing@@XZ` line. T3 access4 retired; nf317 / nf321 pulled for the land and restored unchanged (they ask for the shared-header port) | respell |
| this (nG1) | 0x008FEE09 CAIStateGroup_MinionGossip::Alloc, 0x008FEE49 CAIStateGroup_BanditGossip::Alloc (landing beh39 pP form). Add-only R1 implicit-ctor opt-ins in their headers (includer proof 13 / 13) | new x2 |
| `..._rM4` | Ctors respelt from `CThing*` to the PDB `CThing&`: 0x008D81F0 ScorpionKingTailPlunge, 0x007437C0 DragonFlying, 0x00743BE0 IceTrollGroundSmashIcicleAssault. Also the landed caller 0x00743990 DragonStrafeBurninate (its base-ctor model and its self) | respell |
| `..._nM4` | 0x0073A250 ScorpionKingTailPlunge::Alloc, 0x00743CC0 DragonFlying::Alloc, 0x00743F90 IceTroll::Alloc. Add-only `FABLE_RETAIL_ICICLE_ASSAULT_ALLOC_DECLS` (includer proof 5 / 5) | new x3 |
| `..._nM5` / `_nM6` | 0x00742430 CModeNull::Alloc and 0x007427B0 CModeBlock::Alloc, on the landed CModeBasic::Alloc form, with `??_7CModeNull@NCreatureMode@@6B@` (0x01267588) and `??_7CModeBlock@NCreatureMode@@6B@` (0x01267C3C) bound (ruling 3) | new x2 |

## Rulings
1. **R58-1, accepted (Option S, R48-1 / R57-1):** the inline CAIStateGroup Allocs fail a VC7.1 link against their class's landed ctor rows
   0x008FD3C7 / 0x008FD3F8.
   - FableWin puts all of them in one compiland, ai_brain_tables.obj.
   - HEAD's StandStill pair 0x00900460 / 0x008FDE1B fails the same way.
2. **R58-2, accepted (the R47-2 form):** T3 access4 is retired by exact content. nf317 / nf321 were pulled for the land and restored
   byte-identical in the same commit (the queue diff shows only the retired line).
3. **R58-3, accepted:** a census over every compiled source finds no landed object defining `??_7CModeNull` or `??_7CModeBlock` (3 and 28 objects
   checked). Binding the two vftables therefore cannot turn a landed copy NEQ (R41-1).

## Coordinator checks
- Header bases unchanged since the agent's worktree; the opt-ins are add-only plus pinned static asserts.
- rG1 / rM4 (land_check):
  - pre PASS; land 1 + 4, 0 held.
  - pk OK. rM4's two NEQ copies, `??1CModeDragonFlyingBase` / `??1CModeDragonFlying`, are identical at HEAD.
  - Witness OK: 0 / 0 and 5 / 5.
- New rows (R56-2 recipe): `vland --land` strict RELOCATION_MATCH 2 + 3 + 1 + 1; self_symbols lines; table lines (vland had already written
  them); objcheck9 0 bad; bindings multi-check unchanged from HEAD.
- Derived lines:
  - 20 applied (`DERIVED_TABLE_CHANGES_applied.tsv`): the agent's proposed slot lines for MinionGossip / BanditGossip / CModeNull / CModeBlock.
    All are PDB spellings, with no new multi-target.
  - Skipped (`DERIVED_skipped_coordinator.tsv`):
    - MinionGossip OnReplace, which conflicts with the made-up `@BaseGroupOnReplace@4` at 0x0090CA60 (queued);
    - rM4's 6 `?v00@` lines.
- Tracker: exactly the 7 expected moves.
  - 0x0090CB80, 0x008D81F0, 0x007437C0 and 0x00743BE0 → agree_pdb.
  - The two vftables 0x01267588 / 0x01267C3C → agree_pdb.
  - 0x00743990 split_unknown → split_fixable: its caller 0x00743D10 still binds a made-up spelling (queued).
- agree_pdb is now 34,072.

## Tier-1 count: 30 left
- Held, 1: 0x0073A2E0 JackOfBladesFlash. It needs a class-unit respell of its second caller 0x008C0C00 and SetTarget 0x008D7320 (queued).
- Not attempted, 29:
  - **23 CAIStateGroup rows.**
    - 19 are blocked by vftable slot rows. Those slot rows, cheapest first:
      - access, const or parameter only: 0x0094C850, 0x0092B3E0, 0x00953FE0, and the pair 0x0093D720 + 0x008FF9A0;
      - long → bool: 0x009429C0;
      - stand-in class or free function → member: the rest;
      - not yet read: 0x009552C0, 0x00970DF0.
    - 4 are blocked by base models or NF532-4: 0x00902180, 0x00902D95, 0x00902C83, 0x009032BC.
  - **3 class-unit respells:** 0x00742710, 0x00744250, 0x00744160.
  - **The rest:** 0x00EE9450 (R57-2), 0x00CD4A60, 0x009D8690 (R56-4).
