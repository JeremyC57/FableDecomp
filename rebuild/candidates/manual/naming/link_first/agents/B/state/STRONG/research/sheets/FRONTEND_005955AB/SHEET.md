# FRONTEND_005955AB: DoPressStart calls GetProfileNames under the wrong access (OPEN_1 finding 5)
Problem: 00599d5c has a strong stand-in ?GetProfileNames@CFrontEndManager@NUISystem@@QAEX... with a made-up body (g_standInProfileScan). Retail calls 005955ab.

## Name
- 005955ab ?GetProfileNames@CFrontEndManager@NUISystem@@IAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z, protected in both PDBs. The home has it already.

## The wait is over
- BUILD_NOTES: "waits for 0040f2c0 -> pick-any". At 2b874258f3 the row 0040f2c0 is an explicit instantiation under its real name (pick-any) and has no open claim. The comparison of its other landed definers was not seen by me: run the step 6b pre-check.

## Rows to edit (one kit, five rows)
- 00599d5c owner: SR6 recipe in src/ (bytes match, the stand-in is gone).
- 005955ab thin row of it. SR13 found the recipe's copy IDENTICAL to the home. That makes the home pick-any, as rule 3 wants, and avoids a helper that would need access to a protected member.
- 00596cce 00597006 00599e3f emit a copy that differs (525 v 558 bytes): they must get the owner's copy. All three have `#pragma optimize("y", off)` and lack FABLE_STLP_OUTOFLINE_UNINIT_COPY and FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY, which the recipe has. Try dropping the pragma, then adding UNINIT_COPY, then both. 00597006 also has RELEASEDATA_NOINLINE instead of DECL_ONLY.

## Check first
- SR6's note says that the recipe's copy of 00412330 (_M_insert_overflow of the vector) differs from its home; the ruling names 0040f2c0. Compare both before building.

## Claims and conflicts
- 00599d5c 005955ab 00596cce 00597006: none active, claim them. 00599e3f is claimed by B for another kit: extend.
- RETYPE_1 adds an off-by-default opt-in to engine/CFrontEndManager.h (SetMainMenuDefName). No overlap in the text; land in either order.

## Read or inferred
- Read: all sources, SR6 and SR13 tables, header body, present state of 0040f2c0. Inferred: which of the differing defines makes the 525 bytes.

STATUS: READY TO TRY (compile 00599d5c, then the three definers; if 00412330 still differs, WAITS for that home)
