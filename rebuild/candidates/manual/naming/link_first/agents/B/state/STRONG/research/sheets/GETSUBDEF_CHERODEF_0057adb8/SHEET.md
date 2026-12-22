# GETSUBDEF_CHERODEF_0057adb8

## Name
- 00580034 CDefClassBase::GetSubDef<CHeroDef>: right and pick-any at HEAD (Ego_r + FableWin). No edit.

## Row to edit (symbols, recipe and opt-ins: rows.tsv)
- 0057adb8: SR8's recipe. The stand-in GetSubDef(CHeroDefPointer*) and the local models go, shared headers come. The self ?ResetTrainingStatus@CTCHeroStats_Retail@@QAEXXZ becomes ?ResetTrainingStatus@CTCHeroStats@@QAEXXZ (Ego_r + FableWin). Its callers 0057d1a4 and 00899680 already bind the new spelling: no edit there.

## Settled: do not decide again
- The recipe object's copies of 00580034, 0048550c and 00485033 are IDENTICAL to the homes. Its copy of 0057f875 has the retail bytes and that home is pick-any by its source; compare it once the home is compiled.
- The binding ?GetSubDef@CDefClassBase@@QBE_NPAUCHeroDefPointer@@@Z goes (no user left).
- Other rows that model CTCHeroStats_Retail are not in this kit: none of them binds this function.

## Read or inferred
- All read (recipe object, HEAD objects, bindings, PDB lists).

STATUS: READY
