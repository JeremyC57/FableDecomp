# NFB27 notes (2026-12-09, naming lane, account A; base wt_BEH69 = main 1778ef2e76)

Runs (all in runs/<run>, each with README.md, tables, evidence/):
- **u2a** (18 rows, closed, handed back): ??0CSalSwBaseVoice 0x00C5B1A0 and its forced closure (2D ctor 0x00C3F760, CSalSwVoice ctor / ??_G thin rows,
  3D ctor 0x00C555E0, CSalSwFilter / CSalSwBuffer / CSalIIRFilter ctors, factories calls-only). T3_PULL nf370, nf334.
- **u2b** (5 rows, closed, handed back, stacks on u2a): ??_E / implicit ??1 of CSalSw2DVoice, MixReverbInput, ProcessReverbMixMono / Multichannel.
- **oal** (9 rows, stacks on nothing but lands after u2a by the coordinator's order): ??0CSalOpenALVoice 0x00C72600, ??_G 0x00C72910, implicit ??1 0x00C564B0,
  four calls-only ports (derived ctors 0x00C564C0 / 0x00C56810, factories 0x00C56860 / 0x00C56CD0 + funclets). Header engine/CSalOpenALVoice.h add-only
  (R-NFB27-1): FABLE_RETAIL_CSALOPENALVOICE_CTOR, FABLE_RETAIL_CSALOPENALVOICE_SLOT_OVERRIDES. T3_PULL nf285.

What I learnt (inferred unless a run README says verified):
- The GameCODA voice classes' forwarder destructors are implicit: a declared destructor stores the class vftable first, retail's do not. Under /EHsc
  the implicit destructor is emitted out of line and ??_G calls it; without /EHsc ??_G inlines it (wrong relocation target). So such TUs need /EHsc
  in the catalog even when the function has no EH frame.
- Thin rows (compiler-generated members) take bytes from the parent TU by #include "../src/compiled/<landed path of parent>"; the include path is the
  parent's LANDED file name, which keeps its old stand-in name (e.g. C3DAnimationUtil_C3DAnimationUtil_00c72600.cpp) until the coordinator renames.
- CSalOpenALVoice.h with FABLE_RETAIL_..._CALCPARAMS_PASS31 does not compile in a bare TU (CSalOpenAL.h wants more macros); my SLOT_OVERRIDES opt-in
  declares PlayQueue only when B's two PASS31 macros are not both defined, so B's rows preprocess identically (ppid 6 same).
- pk on any TU using the inline CCodaObjectBase operator delete shows ??3CCodaObjectBase ADDR_CONFLICT(EQ) at 0x00C33100: that is scope 3's F-NFB24-7.
- Tools: tools/pkrun_wt.sh = pkrun against the worktree tables (the main checkout's reloc_bindings.tsv had conflict markers at 10:19 UTC).

Open items: FLAGS.tsv, HELD.tsv, DEBT.tsv, RULINGS_NEEDED.tsv. Resume steps: stage/README.md.
