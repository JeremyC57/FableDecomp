# PLACEMENT_1
(SR13, reading only: nothing compiled by me. "measured" = objects already on disk against retail, relocations masked. Drafts are NOT compiled.)
## Names
- 0043e1c0 (speed, 53 bytes): `public: __thiscall CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>::~CCountedPointer<NPlayerGui::CDrawQuestInfo::CQuestInfoElement>(void)`. Sources: FableWin; 2 landed binders. 
- 0048bc40 (speed, 36 bytes): `public: bool __thiscall CThing::IsIncludedInThingScans(void) const`. Sources: Ego_r/FableWin; 4 landed binders. CThing::IsIncludedInThingScans; the 36-byte text is CThing.h line 391 (FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE), not the default line 393 (27 bytes). Self change WAITS: 29 other rows emit a differing copy (compare.tsv); see SCANINCL
- 0042dae0 (speed, 26 bytes): `public: __thiscall CDefClassInit::CDefClassInit(CCharString const &, CDefClassBase * (__fastcall *)(void))`. Sources: FableWin; 1 landed binders. CDefClassInit constructor; the callers pass a __fastcall function pointer (P6I, also FableWin); the self has __cdecl (P6A): build the row /Gr or write __fastcall in the typedef, as engine/CDefClassInit.h does
- 005157f0 (speed, 54 bytes): `public: __thiscall std::set<long, std::less<long>, std::allocator<long>>::set<long, std::less<long>, std::allocator<long>>(void)`. Sources: FableWin; 1 landed binders. std::set<long>::set(); the self is an invented node class
- 0053c7ef (speed, 34 bytes): `public: bool * __thiscall std::vector<bool, std::allocator<bool>>::erase(bool *)`. Sources: STLport form, callers only (no PDB); 1 landed binders. vector<bool*>-style byte erase: the callers use the element type bool; the self has unsigned char
- 00614a10 (speed, 56 bytes): `private: std::_Rb_tree_node<long> * __thiscall std::_Rb_tree<long, long, std::_Identity<long>, std::less<long>, std::allocator<long>>::_M_find<long>(long const &) const`. Sources: STLport form, callers only (no PDB); 1 landed binders. 
- 00615520 (speed, 32 bytes): `public: __thiscall std::_List_base<CThing const *, std::allocator<CThing const *>>::_List_base<CThing const *, std::allocator<CThing const *>>(std::allocator<CThing const *> const &)`. Sources: STLport form, callers only (no PDB); 1 landed binders. std::_List_base<const CThing*> constructor; the self is an invented free function: explicit instantiation
## Settled by two trials (compiled 2026-12-22 06:0x, headers of wt_coord 11851dc076; before and after compared function by function)
Both rules are right, each for its kind. Leaf grade RELOCATION_MATCH before and after in every trial; no COMDAT appears or disappears.
- Ordinary inline functions and members of non-template classes take the setting where they are DEFINED: move the size pragma below the last #include. Trial M, 0057df85: 8 of 43 functions change, all ordinary; std::_Rb_tree_base_iterator::operator!= 18 -> 22 = 0041c830; the same move makes 0041c7a0, 0041c7c0 (list iterator) and 004159b0 (CGameEvent) equal. No template instance changes.
- Template functions and members of class templates take the setting at the END of the file. Trial T, 0064a3ed. (a) pragma below the includes: ~CCountedPointer stays 44 bytes, only 0041c7a0 and 0041c7c0 become equal. (b) row-end `#pragma optimize("", on)`: ~CCountedPointer 44 -> 53 = 0043e1c0, BUT list::push_back 26 -> 59 bytes no longer equals 00656197 (it was equal before).
- So (b) is NOT allowed in 0064a3ed. EXTRA_RULES R-NF409-2 (line 567) allows the form: "A row may end with `#pragma optimize("", on)`, marked `Fidelity: scaffolding, not retail`, when all of the following hold", and the third condition is "Every COMDAT it changes is EQ at its bound retail address, or tier 1."
- Rule for all sheets: template copy wrong -> declaration only for that member (R4b). Row-end reset only when a compare shows that EVERY template copy it changes is equal afterwards. Move the pragma as well when ordinary inline copies are wrong.
- 0064a3ed in this sheet: pragma below the includes (source: src/0064a3ed.cpp, compiled) plus FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY (NOT compiled; the leaf calls the destructor).
- 0065f744, two steps: move lines 34-35 (`optimize("y",off)`, `optimize("s",on)`) below line 109, AND define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE before engine/CThing.h: without it the shared body gives 27 bytes, with it 36 (read: all 16 measured equal rows define it, none of the 6 that give 27 does).
- 005ad305: no switch for std::set<long>::set() exists. Try the row-end reset under the rule above; if another template copy gets worse, a declaration-only opt-in beside fable_map.h line 1241 is needed: tell main.
## Rows: 16 at most to edit (10 certain, 0 only if the compare differs, 6 mode mismatch)
- certain: 0042dae0 0043e1c0 005157f0 0053c7ef 005ad305 00614a10 00615520 0065914b 0065b400 0065f744
- mode mismatch, edit: 004ee23f 0053b321 0064a3ed 0064dd9a 00655eea 0065cb6b
- switches used: FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY (engine/CCountedPointer.h); FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE (engine/CThing.h); FABLE_RETAIL_STLP_LIST_BASE_OUTOFLINE (stlport/fable_containers.h); FABLE_RETAIL_STLP_TREE_MFIND_DECL (stlport/fable_map.h); FABLE_RETAIL_STLP_VECTOR_ERASE_OUTOFLINE (stlport/fable_containers.h). Define before the first include of that header.
- have a claim line, ask first: 0065f744
- also named in a kit or older sheet: 005ad305 (tattoo), 0065f744 (THINGSEARCH_00617780)
## Settled: do not decide again
- Order: homes first, then compare the binders with the NEW home object, then edit.
- A declaration-only switch is allowed only under R4b: retail calls the home there (read: every binder row binds the address), the leaf stays byte and relocation identical, and only the named COMDAT and helpers it alone referenced leave. If another instance leaves (rows.tsv names them), its retail target must be a landed row too; else make the declaration for this type only.
- An explicit instantiation of a shared-header template is pick-any and outside rule 3; the copies of all landed definers in compare.tsv must still be equal or gone in the same kit (6b). No trailing optimize("s", on).
- 29 further definers are measured DIFFERENT and are not in this sheet (compare.tsv): 0048bc40>004a3740 0048bc40>004acd70 0048bc40>004ad780 0048bc40>004ad810 0048bc40>004baa50 0048bc40>005064c0 0048bc40>00518850 0048bc40>0052b270 ...
## Read or inferred
- Read: sources, headers, both object indexes, bindings, PDB name sets. Inferred: every "likely equal", every mode mismatch without a byte count, the draft instantiations.

STATUS: READY TO TRY (trials done; compile the 6 homes and the edited binders)
