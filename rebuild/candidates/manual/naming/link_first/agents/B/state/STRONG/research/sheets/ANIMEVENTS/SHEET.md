# ANIMEVENTS

## Names
- 006fcf90 std::vector<std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > >::resize(unsigned int, const T&): right at HEAD, no edit.
- 006fd170 the same vector's resize(unsigned int). Sources: its one callee is 006fcf90 with a default element built in place; SR6's shared-header recompile emits exactly this body (RELOCATION_MATCH). No landed row binds the present name.
- 0099a300 CBaseClassNonCopyable::~CBaseClassNonCopyable (MAE): right at HEAD, no edit; it is in this sheet only because the recipe of 006f9f90 touched its name.

## Rows to edit (symbols, recipe path and opt-ins: rows.tsv)
- 006f9f90 (draft, NOT compiled: /opt/fable_lane/sr/sheets/ANIMEVENTS/src/006f9f90.cpp): use the draft in src/: the graded recipe without the line FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY, so that the CDiskFileWin32 local is destroyed through ~CBaseClassNonCopyable, the name HEAD binds. The recipe as graded binds 0099a300 as ??1CAFile@@UAE@XZ, a step back.
- 006fd170 (recipe that graded: /opt/fable_lane/sr/SR6/recipes/006fd170.cpp): use SR6's graded recipe. The label CThingPropertyDialog::SetAsAttachingWithMode is propagated and wrong. [no claim line yet: claim it]

## Settled: do not decide again
- Order for 006f9f90: try the draft; run step5.sh. If it stops on the new ??1CAFile copy, go back to the graded recipe (DECL_ONLY) and say in the README that 0099a300 is then bound as ??1CAFile@@UAE@XZ in this row, as in the 16 landed rows that use the opt-in. Both forms link: 48 rows define ??1CAFile.
- Do not touch the 61 other wrong binders of 0099a300 here.

## Read or inferred
- Read: HEAD source, recipes, engine/CAFile.h lines 73-78 (why the opt-in exists), sources of 006fa4e0, both indexes.
- Inferred: that the draft still matches without the opt-in (006fa4e0 is built that way).

STATUS: READY TO TRY (compile 006f9f90 from src/, then step5.sh)
