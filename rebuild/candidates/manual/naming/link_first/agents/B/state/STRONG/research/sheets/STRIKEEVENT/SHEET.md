# STRIKEEVENT

## Names
- 00856780 ?IsValidStrikeEventName@?A0x...: Ego_r 00836640, FableWin 02822fc0 (anonymous namespace, hash per TU). Home right, not edited.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 00859a70: the stand-in ParseStrikeEventName (its own invented body calling StrikeEventNameHasFlag) is replaced by the real function in the anonymous namespace, with the landed body of 00856780

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none

## Settled, do not decide again
- The body has to be visible in the unit: retail's register use shows the compiler knew the reference arguments do not escape.
- 0085b720 already does the same and is not edited.
- Kit tables keep the hash of the compiled object, as respell_batch writes it.

STATUS: READY (00859a70 RELOCATION_MATCH, no differing copy, its copy of 00856780 equal to retail; gate and behaviour test not run)
