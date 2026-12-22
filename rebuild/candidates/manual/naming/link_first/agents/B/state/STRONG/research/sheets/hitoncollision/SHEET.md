# hitoncollision

## Name
- 007f9330 CDefClassBase::GetSubDef<CAnimatingObjectDef>: right and pick-any at HEAD (Ego_r + FableWin). No edit.

## Row to edit (symbols, recipe and opt-ins: rows.tsv)
- 007f90b0 CTCAnimatingObject::PlayAnimation: drafts/007f90b0.cpp = SR9's graded recipe plus one line, `#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27`. The stand-in GetSubDef_007f9330 and the local models go. Self unchanged; its nine binders need nothing.

## Settled: do not decide again
- Why the extra line: without it the object holds a 31-byte copy of ??_GCAnimFilterBase (home 0041cce4) that differs from the home. It equals only 00834cd0, which is now ??_GCAnimFilterAnyGroup. The switch exists in the shared header. The compare.tsv line "BYTES DIFFER" is the recipe WITHOUT the line; with it the copy must equal 0041cce4.
- 007f8c20: IDENTICAL copy of the home, no edit.
- The binding ?GetSubDef_007f9330@CThingBaseDef@@... goes (no user left).

## Read or inferred
- Read: recipe object, HEAD objects, retail bytes, header switch. Inferred: that the size switch does not change the row's own body.

STATUS: READY TO TRY (compile drafts/007f90b0.cpp and compare its ??_GCAnimFilterBase with 0041cce4)
