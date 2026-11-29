# NF502 item 1: the scope route (R499-5), pilot

Status: **pilot 9 of 50 (18%), under 60%: by the brief the item stops here** (no scale batches). Sub-shapes and routes below.
The 9 pass every gate and are ready to land as `batches/p1/` (land_scripted run dir, lint499 OK).

## The pool (169 addresses, all split_fixable at the 14:46 baseline)
NF499's 29 namespaced alloc rows (`work/g_proj/LEDGER.tsv` `namespaced`), its 91 `scope_missing` pre-screen holds
(`work/pre_E/SUBSHAPE.tsv`) and HP6's 49 `NAMESPACED_CLASS` rows (`evidence/GEN_ALL.tsv`); no overlap. `tools/scopeshape502.py`
parses the old self and the PDB spelling (name, scope list, tail): `work/SCOPE_SHAPE.tsv`.

## The generator feature (one feature, three generators)
- **`tools/scope502.py`** (gen only): the self's local model `class|struct C {...};` moves into the scope chain the PDB spelling names
  after C. A namespace component (no `@STRUCT` of that name in struct_layouts_egor.tsv) becomes `namespace N { }`; an outer class
  either gets a stub `class O { public: <model> };` or, when the row already models O (the NScript script classes), a
  `struct C;` declaration inside O and a qualified class-head `struct N::O::C ...` in place. A `using N::C;` / `typedef N::O::C C;`
  keeps the row's other references resolving; every unqualified `C::` in code (not comments) is qualified. The tail must equal the
  old self's (back-reference digits aside) or differ only by the non-virtual access letter (Q -> A / I: one access label on the one
  declaration). Leaf line = the PDB spelling; body never edited. Route `alloc`: alloc500's edit + the same wrap, the constructor
  declaration = the constructor's own self `??0X@<scope>@@QAE@AAVCThing@@@Z`, which must be agree_pdb (R499-2 / R500-5).
  Caller role: the same wrap in each caller's own row (none needed in the pilot: every old spelling's compiled census = its self).
- **`tools/gen502.py`** = gen499 + route scope / alloc_ns (census, lock, gates chain491, finish unchanged; `PRE502` pre-screen).
- **`tools/gen_madeup502.py`** = HP6 gen_madeup with NAMESPACED_CLASS lifted: the header must declare the class inside its namespace.

## Pilot (`tools/pickscope502.py work/SCOPE_SHAPE.tsv 50 502`: seeded, quota per pool 9 / 27 / 14, one per class first; no hand edits)
| Gate | In | Pass | Failures |
|---|---:|---:|---|
| generator (scope502 / gen_madeup502) | 50 | 19 | HP6: NO_HEADER 8, NS_NOT_IN_HEADER 2, HEADER_NOT_INCLUDED 2, ID_NOT_BOTH_PDB 1, SIG_MISMATCH 1; scope: TAIL_RETYPE 8; alloc: ALLOC_CTOR_SELF 6, ALLOC_FORM 3 |
| compiled census of the old spelling (census489 / ref_scan491, table witnesses) | 19 | 17 | 2 census rows under another agent's lock (0x00CFE030, 0x00E50910): not compiled, held |
| clang precheck of the generated row | 17 | 16 | 0x00E57530: the nested class's body names its outer class `CV_BookCollectingScript` unqualified (not declared in the row) |
| lock + precheck HEAD row / new row / landed test | 16 | 15 | 0x00B21090: the landed HEAD test fails clang in its own text (explicit specialization after instantiation; D1 does not cover it) |
| vland HEAD = new (MATCH / RELOCATION_MATCH, test PASS) | 15 | 14 | 0x00E403D0: test LINK_FAIL on the new side |
| r449d strict HEAD v new not worse | 15 | 11 | 0x00D3A9B0, 0x00D9ECF0, 0x00DA2A20, 0x00E403D0: PASS -> HEADER_POLICY (the PDB scope has a shared header, SHARED_HEADER_AVAILABLE) |
| objgate ALL_EQ (`.drectve` equal) | 15 | 14 | 0x006E9140: the inline `CProng::GetPOccupier` COMDAT respells with its class (`NOT_EQ` COMDAT set) |
| name_gate (namegate489) | 15 | 15 | |
| new-name census (newname491) | 15 | 14 | 0x009FE440: another landed object already DEFINES `?ResetTexture@CFrameData@CGraphicInfoFrame@@QAEXXZ` (RHP5-9 / R496-1) |
| **all per-row gates** | 15 | **9** | |
| /FORCE link of the 9 (relink) | 9 | 9 | duplicates 0 -> 0, new unresolved 0, new names defined 9 |
| callee spellings (R499-2, `reloc_identity.check`, `tools/calleegate502.py`) | 9 | 9 | 0 new (symbol, target) pairs: every relocation is HEAD's |
| `??_7` / `??_G` / `??_E` definer sets HEAD v new (planted `??_7CPlanted@@6B@` flags in 9 / 9) | 9 | 9 | none defined at HEAD or new |
| name_gate like for like (R499-3b, `tools/newsyms502.py`) | 9 | 9 | each new object adds exactly one symbol, its self's PDB spelling |
| graded symbol in a PDB set | 9 | 9 | every self in BOTH Ego_r and FableWin (a scope502 precondition) |
| T3 lines naming a target | 9 | 9 | none in column 2 / unit; 0x00E1F3A0 is named only in nf301's reason text (0x00CB7940's base-member port; not reserved) |
| strict detail for the 9 | 9 | 9 | 2 PASS -> PASS, 7 HEADER_POLICY -> HEADER_POLICY with the same SHARED_HEADER_AVAILABLE set per row (debt by class, DEBT_BY_CLASS.tsv) |
| identity: the one PDB symbol with that member on that class name, any scope, in each set | 9 | 9 | |
| pk (pkgate438) | 9 | 9 | copies EQ; 0x00AC85D0's one HEAD NEQ pick-any copy unchanged (RHP6-4) |
| tracker dry run (tracker/trackdry502.sh, base and overlay back to back) | 9 | 9 | exactly 9 split_fixable -> agree_pdb, 0 other moves (batches/p1/evidence/track_dry.txt) |
| **pilot pass** | **50** | **9 (18%)** | of the 19 generated: 9 (47%); of the 15 gated: 9 (60%) |

The 9 accepted (all route scope, namespace only; no access edit, no caller): 0x006E1B40 NParticleEngine::CParticleEmitter::
GetCurrentOrientation, 0x009C7EF0 NGameText::CDataBank::ConvertNarratorNameToIndex, 0x00AC85D0 QuadricOptimiserInternals::
COptimisedPrimitive::CollapseSegments, and six NScript script classes (0x00CEF550, 0x00CEFCC0, 0x00E1F3A0, 0x00EE71A0, 0x00EFF1C0,
0x00EFF930). After the lint (land_scripted needs a Leaf line) the generator was fixed to write the Leaf line when the row had none and the
9 rows were regenerated (diff: the Leaf line only), prechecked again and regraded (vland, objgate, callee, definers, new symbols, link):
same verdicts. Strict was graded on the first output (the comment line changes no header policy).

## Whole pool, generator stage (no compile; `work/pre_scope/PRESCREEN.tsv`)
| Pool | Generated | Held: sub-shape (n) |
|---|---:|---|
| scope91 | 56 | TAIL_RETYPE 31, SELF_NO_CLASS_SCOPE 4 |
| alloc29 | 3 | ALLOC_CTOR_SELF 13, ALLOC_FORM 13 |
| hp6_49 | 0 | NO_HEADER 34, NS_NOT_IN_HEADER 7, HEADER_NOT_INCLUDED 5, ID_NOT_BOTH_PDB 2, SIG_MISMATCH 1 |

## Sub-shapes and routes (the stop rule: each with a route)
| Sub-shape | Pool rows | Route |
|---|---:|---|
| generated, not piloted | 40 (37 scope, 3 alloc) | this generator, unchanged: a scale batch inside the generator-ready subset (R499-1) if the coordinator allows it (RULINGS R502-1); projected ~50% gate pass from the pilot's 9 of 19 |
| TAIL_RETYPE: scope + const / virtual / static / a parameter type | 31 | two edits on one row: chain scope502 after the access / sr491 retype routes (gen499's access_fix `--wide --virtual` for const / virtual; sr491 for the parameter families); the CMode `Alloc` rows return `CModeBase@CTCCreatureModeManager` (their own alloc form) |
| ALLOC_CTOR_SELF: the constructor's self is unscoped or not agree_pdb (`??0CModeCook@@QAE@PAVCThing@@@Z` agree_unverified, ...) | 13 + pilot 6 | constructor-binder unit (F499-1): the constructor row respelled to `??0X@<scope>@@QAE@AAVCThing@@@Z` first (a ctor retype + scope: the same scope502 wrap on the constructor's row), then this route |
| ALLOC_FORM: the PDB Alloc returns another base (`CModeBase@CTCCreatureModeManager`) | 13 | an alloc500 variant for that return type (no identity work: the PDB sets give the symbol) |
| SELF_NO_CLASS_SCOPE: a free function whose PDB name is a namespaced member | 4 | flatten (flatten499) + this wrap |
| HP6 NO_HEADER (35 classes without a shared header) | 34 | header lane: a namespaced header per class, then gen_madeup502 |
| HP6 NS_NOT_IN_HEADER (engine/CManager.h etc. declare a different, global class of that name) | 7 | header lane: the namespaced class (`NUISystem::CManager`, `NAnimationEvents::CManager`, `NHeroInformationScreens::CManager`) in its own header |
| HP6 HEADER_NOT_INCLUDED / SIG_MISMATCH / ID_NOT_BOTH_PDB | 8 | as HP6's own sub-shapes (local-model port; class-type retype; one-set names) |
| gate holds of the pilot | 6 | strict (4): the scope's shared header exists, so the row ports onto it (header lane); objgate COMDAT (1) and new-name DEF (1): an Option S / pk unit with the other landed definer (R496-1, RHP5-9); test LINK_FAIL (1) |
