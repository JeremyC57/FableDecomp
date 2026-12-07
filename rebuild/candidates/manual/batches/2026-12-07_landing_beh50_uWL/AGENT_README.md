# runs/uWL (agent BEH50, 2026-12-07): the three lightning ctors that defined a same-TU GetDef stand-in -- READY (independent)

3 rows, ACCEPT 3/3 strict headers + strict leaf (RELOCATION_MATCH + test PASS; logs/vland_s2.log, the final grade).

| address | was | now | name source |
|---|---|---|---|
| 0x008BC790 | ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z (spelling already PDB; row-local models + strong GetDef stand-in) | same spelling, shared headers | Ego_r 0x008F4D80 + FableWin 0x02A1D9B0 |
| 0x008BCA00 | ??0CCreatureAction_CastWillLightningSpell@@QAE@PAVCThingCreatureBase@@JJPAVCThing@@@Z | ??0CCreatureAction_CastWillLightningSpell@@QAE@AAVCThingCreatureBase@@JMAAVCThing@@@Z | Ego_r 0x008F5020 + FableWin 0x02A1E410 |
| 0x008BCBE0 | ??0CCreatureAction_ReleaseWillLightningSpell@@QAE@PAVCThingCreatureBase@@@Z | ??0CCreatureAction_ReleaseWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z | Ego_r 0x008F5210 + FableWin 0x02A1ED30 |

- The uLS form (row 0x008BC8C0): the shared template GetDef<T> with its body visible (FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY + SETDYNAMICCAST_REREAD).
  All three matched on the first grade. Each TU's pick-any ??$GetDef@VCSpecialAbilitiesLightningSpellDef@@... copy is pk_all EQ to 0x007A35D0 (evidence/pk_eq_lines.tsv).
- 0x008BC790 writes Level = 0 only (Secs untouched, as retail). 0x008BCA00 assigns PTarget through CIntelligentPointer.h's FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
  (the CastWillEnflameSpell 0x008BB500 form). 0x008BCBE0: action 145, "WILL_FINISH_LIGHTNING" (0x0127DF30), the def's EndHeroSound (+0x118 retail).
- Headers (add-only): CCreatureAction_CastWillLightningSpell.h new `_VM_CTORS` (the two other ctors in the VIRTUAL_MODEL class); CCreatureAction_ReleaseWillLightningSpell.h
  new `_VM_CTOR` (one moved plain assert pinned with FABLE_STATIC_ASSERT_AT(30,...)). hdrcheck2: default and every macro `=same`; includer proof 10/10 SAME.
- TABLE_CHANGES: 1 delete -- the made-up ?GetDef@CDefinitionManager@@QBE_NJPAV?$CDefPointer@VCSpecialAbilitiesLightningSpellDef@@@@@Z line (in no PDB set;
  only these three rows defined it, source grep). T3_PULL: nf306 (0x007A35D0, "port (same-TU body)", binder 0x008BC790): every binder of the stand-in is now
  on the template.
- pk_all NEQ=0 x3. vtgate2 GATE2 OK 3/3 (HEAD bindings and VTG_EXTRA). Relocation symbols (logs/relocs.txt): ??_7 (data), the bound GetDef<T> template,
  the def-lane CVectorMap LowerBound 0x0040F020 (as every GetTC row), GDefStringTable (data), ??_7CIntelligentPointer<CThing> (0x008BCA00).
- Callers (evidence/callers_scan.tsv): 0x008BCA00's landed caller 0x00956380 already binds the PDB spelling; the other sites (0x00955522, 0x007A2966) are in no
  compiled row; 0x008BC790 has no reference. wsweep: nothing missing (the one witnessed line is the deleted stand-in).
- Stock land_check pre: stops only at `holds: no claim line starts with 'BEH50'` (no claim exists yet). The no-claim copy (claim check skipped; T3PORT unset) PASS.
- EXPECTED_MOVES: 0x008BCA00 split_fixable -> agree_pdb, 0x008BCBE0 agree_unverified -> agree_pdb (0x008BC790 stays agree_pdb).
