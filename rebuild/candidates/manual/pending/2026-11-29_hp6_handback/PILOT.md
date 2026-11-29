# HP6 item 1: the made-up-class generator (RHP5-7), pilot and scale

## Step 1: how many sit in a class whose shared header already declares the member
`tools/count_declared.py` -> `evidence/DECLARED.tsv` (text check: `Name(` inside a `class|struct <Real> {` body, any branch).
Of the 877 SCREEN_BE self_madeup / class_move addresses: **567 declared**, 233 header without the member, 30 no header, 47 no class
(operators / special symbols). 41 headers name the address. 22 of the 877 are already done at HEAD (HP5's CScriptThing slots;
SCREEN_BE and OPEN.tsv predate that landing), so the open family is **855**.

## The generator
`tools/gen_madeup.py` (docstring): class-agnostic successor of HP5's gen_cscriptthing.py. Identity first (the PDB target in both
Ego_r and FableWin name sets; stream B also needs the real class's own vftable to list the address, inherited slots allowed only at one
slot number, R490-4), then the shape check (header included by the row; the self's stand-in is a local `struct K : Real { decls }`
subclass that names only the self; K used nowhere else; parameter types, cv, return type and the PDB `U`/`Q` letter (virtual or not)
equal the header declaration; the declaration's #if branch satisfiable), then the edit: K's declaration removed, `K::m(` -> `Real::m(`,
the branch's opt-in macro(s) defined above the first include, the Leaf line set to the PDB spelling. The body is never edited. One rule
was added after compile results (the header's own `#error ... define X before including it` prerequisite, a 4th argument): it changed no
pilot row (rerun: all six generated pilot rows byte-identical, verdicts identical) and the six scale rows it touched still failed.
Frozen pilot list: `work/pilot50.txt` (`tools/pick_pilot.py`, seed 6), generator verdicts `evidence/GEN_PILOT.tsv`.

## Pilot (50 targets: 21 CGameScriptInterface, then 29 classes one each, seed 6; no hand edits)
| Gate | In | Pass | Failures by reason |
|---|---:|---:|---|
| generator (identity + shape) | 50 | 6 | HEADER_NOT_INCLUDED 11, SIG_MISMATCH 10, NOT_DECLARED 9, SPECIAL_SYMBOL 4, STANDIN_NOT_SUBCLASS 3, T3_LINE 2, STANDIN_HAS_DATA 2, STANDIN_USED 1, NO_HEADER 1, NAMESPACED_CLASS 1 |
| clang precheck of the new row | 6 | 5 | 0x008A7F60: CScriptThing.h under FABLE_RETAIL_NSCRIPT does not compile with the row's other local models |
| old-spelling census (table witnesses + landed sources naming K and the member) | 5 | 5 | - |
| new-name census (another landed definition / in-class body / self_symbols line of the PDB name) | 5 | 5 | - |
| vland HEAD / new, non-strict (land grade) | 5 | 5 | all RELOCATION_MATCH PASS both sides |
| strict (LANDVERIFY_STRICT_HEADERS=1), no worse | 5 | 5 | HEADER_POLICY both sides (the rows' other local models: CPlayer, CThingPlayerCreature, CGameDefinitionManager) |
| leaf raw-equal (objcmp2) | 5 | 5 | - |
| DEF delta exactly old self -> PDB self | 5 | 5 | - |
| `??_7` / `??_R` definers unchanged | 5 | 5 | - |
| callee spellings (R499-2: every new relocation pair names its target's self) | 5 | 5 | relocation pairs unchanged |
| whole-set link, tracker | 5 | 5 | 0 added; 5 rtti_identified -> agree_pdb, 0 new splits |
| **pilot pass** | **50** | **5 (10%)** | CGameScriptInterface 5 / 21 (24%); the other classes 0 / 29 |

Of the 21 CGameScriptInterface rows: 11 take the `ScriptMethods` stand-in (a full local model of CScriptThing) as a parameter or
return type (SIG_MISMATCH 10, STANDIN_HAS_DATA 1): a class-type retype where row code reaches into the type (R489-3 / R491-4: own
pilot, not built here); 2 are T3-held; 0x00896D20 uses the stand-in in a member-pointer union (STANDIN_USED); 0x006E7270 has no header
include (local struct T); 0x008A7F60 fails to compile.

## Scale (pilot under 60%: R499-1, inside the generator-ready subset only, one unit)
The whole open family has 46 generator-ready rows (`evidence/GEN_ALL.tsv`); 6 were in the pilot. Of the other 40: 8 census holds
(6 NEW_NAME_COPY: another landed row already defines the PDB name, RHP5-9 / R496-1; 2 OLD_BINDER: a table witness binds the old
spelling), 32 generated, **10 pass every gate** (`evidence/GATES_S1.tsv`), 22 fail to compile (`evidence/PRECHECK_FAILS.tsv`:
HEADER_BRANCH_DEPENDENCY 12, LOCAL_MODEL_CLASH 5, MEMBER_ABSENT_IN_REAL_BRANCH 2, ASSERT_FAILS_IN_REAL_BRANCH 1, other 2).
Compiled rows: 15 of 15 pass every object gate. Unit `madeup_gen`: **15 rows** (per-row unit names).

## Projection
The generator is exhausted at **15 of 855 (1.8%)**: every generator-ready row was taken. It is under 200 per pass on its first pass, so
by the stop rule the family splits by sub-shape (it never goes to state 2: these are rtti_identified / split_fixable with PDB names).
Whole-family generator verdicts (855 open; `evidence/GEN_ALL.tsv`) and the route each sub-shape needs:
| Sub-shape | Rows | Route |
|---|---:|---|
| HEADER_NOT_INCLUDED (the row models the class locally) | 258 | port the local model onto the header: a per-class row rewrite (R499-4 cast debt file), not a mechanical edit |
| NOT_DECLARED (the header lacks the member) | 204 | header lane: add-only declaration opt-ins per class (both PDB sets), then this generator |
| SPECIAL_SYMBOL (ctor / dtor / operator / free stand-in) | 99 | ctor / dtor routes (R499-6, NF500) and the special-member generator |
| STANDIN_HAS_DATA / NOT_SUBCLASS / OTHER_MEMBERS / USED | 93 | stand-in carries fields or other members: per-family port |
| NAMESPACED_CLASS | 49 | scope from the PDB spelling (R499-5) |
| SIG_MISMATCH (stand-in parameter types, chiefly ScriptMethods -> CScriptThing) | 34 | class-type retype pilot (R489-3 / R491-4) |
| ID_NOT_BOTH_PDB | 32 | one-set names (registered best guess) or identity research |
| generator-ready (46): landed-ready 15; compile failures after the branch switch 23; census holds 8 | 46 | header lane: make the real branches self-contained (missing includes / prerequisites) |
| NO_HEADER / T3_LINE / AMBIGUOUS / SELF_DEFS | 40 | header (new file), T3 release, identity |

The 23 compile failures route to the header lane (make the real branches self-contained: missing includes / prerequisites), the 8 census
holds to RHP5-9 pk / R496-1 Option S / a binder unit.
