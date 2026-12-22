# GETSUBDEF_CCREATURENAVIGATIONDEF
(One sheet for the three research groups _006cd890, _009195d0 and _0092c070: same home.)

## Name
- 006cd2f0 CDefClassBase::GetSubDef<CCreatureNavigationDef>: right and pick-any at HEAD (Ego_r + FableWin). No edit.

## Rows to edit (symbols, recipes and opt-ins: rows.tsv)
- 009195d0, 0092c070: SR8's recipes. The local out-pointer models go. These two are independent of the rest and can land in any kit.
- 006cd890 CGroundNavigatorExternalInterface constructor: SR8's recipe. The self takes a reference (AAV, both PDBs); the static list 013d2834 takes the spelling 00a47d80 already uses, so its binding line exists.
- 006cd7b0 CGroundNavigatorExternalInterface::GetPNavigatorObstacles (joins the kit; claim it): strong -> pick-any with drafts/006cd7b0.cpp (`inline` plus a qualified call; the address of a virtual member would give a thunk). Reason: the recipe of 006cd890 holds a pick-any copy, equal to retail.

## Settled: do not decide again
- The screen's HOLD on 004df532 is not a blocker: the 31-byte ??_GCNavigatorExternalInterface copy in 006cd890 is the same at HEAD, nothing calls it, and the kit does not make it worse. List it in the README.
- 006cc6b0 binds the home wrongly, but it is a row of B_GETDEF_1. Do not edit it here.
- 01224320 (the static initializer) and 006ce670 name the list with a local type; 006cdd50 has its own old models. Follow-ups, not in this kit.
- Fallback if the draft of 006cd7b0 does not grade: land 009195d0 and 0092c070 alone.

## Read or inferred
- Read: recipe objects, HEAD objects, retail bytes, bindings, Ego_d list for AgentLists (protected there; the landed spelling is public). Inferred: that the reference helper emits the 64-byte copy.

STATUS: READY (009195d0, 0092c070); READY TO TRY (006cd890 with drafts/006cd7b0.cpp)
