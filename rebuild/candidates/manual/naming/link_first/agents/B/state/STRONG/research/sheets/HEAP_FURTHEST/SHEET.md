# HEAP_FURTHEST: heap helpers of std::sort over const CThing* with CCompare_FurthestFromInitPos2D (CTCStealth)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 00749050 ??$__make_heap@PAPBVCThing@@VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@PBV1@H@std@@YIXPAPBVCThing@@0VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@0PAH@Z. Right at HEAD, no edit (read).
- 00749390 void __fastcall std::sort_heap<class CThing const **, class `anonymous namespace'::CCompare_FurthestFromInitPos2D>(class CThing const **, class CThing const **, class `anonymous namespace'::CCompare_FurthestFromInitPos2D). Right at HEAD, no edit (read).
- 00749530 ??$__partial_sort@PAPBVCThing@@PBV1@VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@@std@@YIXPAPBVCThing@@000VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@@Z. Name already bound by landed 007496B0 (read). This is the binder that spells both homes wrong.
- 00748c90 ??$__adjust_heap@PAPBVCThing@@HPBV1@VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@@std@@YIXPAPBVCThing@@HHPBV1@VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@@Z. Name already bound by landed 00749050 and 00749390 (read).
- 00748880 void __fastcall std::__push_heap<class CThing const **, int, class CThing const *, class `anonymous namespace'::CCompare_FurthestFromInitPos2D>(class CThing const **, int, int, class CThing const *, class `anonymous namespace'::CCompare_FurthestFromInitPos2D). Only caller 00748C90 (read).
- 00748760 ??$__median@PBVCThing@@VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@@std@@YIABQBVCThing@@ABQBV1@00VCCompare_FurthestFromInitPos2D@?A0xae0dd725@@@Z. Name already bound by landed 007496B0 (read).
- 007483e0 public: bool __thiscall `anonymous namespace'::CCompare_FurthestFromInitPos2D::operator()(class CThing const *, class CThing const *) const. Name already bound by landed 00748810 and 00748B60; FableWin.pdb has it (cited there) (read).
## Rows to edit (5; symbols, drafts and opt-ins: rows.tsv)
- 00749530 (home): name only: predicate as class in an anonymous namespace (`namespace { class CCompare_FurthestFromInitPos2D { public: bool operator()(const CThing* a, const CThing* b) const; }; }`), CThing** -> const CThing**, function as STLport template with explicit instantiation. The operator body it reproduces under auto_inline(off) stays (codegen needs it) and moves into the anonymous class
- 00748c90 (home): name only: the same three changes; __push_heap 00748880 declared as template
- 00748880 (home): name only: predicate as anonymous class, CThing* -> const CThing* (already a template)
- 00748760 (home): name only: into std as template `const _Tp& __median(const _Tp&, const _Tp&, const _Tp&, _Compare)` with _Tp = const CThing* (returns a reference, same eax); drop the invented m_reference member if the bytes hold, else keep it with its comment
- 007483e0 (home): name only: the class moves into an anonymous namespace, parameters const CThing*; the casts inside gain const
## Settled, do not decide again
- File-local names: tables take the hash of the compiled object; a hash in this sheet is a placeholder (the PDB one). The alias generator binds an anonymous-namespace reference once the names agree after blanking the hash, so letters and types must be right in every row.
- Build together with STEALTHSORT (3 rows), or after it: 007483E0 changes its name, and 00749170 / 00748C10 bind the old one until STEALTHSORT is in.
- No unit (Option S) is needed for the names; the unit of STEALTHSORT stays a later kit.
## Read or inferred, other groups
- Read: sources, retail calls, landed names.
- Inferred: name-only edits keep the bytes; the reference return of 00748760 is the same code as the pointer return.

STATUS: READY TO TRY (compile the 5 edited rows, in one kit with STEALTHSORT)
