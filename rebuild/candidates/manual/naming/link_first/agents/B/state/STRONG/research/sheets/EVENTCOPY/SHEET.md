# EVENTCOPY: copy of map<CCharString, float> events into a vector
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00a55880: `??$__copy@U?$_Rb_tree_iterator@U?$pair@$$CBVCCharString@@M@std@@U?$_Const_traits@U?$pair@$$CBVCCharString@@M@std@@@2@@std@@V?$back_insert_iterator@V?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2`
Sources: (1) signature of C3DAnimationStats::GetAllEvents 00a50bf0 (vector<pair<CCharString, float> >, landed under its full name) and CFillEvents.Events in the Ego_r layout, as kit B_STRONG_10 records
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (2 rows; details in rows.tsv, spellings old -> new per row there)
- 00a55880: respell to the name 00a50bf0 uses: const map iterator (`_Const_traits`), `std::pair<const CCharString, float>`, back_insert_iterator over `std::vector<std::pair<CCharString, float>, allocator>`, `input_iterator_tag`. Shared-header form: FABLE_RETAIL_STLP_COPY_INPUT_NOINLINE (same function shape, 006c9b70)
- 00a50bf0: DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copy is 119 v 220 bytes (measured). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
## Copies measured at HEAD
- 00a55880: copy in 00a50bf0 DIFFERENT (119 v 220 bytes)
## Held, or also named in another sheet
- 00a55880; HELD: claim B 2026-12-22: strong-copy kits B_STRONG_10 / B_STRONG_11: binders of the g
- 00a50bf0; HELD: claim B 2026-12-22: B_STRONG_12: homes and landed emitters of the groups taken o; also in sheets PLACEMENT_2:definer TREE_ITER_NE:definer
## Order / land together
- Kit B_STRONG_10 took this row out because of clashing copies; builder B4 has claims on 00a55880 and 00a50bf0.
## Settled: do not decide again
- The tag is input_iterator_tag in the caller and not random_access: a map iterator is bidirectional, and STLport 4.6 sends it to the input version.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: WAITS (for builder B4, who holds the claims; then READY TO TRY)
