# Landing BEH49 (2026-12-07): the rest of nf293's family, the twelve CCreatureAction `??_G` leads, TrollProjectileAttack and CastPhysicalShieldSpell

Landing order uWH, uFP, uTG, uGA, uTP, uPS, uLS (33 rows). T3 nf293's FAMILY UNIT line is closed.

| record | rows | kind |
|---|---|---|
| this (uWH) | Whisper IsValid 0x00908D80 / 0x00908D90 and `??_G` 0x008B4AE0 / 0x008B4B60 (`_INLINE_CTOR` in both sequence headers); T3 nf324 ×2 retired | port |
| `..._beh49_uFP` | WillForcePushLongRange's six slot selves 0x008B5370..0x008B53C0 and `??_G` 0x008B53D0 (new `_VIRTUAL_MODEL` / `_OVERRIDES` / `_INLINE_CTOR`); T3 nf324 ×6 retired | port |
| `..._beh49_uTG` | TrollAngryGroundPound PerformAction 0x008C63A0, ctor 0x00908000, `??_G` 0x00908480 (TrollWhackGroundBase `_PERFORMACTION_BODY`); T3 nf319 / nf322 / nF325 retired; 1 delete | port |
| `..._beh49_uGA` | the twelve CCreatureAction `??_G` leads (R48-3 copy-ctor form; 0x008BE070 found by the agent) | port |
| `..._beh49_uTP` | TrollProjectileAttack ctor 0x009080B0, caller 0x009079C0, Clone 0x009085B0, GetEffectName 0x00908140, `??_G` 0x009084A0 (`_CTOR` / `_ANIMNAME`); 1 replace, 1 delete | port |
| `..._beh49_uPS` | CastPhysicalShieldSpell ctor 0x008BB6F0 (`_OVERRIDES`) | port |
| `..._beh49_uLS` | CastWillLightningSpell ctor 0x008BC8C0 (`_VM_CTOR`); T3 nf293 retired (every member R48-1 listed is now ported) | port |

## Rulings
1. **R49-1, accepted:** uFP's new `_VIRTUAL_MODEL` reads DIFF in hdrcheck2 because it is the class's own new opt-in. The default and every
   pre-existing macro are `=same`.
2. **R49-2, accepted:** 0x00908460 TrollWhackGroundBase `??_G` uses the R48-3 copy-ctor form although that base's ctors are inline in
   retail. The row bytes match, and no symbol is invented; the helper only makes the compiler emit the `??_G`.
3. **R49-3, accepted:** uTP models TrollProjectileAttack's three alignment bytes as unnamed bit-fields inside its `_ANIMNAME` opt-in.
   Offsets and sizeof are unchanged. The FableWin implicit copy ctor, expanded in Clone 0x009085B0, then copies OverriddenAnim and AnimName
   and nothing between, as retail does. A named pad member would be copied and read DIFF. This is the pack(1) counterpart of the
   `_NATURAL_TAIL` form (landing beh45 ruling 2).
4. **R49-4, accepted:** uTG's in-class base PerformAction body is inferred, but its compiled pick-any copy is symeq EQ to retail
   0x008C6390 (`..._uTG/evidence/pk_eq_lines.tsv`). That is byte evidence, not a guess.

The agent's land_check copy had a T3PORT switch. Before `pre`, the coordinator retired the 12 T3 lines by exact content instead (nf324 ×8,
nf319 / nf322 / nF325, nf293), so the stock land_check passed.

## Coordinator checks
Every header change is add-only, with four moved asserts re-pinned with `_AT`. Header bases are unchanged since the agent's worktree.
land_check pre PASS x7; land 4 + 7 + 3 + 12 + 5 + 1 + 1, 0 held. pk 0 NEQ on all seven; uLS's GetDef copy is EQ to 0x007A35D0. Witness OK on
all seven.

Derived slot lines: 46. slotscreen skipped the 7 `??_E` CONFLICT lines; the other 36 were applied (`DERIVED_TABLE_CHANGES_applied.tsv`) with
no new multi-target symbol and no made-up spelling.

Tracker: exactly the 34 expected moves before and after the derived lines (`EXPECTED_MOVES_ALL_coordinator.tsv`):
- 28 rtti_identified to agree_pdb.
- 5 split_fixable to agree_pdb.
- 1 agree_unverified to agree_pdb.

agree_pdb is now 33,942.

## Open (`PRIORITY beh50`)
- BEH49's leads: `??_G` 0x008BDDC0, the GetDef stand-in definers 0x008BC790 / 0x008BCA00 / 0x008BCBE0, the allocator 0x008B6450.
- The 11 base-slot derived lines (landing beh48).
- 0x00525CD0, waiting on the def lane's mem_fun1_t / binder2nd / bind2nd opt-ins (`HEADER_REQUESTS.tsv`, routed to DEF42).
- The older queue lines.
- The scope-4 leads.
- The pool (57).
