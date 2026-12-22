# TREE_ITER_NE
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 0041c830 (speed, 22 bytes): `public: bool __thiscall std::_Rb_tree_base_iterator::operator!=(std::_Rb_tree_base_iterator const &) const`. Sources: STLport form, callers only (no PDB); 2 landed binders. std::_Rb_tree_base_iterator::operator!= (fable_map.h 264), an ordinary class member. Self change WAITS: 19 other size rows emit an 18 or 21 byte copy (compare.tsv, DIFFERENT)
## What this is
- Size rows emit an 18 or 21 byte copy of std::_Rb_tree_base_iterator::operator!= (fable_map.h 264); retail's is 22 bytes, speed code. The member belongs to no template. Trial M (PLACEMENT_1) worked: one move per row, the size pragma below the last #include. The same move repairs the list iterator members 0041c7a0 and 0041c7c0.
- 0057df85 is compiled (src/0057df85.cpp): leaf RELOCATION_MATCH, 22 bytes. Its GetPFirstLeafThing copy (005800d6, 72 bytes, referenced by the leaf) differs before and after: that is another name's work.
- 62 speed rows are measured equal: no edit. 65 more size rows are not measured (compare.tsv): most are the same case, so expect a second sheet.
- 005a9cbe 005aaf28 005ad571 005c90fc 00599e3f also stand in other sheets (map operator[], front end): one edit per row.
## Rows: 13 at most to edit (13 certain, 0 only if the compare differs, 0 mode mismatch)
- certain: 00490be0 0057df85 0058578b 0058807d 00595cc1 00599e3f 005c4f42 005d8561 005d8978 005eeff2 005f1b10 005f519f 0064a639
- switches used: none. Define before the first include of that header.
- edited elsewhere: 0041e6d3 in PLACEMENT_2, 005a9cbe in HDR_MAPINDEX_2, 005aaf28 in HDR_MAPINDEX_2, 005ad571 in HDR_MAPINDEX_2, 005b76d1 in HDR_SIZE_VECDTOR, 005b8743 in HDR_SIZE_VECDTOR, 005c90fc in HDR_MAPINDEX_2, 00cbfb7d in PLACEMENT_2
- have a claim line, ask first: 0041e6d3 0058578b 005a9cbe 005aaf28 005ad571 005b76d1 005b8743 005c90fc 005d8978
- also named in a kit or older sheet: 00490be0 (mfind_string), 0058578b (mfind_string), 0058807d (GETSUBDEF_CABILITYDEF_007f4d50), 00595cc1 (mfind_string), 005d8978 (GROUPRANGE), 005eeff2 (ABILITY), 005f1b10 (ABILITY GETSUBDEF_CABILITYDEF_007f4d50), 005f519f (ABILITY), 0064a639 (mfind_string)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (one move per row, 0057df85 already compiled: compile the edited rows; no home changes)
