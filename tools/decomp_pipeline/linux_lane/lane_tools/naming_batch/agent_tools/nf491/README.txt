NF481 tools (2026-11-28). New scripts first; the copied NF438 / NF443 tools follow with what changed.

NEW
  data_route481.py   standalone data-symbol route (gen481 restricted to DATA; usage docstring) -- for NF480 / later agents.
  scope_route481.py  standalone made-up-scope rename route (gen481 restricted to FREE / STATIC / MEMBER; usage docstring).
  master481.sh     serial driver: per batch census -> chain481 -> tablefix -> finalize -> tablefix -> UNITS.
  trackdry481.sh   tracker dry run in work/trk (copied table, apply_table with FABLE_ROOT=work/trk) with a per-address status diff.
  fullspell481.py  ENTRIES -> work/entries_full.tsv (full spellings by prefix; run first).
  classify481.py   work/entries_full.tsv -> work/classified.tsv: full spellings (ENTRIES cut them at 160 chars; resolved from reloc_bindings.tsv /
                   tracker OPEN.tsv; 0 misses), llvm-undname of both, caller / PDB kind (free, member, static, virtual, ctor, dtor, op, vtbl,
                   data, C data `_x`, C fastcall `@x@N`).
  ast481.py        the locator. Replaces ast438.py (libclang Python bindings are not on the lane; installing them was refused). Runs
                   `clang -fsyntax-only -Xclang -ast-dump=json` (NF438 precheck flags) per caller row and records the stand-in
                   declarations (by clang mangledName), every DeclRefExpr / MemberExpr to them, every call (callee / base / argument
                   extents, implicit this, the enclosing function with its mangled name), the PDB symbol's declarations anywhere in the TU
                   and the PDB class's definitions anywhere. JSON omits `file` when unchanged, so the file is tracked in document order.
                   Gap: CXXConstructExpr carries no decl id, so constructor calls cannot be located (one reason special members stay
                   residue).
  gen481.py        the generator (docstring has the shapes): FREE (P free, any namespace), STATIC (free stand-in -> static member, same
                   ABI), MEMBER (stand-in class member, or a one-argument __fastcall stand-in -> thiscall member, through the bodiless
                   class + reinterpret_cast form, `Q::M` for a virtual P), DATA (extern of the PDB type in its namespace / bodiless class;
                   a type pun at each use when the types differ, ruling R481-1). Declaration modes: BODILESS (r3), VISIBLE (P already
                   declared by an included header: callee requalified only), MODEL (P added at the end of the row's own model of Q, as
                   NF438's model edit). q1 friend lines for non-public P (calling class or plain free caller). Argument / return
                   adaptation (T*<->T&, integer <-> enum, class pointer casts, `(&call)` for a T& result). Every reason it declines a line
                   goes to RESIDUE.tsv; TRIAGE.tsv groups them into families.
  pre481.sh        clang -fsyntax-only precheck (NOWCHAR), one PASS / FAIL / TOOLCHAIN_ONLY line per file.
  mkb481.py        batch dir from generator output (rows/, orig/rows, orig/tests, rows.txt, renames.tsv, testhits.tsv).
  predef481.sh     definer targets of a batch: precheck only (coordinator 2026-11-28: HEAD compiles of definers / census rows take NO locks).
  runpair481.sh    NF443 runpair.sh, rewritten: clean.py instead of `rm -rf`, runs from work/rsroot (symlinked src / include / tests,
                   COPIED catalog + oracles) with FABLE_ROOT=rsroot so nothing can reach the repo.
  gates481.sh      pk (pkgate438), definer objects (defobj.py), /FORCE link (linkgate438), xrcheck438; releases definer locks after.
  linkv481.py      link verdict with the NF302 Q2 allowance (a new unresolved name is fine when it renames an old name that was
                   unresolved at HEAD: data targets without a row, definers locked by NF480).
  chain481.sh      runs the gate chain serially per batch (one heavy job at a time).
  tablefix481.py   table lines from the compiled census (ref_scan REFS.tsv): delete / rewitness / add, TABLE_CHANGES v HAND_TABLE_CHANGES,
                   HOLD when the census is not conclusive and the witness is a batch row.
  finalize481.py   ACCEPT / HOLD split, RESULTS.tsv (self symbol in old / new, `; target <addr>`), SELF_SYMBOLS.tsv (five columns),
                   head/payload.json (HEAD sources only; the oracle stays in work/).
  triage481.py     TRIAGE.tsv and STATUS.tsv for every ENTRIES line.

COPIED AND CHANGED
  all *.py / *.sh  hard-coded scratchpad 40effb6c-... -> 5221bbec-..., agentNF438 / agentNF443 -> agentNF481; lock owner NF481 in nf.py /
                   rebind443.py.
  ref_scan.py      `@name@N` identifiers; one token set per source (the per-symbol regex scan of 57k sources took > 10 min); rows locked
                   by another agent are not compiled and are reported (column locked_not_compiled); no test compile for the census.
  namegate438.py   name_gate.py runs from work/rsroot with S=work/fakeS, FABLE_ROOT=rsroot, LANDVERIFY_WORK=work/lv: name_gate writes its
                   compiles to $S/wine/ng, which is outside the agent folder (RULINGS R481-5).
  runpair.sh / run443.sh  superseded by runpair481.sh / chain481.sh (they used `rm -rf` and `wait`); not used.

ROUND 2 (2026-11-28)
  sel481.py        candidate rows for a new batch from a gen481 PLAN: drops rows already batched, rows / targets in any pending
                   RESERVED.tsv (R480-1), rows another owner locks, rows binding a target an existing batch binds, and (transitively)
                   rows sharing a target with a dropped row. Read-only.
  refin481.sh      redo master481's light tail on a gated batch (no compiles): fold the hold split back (finalize481 --fold-only),
                   xrcheck438 + xr2_438, tablefix -> finalize -> tablefix, UNITS.
  zs481.py / zsrun481.sh  NF344's VC7.1 `cl /Zs` precheck (ruling D1), LANDVERIFY_WORK redirected to work/lvzs. Control run: a broken
                   file gives ZS_FAIL rc=2 with the C2065 / C2059 errors, a good one ZS_OK (work/zs_ctl.log).
  symcache_seed481.py  seeds ref_scan's source-hash symbol cache (work/symcache/<sha1>.syms) from an earlier census payload + wd.
  abicut481.py     R481-3 cut by script (`ret N` of the target v each spelling's stack cleanup); evidence/abicut.tsv.
  ref_scan.py      + the symbol cache: key = sha1(source path + compiler flags + text); CACHE481_RESET=1 rebuilds it.
  ast481.py        + sha1 of each source (the generator refuses a row whose source changed since the locator ran); + the enclosing
                   function of every data reference (DATA friend lines).
  gen481.py        + GEN481_MODES route filter; AST481 input; R481-1 split (scalar / pointer: the PDB type with no cast; a class with a
                   shared header: residue for the class-port route; else the pun); destructor calls (`p->Q::~Q()` on a bodiless
                   `virtual ~Q();`) with a destructor-identity guard; nested-class guard (an outer scope that is a PDB class); DATA friend
                   lines for protected / private static data; a row array of T bound to a PDB T: `(&Q::M)` (const_cast when the PDB
                   element is const); one bodiless declaration per class (later ones folded in); a top-level forward declaration with the
                   PDB class-key no longer blocks the bodiless definition; duplicate member inserts deduped; a stand-in that is a member
                   of a class-template instance is template residue; NF281 D1 friend checks (class in pdb_class_keys and the row's own proven
                   class; a free-function friend only as the row's agree_pdb self name). Backups gen481_v1..v6.py.
  xr2_438.py       a row with no new object (SRC_FAIL) keeps its BAD line instead of crashing the batch.
  finalize481.py   --fold-only.
  triage481.py     gen14 (TRIAGE_GEN), batch renames checked first, b4 counted as landed, class-port lines for NF482, R481-7 suspects.
  pull481.py       take rows out of an ungated batch (files via clean.py, census symbols rebuilt, locks released) and log them in
                   batches/PULLED.tsv; finalize481 forces a HOLD for any PULLED row of an already-gated batch.
  recensus481.sh   rerun the census (scope-token candidates) for gated batches, then refin481.sh.
  ref_scan.py      round 2: a candidate source must also name every scope token of the mangled name that no shared header names
                   (superset kept; checked against every round-1 REFS address); `--dry` prints candidate counts / rows, no compile.
  dtorsym481.py    destructor-call rows: the new object adds no ??_G / ??_E / ??_7 over HEAD (b6 evidence/dtorsym.txt).
  linkv481.py      round 2: implements its docstring's exception (an old name still bound only by batch rows that do not rename it).
  xr2_438.py       round 2: a DIR32 value is resolved as retail value minus the addend the new object stores at that offset (a member
                   displacement such as `[obj+0x54]`), then must equal the target exactly.
  summ481.py       batch table + HOLD reasons for NOTES; notes481.sh assembles NOTES.md from work/notes_*.md and summ481.

NF485 (2026-11-29). All NF481 tools copied with agentNF481 -> agentNF485 and lock owner NF481 -> NF485 (nf.py, rebind443.py,
finalize481.py, pull481.py, ref_scan*.py, sel481.py, predef481.sh, gates481.sh). New:
  open485.py       which STATUS.tsv lines are still open at HEAD: <status.tsv> <trk_rec.json> <classified.tsv> [status filter].
  ast485.py        ast481 + `-Wno-address-of-temporary` and the clang-only "deleted function ... cannot override" errors moved to
                   msvc_errs, so rows using MSVC extensions get located (the row precheck then goes NF300 D1 / NF305 Q2: cl /Zs and the
                   same clang error on HEAD). Also reads CLASSIFIED=<tsv>.
  strictpair485.sh the r449d strict check: vland --recheck-landed with LANDVERIFY_STRICT_HEADERS=1 on runpair481's HEAD / new payloads.
  master485.sh     master481 without the vland pair (run runpair481 + strictpair485 first): census -> objgate -> name_gate -> pk / link /
                   xrcheck -> xr2 -> linkv -> tablefix -> finalize -> tablefix -> UNITS.
  abicut485.py     R481-3 cut: abicut481 + `@x@N` C fastcall names, by-value class sizes (struct_layouts_egor), VC7.1 __fastcall rule
                   (only integral / pointer args in ecx / edx; class by value and float on the stack), a tail jmp followed, and a register
                   check (does the callee read ecx / edx before writing them) that splits BOTH lines. evidence/abicut485.tsv.
  dtorid485.py     R481-7 destructor identity: caller catalog class, vftables the target stores (rtti-vtables), RTTI base relation, PDB
                   name sets for the caller class's own destructor; sweep of T1 ??1 spellings on several targets. evidence/dtorid485.tsv,
                   dtor_multi485.tsv.
  status485.py     STATUS.tsv for every line NF485 touched: batch verdicts (c1 / c2 and their _hold dirs), gen15 residue reasons, the
                   R481-7 dtorid485 and R481-3 abicut485 verdicts, the R481-11 line.
  CHANGED (NF485): finalize481.py: RESULTS reasons say "NF485 <b>" and end "r449d strict: no PASS -> HEADER_POLICY flip; callee targets
                   <addr>". There is no `; target` (these are not binder rows, so the lander checks each row's own self symbol, and every
                   `new` is the full decorated self symbol from the compiled object). tablefix481.py: notes say "NF485 <b>".

NF487 (2026-11-29). Tools copied from NF485 with agentNF485 / agentNF481 -> agentNF487 and lock owner NF487. New:
  gen487.py        gen481 + fixes and shapes:
                   (1) `@x@N` C fastcall types: the `__attribute__((fastcall))` suffix is stripped before the parameters are split (the
                       greedy regex had put it into the last parameter, so every one-object `@x@4` stand-in failed the objarg test);
                   (2) objarg shape: a virtual P is called qualified (`Q::M`), as the MEMBER path does;
                   (3) M2F: a thiscall stand-in with no parameters -> P __fastcall free / static taking the object (pointer / reference),
                       or a parameterless static when the call object is `this`;
                   (4) STD2FAST: __stdcall stand-in -> static __fastcall P when every P parameter is stack-passed under the VC7.1 rule;
                   (5) NESTDTOR: R481-7 base-destructor lines (env R4817=<file of "caller target">) on a nested PDB class get an outer
                       bodiless class;
                   (6) ADDR (R485-2 pilot, env ADDR_ROWS=a,b): an address-taken allocator -> reinterpret_cast<row pointer>(&Q::Alloc);
                   (7) precise decline reasons for stdcall / cdecl / `@x@0` stand-ins (no object at the call site);
                   (8) forward declarations for the new shapes use the row's own class key when the row defines the type later.
                   PLAN mode column carries +M2F / +STD2FAST / +NESTDTOR / +ADDR. Backups gen487_v1 / v2.
                   Regression control: on NF485's locator output, every gen481 PLAN line and row file reproduces byte-identically.
  s1res487.py      generator residue restricted to the step-1 lines (NF485 abicut485 + R481-7), with the abicut verdict.
  strictpull487.py after strictpair485: rows strict PASS -> HEADER_POLICY are appended to batches/PULLED.tsv (finalize forces HOLD) and the
                   census symbol list is rebuilt without them.
  chain487.sh      strictpair485 -> strictpull487 -> master485, serial (run runpair481 first).
  evid487.sh       copies a batch's gate logs from work/ into batches/<b>/evidence.
  triage487.py     TRIAGE.tsv for the 159 residue-next lines: EXT / PORT / RESEARCH / BATCH / HELD with the gen487 reason.
  status487.py     STATUS.tsv for every line NF487 touched.

NF489 (2026-11-29). NF487's tools copied with agentNF487 / agentNF485 / agentNF481 -> agentNF489 and lock owner -> NF489. New:
  setup489.sh      sandboxes work/rsroot, work/trk (symlinked repo dirs, COPIED catalog + oracles), work/fakeS, work/symcache (NF487's copy).
  rscat489.py      work/rscat: a sandbox root whose oracles / catalog copies carry the coordinator's landing-time changes (catalog Module,
                   auto-re-candidates label, self_symbols line; each old value asserted), so name_gate can be read as after landing.
  name_gate489.py  the repo name_gate.py with ROOT from NG_ROOT (labels / bindings from the rscat sandbox); used only via namegate489.
  namegate489.py   namegate438 + R484-6: the new row is graded against its NEW self (batches/<b>/selfren.tsv); `row does not match` and
                   TIMEOUT count as FAIL; the new run takes batches/<b>/tests/<a>_test.cpp when present; NG_ROOT=<sandbox> writes
                   evidence/ng489_cat + namegate_cat_summary.tsv (finalize489 accepts NO_WORSE there when the raw run is WORSE only
                   because of the catalog label).
  gate489.py       gate438 objgate + self renames: a rename whose old symbol the HEAD object DEFINES is checked in the DEF set only.
  ref_scan489.py   ref_scan with the R487-2 candidate rule: a scope token is waived only when a rebuild/include header declares the
                   member's identifier inside that class (class / struct body of the innermost scope, `class Outer::Inner` included);
                   otherwise every scope token must be in the row's own text. --oldrule (NF481 round-2 rule), --dumpcand <json> (all
                   uncapped candidates), --waived, --also a,b (rows compiled for every symbol: witnesses, one object per Option S TU).
  recall489.py     recall control for ref_scan489: every (cached HEAD object, member symbol) pair is a known reference; counts HIT / LOST
                   (old rule had the row, new rule drops it) / MISS_BOTH (the identifier rule's own limit). Result: 0 LOST of 20,700.
  census489.sh     background wrapper for one ref_scan489 census (no locks).
  runpair489.sh    runpair481 with `timeout 900` on each vland launch. pairchain489.sh: runpair489 -> strictpair485 per batch.
  gchain489.sh     census (ref_scan489) -> namegate489 -> gates481 (pk / link / xrcheck) -> xr2_438 -> linkv481, per batch.
  finalize489.py   finalize for self-change units: RESULTS old / new = HEAD / new self, SELF_SYMBOLS new self, UNITS from UNITS.tsv_in
                   (a unit holds when any row holds), r449d strict flip = hold, graded-self check (full / prefix / bare leaf against
                   the new object's DEF set), self lines skipped in xrcheck, HOLDS.tsv manual holds, no `; target`.
  trackdry489.sh   trackdry481 + SELF_SYMBOLS applied to work/trk's self_symbols.tsv (reset from the repo each run) + per-address diff.
  rank489.py       self-retype family ranking (llvm-undname, no compiles): signature_unique / both rows -> work/pilot/{rows,families,pairs}.tsv.
  pilotpick489.py  pilot candidates: one differing position, table lines of the old self, identifier census size, stay-off flags.
  sr489.py         the self-retype generator (clang JSON AST locator): ptr2ref / cv_add / cv_drop / int at a parameter or the return,
                   in the self's declaration + definition (+ body uses for ptr2ref) and in each unit caller's own declaration (+ the call
                   argument for ptr2ref). Declines header-declared callers, macro locations, ret ptr2ref. Gap: the locator does not apply
                   the row's CompilerFlags (a /Gr row's YI self is not found).
  mkb489.py        batch dir from sr489 output by unit (rows, orig, renames, selfren, UNITS.tsv_in, route.txt).

NF491 (2026-11-29). NF489's tools copied with agentNF489 -> agentNF491, lock owner -> NF491, the NF488 stay-off glob -> agentNF490, the
setup cache source -> agentNF489/work/symcache. New:
  sr491.py         sr489 + each source parsed with ITS OWN catalog CompilerFlags (/Gr -> -msse2 -Xclang -fdefault-calling-conv=fastcall,
                   /Gz, /TC, /GR-, /MD; role `test` takes none), ptr2ref holds (PointerToBoolean, `!p`, `== 0` / `!= 0`, reassign, ++ / --,
                   index, pointer arithmetic, `&p`, default argument, a null constant at a caller, non-call references), several spec lines
                   on one source in one pass, ptr2cref (`T *` -> `const T &`), cls (R489-3 class pilot: the PDB class type, a forward
                   declaration before the row's top-level declaration, hold on member access / deref), `// Naming (NF491 sr491)` note.
                   Regression control: NF489's p1 spec reproduces every p1 row byte-identically apart from the note line.
  mkspec491.py     units from pick491 candidates + census REFS (several REFS files, later overrides): holds (flags, TOO_MANY, table witness
                   outside the unit, locked / NF490 / T3 / THIN caller, a caller in another unit, > N rows); change per position
                   (`ptr2ref` -> ptr2ref / ptr2cref / hold on a dropped const; `auto` -> cv_add / cv_drop / int).
  pick491.py       wave candidates by family regex (every differing position in the family), current self_symbols check, stay-off and
                   OLDPDB / NEWNOTPDB / HDR / INCL flags.
  mkb491.py        mkb489 with one line per address (multi-position rows) and a route text override.
  lockpre491.sh    lock first, then clang-precheck HEAD + new of each batch row (one call); grades go in a later call.
  chain491.sh      runpair489 -> strictpair485 -> gate489 -> gchain489 (ref_scan491) -> newname491, serial (one heavy job).
  finalize491.py   finalize489 + `NF491` reason prefix + a prefix leaf cut at a scope boundary (`?M@Q`) accepted when exactly one DEF starts
                   with it. NB: it rewrites <b>_hold/RESULTS.tsv; keep earlier manual holds elsewhere or re-add them.
  tchg491.py       TABLE_CHANGES for a finalized self-retype batch (replace old -> new where the witness is in the unit).
  newname491.py    new-name census: self_symbols / full Leaf / DEF of the new spelling at another address, DEF / UND from compiled objects
                   (work/rs_*, wd_*, ho_*), UNREAD where only the symbol cache has the row; includer check (a source / test #including a row).
  headobj491.sh    HEAD compiles (census type, no locks) of named rows into work/ho_<tag>, for newname491's UNREAD rows.
  ref_scan491.py   ref_scan489 + template scopes: `?$Name@<args>` requires Name (and a single plain class argument V<Name> unless waived);
                   the encoded arguments are never row text (ref_scan489 made every CPersistTraits<T> member census NONE).
  hdrdecl491.py    task 1b, slow form: per row, the landed TUs naming the identifier parsed with their own flags (cap) for a declaration of
                   the old spelling located in rebuild/include.
  hdrdecl491s.py   the fast form: each header naming the identifier parsed alone (stub TU); opt-in-guarded / non-parsing headers then through
                   their direct includers (cap). NB: one process per output directory (the stub file sits next to the output).
  hdrtext491.py    text screen for UNKNOWN_CAP rows (a header `<identifier>(` whose differing parameter spells the old type).
  hdmerge491.py    merge hdrdecl outputs; --text turns UNKNOWN_CAP + TEXT_CLEAN into CLEAN_TEXT (pointer -> reference waves only).
  trkbase491.sh    tracker baseline for trackdry489.sh (work/trk_base_rec.json).
  status491.py     STATUS.tsv for every entry touched.
  censusv491.py    the post-census gate finalize491 does not read: every old spelling NONE in work/rs_<b>/REFS.tsv, no TOO_MANY / NOT_COMPILED /
                   locked line (batches/<b>/evidence/census_verdict.txt).
  relink491.sh     linkgate438 + linkv481 rerun on a batch's final rows.txt (after finalize trimmed it).
  hdrcount491.py   task 1b count: merge of every hdrdecl pass + hdrtext491 -> evidence/hdr_count.tsv.
