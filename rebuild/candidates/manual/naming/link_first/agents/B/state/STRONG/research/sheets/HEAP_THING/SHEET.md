# HEAP_THING: the std::sort family over CIntelligentPointer<CThing> with CDoNotUseBinaryPredicate (player targeting)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00807520 ??$__adjust_heap@PAV?$CIntelligentPointer@VCThing@@@@HV1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@HHV1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Name already bound by landed 0080A240, 00809700, 00808230 apart from the letter (read).
- 00806990 ??$__push_heap@PAV?$CIntelligentPointer@VCThing@@@@HV1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@HHV1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Only caller 00807520; twin signature 00807620 (read).
- 008081b0 ??$__pop_heap@PAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@H@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@00V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@PAH@Z. No landed caller; twin signature 00808BD0 (read).
- 00805fe0 ??$__median@V?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIABV?$CIntelligentPointer@VCThing@@@@ABV1@00VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Name already bound by landed 0080AF70 apart from the letter (read).
- 00806910 ??$__unguarded_linear_insert@PAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Name already bound by landed 00809650 apart from the letter (read).
- 00808230 ??$__make_heap@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x58ed6966@@V1@H@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x58ed6966@@0PAH@Z. Letter: both PDBs say class (read).
- 00808950 ??$__unguarded_partition@PAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@0V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Letter: both PDBs say class (read).
- 00809650 ??$__linear_insert@PAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Letter: both PDBs say class (read).
- 00809700 ??$sort_heap@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Letter: both PDBs say class (read).
- 00809f30 ??$__insertion_sort@PAV?$CIntelligentPointer@VCThing@@@@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@0VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Letter: both PDBs say class (read).
- 0080a240 ??$__partial_sort@PAV?$CIntelligentPointer@VCThing@@@@V1@VCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@000VCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Letter: both PDBs say class (read).
- 0080af70 ??$__introsort_loop@PAV?$CIntelligentPointer@VCThing@@@@V1@HVCDoNotUseBinaryPredicate@?A0x58ed6966@@@std@@YIXPAV?$CIntelligentPointer@VCThing@@@@00HVCDoNotUseBinaryPredicate@?A0x58ed6966@@@Z. Letter: both PDBs say class (read).
## Rows to edit (12; symbols, drafts and opt-ins: rows.tsv)
- 00807520 (home): THE HOME. `_Adjust_heap(…, long, long, …)` is only a name: move the function into std as the STLport template with distance `int`, add an explicit instantiation; comparator becomes `class`; body text unchanged; it then calls std::__push_heap (00806990) as template
- 00806990 (home): move the function into std as the STLport template with distance `int`, add an explicit instantiation; comparator becomes `class`; body text unchanged
- 008081b0 (home): replace struct CIntelligentPointerThing by CIntelligentPointer<CThing> (class text of landed 0080A240 / 00807520, or the engine header it already includes); move the function into std as the STLport template with distance `int`, add an explicit instantiation; comparator becomes `class`; body text unchanged
- 00805fe0 (home): move the function into std as the STLport template with distance `int`, add an explicit instantiation; comparator becomes `class`; body text unchanged
- 00806910 (home): move the function into std as the STLport template with distance `int`, add an explicit instantiation; comparator becomes `class`; body text unchanged
- 00808230 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
- 00808950 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
- 00809650 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
- 00809700 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
- 00809f30 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
- 0080a240 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
- 0080af70 (home): only `struct CDoNotUseBinaryPredicate {` -> `class CDoNotUseBinaryPredicate { public:` in the anonymous namespace (letter V, as both PDBs); nothing else
## Settled, do not decide again
- File-local names: tables take the hash of the compiled object; a hash in this sheet is a placeholder (the PDB one). The alias generator binds an anonymous-namespace reference once the names agree after blanking the hash, so letters and types must be right in every row.
- The class key is `class` (V) in Ego_r.pdb and FableWin.pdb; every landed row of the family says struct today: change all 12 here and the 2 of THINGSHUFFLE in one kit. THINGSHUFFLE calls the U names "right at HEAD": this sheet corrects that.
- The distance type is int (STLport ptrdiff_t); `long` in 00807520, 00806990, 008081B0 is only a spelling.
- Keep each row's own small CBaseIntelligentPointer model if the shared engine/CIntelligentPointer.h moves bytes; a swap to the shared header is not part of this kit.
## Read or inferred, other groups
- Read: the PDB name lists, all sources, retail calls.
- Inferred: everything is name-only, so bytes stay.

STATUS: READY TO TRY (compile the 12 rows; one kit with THINGSHUFFLE)
