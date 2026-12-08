# Landing nfb14_round (2026-12-08): 0x005CC530 GFRoundFloatNear (B's acctB_b12b19 line 14469)

Agent NFB14 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB14.md`), coordinator account A. Agent README: AGENT_README.md.

## Row (1 respelt)
- Self `?RoundToDecimalPlaces@@YIMJM@Z` (made up) -> `?GFRoundFloatNear@@YIMMJ@Z`.
  - The name is in FableWin.pdb only (0x021BC850; one PDB, used as proven).
  - It has the same body as retail 0x005CC530. B's 0x00B1BC80 emits a copy EQ to it.
- The row now writes the GFPackFloat.h body out of line. Strict goes LEAF_MISMATCH -> RELOCATION_MATCH, and the test passes.
- Relabel: `_global GFRoundFloatNear`. No binders and no table changes.

## Landing
- Lander: 1 landed, 0 held. Multi-target lines: 21 -> 21.
- Tracker: exactly 1 move (0x005CC530 agree_unverified -> agree_pdb).
- pk: no NEQ.
