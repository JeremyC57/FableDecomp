# wfm2 pool 1: gates per row (finisher P1, 2026-12-01)

Ready 7: 0x00881C90, 0x0096A3C0, 0x0097A1B0, 0x009F3DA0, 0x00A1B5A0, 0x00A4CEC0, 0x00A4D330.
Held 3: 0x00700AE0 (header opt-in), 0x0076CCE0 (test, or ruling R-WFM2P1-3), 0x0098E7D0 (naming port + ruling R-WFM2P1-2).
Edited: only 0x009F3DA0 (row and test). The other nine rows and tests are the inventory drafts, byte for byte.

## How each gate was run (all on my own objects)
- **Grades.** Stock `vland.py`, no `--land`, non-strict then strict (`LANDVERIFY_STRICT_HEADERS/LEAF/RELOCS=1`), `timeout 900`, one job at a
  time, payload and oracle built as `mk_recheck_payload.py` builds them (`evidence/tools/mk.py`, `grade.sh`). `$S/LANDING_IN_PROGRESS` was
  checked before and after each grade and never existed. Log: `evidence/GRADES_LOG.tsv` (last column = sha1 prefix of the row graded);
  per-row logs `evidence/<addr>/ns.log`, `st.log`. Oracles stay in `work/`.
- **Oracle length.** The graded length is the last `ret` (catalog estimates include trailing CC alignment; checked: only CC up to the next
  16-byte boundary). Lengths are in FOLLOWUPS F-WFM2P1-6.
- **Names.** Self, callees and globals through `name_gate.py` (run with `S` pointed into `work/ngS` so the tool writes inside P1; real
  toolchain env). Every FAIL / DEBT line was then checked against `reloc_bindings.tsv`: is the (symbol, target) pair already bound, and
  what do the other landed spellings look like (`evidence/name_gate_fail_analysis.tsv`). All ten selfs are in Ego_r and FableWin and are
  already the spelling a landed caller binds, except 0x009F3DA0 and 0x00A1B5A0, which no landed row calls.
- **Pick-any.** `pk_all.py <strict obj> <addr> --leaf=<self> --row-length=<n> --tsv --addrs=...`. The first pass left NOADDR every copy
  whose only landed owner is a `// Leaf:` line, so I gave pk those addresses (`evidence/<addr>/addrs.tsv`, from the definer scan) and
  re-ran. Result in every row: no leaf-referenced NEQ, no `reach y` copy that is not EQ, no NOADDR copy with `reach y`.
- **Definer link, two directions.** (a) Brief gate 7: every external symbol the object defines, with its COMDAT selection
  (`llvm-readobj`), against `self_symbols.tsv` and all landed `// Leaf:` lines (`definer.tsv`). (b) The reverse: for each pick-any copy
  that is some landed row's self, I compiled that owner from HEAD (69 owners, `--recheck-landed`, all MATCH / RELOCATION_MATCH PASS) and
  read the selection of the symbol in the owner's object (`ownerkind.tsv`; a landed self is read from its HEAD object, never from self_symbols.tsv alone), then compared bodies (masked bytes + relocation symbols) with
  the owner and with other landed rows compiled from HEAD (`precedent.tsv`; 88 HEAD objects in all, every one MATCH / RELOCATION_MATCH PASS).
  - (a) result: 0 strong duplicates in all ten final objects (0x009F3DA0 had one, fixed).
  - (b) result: every row but 0x0098E7D0 emits pick-any copies of functions whose owner row is a NoDuplicates COMDAT. All of them are EQ
    at the owner address and object-identical to the owner's body, except 0x009F3DA0's GetWidth / GetHeight (see that row). This is what
    the Codex "link / owner hold" recorded. HEAD already carries the same thing (0x00A4D770 / 0x00A4D920 emit all six animation copies,
    0x0097A630 emits GFRandom, 0x009F3B00 the CSurface ones), and EXTRA_RULES (nf184) and GOTCHAS (nf140) book it as an identical-bytes
    LNK2005 with the owner port queued. It is booked as DEBT + F-WFM2P1-3, not a hold. Three ready rows each add one duplicate pair that
    no HEAD object I compiled already has (DEBT lines marked NEW): 0x00881C90 / 0x00884B60 `~CScreenFilterEntry`, 0x0097A1B0 / 0x0097B3F0
    the JumpOutFromCover ctor (by the pass-30 header's owner opt-in design), 0x00A1B5A0 / 0x0043CE90 `C3DVector::Initialise`.
- **Tests.** Read each test and compared the function body in the test with the row body (identical in all ten after stripping
  whitespace and comments). See R-WFM2P1-3 for what that does and does not show.

## 0x00700AE0 COpinionReactionManager::GetOpinions: HELD (header opt-in)
- Grades: RELOCATION_MATCH PASS, non-strict and strict (1322 bytes).
- name_gate: FAIL (1): 0x004365B0 split_unknown, spelling already bound by landed 0x005C47D5 (no new spelling). No header / local-class
  findings.
- pk: 9 EQ, 61 NOADDR. Leaf-referenced: LowerBound 0x004365B0 EQ, `??0COpinionSet` 0x004538EB EQ. Definer (a): 0.
- **Blocker.** The row wraps `#include "engine/CTCCreatureOpinionOfHero.h"` in `#pragma optimize("s",on)` / `("y",off)` ... `("",on)`.
  Probe (work/probe): with the three pragma lines removed the leaf still grades RELOCATION_MATCH PASS, and six COMDATs change
  (`??0COpinionSet` 33 -> 40, both `COpinionSet::operator[]`, GetRelativeOpinion 77 -> 103, PeekPPersonalityDef, StatGetInterfaceType).
  So the pragma is a row-level device that reshapes a whole header's inline bodies to make one leaf-called copy read EQ. The sanctioned
  form is a shared-header opt-in around that one definition (EXTRA_RULES 2026-11-20, condition 1 "only that one COMDAT changes"; F519-3).
  Without it the copy is a leaf-referenced NEQ (R502-2).
- **Route, tested.** `held_route/00700ae0/engine/CTCCreatureOpinionOfHero.h` adds FABLE_RETAIL_COPINIONSET_CTOR_SIZE_BODY (the CAnimInit
  NF184 pattern); `held_route/00700ae0/00700ae0_with_optin.cpp` is the row without its pragmas plus that define. With the header as
  `FABLE_HDR_OVERLAY`: strict RELOCATION_MATCH PASS; against the no-pragma object exactly one COMDAT changes (`??0COpinionSet` 40 -> 33);
  that copy is object-identical to owner 0x004538EB's HEAD body; the owner sets `optimize("s",on)` itself. F-WFM2P1-1 / -2.
- Route variant, with the overlay: pk 9 EQ / 61 NOADDR, `??0COpinionSet` EQ at 0x004538EB (leaf-referenced), no NEQ
  (`held_route/00700ae0/pk_with_optin.tsv`); name_gate FAIL (1), the same pre-existing 0x004365B0 line (`name_gate_with_optin.txt`).
  The test is the draft's (it keeps its own pragma lines). Dead define FABLE_RETAIL_CTCVILLAGEMEMBER.

## 0x0076CCE0 CTCEnemy::IsEnemyOf: HELD (test)
- Grades: RELOCATION_MATCH PASS both (754 bytes, /Gr).
- name_gate: FAIL (1): 0x004365B0, same pre-existing split, spelling already bound (0x005C47D5). Nothing else.
- pk: 10 EQ, 66 NOADDR after `--addrs` (`__find` 0x0076D760 EQ). Leaf-referenced: LowerBound, GetSubDef<CCreatureDef> 0x00485815, find_if
  0x0076D810: all EQ. Definer (a): 0. (b): GetSubDef<CCreatureDef> and GetPRegionDef beside strong owners; both copies are
  object-identical to pick-any copies already at HEAD (0x00839420, 0x004A3740), so no new pair.
- Source: engine headers only, no local class, no volatile, no pragma.
- **Blocker: the test.** It carries the row's statements verbatim, but compiles them as `EnemyDecision<CDefPointer>::IsEnemyOf` over
  Test* collaborator classes mapped in by typedefs (3 engine headers, 16 local classes, 39 checks) and links self-contained. That is the
  brief's "models everything locally and never calls the row". A conversion needs fixtures for a dozen engine classes: not small, so
  the row is held on it; R-WFM2P1-3 asks whether the collaborator form is acceptable, in which case the row is ready unchanged.

## 0x00881C90 NScreenEffect::CScreenEffectPriorityStack::InsertScreenFilterEntry: READY
- Grades: RELOCATION_MATCH PASS both (874 bytes, /Gr). The grader prints STANDIN_LEAF only because the catalog label is the old
  `_global::CEnvironmentSpellEffectInterface_AddScreenFilter` (CATALOG.tsv relabels it). The self is Ego_r 0x008C29F0 / FableWin
  0x02A58D60 and landed 0x006B85D0 already binds it here.
- name_gate: FAIL (1): 0x00883FD0 split_unknown, spelling already bound by landed 0x00881690. The old "naming port" hold was the NF374
  binder 0x00881780, a landed row's spelling, not this row's.
- pk: 17 EQ, 4 EQ_AMBIG (one symbol, four table addresses, all EQ), 94 NOADDR. Leaf-referenced: `_M_erase` 0x008834F0, insert_unique
  0x00883FD0, `map::operator[]` 0x00884C70: EQ. Definer (a): 0. (b): `~CScreenFilterEntry` beside strong owner 0x00884B60 (DEBT).
- Source: headers only (`namespace NScreenEffect { ... }` is the member definition). Test compiles the body against 8 shared headers.

## 0x0096A3C0 CAIStateGroup_WhisperPotionCombat::GetValidJumpPosition: READY
- Grades: RELOCATION_MATCH PASS both (872 bytes, /Gr). STANDIN_LEAF again comes from the catalog label FindValidCombatPositions.
- Name: the self is Ego_r 0x0098F220 / FableWin 0x02C4D130 and landed 0x0096B100 binds it here. Landed 0x0096AAD0 binds the non-PDB
  FindValidCombatPositions at the same address: F-WFM2P1-4. name_gate: FAIL (1): 0x0040F020 split_unknown, already bound by 0x00635080.
- pk: 16 EQ, 70 NOADDR. Six leaf-referenced copies, all EQ. Definer (a): 0. (b): GFRandom / fabs, already pick-any at HEAD (DEBT).
- Source: headers; `static const float JUMP_BACK_DISTANCE = 9.5f;` is a compile-time constant with a FableWin S_LDATA32 citation (no
  symbol in the object). Dead define FABLE_RETAIL_CAIBRAIN.

## 0x0097A1B0 CAIStateGroup_CreatureTakeCover::MoveFromCoverToFiringPosition: READY
- Grades: RELOCATION_MATCH PASS both (1143 bytes).
- name_gate with DESCRIPTIVE.tsv: PASS (DEBT `?TWO_PI@@3NB`, DESC x2). Without it: FAIL (2), the two TU-static floats
  `_MAX_JUMP_OUT_DISTANCE` 0x01298860 and `_MIN_JUMP_OUT_DISTANCE` 0x01298864. No PDB set, table line or landed row names them; I checked
  the retail data (1.2f and 0.8f, matching the row's constants and their order). Two DESCRIPTIVE lines.
- pk: 5 EQ, 36 NOADDR. Leaf-referenced: the JumpOutFromCover ctor 0x0097B3F0 EQ. Definer (a): 0. (b): that ctor beside its strong owner
  (the pass-30 header's OWNER opt-in design), identical body (DEBT, R-WFM2P1-1).
- Source: headers only. Dead define FABLE_RETAIL_CCOMBATACTIONBASE. Test: body against 24 shared headers.

## 0x0098E7D0 CThreadedFileManager::CloseAllStreamsForFile: HELD (naming)
- Grades: RELOCATION_MATCH PASS both (840 bytes). pk: 15 EQ, 69 NOADDR, 3 leaf-referenced copies EQ. Definer (a) 0, (b) 0.
- name_gate: FAIL (7). Four are spellings already in the table (0x0042A34E, 0x00464ACE, the two `__imp__` critical-section slots).
  Three are absent from the table. Of those, 0x009902D0 `_Rb_tree::find` is the very symbol the landed self there defines (HEAD
  object; the two table lines are binder stand-ins), so it is not a new name. The other two are real: at 0x0098FCA0 `_M_upper_bound`
  and 0x0098FE70 `_M_find` the row binds the typed-node return, and the landed rows at those addresses define their self with
  `_Rb_tree_node_base*` (read from their HEAD objects, compiled here, not from self_symbols.tsv). One address, two names, twice: held.
- Why not fixed here: the spelling comes from fable_map.h's FABLE_RETAIL_CTHREADEDFILE_CLOSE_STREAMS_PASS30 block, which also has an
  owner opt-in (`_UPPER_OWNER_PASS30`, "published at 0098FCA0") that no landed row uses yet: the owner rows are still the 2026-11-12
  sources with abbreviated leaves. It is a unit (row + two owners + four binders) and needs R-WFM2P1-2 first. F-WFM2P1-5.

## 0x009F3DA0 CSurface::CopyToMemoryB8G8R8A8: READY (after two fixes)
- **Fix 1, strong duplicate.** The draft defined `CSurface::Lock` itself (`__declspec(noinline)`, a NoDuplicates COMDAT) while landed
  0x009F33E0 owns it. Replaced by the header's FABLE_RETAIL_CSURFACE_LOCK_BODY (plus FABLE_RETAIL_C2DEXTENTSI_INITIALISE, which only
  satisfies that block's `#error` guard: the row's `_ORIGINAL_CTOR_BODIES_PASS22` class takes precedence). Lock is now a pick-any copy,
  141 bytes, EQ at 0x009F33E0, identical to the owner's and to 0x009F3B00's HEAD copies. Draft kept in `work/orig/`.
- **Fix 2, test.** The draft test modelled CSurface, CPixelFormat, C2DBoxI, C2DExtentsI, CRGBColour and CSurfaceLockedRect locally
  (name_gate FAIL 6, SHARED_HEADER_AVAILABLE) and ran its own copy of the function. The new test includes the shared headers with the
  row's opt-ins, supplies a fake IDirect3DSurface9 and the external callees, and does not define the function, so the grader's fallback
  links the row object: the graded code is what runs (`.t.obj` has the leaf undefined). 16 cases (source format x box x row order),
  checks on output, lock / unlock / create / copy / destroy counts, GetDesc count and reference counts. Negative control: flipping the
  expected channel order gives RELOCATION_MATCH FAIL.
- Grades after both edits: RELOCATION_MATCH PASS non-strict and strict (582 bytes). name_gate: PASS.
- pk: 5 EQ, 3 NEQ, 13 NOADDR. Leaf-referenced: Lock, EQ. The three NEQ are all `leafref n / reach n`:
  - `??_GCSurface@@UAEPAXI@Z` 58 v 36 at 0x0041C9C0. R-LINKORDER-1 names this row; its four conditions on my object: (1) compiler
    generated. (2) No code relocation in the object names Uninitialise (only `.debug$F` does) although the source calls it and the
    destructor runs it, and the leaf is RELOCATION_MATCH: retail's leaf expands the body, so its TU saw it. (3) Landed 0x004979A0's
    HEAD object carries the 36-byte copy and pk reads it EQ at 0x0041C9C0; definer (a) is 0. (4) Probes on record:
    `pending/2026-11-28_codex_pass31/auth30b_archive/009f3da0/ESCALATE.md`. DEBT line written.
  - GetWidth / GetHeight 24 v 18 / 19 at 0x00415BD0 / 0x00415BF0: object-identical to landed 0x009F3B00's HEAD copies (where pk shows
    them leaf-called and NEQ too). Existing debt of that row, per the brief's exception; DEBT line names it.
- Definer (b): GetDimensions and GetPixelFormat beside strong owners, identical, already pick-any at HEAD in 0x009F3B00.

## 0x00A1B5A0 CNavigatorAStar::GetRandomNavigablePos: READY
- Grades: RELOCATION_MATCH PASS both (1136 bytes).
- name_gate: FAIL (1): `?ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM@?A0x<hash>@@3VC3DVector@@A` at 0x013D27D0. The datum is an anonymous-namespace
  global (Ego_d dynamic initializer; NF494); landed siblings 0x00A1AD40 and 0x00A1E110 declare it with the same line and each has its own
  per-TU hash in the table. A third hash is unavoidable for a third TU and is not a different name. DEBT line.
- pk: 1 EQ (`C3DVector::Initialise` 0x0043CE90 through `--addrs`), 24 NOADDR, nothing leaf-referenced. Definer (a): 0. (b): Initialise
  beside its strong owner (DEBT).
- Source: headers only; the `namespace { extern ... }` line is the landed form. Test: body against 10 shared headers.

## 0x00A4CEC0 C3DAnimation2::CalcLocalTransformations and 0x00A4D330 C3DAnimation2::CalcLocalBoneTransformation: READY
- Grades: RELOCATION_MATCH PASS both, each row (1128 and 1083 bytes). name_gate: PASS, both.
- pk: 7 EQ, 11 NOADDR each. Leaf-referenced: ConvertTimeToFrames 0x00A52650, EQ. The five copies pk first left NOADDR (GFFastArcCos,
  GFFastSin, SetSlerp, both InlineGetKeyframeInterpolate) read EQ at their owners with `--addrs`.
- Definer (a): 0. (b): the old OWNER_LINK_HOLD. All copies are object-identical to the pick-any copies landed 0x00A4D770 and 0x00A4D920
  already emit at HEAD, so these rows add no new duplicate. SetSlerp's owner body has the same bytes with different relocation symbol
  names (the owner row's own spelling of a callee): a note for the owner port, not for these rows.
- Source: 2 engine headers, 5-line bodies. Tests compile the body against the shared headers with fixture data.
