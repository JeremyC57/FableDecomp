# runs/uLS (agent BEH49, 2026-12-07): the CastWillLightningSpell ctor 0x008BC8C0, the last open member of nf293's family -- READY (lands LAST of uWH / uFP / uTG / uLS)

1 row, ACCEPT 1/1 strict headers + strict leaf (RELOCATION_MATCH + test PASS).

| address | was | now | name source | grade |
|---|---|---|---|---|
| 0x008BC8C0 | ??0CCreatureAction_CastWillLightningSpell@@QAE@PAVCThingCreatureBase@@JJ@Z (pointer form, row-local models + a strong same-TU GetDef stand-in) | ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@JM@Z | Ego_r 0x008F4EC0 + FableWin 0x02A1DF90 | RELOCATION_MATCH PASS |

- Header engine/CCreatureAction_CastWillLightningSpell.h (add-only): new `_VM_CTOR` in the `_VIRTUAL_MODEL` class (the uON4 `_CTOR` sits in the `_MAZE` class, which
  lacks Initialise), so the row emits the full vftable 0x0127DB2C (BEH48's CastWillEnflameSpell `_VM_CTORS` form). hdrcheck2 every macro `=same`; includer
  proof 5/5 SAME.
- GetDef: the shared template `CDefinitionManager::GetDef<T>` with its body visible (FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY, noinline, +
  FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD), exactly as the landed witness 0x008548B0. Retail's TU saw that body: with a declaration-only GetDef VC7.1
  re-reads def.Object after every later call (DIFF: no `push ebx`); with the body visible it keeps it in ebx as retail does. The TU's pick-any
  ??$GetDef@VCSpecialAbilitiesLightningSpellDef@@... copy is EQ to 0x007A35D0 (pk_all EQ=8 NEQ=0).
- InitSound (+0x110 retail, engine/CSpecialAbilitiesLightningSpellDef.h) goes to PlayAttachedCriteria through the inline CDefString -> CCharString conversion
  (expanded to GDefStringTable.GetString); the sound player through the shared CThing::GetTC<CTCSoundPlayer> (FABLE_RETAIL_CTHING_GETTC_EXPANDED).
- vtgate2 GATE2 OK (no made-up slot self except ??_G slot 0, which passes on bytes). Relocation symbols: bound callees, ??_7 / GDefStringTable (data), the
  CVectorMap LowerBound 0x0040F020 (def lane, as in every GetTC row).
- T3: nf293's FAMILY UNIT line (keyed here since R48-1) is in T3_PULL.tsv: with uWH, uFP, uTG and this run every member listed by R48-1 is ported.
  land_check pre (no-claim) PASS with T3PORT="008bc8c0:nf293". Land this run last of the four.
- Callers: one call site, 0x00909174 in 0x00909140 (WillLightning OnCreate), whose row already binds the PDB spelling. No table line changes: the made-up
  ?GetDef@CDefinitionManager@@QBE_NJPAV?$CDefPointer@VCSpecialAbilitiesLightningSpellDef@@@@@Z line is witnessed by 0x008BC790 (which, like 0x008BCA00 and
  0x008BCBE0, still defines its own stand-in copy: a lead, NOTES). wsweep: nothing missing. EXPECTED_MOVES: 0x008BC8C0 split_fixable -> agree_pdb.
