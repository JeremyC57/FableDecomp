# GROWTH: three vector growth members: name or letter only
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 005e31f0 ?_M_insert_overflow@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@IAEXPAU?$pair@KVCAnimationEntry@@@2@ABU32@ABU__false_type@2@I_N@Z. Name already bound by landed 005E32F0 (read). ANIMENTRY names it as its "second unit": do it here, once.
- 0075bb00 protected: void __thiscall std::vector<class C3DVector, class std::allocator<class C3DVector>>::_M_fill_insert(class C3DVector *, unsigned int, class C3DVector const &). Name already bound by landed 0075C040, its only landed caller; 0067EF00 has the same letter (read).
- 00ad4d10 ?_M_insert_overflow@?$vector@VCOptimisedEdge@QuadricOptimiserInternals@@V?$allocator@VCOptimisedEdge@QuadricOptimiserInternals@@@std@@@std@@IAEXPAVCOptimisedEdge@QuadricOptimiserInternals@@ABV34@ABU__. Name already bound by 00AD5CE0, its only caller (read).
## Rows to edit (3; symbols, drafts and opt-ins: rows.tsv)
- 005e31f0 (home): replace namespace Row005e31f0 by std with the class texts of landed 005E32F0 (its callers' model): vector<pair<unsigned long, CAnimationEntry> > with allocator, _M_insert_overflow protected; the body keeps its bool-as-tag trick only if the shared text `__false_type()` does not give the bytes. Shared-header route: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE + FABLE_STLP_OUTOFLINE_UNINIT_COPY + FABLE_STLP_OUTOFLINE_UNINIT_FILL_N + FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL with engine/CAnimationEntry.h
- 0075bb00 (home): letter only: `protected:` before _M_fill_insert (explicit instantiation of a protected member is legal)
- 00ad4d10 (home): letter only: `protected:` before _M_insert_overflow
## Settled, do not decide again
- Letter I (protected) for _M_insert_overflow is STLport's; the binders already say it. compare.tsv lists the other definers of the old letter.
- 0086CC50 (same kind) is in SORT_SKELMORPH.
## Read or inferred, other groups
- Read: sources and bindings.
- HDR_QUADRIC and VECOVF_* do not edit 00AD4D10.

STATUS: READY TO TRY (compile 005E31F0; the two letter rows are name-only)
