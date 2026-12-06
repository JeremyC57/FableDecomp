# runs/rsV (agent BEH14): three CThing vftable slot owners ported onto engine/CThing.h (BEH13 ruling 1, slots 3 / 18 / 36)
- 0x004CD1A0 slot 3 ?SerialiseGameState@CThing@@UAE_NAAVCPersistContext@@@Z (was QAE_NH stand-in), 0x004C7470 slot 18
  ?ValidateThing@CThing@@UBE_NAAVCCharString@@@Z (was QAE_NJ), 0x004C7540 slot 36
  ?DrawPreparePrimitivesForRendering@CThing@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z (was QAE_NPAUCRenderContext): Ego_r + FableWin spellings.
- Ports (R522-7): each row-local CThing / CTCBase / CTCDriverBase / pair model is gone; the rows include engine/CThing.h with the existing
  FABLE_RETAIL_CTHING_ORIGINAL_VTABLE (+ _TCDRIVER for 0x004C7540), engine/CTCBase.h (+ existing _SERIALISE for IsToBeRemoved) and
  engine/CTCDriverBase.h. No header change (no HEADERS/ in this run). New tests link the row object (qualified non-virtual calls).
- Gates: vland --recheck-landed strict headers + strict leaf: 3 x MATCH PASS, 0 WARN (logs/vland_new_strict.log). pk_all (PK_new.tsv): 0 NEQ;
  NOADDR = gained inline helper COMDATs (CVectorMap begin/end, CTCBase::IsToBeRemoved, CThing::HasTCDriver / GetTCDriver; no retail home,
  unreferenced: a note). No relocations in any of the three objects; no ??_7 emitted (vtgate2 GATE2 OK). No reloc_bindings line names any
  old spelling (no binder; TABLE: none).
- Tracker (trksim over rsV + rsL): exactly EXPECTED_MOVES.tsv (3 x agree_unverified -> agree_pdb).
- land_check pre: screen / holds (no T3, lock or claim) / results / stale + HEAD grade: PASS through every stage but the claim test
  (tools/land_check_noclaim.py; the real call stops at "no claim line starts with 'BEH14'").
Independent of every other run.
- Includers: none (grep of rebuild/src and rebuild/tests); recheck.py reads `// Leaf:` anywhere (re.M).
