# CLOTHING_SETTHING: CTCInventoryClothing::SetThingAsWearingSelectedClothes, self only

## Names
- 005b406d ?SetThingAsWearingSelectedClothes@CTCInventoryClothing@@AAEXAAVCThing@@@Z. Sources: Ego_r.pdb (private, CThing&); five landed callers and engine/CTCInventoryClothing.h line 139 declare it so.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 005b406d (draft, NOT compiled: /opt/fable_lane/sr/sheets/CLOTHING_SETTHING/src/005b406d.cpp): rename the local CTCInventoryClothing_Retail to class CTCInventoryClothing, make the member private, take the thing by reference. The map model of the row stays.

## Settled: do not decide again
- The row keeps its local class body: it had one at HEAD and gains nothing. The header form (_SELECT) needs _CALCULATE and _SCREEN and is not needed for the name.
- 005b413d is NOT edited here; if its wave 2 kit has not landed, the differing pick-any copy stays one gate line that B already carries.

## Read or inferred
- Read: source of the home, of the five right callers, the header.
- Inferred: nothing.

STATUS: READY
