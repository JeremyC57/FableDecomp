# runs/uAC5 (agent BEH48, 2026-12-07): the MidAttackSide ctor 0x008B8200 to its PDB reference form -- READY (land_check needs T3PORT="008b8200:nf293"; no T3_PULL, see RULINGS_NEEDED 1)

1 row, ACCEPT 1/1 strict headers + strict leaf (RELOCATION_MATCH + HEAD's registered test PASS).

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x008B8200 | ??0CCreatureAction_MidAttackSide@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z | ??0CCreatureAction_MidAttackSide@@QAE@AAVCThingCreatureBase@@0@Z | Ego_r 0x008F0F80 + FableWin 0x029FE250 | RELOCATION_MATCH PASS |

- engine/CCreatureAction_MidAttackSide.h has only the `_PROTOTYPE` polymorphic class, which declares no overrides, so an out-of-line ctor would emit a
  vftable with the base's slots 11 / 12. The new add-only `_OVERRIDES` opt-in declares the class's two retail overrides inside that class (decls only):
  Clone 0x008B8940 and Initialise 0x008B6AD0, Ego_r + FableWin. Every other slot, slot 0 apart, equals the CCombatActionBase vftable (tools/vtcmp.py).
  vtgate2 GATE2 OK (81 slots; slot 0 `??_E` bytes EQ to the made-up `??_G` self 0x008B8760, a lead). hdrcheck2 every macro `=same`; includer proof 3/3 SAME.
- TABLE_CHANGES none: the only caller 0x009062A0 already binds the PDB spelling (uON4). pk_all NEQ=0; wsweep nothing missing.
- land_check pre (no-claim) PASS with T3PORT="008b8200:nf293". nf293's FAMILY UNIT line is keyed here (landing beh47 ruling 3). The family is not closed
  (HELD.tsv: 0x00908000 / 0x008C63A0, 0x008BC8C0, three sequence `??_G` rows), so the line is not pulled; RULINGS_NEEDED 1 proposes re-keying it to
  0x008BC8C0.
- EXPECTED_MOVES: 0x008B8200 split_fixable -> agree_pdb.
