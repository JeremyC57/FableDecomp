# RANGE_1: operator= and erase copies: seven element types, one pattern
(SR19, reading only: nothing compiled. "measured" = objects on disk against retail, relocations masked, sr/SR13/b586/meas.tsv. Drafts in src/ are NOT compiled.)
## Names
- 0059266b (size): `std::__copy<CTCInventory::CContextSensitiveItem>`
- 00722c90 (speed): `std::__copy<CTCSmokeGenerator::CGenerationPos>` (const source range)
- 00769c00 (speed): `std::__copy<AttackParticleAndEndPoints>` (const source range)
- 0084f130 (speed): `std::__copy<CCountedPointer<NCameraModes::CSubComponentBase>>` (const source range)
- 00a82000 (speed): `std::__copy<std::pair<unsigned __int64, std::list<C2DLineF, std::allocator<C2DLineF> > >>` (const source range)
- 00a82ac0 (speed): `std::__copy_ptrs<std::list<C2DLineF, std::allocator<C2DLineF> >>` (const source range)
- 0075b800 (speed): `std::vector::_M_allocate_and_copy<C3DVector>`; name right at HEAD
- 00592d0a (size): `std::__copy_ptrs<CTCInventory::CContextSensitiveItem>`
Sources: (1) the landed operator= rows 00722f30, 0076b320, 0084f740, 00a84940, 00a83d70, 0075b8d0 and erase 0059310d of the vectors, all but 0075b8d0 already spelled right
         (2) the shared header emits exactly this STLport spelling (checked with a mangler that reproduces 285 landed selfs); the `ret N` of each home of my list fits this helper (read in the disassembly).
## Edit (16 rows; details in rows.tsv, spellings old -> new per row there)
- 0059266b: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00722c90: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00769c00: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0084f130: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a82000: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00a82ac0: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 00592d0a: replace the file body by the explicit instantiation in src/ (draft, NOT compiled)
- 0076b320: DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. Reason: its copy is 97 v 108 bytes (measured). R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 00591b7f: its copy of __copy is 46 v 45 bytes (measured): give the element the implicit assignment of the class used for the home, or DECLARATION ONLY: drop the bodies of __copy in this file and leave the templates declared `__fastcall` (the row keeps its text otherwise). The row then refers to the home and emits no copy. R4b: retail calls the home there (bound), the leaf stays byte and relocation identical, only the named COMDAT leaves the object.
- 0075b8d0: respell std::vector<C3DVector> with its allocator argument and the protected member template _M_allocate_and_copy (IAE); respell its single-parameter `__uninitialized_copy<T>` to the two-parameter template. No body changes
- follow callers, respell the callee only (old -> new in rows.tsv, role follow): 00762e10 00764e90 00b21dd0 00bcd850 00bcd8f0 00bcd950
## Copies measured at HEAD
- 0059266b: copy in 00591b7f DIFFERENT (46 v 45 bytes)
- 00769c00: copy in 0076b320 DIFFERENT (97 v 108 bytes)
## Held, or also named in another sheet
- 00591b7f; HELD: claim B 2026-12-22: group ctxdef (context-sensitive item definitions); three row; also in sheets HDR_SIZE_VECDTOR:binder ctxdef:joins
## Order / land together
- Kit B_STRONG_13 edited other CContextSensitiveItem rows (005924d0, 005924f4, 00593f39, 00594782): use its element model. Land after it.
## Settled: do not decide again
- 00592d0a: forwarder (`ret 8`): passes first, last and result on and adds a random_access tag and a null distance (read): it is __copy_ptrs. No landed row calls it; draft needs FABLE_RETAIL_STLP_COPY_NOINLINE and `optimize("y", off)`; otherwise only respell the callee.
- 00591b7f is the reset-menu member of CTCInventory with its own full class: its element model is the first choice for the home draft.
- std::pair is a struct (U): the present self of 00a82000 has V and an ABV tag, that of 00a82ac0 an ABV tag; the callers have the right U spelling.
- 006efdb0, called by 0075b8d0, has a stand-in self and is held by A: bind it by table.
- CContextSensitiveItem has no complete class in engine/CTCInventory.h that I found: use the element model of 0059310d verbatim if the draft does not compile.
- Instances of a shared-header template are pick-any; rule 3 does not apply to the homes, but every copy in compare.tsv must be comdat_cmp IDENTICAL to the NEW home object, or be gone, in this kit.
- No descriptive_names line: STLport instance names count as proven by form. No trailing optimize("s", on). A copy takes the optimize setting in force where the template is defined.

STATUS: READY TO TRY (compile the drafts in src/, then compare.tsv)
