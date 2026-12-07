# runs/uSG (agent BEH50, 2026-12-07): CastPhysicalShieldSpell `??_G` 0x008BDDC0 on the R48-3 copy-ctor form -- READY (independent)

1 row, ACCEPT strict headers + strict leaf (RELOCATION_MATCH + test PASS; logs/vland_s3.log).

- Was the made-up free ?CCreatureAction_CastPhysicalShieldSpell_scalar_deleting_destructor@@YIPAXPAVCCreatureAction_CastPhysicalShieldSpell@@HI@Z; now
  ??_GCCreatureAction_CastPhysicalShieldSpell@@UAEPAXI@Z (FableWin 0x02A18890, one PDB, used as proven). Slot 0 of vftable 0x0127BDCC.
- uGA form (genGA.py): an unnamed-namespace helper `return new C(source);`. The Clone row 0x008BE400 models the class locally, so the define block is the shared-header
  ctor row 0x008BB6F0's (uPS, `_CTOR` + `_OVERRIDES` + `_RTTI_DECLS`). No header edited.
- Unlike uGA's classes, this copy constructor has a retail address: the helper calls the implicit copy ctor out of line, and the TU's pick-any
  ??0CCreatureAction_CastPhysicalShieldSpell@@QAE@ABV0@@Z is pk_all EQ to 0x008BE430 (evidence/pk_eq_lines.tsv). pk_all EQ=1 NEQ=0 (NOADDR = the helper).
- vtgate2 GATE2 OK. Relocation symbols: ~CCombatActionBase (bound), ??3. vland WARN STANDIN_LEAF (catalog `scalar_deleting_destructor') as on every uGA row.
- Callers: vftable slot 0 only. No table line binds the old self. Stock pre: claim hold only; no-claim PASS. EXPECTED_MOVES: rtti_identified -> agree_pdb.
