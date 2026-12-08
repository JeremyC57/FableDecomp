# T1B5 batch b2: 0x00EC29F0 NScript::CV_RandomPopulationSimScript::HighDetailPopulationSim (1849 B)
1 row, RELOCATION_MATCH + test PASS, strict headers + strict leaf, oracle `T1B5_b2`. Independent of b1 and every run.

- Form: out-of-class member through a shared-header declaration opt-in (RT1B-1), on the landed siblings' header
  `engine/NScript_CV_RandomPopulationSimScript.h` (0x00EC3270 / 0x00EC32F0 use it).
- Header: new add-only opt-in `FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_HIGHDETAIL` declaring HighDetailPopulationSim (0x00EC29F0),
  ChooseRandomVillagerFromDefs (0x00EC3130), ChooseRandomGuardFromDefs (0x00EC3230): Ego_r 0x00F32510 / 0x00F30450 / 0x00F30570 and
  FableWin 0x03A82200 / 0x03A83930 / 0x03A83B10. hdrcheck2: default=same, BANDITDEFS=same (HEADERS_TOUCHED.txt; header copy here).
- Frame devices (both measured, in the row comment):
  - ~CTimer as a visible `__declspec(noinline) inline` body (GOTCHAS 2026-11-24; landed 0x00E11670 uses the noinline form): VC7.1 keeps
    TimerIndex in ebp and homes the timer above the vectors as retail does, and still calls ~CTimer (COMDAT EQ 0x00CD4470).
    Declared-only: 1851 v 1849. The ctor / GetTime / operator= are expanded through pDSTGame as in landed 0x00D91E00.
  - `FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE` (existing opt-in; 36 landed users): retail calls ~vector<CScriptThing> 0x008AC970 at all
    four sites; expanded: 2530 B.
- Pick-any: EQ 4, NEQ 0, NOADDR 12 (logs/pk_all_00ec29f0.tsv, logs/pickany_vs_retail.txt): ??0CTimer 0x00CD4450, ??1CTimer 0x00CD4470,
  vector<CScriptThing>::operator[] 0x00CD1FB1, vector copy ctor 0x008AC5A0.
- relsym (logs/RELSYM.txt): every relocation bound except four callees, all landed rows whose self symbol is the exact Ego_r + FableWin
  spelling: TABLE_CHANGES.tsv adds GetCurrentPopulationLevel 0x00EC3270, ChooseRandomVillagerFromDefs 0x00EC3130,
  ChooseRandomGuardFromDefs 0x00EC3230, ChooseRandomBanditFromDefs 0x00EC32F0 (witness 0x00EC29F0; none already in reloc_bindings).
  Self already bound (witness Main 0x00EC1910).
- Inferred: none beyond the PDB-named members; the five marker / script-name strings are retail's.

## Regrade 2026-12-08 (after review)
- CTimer::operator= and GetTime are now plain `inline` (FABLE_FORCEINLINE dropped): cmp.sh EQ 1849 both ways, so the forceinline was
  not needed; strict vland regraded: 00ec29f0 RELOCATION_MATCH PASS; pk_all EQ 4 / NEQ 0 / NOADDR 12; pickany_vs_retail EQ 4 / NEQ 0.
- TABLE_CHANGES.tsv: the four adds are the bindings this row's leaf needs; `vland --land` may write the same lines itself, so the
  coordinator should drop any that are already present after landing (no duplicates in reloc_bindings.tsv).
