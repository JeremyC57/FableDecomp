# Landing DEF45 (2026-12-07): the CTCInventoryStats methods (sv), CTCInventory::Copy (ic), `vector<CCategory>::_M_clear` (mc), `allocator<CItem>::allocate` (al); sd held

sv, ic, mc and al land (9 rows). DEF45's sd (`~CTCInventoryStats` 0x005CD2FE + 0x004518E1) is held (R45-1); its README and table are in `held_sd/`.

| record | rows | kind |
|---|---|---|
| this (sv) | CTCInventoryStats OnItemSelected 0x005D8797, Copy 0x005CDC1C, OpenInventory 0x005CCF86 (full ports on the shared headers); FrameUpdate 0x005CDCCB and ConstructScreen 0x005CD074 (narrow: strict verdict lines identical to HEAD's); NHeroInformationScreens::CBase::Copy 0x0066E7A6, from the placeholder `?Hook@T@@` | port |
| `..._def45_ic` | CTCInventory::Copy 0x00583A6D (port); deletes one of the two stale `?Copy@CTCInventoryBase@@` lines at 0x005BFB96 | port |
| `..._def45_mc` | `vector<CCategory>::_M_clear` 0x005C2C42 (port); deletes the made-up `AutoTinyFinishRead` binder | port |
| `..._def45_al` | `allocator<CItem>::allocate` 0x005C0436, respelt to the spelling the table already binds there | respell |

## Rulings
1. **R45-1, sd held (R41-1 as applied to vg at landing def41):** respelling 0x004518E1, the `map<unsigned long,long>` tree destructor, turns
   pick-any copies of it into NEQ copies at the new table address. They sit in four CVertexGroupBlock-family objects (0x00A96DA0 /
   0x00AD9F10 / 0x00AD94F0 / 0x00ADD020) and are NOADDR at HEAD. Those objects already read NEQ on this tree's `clear` / `_M_erase`, but the
   respell still adds a NEQ copy to each, so their TUs are fixed first (`PRIORITY def46`, BRIEF_DEF46 scope 1).
   - R45-2 (retire nf303 line 709 and nf334 line 2454 with sd) and R45-4 (the 0x01254ADC vftable line beside ctor 0x005CD2A6's made-up line) wait
     with sd.
2. **R45-3, 0x005F3DC6 held:** porting CTCInventoryAbilities::Copy binds 0x005F9BB2. That address is an identical-code-folded body whose self is
   `??4CTavernTableDef@@`, so two names meet at one address. DEF46 lists every PDB name and landed binder there; the coordinator then rules
   which single name it carries.
3. **F45-1 (process):** the agent simulated vtmi with a patched copy (`gen/vtmi45.py`) for sd's proposed table lines. That is evidence only; the
   stock vtmi.py on a sandbox after-table also gave GATE2 OK. Gates use the stock tools.

## Coordinator checks
No header changed. land_check pre PASS x4; land 6 + 1 + 1 + 1, 0 held. pk OK on all four; sv's 6 NEQ debt lines are each identical to HEAD's
copy. Witness OK on all four.

Derived lines:
- The witness derived two leaf adds: the PDB `Copy` spellings onto 0x005BFB96 (CTCInventoryBase, the target's landed self since landing def40;
  sv and ic derived the same line) and onto 0x0066E7A6. Both were applied (`DERIVED_TABLE_CHANGES_applied.tsv`).
- sv's two slot lines bind the made-up `?v00@CActionParam@NUISystem@@`, one of them a CONFLICT. Neither was applied
  (`DERIVED_skipped_madeup_or_conflict.tsv`).

Tracker: exactly the 8 expected moves without sd (`EXPECTED_MOVES_ALL_coordinator.tsv`). agree_pdb is now 34,029; agree_std is 5,535.

## Open (`PRIORITY def46`)
- The four CVertexGroupBlock TUs, then sd.
- 0x005BF77D (nf303 line 851; CDefPointer release form).
- R45-3 evidence.
- DEF45's NAME_FIXES.
- The narrow 0x005CDCCB / 0x005CD074 full header ports.
- F42-1 / F42-2.
- nf308.
- Campaign runs 4-5.
- 0x0062A180 + the CWorld rows.
- 0x0057A28B.
