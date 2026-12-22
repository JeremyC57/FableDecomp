# FIND_LONG: std::__find<long*,long> (home 0050E540)
Nothing was compiled. 7 binder rows edited; home and self are right (STLport header port already landed). Eleven binders, four spellings at HEAD.
## Edits
- 004FEEC0, 007FEFE0, 008285D0 bind stand-in names (`Find`, `find` with a tag): they move to std::find on std::vector<long> through stlport/fable_algorithm.h. Models: 004FEDE0 line 67, 007FEDE0 line 72, 007CB850 line 36.
- 006BC160, 007FEC30, 00605570, 007FF190 have the right name but an own copy of the body: take the shared body (FIND_NOINLINE_BODY + FIND_RANDOM_DISPATCH).
- 004FEDE0, 00605CE0, 007CB850, 007FEDE0: nothing, already on the shared body.
- Shape point: the caller needs the body visible, so that the empty tag gets a live argument slot. A bare declaration gives other bytes (header comment of the opt-in).
## The second address with this name
- 0040E170 has the same self at HEAD, but both its callers bind `__find<const ETutorialCategory*,ETutorialCategory>`. It is held by account A. Its respell is one line (form of 0050E540, element from engine/ETutorialCategory.h). Until then two objects define `__find<long*,long>` with equal 112-byte bodies. It is in SIDE_FINDINGS.tsv.
## Decisions
- 006BC160's `erase(remove(..))` with one iterator is the retail form: keep it.
- 008285D0: its stub body of vector<long>::_M_insert_overflow (`__x == 0 && __atend`) must go; use VECTOR_OVERFLOW_OUTOFLINE (home 00440990).

STATUS: READY TO TRY (compile the 7 rows; copies against 0050E540)
