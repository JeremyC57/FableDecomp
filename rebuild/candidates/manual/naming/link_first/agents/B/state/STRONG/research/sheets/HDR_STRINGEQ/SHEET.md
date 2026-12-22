# HDR_STRINGEQ
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 004115a0 (speed, 88 bytes): `public: bool __thiscall CBasicString<char>::operator==(char const *) const`. Sources: Ego_r/FableWin; 146 landed binders. Self right. 
## What the copies are (macro read in every row that emits one)
- Need no edit: rows with FABLE_RETAIL_CBASICSTRING_COMPARE_BODY + _TEXT_EQ_NOINLINE_COMPARE_ZERO or _TEXT_EQ_COMPARE_ZERO in speed code, and rows on the default (declaration only). All measured ones of these are equal.
- Need FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY (with _COMPARE_BODY, size pragma below the include of fable_string.h): size binders 00648820, 0064a9c8 (replaces its _NOINLINE_COMPARE_ZERO), and the size definers 00580194 (22 v 88), 005c2118, 005a94bd, 00cbf9de.
- Own models in size code: 0065a075 (binder), 00463334, 00475026, 0047550f: take the class from fable_string.h with the same switch, or bracket the own operator with optimize("ty", on) .. ("s", on).
- Not in this sheet: 005a04f7 005ac10e 005a4cdd 005a5b31 (HDR_UITREE), 00cbfb7d (PLACEMENT_2), 00507c30 (HDR_VECRESIZE, no edit for this name).
- 004fe630 is edited HERE for 00516180 too (sheet HDR_MISC): own ReadVar model, declare it only.
- 44 quest rows with _TEXT_EQ_INLINE emit the `? false : true` body (inferred 76 v 88 bytes, fable_string.h 293 note). Compare ONE (00d13580). If it differs it is a follow-up list of 44 rows, not this kit.
## Rows: 35 at most to edit (11 certain, 24 only if the compare differs, 0 mode mismatch)
- certain: 00463334 00475026 0047550f 004fe630 00580194 005a94bd 00648820 0064a9c8 0065a075 006d41f0 00cbf9de
- compare first, likely no edit: 004112a0 00419880 004afe20 004caa00 004fdcb0 00678760 006a5d90 007d2cc0 00837570 00837e40 0083c2d0 0083d990 00870e00 00870fc0 00871290 009acee0 009ae7c0 009af1e0 009bb110 009bc120 009e81e0 009e84d0 009e8c10 00aad650
- measured equal, NO edit: 004a0d90 00501d30 006238a0 00677970 006c9490 007c0ad0 008315c0
- switches used: FABLE_RETAIL_CBASICSTRING_TEXT_EQ_OWNER_BODY (fable_string.h). Define before the first include of that header.
- edited elsewhere: 00507c30 in HDR_VECRESIZE, 005a04f7 in HDR_UITREE, 005a4cdd in HDR_UITREE, 005a5b31 in HDR_UITREE, 005ac10e in HDR_UITREE, 005c2118 in HDR_COUNTED, 00cbfb7d in PLACEMENT_2
- have a claim line, ask first: 00580194 005a04f7 009acee0
- also named in a kit or older sheet: 00463334 (mfind_string), 00580194 (booltraits), 0064a9c8 (UNIT_0066bc10 mfind_string)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the edited rows; no home changes)
