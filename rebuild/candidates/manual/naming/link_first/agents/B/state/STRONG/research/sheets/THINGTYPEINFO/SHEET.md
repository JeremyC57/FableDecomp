# THINGTYPEINFO: std::vector<CThingTypeInfo> growth helpers
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 00526e40 (speed): `std::__uninitialized_fill_n<CThingTypeInfo>`
- 00527bb0 (speed): `std::__uninitialized_copy<CThingTypeInfo>`
- 00526fe0 (speed): `std::__copy_backward<CThingTypeInfo>`
- 00527c10 (speed): `std::fill<CThingTypeInfo>`
Sources: (1) vector<CThingTypeInfo>::_M_insert_overflow 0052b3d0 (landed under its full name) calls 00526e40 and 00527bb0; 0052b9d0 calls the same two plus 0052b3d0, so it is the same vector (read from the calls)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (5 rows; details in rows.tsv, spellings old -> new per row there)
- 00526e40: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00527bb0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00526fe0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00527c10: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0052b9d0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 0052b9d0 -> 0052b3d0: caller says `?_M_insert_overflow@?$vector@UElement@N0052b9d0@@@N0052b9d0@@QAEXPAUElement@2@ABU32@ABU__false_type@2@I_N@Z`, self is `?_M_insert_overflow@?$vector@VCThingTypeInfo@@V?$allocator@VCThingTypeInfo@@@std@@@std@@IAEXPAVCThingTypeInfo@@ABV3@ABU__false_type@2@I_N@Z`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Settled: do not decide again
- CEntry of CSharerParserOutputToDebugContextMapper (present self of 00526e40 and 00527c10) is a byte twin guess: no caller refers to that class here.
- 0052b3d0 keeps its text; its name is right.
- CThingTypeInfo.h has the implicit copy constructor and assignment; CCharString copy (0099ec30) is called out of line in all four helpers.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
