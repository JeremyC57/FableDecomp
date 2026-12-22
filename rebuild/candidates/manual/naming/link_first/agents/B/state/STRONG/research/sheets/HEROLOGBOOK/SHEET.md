# HEROLOGBOOK: CHeroLogBook: vector<CQuestDesc>
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 0047c800 (speed): `std::__destroy_aux<CHeroLogBook::CQuestDesc>`
- 0047c600 (speed): `std::__copy<CHeroLogBook::CQuestDesc>`
Sources: (1) ??1CHeroLogBook@@QAE@XZ stands in Ego_r and in FableWin; engine/CHeroLogBook.h and the landed 0048d890 (DeleteData<CHeroLogBook>) name 0x0048D7C0 as this destructor
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (6 rows; details in rows.tsv, spellings old -> new per row there)
- 0047c800: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0047c600: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0048d7c0: rename the class CKeyedDefStringTable to CHeroLogBook (the map member is LogEntries, the vector GivenQuests); DestroyRange(SKeyedDefString*) becomes std::__destroy_aux<CHeroLogBook::CQuestDesc*>, declared only; Erase of the tree becomes the _M_erase name that 0047ae50 uses
- 0047ccd0: respell std::vector<CQuestDesc> with allocator and protected _M_insert_overflow; DECLARATION ONLY: drop the bodies of __destroy_aux in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. only if its copy differs from the new home
- 0047cde0: respell its callee _M_insert_overflow to the new name of 0047ccd0
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 0048d870
## Settled: do not decide again
- 0048d7c0 today says ~CKeyedDefStringTable; its layout (vector, long, map) is CHeroLogBook: GivenQuests, QuestBeingViewed, LogEntries. The old name is a stand-in.
- 0048d870 (its scalar deleting destructor, labelled CLandscapeBackgroundPatch) is held by A: its caller name stays bound by table until then.
- CHeroLogBook::CQuestDesc is only forward-declared in the header: take the element model of 0047ccd0 (12 bytes) into the home draft.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
