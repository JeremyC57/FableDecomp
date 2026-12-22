# HDR_TREE
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
**CORRECTION 2026-12-22 12:20 (main, read from retail): the tree of 0046ece7, 0046ec57, 0046ebe4, 004759ad is map<CCharString, EGameAction>, NOT long (CPlayerGuiDef::GameActionValues +0x940; TransferMap<EGameAction, CCharString>). 0046ece7, 0046ec57 and 0046ebe4 move to B_SH_RANGEHOMES_1; 004759ad is released to A (NE3_SELF_1). Ignore the long spellings below for these rows.**
## Names
- 004507a1 (size, 45 bytes): `private: void __thiscall std::_Rb_tree<unsigned long, std::pair<unsigned long const, long>, std::_Select1st<std::pair<unsigned long const, long>>, std::less<unsigned long>, std::allocator<std::pair<unsigned long const, long>>>:...`. Sources: STLport form, callers only (no PDB); 5 landed binders. Self right. 
- 00451b07 (size, 23 bytes): `public: __thiscall std::_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EWeaponClass>, std::allocator<EWeaponClass>>::~_Rb_tree<EWeaponClass, EWeaponClass, std::_Identity<EWeaponClass>, std::less<EW...`. Sources: STLport form, callers only (no PDB); 1 landed binders. ~_Rb_tree, not ~set (ruling main, rule of sheet LISTDTOR): the clear + free code is the tree's destructor, `~set() {}` is empty and expands. Read: 00465c54, built from the shared set / tree headers, references ~_Rb_tree (and the tree constructor 00451add); 00453e1a names ~set only through its own local model of std::set (line 15). 00453e1a: replace that model by stlport/fable_map.h set<EWeaponClass> with FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY, so that the call goes to ~_Rb_tree
- 0046ece7 (size, 46 bytes): `protected: std::_Rb_tree_node<std::pair<CCharString const, long>> * __thiscall std::_Rb_tree<CCharString, std::pair<CCharString const, long>, std::_Select1st<std::pair<CCharString const, long>>, std::less<CCharString>, std::all...`. Sources: STLport form, callers only (no PDB); 1 landed binders. _Rb_tree<CCharString, pair<const CCharString,long>>::_M_create_node: no declaration-only switch; 004759ad emits a differing size copy
- 005f8c1f (size, 34 bytes): `protected: std::_Rb_tree_node<std::pair<CTCInventoryAbilities::EUISpellCategory const, NUISystem::CComponent *>> * __thiscall std::_Rb_tree<CTCInventoryAbilities::EUISpellCategory, std::pair<CTCInventoryAbilities::EUISpellCateg...`. Sources: STLport form, callers only (no PDB); 1 landed binders. _Rb_tree<CTCInventoryAbilities::EUISpellCategory, ..>::_M_create_node: the self is made of Unproven placeholder types; 348-line home
- 00cd2b1c (size, 92 bytes): `private: std::_Rb_tree_node<std::pair<CCharString const, EScriptActiveStatus>> * __thiscall std::_Rb_tree<CCharString, std::pair<CCharString const, EScriptActiveStatus>, std::_Select1st<std::pair<CCharString const, EScriptActiv...`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
## Rows: 18 at most to edit (12 certain, 5 only if the compare differs, 1 mode mismatch)
- certain: 00451b07 00453e1a 0046ec57 0046ece7 004759ad 005f8c1f 00ad90c0 00ad9b20 00adc190 00adc250 00adc4e0 00cd2b1c
- compare first, likely no edit: 00451046 00465c54 005f915d 00a90ae0 00cbf9cf
- mode mismatch, edit: 00a96da0
- measured equal, NO edit: 00ad94f0
- switches used: FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (stlport/fable_map.h); FABLE_RETAIL_STLP_TREE_MFIND_DECL (stlport/fable_map.h). Define before the first include of that header.
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (compile the 4 homes and the edited binders)
