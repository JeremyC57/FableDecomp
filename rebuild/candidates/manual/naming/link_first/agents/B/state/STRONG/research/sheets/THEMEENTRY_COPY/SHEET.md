# THEMEENTRY_COPY: std::__uninitialized_copy<const CEnvironmentThemePriorityStackEntry*>

## Names
- 006b6710 ??$__uninitialized_copy@PBVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@@std@@YIPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PBV12@0PAV12@ABU__false_type@0@@Z. Sources: STLport 4.6 vector copy constructor (it passes const pointers) and its only caller, landed 006b6840, which binds this name.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 006b6710 (draft, NOT compiled: /opt/fable_lane/sr/sheets/THEMEENTRY_COPY/src/006b6710.cpp): instantiate with const source pointers and move __false_type into std; new self.

## Settled: do not decide again
- Build this row once: THEMESTACK (SR19) edits 006b6710 to the same name in its own kit. Take this sheet only if it goes before THEMESTACK; then drop the row there.
- Only the caller 006b6840 calls the address. 006b6840 itself has three stand-in binders (sheet THEMESTACK, SR19): nothing here.

## Read or inferred
- Read: both sources and all binders.
- Inferred: nothing.

STATUS: READY
