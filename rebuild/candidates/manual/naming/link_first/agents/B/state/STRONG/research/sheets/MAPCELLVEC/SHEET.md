# MAPCELLVEC: std::vector<std::vector<NThingMap::CThingMapCell> >
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 0085e3e0 (speed): `std::__uninitialized_copy<std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >>`
- 0085e440 (speed): `std::uninitialized_fill_n<std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >>`
- 0085e4c0 (speed): `std::__copy_backward<std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >>`
- 0085e410 (speed): `std::fill<std::vector<NThingMap::CThingMapCell, std::allocator<NThingMap::CThingMapCell> >>`
Sources: (1) _M_insert_overflow 0085eaa0 (landed under its full name) calls 0085e3e0; 0085ebb0 calls 0085eaa0 and the four helpers, so it is _M_fill_insert of the same vector (read from the calls)
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (5 rows; details in rows.tsv, spellings old -> new per row there)
- 0085e3e0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0085e440: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0085e4c0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0085e410: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0085ebb0: PORT: replace the local STLport model by the explicit instantiation in src/ (draft, NOT compiled)
## Other callees the ported rows call under a name their row does not carry (not homes of my list)
- 0085ebb0 -> 0085eaa0: caller says `??$_M_insert_overflow@U__false_type@N0085ebb0@@@?$vector@UElement@N0085ebb0@@@N0085ebb0@@QAEXPAUElement@1@ABU21@ABU__false_type@1@I_N@Z`, self is `?_M_insert_overflow@?$vector@V?$vector@VCThingMapCell@NThingMap@@V?$allocator@VCThingMapCell@NThingMap@@@std@@@std@@V?$allocator@V?$vector@VCThingMapC`
- 0085ebb0 -> 0085de40: caller says `??0Buffer@N0085ebb0@@QAE@ABU01@@Z`, self is `??0?$vector@W4CUnprovenEnum4_0085de40@@V?$allocator@W4CUnprovenEnum4_0085de40@@@std@@@std@@QAE@ABV01@@Z`
  Bind them by the new spelling in reloc_bindings.tsv (as the row does today); respell the row itself in its own kit. The name must be the one given here.
## Order / land together
- SR20 has left 0085ebb0 to this sheet; VECOVF_MEMBERS edits 0085eaa0 (its own name only): either order works. 0085e3e0 and 0085e440 are also on the list of SR21: their edits are here.
## Settled: do not decide again
- The element copy is the vector<CThingMapCell> copy constructor 0085de40, called out of line; its self carries CUnprovenEnum4_0085de40. Its right name is the one 0085eaa0 uses; respell it with its own kit.
- 0085eaa0 needs no edit; 0085e9c0 (_M_clear) has a stand-in self and is not in my list.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
