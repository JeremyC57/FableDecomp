# HP7 item 2: the local-model port generator (`tools/gen_port.py`), pilot

## The generator
`gen_port.py` (docstring) extends HP6's `gen_madeup.py` (shared screens and header parsing) to HP6's HEADER_NOT_INCLUDED sub-shape:
the row's self lives on a local stand-in `K` (`struct C_00405d30 { char pad[0x1c]; unsigned char f; ... }`) while the class has a
shared header that declares the member. Per row, no hand edit: K's and the real class's layouts from clang's record-layout dump (K
from the HEAD row, the real class from a probe TU that includes only the header with the branch's opt-ins), every K field the body
names mapped to the real member at the same offset and size, K's declaration replaced by the header include, the definition respelled
to the header signature (PDB const / virtual letters), fields respelled, Leaf set to the PDB spelling. Prerequisites are found
mechanically: a header's own `#error define X before including it` adds X; `unknown type` / `incomplete type` adds the one shared
header that defines the type. Last generator gate: clang (i686-pc-windows-msvc) compiles the new row and must define the exact PDB
symbol (else DEF_NOT_PDB). The brief names `retype_landed.py`; it rejects polymorphic `this` models (VIRTUAL_THIS), handles only
field-pad structs, needs `--apply` into the tree and appends to rebuild/backlog/retype_log.tsv even on a dry run (the sandbox
rebuild/backlog is a symlink into the repo), so it was not run; `gen_port.py` is its generalisation for this sub-shape.

The rules were extended while the pilot rows were being generated (crash fallback for clang's `-complete` dump, `(empty)` records,
prerequisite includes, access labels in return types, ctor `return this;`) before any VC7.1 compile. One gate was added after the
compile results: the row-level clang compile + mangle check (ROW_CLANG_FAIL / DEF_NOT_PDB). Rerun on the frozen list it writes the 7
passing rows byte-identically and moves exactly the 4 rows that failed precheck or the DEF gate (3 + 0x009F2E50) to those holds.

## Pilot (50 targets, one per class, seed 7, `tools/pick_pilot7.py`, frozen before any compile: `evidence/pilot50.txt`)
| Gate | In | Pass | Failures by reason |
|---|---:|---:|---|
| generator (as compiled) | 50 | 11 | HEADER_ALONE_FAILS 17, K_LAYOUT 6, FIELD_NO_EXACT_MAP 6, STANDIN_OTHER_MEMBER_USED 5, PRAGMA_PACK 2, SIG_CV_OR_VIRTUAL 1, STANDIN_USED 1, INCLASS_DEF 1 |
| clang precheck (new row) | 11 | 8 | 006334f0 / 0083e1b0 / 009f16d0: the body uses the row's stand-in types (no member RemoveFromInterface; return types of another class): identity / per-row port |
| vland HEAD / new, non-strict | 8 | 8 | all MATCH / RELOCATION_MATCH PASS |
| strict (r449d) no worse | 8 | 8 | 3 improve HEADER_POLICY -> PASS (004525e9, 004de3af, 00a5f220) |
| leaf raw-equal (objcmp2) | 8 | 8 | - |
| DEF delta = old self -> PDB self | 8 | 7 | 0x009F2E50: the header declares `Unswizzle(unsigned long)`, PDB `Unswizzle(CSurfaceLockedRect&)` (DEF_NOT_PDB; NAME_FIXES / DEBT) |
| `??_7` / `??_R` definers, callee pairs (R499-2) | 7 | 7 | no definer in any object HEAD or new (control flags); relocation pairs unchanged |
| old-spelling census (compiled) / new-name census | 7 | 6 | 0x0042D9D0: landed rows write in-class `CDefString()` bodies (pick-any copies of the new name): RHP5-9 / R493-1 |
| whole-set link, tracker | 6 | 6 | 0 added; tracker 0 new splits (00a753f0 reads catalog_standin until its CATALOG line is applied) |
| **pilot pass** | **50** | **6 (12%)** | |

## Whole family (generator only, 252 rows, `evidence/GEN_PORT_ALL.tsv`)
OK 38 (pilot 7, non-pilot 31 of 202 = 15%), HEADER_ALONE_FAILS 69, FIELD_NO_EXACT_MAP 30, STANDIN_OTHER_MEMBER_USED 23,
ROW_CLANG_FAIL 22, K_LAYOUT 20, COMPLEX_CONDITION 12, AMBIGUOUS_DECL 11, SIG_PTR_REF 6, PRAGMA_PACK 5, INCLASS_DEF 4, DEF_NOT_PDB 3,
STANDIN_USED 3, SIG_ARITY_USED_PARAM 2, SIG_CV_OR_VIRTUAL 2, STANDIN_NOT_FOUND 2.
Under 60%, so the brief's scale did not trigger. Projection: compiled generator rows passed 6 of 7 (one census hold), so the 31
non-pilot generator-ready rows would give about 25-27 more under R499-1; the family's ceiling with this generator is about 33 of 252.
Routes for the rest: HEADER_ALONE_FAILS (69) is header-lane work (branches that need includer-supplied types, or whose
FABLE_STATIC_ASSERTs fail in that branch); FIELD_NO_EXACT_MAP (30) needs the header member at that offset; STANDIN_OTHER_MEMBER_USED /
K_LAYOUT / SIG_* / STANDIN_USED are rows whose local model carries callee stand-ins (per-row port, R489-3 / R491-4 class-type pilots).

## Scale under R499-1 (generator-ready subset, one batch, `UNITS/port_scale`)
The 31 non-pilot generator-ready rows (no T3 line, not reserved, all locked) were compiled after the hand-back files were written:
31 / 31 pass precheck, vland HEAD / new non-strict and strict (no row worse), leaf raw-equal, DEF delta old self -> PDB self, no
`??_7` definer (control flags), relocation pairs unchanged (`evidence/GATES_SCALE.tsv`: 31 PASS). The census
(`evidence/CENSUS_SCALE.tsv`) holds 8: 0x00A63140 (0x00662160 already defines the PDB name) and 7 whose old stand-in spelling (a generic
`S::M` / `T::...`) is spelled by landed rows outside the compiled census (1 to 303 rows each; a scoped compiled census is the route).
0x00A63550's 9 co-spellers (T::IsSet) were in the compiled census: no bind. **23 ready**; link 0 added (control +1); tracker at
the current tree: see NOTES. Item 2 total: 6 + 23 = **29 rows**.
