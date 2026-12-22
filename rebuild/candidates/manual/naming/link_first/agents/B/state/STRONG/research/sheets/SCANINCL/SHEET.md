# SCANINCL
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 0048bc40 (speed, 36 bytes): `public: bool __thiscall CThing::IsIncludedInThingScans(void) const`. Sources: Ego_r/FableWin; 4 landed binders. CThing::IsIncludedInThingScans; the 36-byte text is CThing.h line 391 (FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE), not the default line 393 (27 bytes). Self change WAITS: 29 other rows emit a differing copy (compare.tsv); see SCANINCL
## What this is
- 29 landed rows emit a copy of CThing::IsIncludedInThingScans that is not the 36-byte body of 0048bc40. Until they are equal or gone, 0048bc40 cannot take its PDB name. PLACEMENT_1 repairs 0065f744 and does not need this sheet.
- 27 v 36 bytes, shared header (004a3740 00603000 00606300 006992a0 00725b70 008dcb60): they lack FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE. All 16 equal rows define it (read). Add it: one line per row. The leaf may change where the row expands the test: grade it.
- 27 bytes, own model: 005064c0. 33 bytes, own model with a byte test (`StateBits`, `nf = ~f`): the other 21 or so. Both take the text `IncludeInThingScans && Activated && IsAlive() && !InLimbo` over one-bit members with `IsAlive() { return !Dead; }`, better engine/CThing.h with the opt-in. Leaf risk: the byte text was written to match the leaf; if the leaf breaks, hand the row back (a second member name for the byte text is an invented name).
- 25 bytes: 00659800 is size code: opt-in plus the size pragma below the includes (trial M).
- FABLE_RETAIL_CTHING_SCANINCLUSION_OUTOFLINE (declaration only) only for a row whose own code calls 0048bc40.
- Last step, when all copies are equal: 0048bc40 takes its PDB name in the same kit as the last of them.
- Rows 004a3740, 00518850 are also in HDR_SEARCH: that sheet goes first. Twenty rows are also in sheet THINGSEARCH_00617780: land that one first, then compare again; it may settle many of these.
## Rows: 26 at most to edit (26 certain, 0 only if the compare differs, 0 mode mismatch)
- certain: 004acd70 004ad780 004ad810 004baa50 005064c0 0052b270 00606300 00617860 00617970 006186f0 00618790 00659800 006992a0 006ae830 00725b70 008ac5d0 008adba0 008adc30 008dcb60 009107b0 00935040 00936070 00936950 00943830 009650c0 00965e80
- switches used: FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE (engine/CThing.h). Define before the first include of that header.
- edited elsewhere: 004a3740 in HDR_SEARCH, 00518850 in HDR_SEARCH, 00603000 in HDR_SEARCH, 0065f744 in PLACEMENT_1
- have a claim line, ask first: 004a3740 004acd70 004ad780 004baa50 005064c0 00603000 00606300 00617860 00617970 006186f0 00618790 0065f744 006992a0 006ae830 008ac5d0 008adba0 008adc30 009107b0 00935040 00936070 00936950 00943830 009650c0 00965e80
- also named in a kit or older sheet: 004acd70 (THINGSEARCH_00617780 THINGSEARCH_LISTS), 004ad780 (B_STRONG_5 THINGSEARCH_00617780), 004baa50 (GETALLTHINGS_004BAA50), 005064c0 (THINGSEARCH_LISTS), 0052b270 (AICREATUREVEC), 00606300 (B_STRONG_2 THINGSEARCH_00617780), 00617860 (B_STRONG_33 THINGSEARCH_00617780), 00617970 (B_STRONG_2 THINGSEARCH_00617780), 006186f0 (AICREATUREVEC THINGSEARCH_00617780), 00618790 (AICREATUREVEC), 006992a0 (THINGSEARCH_LISTS), 008ac5d0 (THINGSEARCH_LISTS), 008adba0 (B_STRONG_3), 008adc30 (B_STRONG_3), 008dcb60 (AICREATUREVEC), 00935040 (THINGSEARCH_00617780), 00936070 (B_STRONG_33), 00936950 (B_STRONG_33), 00943830 (B_STRONG_33), 009650c0 (B_STRONG_5 THINGSEARCH_00617780), 00965e80 (B_STRONG_33 THINGSEARCH_00617780)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (after HDR_SEARCH; add the opt-in to the 4 shared-header rows first: compile the edited rows; no home changes)
