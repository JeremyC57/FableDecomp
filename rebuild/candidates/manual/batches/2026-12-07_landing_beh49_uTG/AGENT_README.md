# runs/uTG (agent BEH49, 2026-12-07): TrollAngryGroundPound PerformAction 0x008C63A0 + its ctor 0x00908000 (nf293 family) + its `??_G` 0x00908480 -- READY (independent)

3 rows, ACCEPT 3/3 strict headers + strict leaf (RELOCATION_MATCH + test PASS).

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x008C63A0 | ?PerformAction@CCreatureAction_TrollAngryGroundPound_Methods@@QAEXXZ (row-local `_Methods` struct) | ?PerformAction@CCreatureAction_TrollAngryGroundPound@@UAEXXZ | Ego_r 0x008FEC00 + FableWin 0x02A28380 | RELOCATION_MATCH PASS |
| 0x00908000 | ??0CCreatureAction_TrollAngryGroundPound@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z (pointer form) | ??0CCreatureAction_TrollAngryGroundPound@@QAE@AAVCThingCreatureBase@@0@Z | FableWin 0x02B41510 (one PDB) | RELOCATION_MATCH PASS |
| 0x00908480 | ?CCreatureAction_TrollAngryGroundPound_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_TrollAngryGroundPound@@HI@Z (made-up free self) | ??_GCCreatureAction_TrollAngryGroundPound@@UAEPAXI@Z | Ego_d carved (one PDB) | RELOCATION_MATCH PASS |

- The +0x1C8 member (HELD reason in BEH48): the CThingAICreature bitfield byte, Ego_r.pdb +0x1F8 (PerformingVillageTaskFlag, AISuspended, HasInformation,
  WanderWithInformation, WaveWithInformation, ContinueAIWithInformation, **ImmuneToAttack** = bit 6 = 0x40, EnableCreatureAutoPlacing), retail +0x1C8 in
  engine/CThingAICreature.h. The write is FableWin ?SetAsImmuneToAttack@CThingAICreature@@QAEX_N@Z (inline, 0x02845660; the existing
  FABLE_RETAIL_CTHINGAICREATURE_IMMUNETOATTACK opt-in, as row 0x00924C70). Body: `CCreatureAction_TrollWhackGroundBase::PerformAction();
  static_cast<CThingAICreature*>(PCreature.Get())->SetAsImmuneToAttack(true);`.
- Retail inlines the base PerformAction (0x008C6390 = `jmp WhackGround`; WhackGround is private, so the derived `call 0x008C61C0` is the expanded base call).
  New add-only opt-in on engine/CCreatureAction_TrollWhackGroundBase.h: `_PERFORMACTION_BODY` gives the in-class body `{ WhackGround(); }` (`#ifdef`/`#else`
  around the existing declaration line, which stays the default). Only 0x008C63A0 opts in.
- The ctor uses the uAC2 form (TrollTunnel 0x00908160): `_VIRTUAL_MODEL` + uON4's `_CTOR`, through the landed `_INLINE_CTOR` of the base. Its vftable slot 3 is
  PerformAction (this run): vtgate2 BAD on that slot against HEAD (logs/vtgate2.txt), OK 3/3 with VTG_EXTRA (logs/vtgate2_extra.txt). Slot 0 (??_G 0x00908480,
  still a made-up self) passes on bytes (??_G bytes EQ).
- 0x00908480 is one of the twelve R48-3 `??_G` leads (uGA's form: unnamed-namespace helper `new C(source)` through the implicit copy ctor, the Clone row
  0x00908750's define block). It is in this run because its vftable's slot 3 is the PerformAction ported here (vtgate2 VTG_EXTRA).
- TABLE_CHANGES (1 delete): `?DoBase@CCreatureAction_TrollAngryGroundPound_Methods@@QAEXXZ` -> 0x008C61C0, a made-up member emitted only by 0x008C63A0 (source
  grep). The ported row calls ?WhackGround@CCreatureAction_TrollWhackGroundBase@@AAEXXZ (bound). wsweep: nothing missing.
- T3: 0x008C63A0 is keyed by nf319 / nf322 / nF325 (`port`): T3_PULL.tsv holds the three exact lines. land_check pre (no-claim) PASS with
  T3PORT="008c63a0:nf319 008c63a0:nf322 008c63a0:nF325". nf293 (keyed at 0x008BC8C0) is pulled by the run that lands 0x008BC8C0 (see the landing order).
- hdrcheck2: default and every macro `=same`; includer proof 23/23 SAME. pk_all NEQ=0 x3; 0x008C63A0's one EQ is the in-class base body's pick-any copy ?PerformAction@CCreatureAction_TrollWhackGroundBase@@UAEXXZ, EQ to 0x008C6390 (5 bytes, evidence/pk_eq_lines.tsv). Relocation symbols: bound callees and ??_7 only.
- Callers: 0x00908000 has one call site (0x00907968 in 0x00907930 TrollOpeningGroundPound::OnCreate), whose row already binds the PDB spelling (the
  split_fixable witness); 0x008C63A0 is vftable-only. EXPECTED_MOVES: 0x008C63A0 rtti_identified -> agree_pdb; 0x00908000 and 0x008C61C0 (WhackGround,
  freed of the DoBase binder) split_fixable -> agree_pdb; 0x00908480 rtti_identified -> agree_pdb.
