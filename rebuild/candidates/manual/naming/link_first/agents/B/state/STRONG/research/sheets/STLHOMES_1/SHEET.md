# STLHOMES_1: eight STLport homes under their own names (SR26, for A's own-name list; nothing compiled)

## Names (all are the spelling that landed callers bind already)
- 0043027a `std::_Rb_tree<CCharString, pair<const CCharString, long>, ..>::clear()`. Sources: landed 0043151d, 00432b38 (operator= of the same tree), 004753d4; its callee 0043020a is landed as _M_erase of this tree. The open name in ROWS.tsv (`clear@multimap<..>`) is a caller's stand-in: map and multimap share this tree type.
- 005356a0 `std::_List_base<CCountedPointer<NUISystem::CAction> >::clear()`. Sources: landed 005357e0 (~_List_base of the list), 005408f0, 00559520; Ego_r.pdb members of the NUISystem components.
- 007a3910 `std::_List_base<CCountedPointer<CTCWillLightning::CLightningBeam> >::clear()`. Sources: landed ~CLightningBeam 007a0770; Ego_r.pdb members m_lChildren and m_lbBeams.
- 005b26e9 `std::__destroy_aux<CDefPointer<const CThingBaseDef>*>`. Sources: landed 005b31ec, 00721150, 0071d940, 0076bf80; its callee 005b1b5e is landed as the element's deleting destructor.
- 0053cc6a `std::__destroy_aux<std::map<unsigned long, NUISystem::CUIState>*>`. Sources: landed 0053cd46 and 0053cd69; its callee 0042b755 is landed as ~_Rb_tree of the map. Taken out of HDR_MAPINDEX_2.
- 0076d7b0 `std::list<CIntelligentPointer<const CThing> >::remove`. Sources: Ego_r.pdb and FableWin.pdb both hold this instance; Ego_r.pdb types both lists of CTCEnemy so, and its only callers are CTCEnemy members (0076c850 binds the name). The present name is that of 0065de8a (list of CIntelligentPointer<CThing>).
- 00787120 `std::_Destroy<CTCSkeletalMorph::CSkeletalMorph*>`. Source: its only caller, landed operator= 007871d0 of the vector; element layout Ego_r.pdb (12 bytes, string at +4).
- 00655a2e `std::list<long>::pop_front()`. Sources: landed 00683770 (PendingDeeds is std::list<long>); its callee 00429b02 is bound as list<long>::erase by 005791b5 and 005b43a2.

## Rows to edit (8, all drafts in src/, each a one-line explicit instantiation of the shared template)
- Six drafts are the text of a landed sibling with another element type (named in the draft and in rows.tsv); 0053cc6a and 0076d7b0 combine opt-ins that exist at HEAD but were not landed together.
- 00787120 needs one header edit: opt-in FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT in engine/CTCSkeletalMorph.h, text in hdr/CTCSkeletalMorph.h.add.txt (add-only; no landed user of the header changes).

## Callers: no edit
- Rows with another spelling bind private stand-ins (no other row has the name): "alias, leave". Their lines in reloc_bindings.tsv stay. List in rows.tsv.
- Retail calls of 005b26e9 near 0071cd90, 00720e80, 005b2df4 and 005b2efe have no binding in the index (an expanded copy, or a neighbour without a row); not looked into, no edit planned.

## Settled: do not decide again
- Explicit instantiations of shared-header templates are pick-any and outside rule 3. Landed rows emit copies of six of the names (not of 0076d7b0 and 00787120) (compare.tsv): not in this kit, A's build keeps the home's.
- STLport instance names by form need no descriptive_names line. 00787120 and 00655a2e: the same.
- 0062e2b0 has a generated name that contains the old spelling of 005356a0: another row, its descriptive line stays.
- Fits in one kit with LIST_EHEROABILITY_CLEAR (1), LIPSYNC_DELETEDATA (1), PAIR_CCHARSTRING_DTOR (2) and MEMBERDTOR (9), or with DESTROY_PAIR_1: at most 24 rows, no common row, no common header edit.

## Read or inferred
- Read: all eight rows, their retail bytes, the siblings, the binders. 005b26e9 and 00655a2e have the bytes of their siblings apart from the call target; 00787120 has those of 0047bca0.
- Inferred: that the instantiations give the same bytes with the other element type.
- 0076d7b0 gives up its row-local STLport model; its operator== is the header's (FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_MIXED). If the bytes differ, keep the present text and change only the element type to `const CThing`.
- If 005b26e9 expands the destructor instead of calling ??_G, take the include list of landed 00580a0b.

STATUS: READY TO TRY (compile the eight)
CHECKED AT 5af3fec296
