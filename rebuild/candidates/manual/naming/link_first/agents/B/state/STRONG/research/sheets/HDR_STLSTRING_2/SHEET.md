# HDR_STLSTRING_2
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00567d00 (speed, 90 bytes): `private: void __thiscall std::basic_string<char, std::char_traits<char>, std::allocator<char>>::_M_range_initialize<char *>(char *, char *, std::forward_iterator_tag const &)`. Sources: STLport form, callers only (no PDB); 21 landed binders. basic_string<char>::_M_range_initialize<char*>: the self has it public (QAE), callers private (AAE). Declaration-only branch: fable_string.h (stlport) line 402. Claimed
- 005693b0 (speed, 151 bytes): `public: std::basic_string<char, std::char_traits<char>, std::allocator<char>> & __thiscall std::basic_string<char, std::char_traits<char>, std::allocator<char>>::assign(char const *, char const *)`. Sources: STLport form, callers only (no PDB); 14 landed binders. Self right. self already right. The copy differs where the row uses the allocator char_traits spelling or a wrong `assign` model
## Rows: 15 at most to edit (14 certain, 1 only if the compare differs, 0 mode mismatch)
- certain: 0055f710 00567d00 00569690 00569c50 007748e0 0083f5c0 0083f600 0083f650 0083f980 00840f50 00841e90 00841ee0 008f99a0 0090aec0
- compare first, likely no edit: 00841c50
- measured equal, NO edit: 0055f090 0055f140 00560920 00560bb0 00560d00 00563480 00569330 0083ee10 0083fc00 0083fce0 008400b0 00840740 00840b60 00841b70
- switches used: none. Define before the first include of that header.
- edited elsewhere: 00569e30 in HDR_STLSTRING_1, 0056a2d0 in HDR_STLSTRING_1, 0083fce0 in HDR_STLSTRING_1, 008400b0 in HDR_STLSTRING_1, 00840740 in HDR_STLSTRING_1
- have a claim line, ask first: 0055f710 00567d00 005693b0 00569690 007748e0 0083f5c0 0083f600 0083f650 0083f980 0083fce0 008400b0 00840740 00841c50 00841ee0 008f99a0
- also named in a kit or older sheet: 0055f710 (LHSTRING SCOREBOARD), 00567d00 (STLSTRING_HELPERS), 00569690 (STLSTRING_HELPERS), 007748e0 (B_CTRAITS_V_1 LHNETWORKLIB STLSTRING_HELPERS), 0083f650 (LHNETWORKLIB LHSTRING LHSTRING_U STLSTRING_HELPERS), 00841c50 (STLSTRING_HELPERS), 00841ee0 (STLSTRING_HELPERS), 008f99a0 (LHSTRING STLSTRING_HELPERS)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 1 homes and the edited binders)
NOTE from main, 2026-12-22: 008f99a0 is rebuilt as the owner of LSOCKET_UNIT; this kit goes after LSOCKET_UNIT and keeps its text.
