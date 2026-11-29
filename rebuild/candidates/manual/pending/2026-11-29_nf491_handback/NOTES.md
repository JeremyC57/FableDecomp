# NF491 hand-back (2026-11-29): self-retype waves (continuing NF489)

## Setup
- NF489's tools copied in (tools/), `agentNF489` -> `agentNF491`, lock owner -> NF491, the NF488 stay-off glob -> NF490
  (`$S/w22/agentNF490/batches/*/rows/`), setup489.sh's cache source -> `$S/w22/agentNF489/work/symcache` (1,902 entries).
- Coordinator correction (2026-11-29): `input/retype_rank.tsv` / `retype_pairs.tsv` do not exist; the per-row family table was rebuilt by
  script (tools/rank489.py over input/SELF_EDIT_CLASSES.tsv -> work/rank/rows.tsv) and every pick drops rows whose CURRENT
  self_symbols.tsv symbol differs from the snapshot's landed_self (the 14 NF489 p1 rows and any later landing): tools/pick491.py.
- Symbol cache caveat: keys are source + flags + text; a header landed since an entry was cached is not seen (ref_scan's own note).

## Task 1: generator flags (sr491.py) and the header-declared count (hdrdecl491.py)
- sr491.py = sr489 + each source parsed with ITS OWN catalog CompilerFlags. `/Gr` needs `-msse2 -Xclang -fdefault-calling-conv=fastcall`:
  clang 18 applies a fastcall default only when the target has sse2 (without -msse2 the flag is silently ignored and the self stays `YA`).
  Static members become `SI` as under VC7.1 /Gr. /TC -> `-x c`, /GR- -> -fno-rtti, /MD -> _DLL / _MT, else _USE_ANSI_CPP.
- Regression control (evidence/regress_sr491_*.tsv): sr491 over NF489's spec (sp1.tsv, against p1/orig/rows) reproduces all 14 p1 rows
  byte-identically apart from the note line (0x00A36010 differs only by NF489's hand const_cast), and now locates 0x004138D0 (`YI`).
- Further sr491 changes: ptr2ref holds (null test, reassign, index, `&p`, default argument, a null constant at a caller, non-call
  references); an identity compare `q == p` with a non-null pointer stays `(&p)` (0x006473B9, landed by NF489, is that shape); several
  spec lines on one source are applied in one pass.
- **Header-declared count (hdrdecl491.py, then the faster hdrdecl491s.py + hdrtext491.py):** the old self spelling is looked for as a
  declaration located in rebuild/include, (a) in each header parsed alone through a stub TU, (b) for opt-in-guarded or non-parsing headers,
  in the landed TUs that #include them (each with its own flags, so opt-in macros are seen), cap 40. Validation on the slow pass's
  23 rows: same verdicts (5 HEADER, 14 CLEAN_PARSED, 3 CLEAN_NOHDR, 1 CLEAN_PARSED -> CLEAN_STUB). UNKNOWN_CAP rows (too many includers)
  go through a text screen (hdrtext491: every `<identifier>(` in a header with the old parameter type at the differing positions); its
  validation caught 2 of 5 known HEADER rows only (the misses are wchar_t typedef, std template and return shapes), so TEXT_CLEAN is
  used for the pointer -> reference waves only (class-pointer types are not typedef'd), never for integer / cv rows.

## Census fix: template scopes (ref_scan491.py)
- ref_scan489's R487-2 scope rule required every scope token of `?M@?$CPersistTraits@VCWideString@@@@...` in the row text, including the
  encoded template argument `VCWideString`, which no source spells: every CPersistTraits<T> member census came out NONE (the self's own
  object never became a candidate). 0x0057A3CD's table witness 0x0057F109 showed it (a witness not in the NONE unit).
- ref_scan491: a `?$Name` scope is required as `Name`, the encoded arguments after it are dropped (a single plain class argument `V<Name>`
  is required too, unless the symbol is waived by R487-2). Rerun at cap 300 (rs_tpl): 21 REFS, 2 TOO_MANY, 0 NONE.

## Pointer -> reference: the family includes pointer -> CONST reference
- rank489's family strips const, so `T *` -> `T const &` is in "ptr->ref same type". The first b1 run graded 22 rows NOT_EQ in objgate:
  the generated self was `AAV` where the PDB is `ABV`. mkspec491 now cuts per position: ptr2ref (const kept), ptr2cref (the PDB adds the
  referee const; sr491 writes `const T&`), hold when the PDB drops a const. 10 of the 21 ptr2cref rows then fail clang: the row writes
  through the parameter or passes it to a non-const stand-in callee (R489-3: revision-difference hold; listed in STATUS).

## Wave pipeline (per batch)
pick491 (family regex over work/rank/rows.tsv, current self_symbols, stay-off flags, hdr verdicts) -> compiled census of the old spellings
(census489.sh -> ref_scan491, no locks) -> mkspec491 (units = self + every census hit; holds: flags, TOO_MANY / NOT_COMPILED, table witness
outside the unit, locked / NF490 / T3 / THIN callers, a caller already in another unit, > 6 rows) -> sr491 -> clang precheck of the generated
rows (FAIL drops the unit) -> mkb491 -> lockpre491 (lock FIRST, then precheck HEAD + new, one call) -> chain491 in a later call (runpair489,
strictpair485 = r449d, gate489 objgate, gchain489 = post census + namegate489 + pk / link / xrcheck + xr2 + linkv, newname491) -> finalize491
-> tchg491 (TABLE_CHANGES: `replace old -> new` for each table line binding the old spelling to the self, witness in the unit).

## Batch b1: pointer -> reference (ptr2ref), 28 ACCEPT / 26 units
- 26 selves + 2 unit callers (0x004C7CF0 for 0x00520C80 OnThingKill, 0x00676BE0 for 0x008707A0 TransferBinaryIn). Every row: vland HEAD = new
  (RELOCATION_MATCH 24 / MATCH 4, test PASS), objgate ALL_EQ (`.drectve` equal), strict HEADER_POLICY -> HEADER_POLICY (27) / PASS -> PASS (1),
  name_gate NO_WORSE against the new self (26 rows drop one FAIL), pk OK, link PASS (duplicates 0 -> 0, new unresolved 0), xrcheck OK on the
  2 callers (self lines checked as the graded self: the new object defines exactly the new self), post census: the old spellings NONE outside
  the units; new-name census: 0 conflicts (the 6 rows the symbol cache could not read were compiled at HEAD, tools/headobj491.sh: all UND).
- TABLE_CHANGES: 2 replaces (OnThingKill @ 00520c80 witness 004c7cf0; CThingComponentSet::TransferBinaryIn @ 008707a0 witness 00676be0).
- The first b1 run carried 22 pointer -> CONST reference rows generated as `T&` (objgate NOT_EQ, `AAV` v the PDB `ABV`); they were moved to
  b1_hold (locks released) and regenerated as ptr2cref: 9 of them pass and are in b2, 10 fail clang (row writes through the parameter or
  passes it to a non-const stand-in callee: revision-difference holds), 0x00762AB0 drops a const (hold). 0x006E5800's prefix leaf
  `?AddPersonToConversation@CScriptConversationManager` (no trailing `@`) was a finalize false hold: finalize491 now accepts a prefix leaf cut
  at a scope boundary when exactly one DEF starts with it.

## Batch b2: pointer -> reference, the rest + ptr2cref, 28 ACCEPT / 22 units
- 19 ptr2ref rows (incl. 14 CPersistTraits<T> selves, 6 TransferOut + 8 TransferBinaryOut, found by the template-scope census fix,
  several with three positions each; engine/CPersistTraits.h's primary template declares all three members in the reference form
  (`TransferBinaryIn(CMemoryDataInputStream&, T&)`, `TransferBinaryOut(CDataOutputStream&, const T&)`, `TransferOut(CPersistContext&,
  CCharString&, const T&)`, lines 52-67), so no shared header declares the old pointer form: their CLEAN_TEXT verdict is backed by that read) + 9 ptr2cref rows (`T *` -> `const T &`); 6 units carry a caller.
- Gates as b1: vland HEAD = new RELOCATION_MATCH 28 / test PASS, objgate ALL_EQ 28, strict HP -> HP 25 / PASS -> PASS 3, name_gate NO_WORSE 28
  (23 drop a FAIL), pk OK, link PASS, xrcheck OK on the callers, post census NONE outside the units, new-name census 0 conflicts.
- TABLE_CHANGES: 5 replaces (targets 0040fa20, 004ea26b, 0057a3cd, 0067f7d0, 008328d0, each witnessed by its unit caller).
- Held from the b2 set: 0x006859F0 (an explicit-specialization definition the locator does not edit: generator gap), 0x00AEE560 (clang
  -Waddress-of-temporary in the row itself; not cleared by the precheck rule).

## Batch b3: const and integer width / sign / bool, 30 ACCEPT / 30 units of one
- 15 `cv_add ret` (mostly `CCharString` -> `const CCharString` by-value returns, `?A` -> `?B`), 14 integer positions (7 p0, 3 ret, 1 p1, and
  one row with cv_drop p2 + int p1), 3 cv_drop / 1 cv_add parameter rows. The hdr check for this wave is parse-based only (no CLEAN_TEXT).
- Gates: vland HEAD = new (RELOCATION_MATCH 25 / MATCH 5, tests PASS), objgate ALL_EQ 30, strict HP -> HP 29 / PASS -> PASS 1, name_gate
  NO_WORSE 30 (29 drop a FAIL), pk OK, link PASS (duplicates 0 -> 0, new unresolved 0, 33 new names defined), post census of the old
  spellings NONE outside the units. TABLE_CHANGES: none (no table line binds an old spelling; several new spellings already had lines).
- **Tests are not always standalone.** 10 b3 rows' landed tests link against the row object and declare the self (first run: test
  LINK_FAIL on 0x006815D0 and 9 GetChunkDescription / GetChunkInfo rows). sr491 ran over those tests as role `test` (no flags, as vland's /Od
  test compile) and the edited tests are in batches/b3/tests/ (prechecked, then the chain was rerun: all PASS). The ptr2ref tests of b1 / b2
  happen to be standalone models (no edit needed; all PASS).
- **b3_hold (17):** 10 virtual GetChunkInfo overrides (base slot in the row model returns CCharString; R491-3); 4 integer rows whose bytes
  move (0x007234C0 `unsigned long` -> `long` DIFFER 169v169, 0x007BBA50 / 0x008640C0 / 0x008640F0 `long` -> `bool` returns DIFFER 22v25 /
  31v34: revision-difference holds); 3 new-name conflicts (0x00A5C5C0: 0x00A5C570 defines an inline COMDAT SetCapacity under the new
  spelling; 0x00B50C80: 0x00BB6B50 defines a noinline stand-in AddWeatherMask body under it; 0x00C1BC00: the new spelling is 0x004C7580's
  full Leaf and DEF, identity research).

## Task 3: class-type pilot (R489-3), batch c1
- Screen (work/w4_selfonly.tsv, g_w4so): TYPES_ONLY, one position, reference / pointer to a non-template class -> a PDB class reachable by a
  forward declaration (global or namespace scope; nested-class targets skipped), no T3 / lock / NF490 / THIN / INCL flag: 26 rows.
  - 16 declined by sr491: 15 reach into the parameter (arrow member access 6, other member-expression uses 9) and 0x00BDD0E0 is
    declared in a shared header (a header edit: listed with the task 1 HEADER rows);
  - 8 fail clang with the PDB class: the parameter flows into code typed for the stand-in (C2DVector -> C3DVector into a C2DVector
    callee, CThing -> CThingAICreature compared with CThing*, SDecalData -> CCompositeBlendDesc assigned, a CIntelligentPointer built
    from it, CAddMeshDesc passed to the stand-in, a script ctor);
  - 0x00AF4530 (`NParticleEngine::CCharString` -> `::CCharString`) cannot be spelled without renaming the row's own stand-in namespace
    class, which its callee CreateComponent also takes: held;
  - 1 row reaches the gates: 0x00946E10 CAIStateGroup_WanderAroundShops::InitStateGroup(CAIBrain&, ...) -> (const CWorld&, ...), the
    parameter unused; `class CWorld;` forward-declared before the row's class model. Census of the old spelling: REFS only the self; no
    table line binds it (unit of one).
- Result: the class family is not a generator wave: 25 of 26 rows need their own code changed (R491-4 proposes booking it as port lines).
- **c1: 1 ACCEPT (0x00946E10).** vland HEAD = new RELOCATION_MATCH / test PASS, objgate ALL_EQ (`.drectve` equal, no COMDAT change), strict
  HEADER_POLICY -> HEADER_POLICY (the bodiless `class CWorld;` does not flip it; HEAD already HEADER_POLICY), name_gate 8 -> 7 NO_WORSE (the
  self's FAIL goes; the forward declaration adds no LOCAL_CLASS line), pk OK, link PASS, post census NONE for both spellings, new-name census
  clean. A virtual self: no landed object names the old spelling (no `??_7` of the class emitted anywhere in the census), so the slot moves
  with the self. T3 debt: none (a forward declaration of a class with a header, not a local model).

## Post-checks after the advisor review
- **Post census verdict (tools/censusv491.py, batches/<b>/evidence/census_verdict.txt):** every old spelling of every ACCEPT row is NONE in
  the batch census with its unit's rows left out (b1 26, b2 22, b3 30, c1 1 old spellings; BAD 0), and no census line is TOO_MANY /
  NOT_COMPILED / locked. finalize491 does not read this file; it is the census gate.
- **Link reruns on the final sets (tools/relink491.sh):** b1 (28 rows; the first verdict was on 50) and b3 (30; first on 33): duplicates 0 -> 0,
  new unresolved 0, PASS (26 / 30 new names defined). b2 (28) and c1 (1) were linked on their final sets. b1's objgate / pk / namegate /
  xrcheck evidence files still list the 22 rows moved to b1_hold (their lines are not ACCEPT evidence).
- **b1_hold** now lists only its 13 rows with their real reasons (10 ptr2cref clang failures, 0x00762AB0 dropped const, 2 unit callers);
  the 9 rows that landed in b2 were taken out (their stale b1-run files are in work/b1hold_moved/).
- **0x004138D0** (the /Gr row NF489's locator missed) landed in b3: `char *` -> `const char *` (cv_add p0), census NONE, no const_cast needed,
  objgate ALL_EQ.

## Tracker dry run (tools/trkbase491.sh + trackdry489.sh b1 b2 b3 c1; evidence/trackdry_all.txt v evidence/trackdry_base_headnow.txt)
- apply_table: 0 misses, multi-target 1 -> 1 in every file; SELF_SYMBOLS applied 28 / 26 / 30 / 1 (b2's 2 caller rows without a
  self_symbols line were dropped from its SELF_SYMBOLS.tsv: their symbol column was empty).
- Against HEAD now: agree_pdb 31,339 -> 31,399 (+60), split_fixable 4,303 -> 4,294, split_unknown 6,226 -> 6,208, agree_unverified
  4,072 -> 4,054, rtti_identified 2,320 -> 2,305, T3 19,838 -> 19,777, T1 1,683 -> 1,702.
  - Status changes: split_fixable -> agree_pdb 27, agree_unverified -> agree_pdb 18, rtti_identified -> agree_pdb 15, split_unknown ->
    split_fixable 18.
  - **T1 +19:** the 18 split_unknown -> split_fixable targets: the self is now the PDB spelling, and 19 OTHER landed rows still bind their own
    stand-in spellings (not the self's old spelling, so not unit members: R489-1). They are T1 caller respells now (8 signature, 5
    standin_alias, 6 other), listed with their witnesses in evidence/trackdry_t1_remaining_callers.tsv: the next caller-respell queue.

## Housekeeping and disclosures
- **Precheck order:** every generated row was clang-screened (pre_g_*.log) BEFORE its lock, to drop failing units before batching; the
  binding prechecks of every landed row (HEAD + new, and b3's 10 edited tests) ran in lockpre491 / pre_b3t AFTER the lock was mine, in a call
  before any grade of that row.
- **The first `finalize491 b1` ran without S exported:** its lock calls printed "S not set" (LOCK_LOST); the locks were in fact still mine
  (claimed by lockpre491). The holds were released and the ACCEPT locks re-checked by a second run with S exported.
- **Jobs:** VC7.1 jobs ran one at a time (censuses, chains, headobj). clang-only scans (hdrdecl491 / 491s, hdrtext491) and the tracker ran
  beside them.
- **PIDs I killed (all mine):** the slow hdrdecl491 runs (twice), the first hdrdecl491s wave run, hdrdecl491s instances superseded by a split,
  and the first b3 chain (chain491.sh, its gchain489.sh and the `timeout` wrapping namegate489) after its vland showed the test LINK_FAILs.
  No other process was touched; no pkill / killall / wineserver -k.
- **Stub-file collision:** two hdrdecl491s processes briefly (~10 s) shared work/hdall/ (one stub file). The rows the first process wrote in
  that window (13 rows around 0x006EABB0..0x006F8390) were rerun alone (work/hdall3) and that result replaces them.
- One `sleep 0` slipped into a status command (no wait; noted against the no-sleep rule).
- No git, nothing written under /home/user/FableDecomp, no header changes, removal only through clean.py (the first b2 dir).

## Not reached / left for the next agent
- **`??` selves (80 of the held-unit lines):** constructors, operators and member templates (`??0`, `??$`) were not censused or generated:
  sr491 locates FunctionDecl / CXXMethodDecl only (a CXXConstructExpr carries no decl id, NF481's gap), so these stay `held-unit
  (HDR:unscanned)` in STATUS. The other 19 unscanned lines are T3-flagged rows.
- **Task 4 (R489-4, the 5 `_x@N` / `_x` lines) and task 5 (the 18 EXT lines):** not reached (STATUS `not-reached`, TRIAGE.tsv column
  nf491). 0x00AF4530 is both an EXT caller line and a class-pilot row (held, see above).

## Task 1b result: the header-declared count over all 1,540 signature_unique / both rows (evidence/hdr_count.tsv, tools/hdrcount491.py)
Merged from the cap-0 stub pass (all rows, its 13-row collision redo), the cap-60 slow pass (its first 600 rows) and the cap-40 wave passes,
HEADER > CLEAN > STALE > UNKNOWN per row, then hdrtext491 over the UNKNOWN_CAP rows:
- **HEADER 9 (parsed proof: header edits, listed, not done):** 0x00408C90 (CUserProfileManager.h:184, the known case), 0x00540320
  (NUISystem_CEditBox.h), 0x0054F4B0 (NUISystem_CText.h:47), 0x00560BB0 (CTCHeroOnlineScoreboard.h:137), 0x005DC020 (CAnimationSet.h:44),
  0x0083FCE0 (LHHttp2.h), 0x00BDD0E0 / 0x00BEAA30 / 0x00BEBED0 (rebuild/include/candidates/*_compiled.h).
- **SUSPECT 224 (text screen: a header declaration whose differing parameter spells the old type; possible header edits, unproven).**
- **Cleared 1,124:** CLEAN_NOHDR 195, CLEAN_PARSED 264, CLEAN_STUB 95 (parsed), TEXT_CLEAN 570 (text screen only: weak, it misses wchar_t
  typedefs, std templates, return shapes and template parameters).
- **Not cleared:** UNKNOWN_SPECIAL 171 (operators / special names with no plain identifier), STALE 12 (self already changed since the
  snapshot).
- So at least 9 rows, and at most 9 + 224 + 171 (+ the text screen's blind shapes), have their old signature in a shared header.
- 0x004138D0 (NF489's /Gr locator miss) is CLEAN_NOHDR and landed in b3. The wave rows were cleared by the parse passes (CLEAN_TEXT only
  for 22 pointer -> reference rows, R491-1); the 2 HEADER rows among the wave candidates (0x00408C90, 0x0083FCE0) were held.
