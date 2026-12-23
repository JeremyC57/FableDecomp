# K6_GUILDSEAL SetGuildSealRecallPos (0049c9b0): READY, 1 rows; graded and tested 2026-12-23 (SR24)

READY TO BUILD after K_SCANINCL (SR29), which rewrites 004a3740; no common row. 0049c9b0 is `CWorld::SetGuildSealRecallPos(const C3DVector&)` (Ego_r.pdb and FableWin.pdb). The landed row 004a3740 (CWorld::UpdateRegionLoad) defines it in its own unit, as retail does (expanded at one site, called at 0x004A45E7), byte for byte equal. So 0049c9b0 becomes an include row (option S) of 004a3740, and the wrong name CTCCoopSpirit_ApplyMovementVector goes.

Closes by OPEN.tsv: 0049c9b0 (1).

## Rows (1)

- 0049c9b0 `<plans>/src_K6_GUILDSEAL/0049c9b0.cpp`: MATCH; test PASS (text unchanged); self becomes `?SetGuildSealRecallPos@CWorld@@QAEXABVC3DVector@@@Z`
  - the "Plan phase 3" line describes the local class CTCCoopSpirit, which goes with the row's own text.

Lines table: `<plans>/K6_GUILDSEAL_lines.tsv` (1 self, 1 option_s, 1 source, 1 test, 1 kind, 1 move).

## Names that stay open after this kit

None.

## Checks

- lmpre: 0 new models, OK. selpick: 0 STOP, 0 LOOK.
- No newly emitted copy (nk): the object of an include row is the object of 004a3740, which is in the link today. The class-table note of vtpre (??_7CBaseIntelligentPointer) belongs to that object at HEAD as well.
- The coordinator's step for an include row: 0049c9b0 has no object of its own any more; its line in link_order.txt goes.
- The test text is unchanged.
