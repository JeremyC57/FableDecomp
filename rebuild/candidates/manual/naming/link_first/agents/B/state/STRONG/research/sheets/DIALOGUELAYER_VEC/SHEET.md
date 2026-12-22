# DIALOGUELAYER_VEC: std::vector<NSpeechGainManager::CDialogueLayerDef>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00450a14 (size): `std::__destroy_aux<NSpeechGainManager::CDialogueLayerDef>`
- 0046656f (size): `std::vector::_M_allocate_and_copy<NSpeechGainManager::CDialogueLayerDef>`
Sources: (1) CGlobalDef::DialogueLayers has this type in the Ego_r layout and in engine/CGlobalDef.h; erase 00472bdd calls 00450a14 as __destroy_aux<CDialogueLayerDef*>
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (11 rows; details in rows.tsv, spellings old -> new per row there)
- 00450a14: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0046656f: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0045322c: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 0046638b: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- 00466281: respell std::vector<CDialogueLayerDef> with its allocator argument, operator= public; the made-up `_Destroy<Tag>(first, last, tag)` becomes std::__destroy_aux<CDialogueLayerDef*>, declared only; _M_allocate_and_copy becomes the protected member template (IAE, const pointer source)
- 00472bdd: respell with the allocator argument; its __destroy_aux has the right name already
- 00472d79: respell with the allocator argument, protected (IAE); callee _M_clear to IAE with allocator
- 00465eb3: respell CDialogueLayerVector::operator= to std::vector<NSpeechGainManager::CDialogueLayerDef>::operator= (member DialogueLayers of CGlobalDef, engine/CGlobalDef.h)
- 00472c2a: respell the callee _M_insert_overflow (allocator argument, IAE); the row itself is _M_fill_insert of the same vector
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 00458a4f 00472b9d
## Held, or also named in another sheet
- 0045322c; also in sheets GLOBALDEF_DTORS:home EDIT
## Order / land together
- All rows here in one kit: they change each other's names.
## Settled: do not decide again
- 0045322c and 0046638b have the same shape but two addresses, so two names: 0045322c is called by the CGlobalDef destructor on member +0x10c = ~vector; 0046638b is called by operator= and _M_insert_overflow = _M_clear (read).
- All rows of the family are size mode.
- 00458a4f (the destructor) still calls four stand-in destructors through extern "C" names: outside this sheet, table binding stays.
- 00472b9d (resize) calls erase through a stand-in name and is held by A: table binding stays.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
