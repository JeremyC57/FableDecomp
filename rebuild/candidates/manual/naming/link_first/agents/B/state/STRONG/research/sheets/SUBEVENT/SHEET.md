# SUBEVENT: IsSubEventName (libpk bank processor) with AddEvent and AddSubEvent

## Names
- 00c2ecd0 ?IsSubEventName@@YI_NABVCString@@@Z. libpk: no PDB, SDK or string names it. DESCRIPTIVE: both callers route sub-events on it (CBankProcessor::AddEvent / AddSubEvent), and it returns bool in al. "Animation" in the landed name is wrong.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00c2e960 (recipe: /opt/fable_lane/sr/SR12/recipes/00c2e960.cpp): owner of all three bodies. Its text is the landed row plus AddEvent and the helper in the form of the home (literal first in strncmp, dllimport).
- 00c2e8d0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBEVENT/src/00c2e8d0.cpp): thin row on 00c2e960.
- 00c2ecd0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/SUBEVENT/src/00c2ecd0.cpp): thin row on 00c2e960; new self.

## Settled: do not decide again
- The names of 00c2e8d0 and 00c2e960 stay.
- LIBPK_BANKRECORDS lists 00c2e960 as a binder only (no edit): no conflict.

## Read or inferred
- SR12 compiled the unit: all three match. The only NEQ lines are unwind stubs of the siblings (01213c2c 01213c3e 01213c46).
- The owner keeps the row-local CBankProcessor of the two landed rows, joined (one member declaration more). If the gate counts that as wider, take libpk/CBankProcessor.h with FABLE_RETAIL_CBANKPROCESSOR_ADDEVENTTRIGGER and a new opt-in that declares AddEvent and AddSubEvent.

STATUS: READY TO TRY (recipe matches; only the two thin texts are new). All three rows are claimed.
