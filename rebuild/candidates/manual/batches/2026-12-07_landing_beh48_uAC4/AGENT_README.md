# runs/uAC4 (agent BEH48, 2026-12-07): the two CastWillEnflameSpell ctors to their PDB reference forms -- READY (independent)

2 rows, ACCEPT 2/2 strict headers + strict leaf, first attempt (RELOCATION_MATCH + HEAD's registered tests PASS; tests print `ADDR "_TEST PASS"`).

| address | was (pointer form) | now | name source | grade |
|---|---|---|---|---|
| 0x008BB450 | ??0CCreatureAction_CastWillEnflameSpell@@QAE@PAVCThingCreatureBase@@J@Z | ??0CCreatureAction_CastWillEnflameSpell@@QAE@AAVCThingCreatureBase@@J@Z | Ego_r 0x008F3990 + FableWin 0x02A16EB0 | RELOCATION_MATCH PASS |
| 0x008BB500 | ??0CCreatureAction_CastWillEnflameSpell@@QAE@PAVCThingCreatureBase@@PAVCThing@@_NJ@Z | ??0CCreatureAction_CastWillEnflameSpell@@QAE@AAVCThingCreatureBase@@PAVCThing@@_NJ@Z | Ego_r 0x008F3A40 + FableWin 0x02A17110 | RELOCATION_MATCH PASS |

- Both are on engine/CCreatureAction_CastWillEnflameSpell.h. The `_CLASS` branch declares both ctors but only two of the class's six overrides, so
  an out-of-line ctor there would emit a wrong vftable. The rows use the generated VIRTUAL_MODEL class instead, with a new declaration-only
  `_VM_CTORS` opt-in (the same two ctors). The moved asserts are pinned (AT 65 / 66 / 67).
- The base target pointer (CCombatActionBase::PTarget +0xA8) is assigned from a converting CIntelligentPointer<CThing> temporary through
  CIntelligentPointer.h's FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN (GetPItem then SetPItem). This is the same source shape as HEAD's row-local model.
- hdrcheck2 1 CHANGED, every macro `=same`; includer proof 6/6 SAME. vtgate2 GATE2 OK 2/2 (vftable 0x0127B9DC, 81 slots; slot 0 `??_E` bytes EQ to
  the made-up `??_G` self 0x008BDD60, a lead); pk_all NEQ=0.
- TABLE_CHANGES: none. Object census of every retail caller (evidence/census_callers.tsv): 0x008C2A80 / 0x009091D0 / 0x0072C790 reference only
  the PDB forms. land_check pre (no-claim) PASS.
- EXPECTED_MOVES: both split_fixable -> agree_pdb.
- Not here: 0x008BC8C0 CastWillLightningSpell (JJ -> JM, 320 bytes), held (HELD.tsv).
