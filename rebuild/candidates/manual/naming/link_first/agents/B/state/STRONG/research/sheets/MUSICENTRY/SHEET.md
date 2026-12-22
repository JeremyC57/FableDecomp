# MUSICENTRY: std::vector<std::pair<long, CMusicManager::CRegisteredMusicEntry> > growth
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 006be700 (speed): `std::__uninitialized_copy<std::pair<long, CMusicManager::CRegisteredMusicEntry>>`
- 006be770 (speed): `std::__uninitialized_fill_n<std::pair<long, CMusicManager::CRegisteredMusicEntry>>`
Sources: (1) its caller 006bf1a0 is named by that vector in both self and the landed _M_clear 006befe0; CRegisteredMusicEntry is a member class of CMusicManager (engine/CMusicManager.h, from the PDB)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (4 rows; details in rows.tsv, spellings old -> new per row there)
- 006be700: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006be770: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 006bf1a0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 006bf410
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 006bf1a0 -> 006befe0: caller says `?_M_clear@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@std@@QAEXXZ`, self is `?_M_clear@?$vector@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@V?$allocator@U?$pair@JVCRegisteredMusicEntry@CMusicManager@@@std@@@2@@std@@IAE`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Settled: do not decide again
- 006befe0 (_M_clear) has the right self already; the port makes the caller agree with it (allocator argument, IAE).
- The element has two CWideString members: 0099b720 is called out of line in the homes.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
