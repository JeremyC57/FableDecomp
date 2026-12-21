# LF21_DPREL_1: A CDefPointer release body in the localisation unit takes CDefPointer<const CUILocaleGraphicsDef>::Release (best evidence, same-compiland neighbours) and leaves the ?Release@CIVCP stand-in

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_DPREL_1.tsv`, `logs/edits.patch`). Built at 56dee04e95. Gated at 56dee04e95: `KIT_LF21_DPREL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (1).** 0x00415830 `?Release@?$CDefPointer@$$CBVCUILocaleGraphicsDef@NUISystem@@@@QAEXXZ` (was `?Release@CIVCP@@QAEXXZ`).

**Headers.** none. Explicit instantiation of engine/CDefPointer.h Release (the landed 0x0048AD60 form).

**Source.** GEN3 AGENT_ROWS CDefPointer::Release row; main 2026-12-21: 0x00415830 stays with LF21 (its sandwich T has no Release home), named if both neighbours prove the same compiland, as a descriptive name (layout predictor). The other three CDefPointer::Release rows went to GEN3 (GEN_B03).
**Catalog.** RELABEL.tsv moves the catalog label _global::CIVCountedPointer_Release_00415830 to the new name (tracker catalog_standin otherwise).
**Rows.** MATCH (try at HEAD), no NEQ copy.
**Home changes:** none. **Header changes:** none.

**Link items cleared (1).** group 1 collision definer removed: ?Release@CIVCP@@QAEXXZ loses 0x00415830.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (1).** 00415830 standin -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: A CDefPointer release body in the localisation unit takes CDefPointer<const CUILocaleGraphicsDef>::Release (best evidence, same-compiland neighbours) and leaves the ?Release@CIVCP stand-in, 1 rows, 1 tracker moves (LF3 kit LF21_DPREL_1)`
- Body: `The localisation unit's def-pointer release helper takes the CDefPointer Release name for the UI locale graphics def instead of a shared made-up stand-in. Built at 56dee04e95: 1 tracker moves expected (EXPECTED_MOVES.tsv).`
