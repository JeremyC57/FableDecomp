# FIRSTTHING_0056D050

## Names
- 0056d050 CThingSearchTools::GetPFirstThing<CThingFilter_HasScriptName,CThing>: Ego_r 005a0ff0, FableWin 01f8be70; home right and pick-any, not edited. Four byte twins (006d3fb0 00783020 007e6ec0 00910740) are separated by the called filter 006a7e30.

## Rows to edit (rows.tsv has symbols, recipe path and opt-ins)
- 00963640: binds the template name through the shared CThingSearchTools.h; no new differing copy
- 0097b900: as 00963640
- 00921630: binds the template name (declaration only); no copy emitted
- 0056be00: ported to the shared headers; its copy of 0056d050 becomes pick-any and IDENTICAL (34 v 99 bytes at HEAD). Gains three differing pick-any copies: 004855a3 (47 v 39), 00485d25 (41 v 11), 00485aa7 (58 v 30): three `pick-any debt` lines, homes stand earlier in catalog order

## Header edits (from SR14/recipes/headers.patch; take only these files)
- none

## Settled, do not decide again
- The three copies of 0056be00 were accepted for this row in the first research round; landed 00621720 emits the same three.
- 0096a7a0 and 0096c2e0 keep a row-local stand-in body (34 v 99 bytes) under the right name. Landed debt, unchanged by this kit.

STATUS: READY (all four RELOCATION_MATCH by full.py; gate and behaviour tests not run). 0056be00 can be left out if its debt lines are refused; the other three do not depend on it.
