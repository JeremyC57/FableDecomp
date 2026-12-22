# HDR_STLSTRING_1
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 00569e30 (speed, 225 bytes): `protected: void __thiscall std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char>>, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char>>>>::_M_insert_overflow(std::basic...`. Sources: STLport form, callers only (no PDB); 5 landed binders. 
- 00567560 (speed, 101 bytes): `public: __thiscall std::vector<char, std::allocator<char>>::vector<char, std::allocator<char>>(unsigned int, char const &, std::allocator<char> const &)`. Sources: STLport form, callers only (no PDB); 3 landed binders. claimed; recipe exists (p9_b6/k22)
- 00567240 (speed, 91 bytes): `std::_List_iterator<CTCHeroOnlineScoreboard::CClanMember, std::_Nonconst_traits<CTCHeroOnlineScoreboard::CClanMember>> __fastcall std::__find<std::_List_iterator<CTCHeroOnlineScoreboard::CClanMember, std::_Nonconst_traits<CTCHe...`. Sources: STLport form, callers only (no PDB); 1 landed binders. std::__find over list<CTCHeroOnlineScoreboard::CClanMember>: input-iterator form, fable_algorithm.h 387-392; no declaration-only switch
## Rows: 12 at most to edit (11 certain, 1 only if the compare differs, 0 mode mismatch)
- certain: 00560bb0 00567240 00567560 00567a40 00569e30 0056a2d0 0083fc00 0083fce0 008400b0 00840740 00840b60
- compare first, likely no edit: 00563920
- measured equal, NO edit: 0055f090 0055f140
- switches used: FABLE_RETAIL_STLP_VECTOR_FILL_OUTOFLINE (stlport/fable_containers.h); FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 00560bb0 00567560 0083fc00 0083fce0 008400b0 00840740 00840b60
- also named in a kit or older sheet: 00560bb0 (LHSTRING SCOREBOARD STLSTRING_HELPERS), 00569e30 (STLSTRING_HELPERS), 0083fc00 (STLSTRING_HELPERS), 0083fce0 (LHNETWORKLIB LHSTRING LHSTRING_U STLSTRING_HELPERS), 008400b0 (LHNETWORKLIB LHSTRING STLSTRING_HELPERS), 00840740 (LHNETWORKLIB LHSTRING LHSTRING_U STLSTRING_HELPERS), 00840b60 (LHNETWORKLIB LHSTRING LHSTRING_U STLSTRING_HELPERS)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 3 homes and the edited binders)
