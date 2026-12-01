# Naming batch agent brief (tracker batches T1 / T2), consolidated 2026-11-23

This is the standing brief for the naming-tracker batch agents (NF28x and later). It replaces the scratch-only chain (NF214_BRIEF.md,
NF278 / NF282 / NF283 briefs) that the 2026-11-23 container restart wiped. Each agent's own `BRIEF.md` is a short prefix (scope, order,
new rulings) plus a pointer here; where the prefix and this file disagree, the prefix wins.

Owner (2026-11-22): "make it easier to track our naming progress ... and batch items that are easier to work together".
Owner (2026-11-23): "continue where the naming queue batches left off before reset".

## Paths
- `S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad`; `source $S/wine/env.sh` in every Bash call
  (Wine prefix, `FABLE_VC71` = cl 13.10.3077, `FABLE_EXE` = retail Fable.exe, `/run/user/0`, a persistent wineserver).
- Your folder: `$S/w22/agentNF<nn>/` (rows/, hdr/, orig/, evidence/, work/, tools/). Locks: `$S/w22/nflocks/<addr>/owner`.
- Shared toolkit (repo, read-only for you; copy into your tools/ if you change it): `tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/`:
  `lock.sh <AGENT> <addr> [release]`, `clean.py <your folder> <paths...>`. Write every other helper you need (precheck, objsec /
  cmpobj object diff, link check, vtable map, census, xsites) into YOUR `tools/` and hand it back: the coordinator commits useful ones
  to the toolkit so the next reset does not lose them.
- Donor debug builds are on the lane since 2026-11-23: `$S/pdb/debug tlc/` (FableWin.exe/.pdb, Ego_d.exe/.pdb, ego_r.exe, Ego_r.pdb).
  Read them for evidence (call order, call counts, which overload a caller binds); NEVER copy, commit or quote their bytes or the PDBs.
- PDB name sets in the repo: `ghidra_out/egor_pdb_names.tsv`, `ghidra_out/fablewin_pdb_names.tsv`; per-object function lists
  `ghidra_out/egor_obj_functions.tsv`, `ghidra_out/fablewin_obj_functions.tsv`; types `ghidra_out/struct_layouts_egor.tsv`.
- Tracker: `tools/decomp_pipeline/naming_status.py`, output `rebuild/candidates/manual/naming/status/` (SUMMARY.md, OPEN.tsv columns:
  target status tier fix klass n_spellings pdb_spelling self_leaf landed catalog source spellings). Table: `rebuild/oracles/reloc_bindings.tsv`
  (symbol, target, witness). Catalog: `rebuild/build_candidates.ps1` (find a row's files BY ADDRESS there, never by a remembered path).
- Queues: `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv`, `rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv` (ports: not yours).

## Reading list (in full, before your first compile)
This file; your BRIEF.md prefix; CLAUDE.md; docs/pipeline/ASM_RULES.md; tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md;
docs/COORDINATION.md; docs/pipeline/GOTCHAS.md (all of it); the landing READMEs of the batches before you
(`rebuild/candidates/manual/batches/2026-11-22_landing_nf281_282/`, `_nf283/`, `_nf284/`, `_nf285/`) and the hand-backs they point to
(`rebuild/candidates/manual/pending/<date>_nf<NNN>_handback/`, e.g. `2026-11-23_nf296_handback/`: NOTES.md, LESSONS.md, STATUS.tsv, evidence/).

## Hard rules
- Never write into /home/user/FableDecomp; never run git, not even read-only. Write only inside your folder.
- NEVER any sleep and NO foreground waits or links: launch grades / links / `cl /Zs` in the background (`nohup ... &`, save the PID),
  check them with `kill -0 <pid>` in a LATER call. Never `pgrep -f`, `pkill`, `killall`, `wineserver -k`; kill only PIDs you started.
- Every grade has `timeout 900` ON ITS OWN LAUNCH LINE (no outer timeout around a batch).
- Every source a grade compiles (unchanged HEAD sources and tests included) has its own passing precheck in an EARLIER call, after its
  lock is yours. Precheck = clang `-fsyntax-only` (write your own `tools/pre.sh`; `NOWCHAR=1` / `-Xclang -fno-wchar` matches VC7.1's
  default wchar_t and is accepted). Ruling D1: when clang fails ONLY inside toolchain headers (VC7.1 CRT / STLport / `<cwchar>` /
  iostream / `_assert` / `short wchar_t`) or on a shared-header FABLE_STATIC_ASSERT typedef redefinition, a VC7.1 syntax-only compile
  (`cl /Zs` with the row's flags and includes, background, `timeout 900`) passing in an earlier call counts. Record which check each source
  passed in work/pre_*.log. Precheck a row's landed test BEFORE you claim its lock.
- Claim a lock with `lock.sh` before ANY compile of that row (controls included); claim only rows you will compile; a lock held by
  another agent means skip that address and note it. Release every lock you no longer need (`lock.sh <AGENT> <addr> release`).
- NEVER `rm` / `rm -f` / `rm -rf` any variable path, not even a symlink in your own folder: use `clean.py`.
- Quote every heredoc delimiter (`<<'EOF'`). Absolute paths in every precheck.
- No `__asm`, `naked`, `_emit`; `volatile` only where retail used it. Any edit to an existing SHARED HEADER line goes under an opt-in macro
  with an equiv_check proof (`tools/decomp_pipeline/linux_lane/lane_tools/lane_merge/equiv_check.py old_tree new_tree out.tsv`, with S
  pointing INTO your folder, plus a planted-token control that must flag). Add-only opt-ins: declarations only, both PDB name sets agree,
  0 differing includers.
- No retail byte dumps (or donor-build bytes) in hand-back files. Names from two sources (both PDB name sets, or one PDB plus the retail
  call site / donor call); one retail address, one name, in the exact PDB spelling. Census every new symbol NAME (grep the landed sources
  and objects) before handing back: a same-TU helper under the new name with another body is a conflict.
- Stay off: other agents' entries and locks; the Codex pass 28 reserved rows (`pending/2026-11-22_codex_pass28/RESERVED.tsv`); held rows
  0x00B4D370 / 0x00BD3070, 0x00890250, 0x0091C080, 0x0052C7E0, 0x00A254A0, 0x00ADC190 / 0x00ADC250 / 0x00ADC4E0 / 0x00ADCB90 /
  0x00ADCE60, 0x00BE8E60 / 0x00BFBD80 / 0x00BE6090 / 0x00BFB590; everything in T3_PORT_QUEUE.tsv (unless your prefix sends you there to re-read).
- Disk is a fixed allowance: keep work/ small, delete build dirs with clean.py when done.

## What a fix is
An entry is an address whose PDB spelling (`pdb_spelling`) differs from what some landed row binds or defines. Fix in place, in each
row's OWN local model, the smallest change that makes the row bind / define the PDB spelling with the object bytes unchanged:
- T1 access / T2: `private:` / `protected:` labels, `virtual`, `const`, an existing `// Leaf:` line. Wider fixes are allowed when
  byte-identical, evidence-backed and recorded per row (ruling R1 examples: a const slot the PDB-const body forces; `virtual` on a
  non-polymorphic local model with the leading pad shrunk to keep every offset; a return type both PDBs give; a `friend` naming the real class).
- T1 standin_alias: a caller binds a stand-in alias (`Foo_<addr>`, `...Methods` / `_Retail` class, `struct T`, `Native::`): declare the
  real member (PDB signature) in the caller's local model, or use the shared header / an existing opt-in. The CCountedPointer DeleteData form
  is the landed `FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY` + `engine/CCountedPointer.h` hybrid (NF282).
- A stand-in that is a DIFFERENT function, or needs a port (stand-in class or parameter types, a new class header, a table change, a
  same-TU strong copy that already carries the PDB spelling, `mutable`): REJECTED.tsv or STATUS `skipped-port` with the reason (T3).
- If a vtable appears or changes, stop on that address and hand it back as a decision.

## Proof per changed row
- objsec / cmpobj HEAD v new object: every non-debug section, bytes and relocation lists equal under the respelled names (ALL_EQ),
  `.drectve` included; both function COMDAT sets SAME; vtmap of any emitted table unchanged.
- Link check: HEAD leaves the wrong spelling unresolved where the new set resolves it; never leave unresolved a reference HEAD resolved;
  no new duplicate definition with a different body.
- Recheck every changed row through vland (`python3 tools/decomp_pipeline/linux_lane/lane_tools/recheck.py <dir> <bare lowercase addrs>`
  then `nohup env LANDVERIFY_WORK=<your work dir> timeout 900 python3 -u tools/decomp_pipeline/linux_lane/lane_tools/vland.py
  <dir>/payload.json <dir>/oracle.tsv --recheck-landed > ... &` with FABLE_ROOT pointing at a copy of the repo tree that has your rows,
  or hand the recheck to the coordinator with a note). The oracle file holds retail bytes: keep it in work/, never in a hand-back file.
- E1: a row whose own precheck passes but whose unchanged landed test fails clang only in VC7.1 headers may be handed back with that noted
  (the landing recheck compiles the test with VC7.1).

## Hand-back (after about 60 addresses, or sooner when context gets heavy)
NOTES.md, LESSONS.md, STATUS.tsv (one line per ENTRIES address reached: done / done-partial / skipped-held / skipped-port / rejected +
reason), APPLIED.tsv, REJECTED.tsv, RENAMES.tsv (self renames + caller respellings), TABLE_CHANGES.tsv (action symbol target witness note;
actions delete / add / replace `old -> new` / rewitness), NAME_FIXES.tsv (address correct_symbol evidence wrong_spellings_seen), rows/
(`<addr>.cpp`, `<addr>_test.cpp`), hdr/ + orig/ for any header change, evidence/, recheck_final.log, rows.txt (one bare lowercase address
per changed row), tools/ (every helper you wrote), and the decisions you need. Keep every file current as you go: a restart can stop you.

## Standing rulings (accumulated)
- NF281 D2 / NF283 D3: a self move that would duplicate another row's strong same-TU copy is T3. NF281 D4: 0x0052C7E0 held until
  0x005367F3 is fixed (RELOC_CONFLICT). D1 (NF281): a `friend` naming a stand-in is held; a friend naming the real class lands.
- NF282 D1: the hybrid CCountedPointer form is accepted; D2: binder / owner self names are T3 ports; D3: pinned `// Leaf:` lines stay.
- NF284 D1: 0x00B94F90's self row is a T3 port with 0x0067F650 / 0x00A110D0 / 0x00A99FE0 / 0x00A9CB20; D2: standalone tests with stub
  definitions under stand-in names stay; D3: one address bound under two stand-in spellings is one entry, fix both.
- NF285 E2: in-place-shaped entries may be pulled first, but open every binder before classifying; record the order in STATUS.
- Identical-body equal-copy LNK4006 from folds is accepted; a RELOC_CONFLICT (one symbol, two targets) is held.
- NF291 Q4: a flat branch marked "GENERATED ... do not edit by hand" may take an add-only declaration opt-in (gen_class_headers.py keeps
  any header with a `FABLE_RETAIL_` mark, so a regenerate cannot drop it), with the usual equiv_check and planted control.
- NF289 / NF291 Q1: a table-only fix whose witness fails the clang precheck: compile the witness's HEAD object (D1 / D1b) and read what it binds.
- NF301: a tracker PDB spelling in the VC10 Dinkumware form (`_List_val`, `_Vector_val`, `_Tree_val`, ...) where the binders bind the
  STLport form is `done-equivalent`, not a fix target; a table-less global base may move into its PDB namespace in place when objsec is ALL_EQ.
- NF299 Q1 / Q2: a `friend` naming the real class after an alias-pattern `#undef` lands (NF281 D1); a full mangled `// Leaf:` replacing a
  bare one lands when the recheck payload follows it.
- NF299 Q3: `virtual` on a local base model (the PDB member is virtual, the binder calls it qualified) is allowed under R1 when the binder's
  TU emits no vftable / RTTI COMDAT for that class (no new `??_7` / `??_R` symbol), every member offset is kept (leading pad shrunk where
  the model was non-polymorphic) and objsec is ALL_EQ with the COMDAT sets SAME; anything else stops and is handed back.
- NF299 Q4: entries whose every binder binds through a class or scope found in neither PDB name set (or the wrong class) may be marked
  `skipped-port (census)` from a census script without opening each binder; commit the script in tools/, open 1 in 10 of them (and every
  entry where a binder includes a shared header that already declares the PDB member) and record the sample in STATUS.
- NF300 Q1: including an existing shared enum header above a local model and replacing a literal by its enumerator lands when objsec is
  ALL_EQ and the preprocessed diff shows only the enum, the parameter type and the literal changing.
- NF300 Q2: re-scoping a local model of a nested or namespaced PDB type (global `struct T` -> `NFoo::T` / `COuter::T`) is in place (T1)
  when the TU emits no vftable / RTTI for it, none of the TU's own definitions change name, and objsec is ALL_EQ; otherwise a port.
- NF300 D1 extension: a clang failure only on MSVC-only syntax in an UNCHANGED landed source (e.g. the `unsigned int(...)` functional
  cast) is covered by D1: a passing `cl /Zs` in an earlier call is the precheck.
- NF302 Q2: a binder respelled onto the PDB name whose owner row still defines a stand-in lands (unresolved before and after); queue the
  owner in NAME_FIXES. Q5: an owner's own const / access self fix is in place when objsec is ALL_EQ and every landed binder of the old
  spelling moves in the same landing (NF282 D2 is about re-scoping a self, not this). Q1: giving a flat shared-header class a base it lacks is a
  layout change, so a port.
- NF303 Q1: `virtual` on a local base that also flips the binder's own override leaf QAE -> UAE (the PDB spelling) is allowed per row under
  NF299 Q3 + NF302 Q5, recorded in RENAMES section 1. Q2: a member-template declaration that adds a `/alternatename` line to `.drectve` is
  T3 (a `.drectve` change is T3). Q4: held entries are taken once their locks are free, after re-reading the landed rows.
- NF304 Q6: an owner's own PDB-signature self fix (bytes equal) lands when every landed binder of the old self spelling moves in the same
  landing (NF302 Q5 widened; NF282 D2 covers re-scoping a self onto a made-up owner). Q1: a re-scope whose only renamed definitions are
  pick-any copies of the type's implicit members or local inline getters, now in the PDB spelling, lands when each copy's body equals the
  landed PDB definition or no landed strong definition of that symbol exists; otherwise T3. Q2: a local `long` member / parameter retyped to
  the shared 4-byte enum lands under NF300 Q1.
- NF305 Q1: a respell that moves another call onto a DIFFERENT wrong form is a port (a binder may stay unresolved only on the PDB name).
  Q2: `cl /Zs` counts as the precheck of a CHANGED source only when the same clang error (outside the toolchain headers) also fires on
  its unchanged HEAD source; record both logs. Q3: a native `wchar_t` (`_W`) need is a compile-flag change: T3. Q5: a `friend` the retail
  access forces, naming the real class, lands under R1.
- NF306 Q2: a tiny stub target (GOTCHAS NF30 shape) is not named on one-step-indirect donor evidence (a callee the retail build inlined);
  hold it as identity research. Q3: a binder-only fix where the self row already carries the PDB Leaf lands.
- NF307 D1: NF304 Q1 covers renamed pick-any copies only when the new names are the PDB names; a re-scope that renames getters of a
  stand-in class onto other made-up names is held (port the stand-in). D3: a literal passed as the PDB enum (`(E)0xC` or an OR of
  enumerators) lands as one unit with the selves retyped to the enum and every binder moving (NF304 Q6). D5: a binder may bind a PDB name
  that a pre-existing TU emitter also defines strongly; queue the emitter for the nf86 / nf88 pick-any scaffolding.
- NF308 Q2: a re-scope that renames an emitted vftable (`??_7...@6B<base>@@` included) is a port, not a per-case decision. Q3: a table line
  carries the spelling its witness object binds; a Dinkumware `U?$char_traits` line whose witness binds the STLport `V` form is respelled
  after compiling the witness. Q4: an owner free function moving into its PDB namespace (all binders with it, catalog Module updated by the
  coordinator) lands in place.
- NF310 D1: a binder may land alone on the PDB name when it resolves to byte-equal pick-any COMDATs other rows emit, while the strong self
  would collide (LNK2005); queue the self for the nf86 / nf88 pick-any form. Helpers: copy nf310's nf.py (clean.py, not rmtree / unlink).
- NF311 Q5 / Q6: NF299 Q3 also covers a `virtual` destructor on a local member model and the access label the PDB gives the override
  (e.g. MAE), under the same conditions. Stale witnesses can hide behind access / const / pointer-v-reference differences: compile the
  witness rather than screening identifiers, and read full spellings from the table (ENTRIES cuts them at 160 characters).
- NF309 Q2: an `#ifdef` opt-in giving an existing shared-header declaration its PDB access (`#ifdef` new / `#else` old) plus a friend naming
  the real class lands with equiv_check and a planted control. Q3: a self fix that forces const onto same-TU stand-ins is T3. Q4: a
  table-only delete of a stale line, proved from the witness's object, counts as `done`. Q5: nested types only a shared header can declare
  are header-lane / T3 work. Screen TARGETS as well as binders against stay-off (T3_PORT_QUEUE column 3 lists unit targets too), and keep
  the changed rows' locks until the landing.
- NF313 Q2: the call-site edits a pointer -> reference fix needs (`&x` -> `x`, `p` -> `*p`) are part of it. Q3: a row whose own self is a
  virtual override (local `typedef long E` models) may retype that self only when every landed vftable and binder of the old self spelling
  moves in the same landing; otherwise a port. Never pipe a payload build or a grade into `head` (broken pipe).
- NF312 D3: dropping a made-up `__fastcall` from a self and its callee is an in-place self fix when objsec is ALL_EQ and no landed row binds
  the old spelling. D5: an object's UND symbol proves the binding for a rewitness whatever the row's grade. Write a rewitness's witness
  column as the NEW bare address only (not `old -> new`).
- NF316 Q3: a binder named only in a T3_PORT_QUEUE reason column is not reserved; an address in column 2 or listed in a unit's column 3 is.
- Coordinator, 2026-11-23 (flatten switch route; scripted coordinator route only, NOT the T1 agent standard above, which keeps
  `.drectve` in ALL_EQ):
  - Scope: a flattened row moved onto its class header under an existing landed class-model switch (`flatten_pilot.py --switch`).
  - The move may add exactly `/DEFAULTLIB:"libcp"` to `.drectve`, under these conditions:
    - every other section is ALL_EQ;
    - the new `.drectve` tokens are HEAD's plus that one token;
    - the undefined-symbol sets are equal;
    - the grade is MATCH / RELOCATION_MATCH PASS.
  - Why: NF303 Q2 covers `/alternatename`, which changes symbol resolution. libcp only extends the library search, comes from the shared
    header the header rule requires, and is already carried by about 17% of landed objects. It is not a claim that retail linked libcp.
  - Virtual targets also need the RTTI vftable placement (`labels_rtti_port.tsv`) to name the same symbol at that address.
- Owner question 2026-11-23, decided with the advisor: deleting destructors.
  - **Spelling.** A deleting destructor takes `??_G<Class>` or `??_E<Class>` per address:
    - the CLASS comes from the retail RTTI vftable slot (`ghidra_out/labels_rtti_port_dtors.tsv`);
    - the KIND comes from the retail body (scalar = `??_G`, vector = `??_E`), which the grade enforces;
    - the tail (access, virtuality) comes from the donor name.

    A donor `??_E` only means some donor TU array-news the class, so a retail scalar body is `??_G` even when no PDB set spells it. VC7.1
    defines `??_G` and makes `??_E` a weak alias of it unless the TU uses `new X[]` (lane test, `$S/dtor/`).
  - **Emission.** No forcing construct at scale. A helper that constructs X (`MakeOne`, an explicit template instance, a `selectany`
    pointer) also defines `??0X@@QAE@XZ` and `??_7X@@6B@` from a throwaway model: a fake constructor and a truncated vftable under real
    PDB-shaped names. With the constructor and destructor declared out of line, `new X` emits neither (lane test). So `??_GX` belongs to the
    TU that compiles X's constructor, and its emission is part of each class's ctor port.
  - **The 539 landed `MakeOne` rows are debt.** Each defines the same strong `?MakeOne@@YAPAXXZ` (a full-link duplicate) plus a fake
    constructor and vftable. Do not copy that pattern.
- NF317:
  - **Q1:** const overloads added to local inline container stand-ins, whose pick-any helper COMDATs then carry renamed stand-in symbols,
    are T3 (NF309 Q3).
  - **Q2:** const on a force-inline lookup or a virtual-slot call of the local model, which the PDB-const body forces and which emits no
    symbol, lands under R1.
  - **Q3:** a fix that grows a stand-in vftable is a port onto the class header, never a COMDAT vftable change.
  - **Q4:** when retail's bytes show an int / byte return width and the PDB says bool / void, the retail code wins. Record it as a PDB
    revision difference and do not respell.
  - **Gotcha:** HEAD and new must be compiled at ONE path, or `?A0x` anonymous-namespace hashes differ and objsec reports false diffs.
- NF318:
  - **Q1:** the coordinator's libcp `.drectve` exception covers every move of a row onto its class's shared header under an existing
    class-model switch (the alias route as well as the flatten switch route), with the same conditions.
  - **Q2:** a class-model switch no landed row defines yet stays out of these routes. Hold the row.
  - **Q3:** an enum return written as a literal cast to the PDB enum is the NF307 D3 form, and allowed.
  - **Q4:** respelling a callee during a move needs the callee's own second source; otherwise it is a T3 unit.
  - **Q5:** a move that drops a COMDAT (even an unreferenced made-up one) fails "COMDAT sets SAME". Hold it.
- NF319:
  - **Q1:** triaging all entries by script first and then working the feasible ones meets the stop rule's intent.
  - **Q2:** the libcp rows of header moves fall under NF318 Q1.
  - **Q3:** adding a declaration to a class written on one line edits that existing line, so it is a class-model change (hold).
  - **Landed precedent:** `FABLE_RETAIL_<CLASS>_RTTI_DECLS` add-only opt-ins, each declaration overriding a base virtual at the RTTI slot
    (clang `override` probe plus a made-up-name control), with `FABLE_STATIC_ASSERT_AT` pins.
- NF320:
  - **Q1:** a TU that faithfully emits a class vftable (a Clone constructs a copy) may land only when the emitted `??_7` matches retail
    slot for slot. Missing overrides are added as add-only declarations first, and `??_G` / `??_E` pick-any is fine.
  - **Q2:** a move that ADDS unreferenced pick-any COMDATs fails "COMDAT sets SAME" (the mirror of NF318 Q5). Hold it.
  - **Q3:** the retail RTTI placement plus ONE PDB name set count as two sources.
- NF321:
  - **Q1:** a move whose only symbol change is a new UND `__fltused` is allowed, as a narrow exception shaped like the libcp one. VC7.1
    emits that marker for any float-typed expression, so a PDB float parameter requires it. Conditions:
    - symdiff shows the UND delta is exactly `__fltused`;
    - an already-landed MATCH row's object carries it;
    - the callee has its own second source (NF318 Q4).
  - **Q2:** an out-of-line copy of an in-class header inline whose scaffolding adds a helper falls under NF320 Q2 (hold), unless
    coff_info shows no COMDAT or symbol the HEAD object lacks. The whole-unit route (self plus every landed copy, with a census) stays open.
  - **Q3:** a port that drops a same-TU strong stand-in definition (a faked CCharString constructor) is held in the naming lane.
    Queue it as a re-author row, with a link check and the real constructor's owner defining the PDB symbol.
- NF322:
  - **Q1:** widening an existing `_PASS<n>` class-model guard with `|| defined(FABLE_RETAIL_<CLASS>)` is in effect an opt-in, because no
    TU defines the new macro. Conditions:
    - the region holds only the class model;
    - every other `_PASS<n>` use under rebuild/include is checked;
    - the model is proved by the compiler-emitted `??_7` probe against retail (declaration order alone is not proof);
    - equiv_check plus a planted control inside the block.
  - **Q2:** a new base header is part of a class-model port when the base is in rtti_bases.tsv, `gen_class_headers.py` produces its flat
    header from the PDB layout, and it takes the opt-in model, probe and asserts and lands with or before its rows. A class absent from
    the layout TSV is a separate authoring unit.
  - **Q3:** NF318 Q1 covers libcp on header-route rows.
- **Table replaces (coordinator, 2026-11-24):** a `replace W -> P` is only safe when no landed row still references W. The table keeps one
  witness per line, so check with `ref_scan.py` (compile every landed row naming the identifier) before applying. Where another row still
  references W, move it in the same landing, or use `add` plus a `rewitness` of the old line.
- **Identity claims (coordinator, 2026-11-24):** when another address claims the PDB name:
  - a catalog label only, proven wrong: proceed, with a NAME_FIXES line;
  - a different symbol (an overload): not a conflict;
  - a landed self defining the SAME symbol: hold both as one unit, because landing one would create a second strong definition.
- NF323 (full text in `batches/2026-11-24_landing_nf323/README.md`):
  - **Q1:** a brand-new class header takes the opt-in form. gen_class_headers.py's flat output is the default branch, and the polymorphic
    model goes under `FABLE_RETAIL_<CLASS>_VIRTUAL_MODEL`. Never an unguarded polymorphic default.
  - **Q2:** an out-of-line base copy-constructor call needs two sources, `??0<Base>@@QAE@ABV0@@Z` in the PDB sets plus a landed row or
    a donor call; then an add-only declaration.
  - **Q3:** NF309 Q2 covers PDB access on a virtual. The binders define the same opt-in and land as one unit.
  - **Q6:** a Clone TU's UND set may grow by exactly what its emitted `??_7` / `??_G` reference (under NF320 Q1).
- NF324 (`batches/2026-11-24_landing_nf324_b1/README.md`):
  - **Q3:** same-width integer, `char` -> `bool` and pointer -> reference retypes onto the PDB parameter types are accepted when proven
    byte-equal.
  - **Q7:** RTTI-evidenced declarations that no landed row defines may stay in an opt-in block; they emit nothing.
- NF325:
  - **Q1:** `friend` under an add-only opt-in is allowed (NF309 Q2).
  - **Q2:** base slots may be declared `= 0` from retail `_purecall` plus the derived classes' override spellings, under the opt-in, with
    the vftable probe.
  - **Q3:** a new shared header lands even though local models of the class elsewhere then get SHARED_HEADER_AVAILABLE warnings.
- NF327:
  - **Q1:** a TU that adds `??1` destructors, or an out-of-line base destructor call that retail inlines, is held (NF320 Q2).
  - **Q2:** a unit whose binders are not ALL_EQ under the one rename (their own emitted vftable moves) is held whole.
  - **Q3:** keeping HEAD's existing helper class unchanged is not new scaffolding.
- NF326:
  - **Q1:** the pick-any whole-unit form is allowed, for this unit only:
    - each self defines its member `inline` on the shared header and emits it pick-any through ONE per-TU (`?A0x`) helper in the landed
      nf86 / nf88 form;
    - every landed copy is respelled to the same COMDAT bytes;
    - the unit lands whole or not at all, and the helpers are recorded as scaffolding debt.
    Later units of this kind (~CScriptThing / copy constructor, NF321 Q2) come back with the same proof set: the selfproof, the copyproof,
    the object COMDAT census, and a full link of the census objects.
  - **Q2:** a copy that still differs from retail (0x00DF6010's GetDataString) does not hold the self; queue it as debt.
  - **Q3:** mixed accessor / local spelling in copies is fine when the bytes are equal. The accessor form's two extra COMDATs per object
    are forbidden (NF320 Q2).
- **Equiv-check scope (coordinator, 2026-11-24):** an equiv_check over the reverse include closure of the changed headers is accepted,
  provided the closure follows quoted includes and folded `../src/compiled` TUs and the planted control is cross-checked. NF325's full
  57,146-row run found nothing beyond its closure run except path-only `__FILE__` lines.
- **Paths are per session.** The S path at the top names one session's scratchpad. Each agent's BRIEF.md prefix gives the current S and the
  donor-build path. Wine tools need `unset TMPDIR TMP`: a TMPDIR inside the scratchpad makes cl segfault.
- NF326 Q4 / NF328 (`batches/2026-11-24_landing_nf328/README.md`) and NF331 (`_nf331/`): CScriptThing member units.
  - **Form:** every strong definer of a member that retail expands inline becomes `inline` (pick-any). If nothing else emits the member
    out of line, the self gets ONE `?A0x` helper: a qualified explicit destructor call, a by-value copy return, or an assignment.
  - **Helper device:** `#pragma inline_depth(0)` over that one helper function, restored right after it, below the row's own code, with
    an `// Inline-budget: scaffolding, not retail` line. Ruled per unit; it is debt.
  - **Differing copies:** pre-existing copies that differ from retail are queued debt (T3 one line per copy), not a hold, provided the
    change adds or alters none (NF326 Q2 / NF328 D1).
  - **Census holes:** Codex-reserved rows may be compiled read-only for a census.
- NF329 / NF330 (`batches/2026-11-24_landing_nf329_b3/README.md`, `_nf330_b*`): flat-header ports onto generated
  `FABLE_RETAIL_<CLASS>_VIRTUAL_MODEL` opt-in derived models.
  - **New slot:** a member on a NEW slot is proven when the retail vftable slot holds the row's own address (D-a).
  - **Packing:** the generator's `#pragma pack(push, 1)` with explicit pads and every offset asserted is the convention, not authored
    packing (D-g).
  - **Base selection:** `// Needs` lines may select a landed base switch (D-d).
  - **Base-model `_RTTI_DECLS` blocks:** allowed (NF324 b5 / b6 form) only when the BASE class's own emitted `??_7` matches retail slot for
    slot with the block on. A derived-class probe is not enough (NF330 D1 / b6).
  - **Non-public destructor:** declared where the retail slot's `??_G` tail and both PDB sets give it (NF330 D3).
  - **HEAD entries:** a row whose landed source carries a retail byte-dump comment needs its HEAD entry rebuilt from the repo before
    `land_scripted.py` (D-f).
  - **T3 lines:** the coordinator lands rows it sent an agent into from T3 with `land_scripted.py --release-t3 <tag>`.
- NF340 (pick-any all-copies audit, `naming/audits/2026-11-24_pk_all_nf340/SUMMARY.md`; advisor decision, owner delegated):
  - **Checker:** `lane_tools/pk_all/pk_all.py <obj> <row-address>` sits ALONGSIDE `pickany_vs_retail.py`. It finds each copy's retail address
    from the leaf's own relocations, so it also sees `?A0x` and stand-in-named copies. Run both on every row you change.
  - **Gate:**
    - **Row change:** compare HEAD with new. A leaf-called NEQ copy that is new, or that turns NEQ, holds the row. A copy that was already
      NEQ is debt; list it in NOTES.
    - **New row:** any leaf-called NEQ copy holds it.
      Exception (advisor decision, owner delegated, 2026-11-24; EXTRA_RULES 2026-11-24 pick-any entry): the row lands as debt when ALL hold: (1) the NEQ copy equals a landed row's HEAD copy at object level (bytes, relocation symbols, COMDAT selection); (2) no fix is on record (measured copy-EQ texts all move the leaf); (3) every other leaf-called copy is EQ under both checkers on A's object; (4) the row carries a `// Pick-any:` note and the copy's T3 line lists it as an emitter. Where a fix exists the row still holds and takes it (0x00839940). First use: 0x00ED8680 (batches/2026-11-24_landing_acctB_b24d).
      Scope (advisor decision, owner delegated, 2026-11-24): NF318 Q5 and NF320 Q2 ("COMDAT sets SAME") gate MOVES (renames, header moves). A copy repair changes the COMDAT set on purpose and is gated by the drop test instead: no reloc_bindings line witnessed by the row names a dropped symbol, no landed object is left undefined, and every dropped EQ copy with a retail address keeps an EQ definer elsewhere (nf341_r2, nf346, nf347). A declaration-only opt-in additionally lands only where the new external reference resolves to a landed EQ row defining that exact symbol (nf347: 0x00D58490 lands; 0x00EA59E0 / 0x00E8EF80 wait for the 0x00CD3D2E owner respell).
    - **CompilerFlags change** (`/d2inl*`, `/Os`, `/O1`, `/GS`): it must pass this gate, because the flag both breaks and repairs copies.
  - **Debt:** it is queued per copy (T3 `nf340`, column 2 = the copy's retail address). The fix is the emitting header text or local model.
- NF348 (advisor decision, owner delegated, 2026-11-24):
  - **D1:** a port whose object gains a CCountedPointer accessor COMDAT (`operator->`) is the accessor form NF326 Q3 forbids under
    NF320 Q2, even when that COMDAT equals an already-landed copy; hold it and retry with the local spelling (NF326 Q3 allows it when
    the bytes are equal). A sibling landed before NF320 is no precedent.
  - **D2:** "both PDB name sets agree" (add-only opt-ins) is met when one PDB names the member and the other is SILENT (no rival
    unplaced member fits the body), with the retail placement as the second source (line 52; NF320 Q3): 0x00E1AD30 InitialiseVariables
    (FableWin + retail Main's first call + object order; Ego_r carries no Main / DoMission / EndMission either).
- NF352 (advisor decision, owner delegated, 2026-11-24; batches nf352_r1 / b1k):
  - **Reach flips:** an already-NEQ copy whose leaf reach flips n -> y under the change counts as a newly leaf-reached NEQ copy and holds
    the row. pkcmp does not test this; compare pk_all's reach column HEAD v new (agent_tools/nf352/reachflip_coordinator.py). A flip
    onto an EQ copy is fine. A retro scan of NF341 / NF346 / NF349's gate pairs found none.
  - **Q1b:** a size-body opt-in may cover a further copy outside the brief's addresses when it meets the same conditions (owner sets
    `optimize("s", on)`, no CompilerFlags entry, pragscan clean) and the retail caller-callee shape needs it (Reset 59 B calls ReleaseData 44 B).
  - **Q2:** condition (a) "one COMDAT changes" is per opt-in; with two opt-ins, exactly their two COMDATs may change if a run with one
    opt-in alone isolates the first.
  - **Q3:** no second-header opt-in whose device does not reach retail (DeleteData<CAction> 12 B v 21): that is the forbidden second device.
    Queue it diagnosis-only.
- NF361 / NF362 (advisor decision, owner delegated, 2026-11-24):
  - **Census labels:** NF358's "shared-body" label was wrong for the /O2 GetDef emitters. Their copies come from a row-local
    `template<class T> GetDef(long, ...)`, so a define-only fix fails (C2995). Check where a copy is defined before choosing an opt-in.
  - **SIZE_BODY blocks** (NF349 / NF352 / NF357) re-mode the rest of a TU that sets its own pragmas, and move the leaf wherever the leaf
    inlines the function (GOTCHAS 2026-11-24). A 101 B GetDef in a size TU takes `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD` alone,
    an existing opt-in.
  - **Include moves** stay byte-neutral only (NF357 Q2). NF362's P2 moved `??0CCPPointerInfo` (26 -> 25 B) and is rejected.
  - **P1 sibling block** (Reset for y-off size TUs) is allowed with these conditions:
    - its own macro name, add-only, with `#error` if defined together with the RESET macro;
    - pragscan: the state before the block equals the restored state after it;
    - exactly one COMDAT changes, and the copy equals the owner object;
    - whole-catalog equiv_check plus a planted control.
  - **NF361 swap** (a row drops its local GetDef template for GLOBAL_BODY + REREAD + SIZE_BODY): allowed as a copy repair gated by the drop
    test, if the helper COMDATs equal those of an already-landed shared-body row. Rows whose leaf moves are skipped.
  - **B's rows:** agents stay off them, even read-only; the coordinator rechecks them from the repo.
- NF364 (advisor decision, owner delegated, 2026-11-24): `FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_YOFF_TU` (engine/CCountedPointer.h)
  is the Reset<NUISystem::CComponent> size body for TUs that set `optimize("y", off)` + `("s", on)` ABOVE the header; it restores exactly that
  state. Precondition: pragscan shows y off + s on immediately before the block. Never together with ..._RESET_SIZE_BODY (`#error`).
  Rows whose leaf inlines Reset or GetDef (the /O2 rows 005ff190 00603000 00607330 0061b610 0061e6d0 006096e0 0060c900 0060eeb0 00622a00,
  and the swap's 005ff190 00605570 00607330) are closed for row devices: noinline and inline bodies both move the leaf (FINDINGS_LOG).

## Option S units (2026-11-24)
Option S units (advisor ruling 2026-11-24, pilot nf376: 0x00B80AD0 / 0x00B80F90 / 0x00B80FE0): one retail .obj slice is ONE translation unit. The owner row's .cpp holds every body in retail address order; each absorbed address is a thin row (its own `// Leaf:`, test and catalog entry) that only `#include "../src/compiled/<owner>.cpp"`, like the EH-funclet rows. Edits go to the owner file, never the thin rows, and an owner edit must regrade every includer. Link and census sets take ONE object per TU: a thin row's object defines every body of the unit, so two of them (or a thin row plus its owner) show duplicate strong definitions that are not real.
- NF480 (2026-11-28, advisor decision, owner delegated):
  - **R480-1:** a caller whose target is Codex-reserved (pass 30 / 31) is held, even when the target's landed Leaf already equals the PDB
    spelling. Codex hand-backs bring their own caller respells.
  - **R480-2:** emitted `??_7` sub-vftable spellings are class-model ports (NF308 Q2). Book them as one T3 family line per shape; extend
    nf459's "short COMDAT vftables" line when the shape matches.
  - **R480-3:** stand-in container or template parameter types may be replaced by a forward declaration of the std template, by reference
    or pointer only, and only when:
    - the row reaches no stlport header (otherwise use that header's type);
    - the allocator is spelled in full, with no default template argument;
    - `.drectve` is equal (r450a) and name_gate is no worse.
    Pilot it on 3 rows or fewer first. By-value parameters need a complete type: that is r450b (port or hold).
  - **R480-4:** namespace-only re-scopes go through the `--rename-pairs` header guard (NF481's route). Nested or virtual re-scopes are
    T3.
  - **R480-5:** a `struct` -> `class` key change in a local model remangles every symbol of that type in the TU. Add `public:`, list
    every changed symbol, and check each new spelling is its target's proven name. One that isn't makes the row a hold.
  - **R480-6:** data spellings use NF481's data route. The screen counts Ego_d carved names (`ghidra_out/egod_carved_names.tsv`) as the
    third PDB name set, as the tracker has since 6390e7875e.
  - **R480-7:** a table line left with a stale witness because its identifier is too common to scan is acceptable as booked debt.
- **Census compiles take no locks (coordinator, 2026-11-28).** Lock only the rows you will change and hand back.
- NF481 (2026-11-28, advisor decision, owner delegated):
  - **R481-1: data respells with a type pun `(*reinterpret_cast<OLD*>(&PDB))` are not allowed as one rule.** A data symbol's type is
    part of its mangled name, so a pun binds a PDB type the row's code never uses. Split by the PDB type:
    - scalar or pointer: declare the PDB type and drop the cast. objgate ALL_EQ lands; otherwise retail's access disagrees with the PDB
      type, and the row is held as a revision difference (NF317 Q4);
    - a class type no include defines: the pun is the data form of r3, allowed with name_gate no worse and one T3 debt line;
    - a class type with a header: class-port route (r450b, r460d).
    Check the landed precedent first (NF479 b3's data binders CRC32TAB, NoStrings).
  - **R481-2: confirmed.** The special-member and vftable lines are ports. Book them per shape; vftables under nf459's line.
  - **R481-3:** calling-convention / parameter-count mismatches are identity research, never table edits. Cut first by script: the
    callee's own retail stack cleanup (`ret N`) against P's parameter bytes. Where it fits the witness spelling and not P, the suspect is
    the target's "proven" name.
  - **R481-4:** keep the JSON-AST locator; libclang is not installed on this lane (`import clang.cindex` fails) and is not installed for
    an agent whose own install was refused.
  - **R481-5:** scratch dirs under `$S/wine/ng` are left as they are.
  - **R481-6:** adding the PDB member to the row's own local model is allowed for NON-VIRTUAL member declarations, with objgate ALL_EQ,
    no COMDAT change and name_gate no worse. A virtual grows a stand-in vftable (NF317 Q3) and is a port. (Checked at ruling time: b4's
    0x004088E0, 0x007FC6F0 and 0x007FC710 each added a non-virtual member.)
  - **`--rename-pairs` runs take one pair per caller per run.** rename2 accepted HEIGHT and rejected WIDTH for the same five callers;
    NF480 r2a_1 is that second wave.
- NF480 round 2 (2026-11-28, coordinator): 0x00962A90 stays held until the nf293 RegisterCombatant unit lands as a unit (its target is in
  that T3 unit). Class ports start with NInventory::CTCInventoryBase, then the NUISystem component family (CLASS_RANK.tsv).
- NF482 (2026-11-28, advisor decision, owner delegated):
  - **R482-1: route B is accepted.** A caller row replaces its stand-in BASE model with the shared header (a landed opt-in) and derives its
    EXISTING local model of the derived class from it. Conditions: the derived local model already exists at HEAD (a new local model of a
    class with a header stays barred, r450b); it declares only overrides of slots the real base header declares; objgate ALL_EQ with no new
    COMDAT; name_gate no worse; every new callee spelling string-equals its entry's PDB spelling (objgate caught a silent bind to
    `CTCBase::OnInitialActivate` in c1). The derived class's own header port stays existing header debt; no new T3 line.
  - **R482-2: a QAE -> UAE self flip under a class port is an in-place fix, as a unit of one** (the unit_fix `--virtual` precedent): both
    PDB name sets spell the virtual, rtti-vtables.tsv puts the row at the slot of the base member it overrides, and a compiled census of
    every landed row naming the method finds NONE. A census hit makes it a unit with those callers. Update self_symbols.tsv at landing.
  - **R482-4:** the NUISystem component family (ctor-emitted sub-vftables, ~40 classes, 109 lines) stays booked in T3; no pilot now.
  - **R482-5: yes,** the CTCInventoryBase OnCreate / `_Map` rows may be ported using the landed 0x0061A6A0 define set, each row opened and
    gated itself ("by sibling shape" is not proof), landed opt-ins only, and all 8 OnCreate callers in one batch.
- NF481 round 2 (2026-11-28, advisor decision, owner delegated):
  - **R481-7, R481-11:** destructor-identity and GetDVDMusicDir questions are research, never edits (as R481-3). For CMode* destructor
    lines, first check whether the caller is a derived destructor: a base-destructor call is normal. 0x006BE080 stays held.
  - **R481-8: allowed:** a row array bound to a PDB scalar is respelled `(&Q::M)` / `const_cast<char*>(&Q::M)`, while the row's accesses
    stay inside the PDB object's size; indexing past it is a revision-difference hold.
  - **R481-9: allowed as r3** (a bodiless class after a forward declaration, for destructor calls), one T3 debt line, when the new object
    emits no `??_G` / `??_E` / `??_7`.
  - **R481-10:** b4's three friend lines naming stand-ins (0x0065BFBC, 0x007FC6F0, 0x007FC710) stay, one T3 line each; they go when the
    row's self moves onto its member.
  - **R481-12: accepted** (census candidates must also spell every scope no shared header spells), after a recall control over the known
    referencing rows.
  - **R481-13a / b: accepted:** an old name left in the link by batch rows that do not rename it keeps its table line; xrcheck subtracts
    the stored DIR32 addend before comparing with the target.
  - **r449d applies to every bodiless declaration (coordinator, at landing):** run the strict check (`LANDVERIFY_STRICT_HEADERS=1`) HEAD v
    new on every row that adds a bodiless declaration of a class with a header; a row that goes strict PASS -> HEADER_POLICY is a header
    port, not r3. Fourteen nf481 round-2 rows were restored for this. Add it to every agent's gate set.
- NF483 (2026-11-28, advisor decision, owner delegated):
  - **R483-1: route B on a local model with no stand-in base is allowed, pilot first.** The dropped fields must be exactly the base's
    bytes (clang record layout equal for every kept field, sizeof equal); row code that touched a dropped field uses the base header's
    member, never an offset cast; R482-1 / R482-2 in full. Pilot 10 rows over at least 3 bases before the 128.
  - **R483-2:** A-own-header rows (the slot is declared only by the class's own header) are held, one T3 family line: the row's own
    header port is a later route.
  - **R483-3: yes:** defining a landed opt-in before an existing include is route B (c1's 0x005F6B47 did it).
  - **R483-4: moot:** nf481 b6 respelled four of the five clean OnCreate callers at the call site; the rest land per row as each gates.
  - **R483-5: yes:** any subset of landed opt-ins; the row's layout check and objgate are the proof.
- NF485 (2026-11-29, advisor decision, owner delegated):
  - **R485-1: yes:** the locator may run with `-Wno-address-of-temporary`; the proof stays the VC7.1 gates (NF305 Q2 precheck).
  - **R485-2: pilot on 2 rows, no blanket rule:** an allocator whose address is stored in a table may take `&Q::Alloc` cast to the row's
    own pointer type when the PDB member is static and its convention and parameter bytes equal the row's pointer type, objgate ALL_EQ.
    A mismatch is research (R481-3).
  - **R485-3: yes:** reordering arguments into PDB order is in place when each argument expression only moves (objgate ALL_EQ fixes which
    value lands where); an added conversion that changes bytes is a hold.
  - **R485-4: yes:** a member call on a bodiless class declared after a forward declaration is r3; the strict check applies.
  - **R481-3 closed:** the `ret N` cut separates nothing (41 of 55 BOTH, none witness-only): BOTH / P_FITS lines return to the generator
    with objgate as the proof; the UNKNOWN lines stay research. R481-7's 16 base-destructor lines keep their names (DTOR generator).
  - **NAME_FIXES from research are their own gated batches,** never hand-applied at a landing: 0x0042DED5 (GetHDMusicDir) after reading
    what the landed bodies of 0x0041A3D0 / 0x0041A3F0 return against the donor of each name; 0x004E0D7E / 0x004E424B (overturns a proven
    name) after checking rtti-vtables.tsv, label_trust.py and where the wrong name lives.
- NF484 (2026-11-29, advisor decision, owner delegated):
  - **R484-1:** adding `virtual` to the self in the row's own model, with no new COMDAT, is in place, not a port (R481-6's "a virtual is a
    port" covers callee declarations). Instead of the slot condition, the pool's retail_vftable_slots entry must name the self's own class.
    Land through `access_fix.py --virtual` under locks with the full gates.
  - **R484-2 / R484-3 / R484-4: yes:** an empty HEAD model may take sizeof(base); an unused pad straddling the base end may be split (kept
    named fields at equal offsets, sizeof equal); an unused placeholder `virtual vNN()` with no body and no reference is dropped like the
    vfptr field. objgate ALL_EQ with no new COMDAT is the proof.
  - **R484-5:** route B on the direct (RTTI primary) base's own header only; never re-parent. A direct base with no landed opt-in is a
    header change.
  - **R484-6:** namegate438 graded the new row against the old self, so its NO_WORSE was vacuous for flipped selves; use namegate484.py
    (new row against its new self). The coordinator re-runs it over nf482 c1 and nf483 b1 / b2.
- NF486 (2026-11-29, advisor decision, owner delegated):
  - **R484-1 condition added:** adding `virtual` to the self must leave the clang record layout of the self's class unchanged (a stand-in
    base with no vfptr would gain one at +0 and shift the model); check HEAD v new at landing.
  - **R486-1: yes, where the class is modelled in the row itself:** R484-1 may cover the (c) rows, census first, with the layout check. A
    row that takes its class from a shared header needs a guarded model (NF322 Q1), a later route.
  - **R486-2: yes:** a `cl /Zs` pass counts as the precheck for an unchanged test that fails clang in its own file, when it grades PASS at
    HEAD under VC7.1 (as R485-1).
  - **R486-3: hold pending a lookup:** if rtti_bases.tsv shows the slot's class derives from the self's class, the slot is inherited and
    R482-2 holds; if they are true siblings, the name's class is in doubt (label_trust.py, no flip). Retail has no ICF (NF379): "folded"
    needs evidence.
  - **R486-5: allowed** (NF309 Q2 access opt-in, NF281 D1 on the friend), carried in a header batch that has other content.
  - **R486-6: accept** (empty model + header-chain drop; both forms ruled, objgate is the proof).
  - **R486-4 (next route):** header member additions are never the sole blocker (5 rows, 0 unblocked); the blocker is row code written
    against stand-ins (82 rows, plus 29 for stand-in members). Next: the R486-1 census, a split of the generator / layout-limit rows by
    cause (48 of 159 rows; NF486's "66 of 177" counted 18 class-rank lines as rows, NF488), and a stand-in-member respell pilot on 5 rows (each respelled member is the header's PDB-named member at the same offset, as p1's
    `ParentThing`). vslot opt-ins and own-class header ports wait until measured.
- NF487 (2026-11-29, advisor decision, owner delegated):
  - **R487-1: identity accepted** (0x004E0D7E = `??1CBossDef@@UAE@XZ`, 0x004E424B = `??1CHeroMorphDef@@UAE@XZ`: each caller is slot 0 of
    that class's vftable; the ~CPatchTesselationEdgeStrip labels are untrusted). One unit per class, its own batch: the self row, its
    deleting-destructor caller, the catalog label, the table line and the self_symbols.tsv line. Renaming the row's local model to the right
    class is allowed (HEAD already models a header class there, so no debt is added); strict stays HEADER_POLICY, name_gate no worse,
    R480-5 (list every remangled symbol). If the PDB `U` needs `virtual`, R484-1 applies; if it emits `??_7` / `??_G`, land the class
    rename alone and book the flip as T3. 0x00BFC410 is left alone (its label is untrusted too).
  - **R487-2: no delete on a declaration scan alone.** Tighten ref_scan instead: the scope token is required in a row's text unless a
    header under rebuild/include declares that identifier inside that class; rerun `--dry`, compile what is left plus the witnesses,
    delete on NONE; if still too large, book R480-7 debt.
  - **R487-3: yes:** "convention equal" (R485-2) means the same call sequence; a parameterless `__fastcall` and a `__cdecl` function have
    one. With parameters it stays a mismatch.
  - **R481-11 landed** on call order + definition order (the bodies do not discriminate).
- NF488 (2026-11-29, advisor decision, owner delegated):
  - **R484-1 layout condition, restated:** no named field of the self's class moves (HEAD v new clang record layout).
  - **R488-1: yes:** an empty local model may take the vfptr under R484-1 (no field to move, as R484-2), with locks and the full gates.
  - **R488-2: pilot 2 rows (0x008DB240, 0x0075D8F0):** a stand-in base / model without a vfptr may drop a pointer-sized stand-in field at
    +0 that row code never references, when every kept field stays at its HEAD offset and sizeof is equal.
  - **R488-3: yes where the RTTI label is absent:** access_fix may accept an rtti-vtables slot naming the self's own class plus both PDB
    sets. If a label exists and names a different member, that is identity research, not a flip.
  - **R488-4: pilot 3 rows:** a stand-in base field that is really the derived class's own PDB member moves into the existing derived local
    model at the same offset, under its PDB name and type from struct_layouts_egor.tsv; if the PDB type changes bytes, hold (NF317 Q4);
    never a stand-in type under a PDB name. (It replaces the stand-in-member respell pilot, which assumed the field belonged to the base.)
  - **R488-5: yes, route B:** dropping a bodiless declaration of the direct base (kept for qualified base calls) for the base's header
    replaces an r3 declaration with the header; the empty UND delta shows the callees kept their spellings. Each row must sit in the class's
    primary vftable (a slot in a secondary vftable overrides the second base: hold).
- NF489 (2026-11-29, advisor decision, owner delegated):
  - **R489-1: yes:** a self lands alone when its callers bind stand-ins, not the self's old spelling (the unit rule ties a self only to
    callers of its old spelling); the catalog label and self_symbols.tsv line go with the self; one T3 line per held caller.
  - **R489-2: no:** "name_gate no worse" stays as counted; a LOCAL_CLASS FAIL from a bodiless declaration counts even where the stand-in it
    replaces was a DEBT line.
  - **R489-3: the self-retype route is accepted for the three piloted families** (pointer -> reference of the same type, const, integer
    width / sign / bool), when the new self string-equals the PDB candidate and no shared header declares the old signature. Pointer ->
    reference: a body that null-tests, reassigns or indexes the parameter is a revision-difference hold (NF317 Q4). `const_cast` only where
    the stored-to member's PDB type is non-const and no byte changes. Class-type families (reference / pointer to a stand-in -> PDB class)
    need their own pilot (forward declaration only, strict check, hold where row code reaches into the type); by-value classes hold; an
    enum comes from its engine header or holds.
  - **R489-4: not research yet:** for the `_x@N` / `_x` lines, check whether the caller is thiscall / fastcall with its own object still in
    ecx at the call; if so try `self->Member(...)` and let objgate decide. A caller with nothing in ecx is research.
- NF490 (2026-11-29, advisor decision, owner delegated):
  - **R490-1: yes:** defining a landed opt-in on a header the row already includes is R483-3 (the row's own base does not change); lock it and
    run the full gates.
  - **R490-2: yes:** R488-2 also needs every base subobject to stay at its offset (0x008DB240 goes to T3).
  - **R490-3: yes (q2):** a test that models the class gets the same declaration edit as its row.
  - **R490-4: yes, it is R486-3:** an inherited slot plus both PDB sets is the identity, unless the base's own vftable lists a different
    address at that slot (then the row is the derived override: hold).
  - **R490-5: pilot 3 rows:** a callee respelled const only where that string-equals the callee's PDB name; `const_cast` on `this` only
    where the callee's PDB name is non-const and no byte changes.
  - **R490-6:** the FIELD_MOVED rows are holds, except where the +0 stand-in comes from a shared header with a landed opt-in (retry as R490-1).
  - **R490-7:** an R488-4 field move lands together with the route-B port (alone it changes no symbol).
  - **One-set names (coordinator):** a self whose PDB spelling is in one name set only lands when the other sets are silent (no rival
    spelling), with a descriptive_names.tsv line naming the basis; a rival spelling is a hold.
- NF491 (2026-11-29, advisor decision, owner delegated):
  - **R491-1: yes, on two checks:** a whole-word grep of rebuild/include for the member inside the self's class (a header that declares the
    OLD signature is a header edit: pull the row with its unit and table line), and the cached-symbol-table check on all old selves.
  - **R491-2: as R490-5:** a callee takes `const` only where that string-equals its PDB name; a `const_cast` at the call only where the
    callee's PDB parameter is non-const and no byte changes; a callee with no proven name is a hold.
  - **R491-3: yes** (the 10 GetChunkInfo overrides' local base slot may take `const`) where the base's own PDB spelling carries the same
    const in both sets and the base model is in the row: same slot count, R484-1 layout, objgate ALL_EQ, R480-5 list; a base self landed
    non-const goes in the same batch; a base from a shared header is a hold.
  - **R491-4: yes, one T3 family line** for the class-type retype family (code typed for the stand-in).
  - **R491-5, R491-7:** identity research, no edit (one name, one address; label_trust.py on both sides).
  - **R491-6:** another row's inline COMDAT copy under the new name: pk the copy against the row's bytes; NEQ is a different function
    (research); EQ lands only if the /FORCE link shows no new duplicate (NF382 p1).
  - **Census rule fix:** ref_scan489's scope-token rule missed every template-class member (`?$` scopes); use ref_scan491.
- NF493 (2026-11-29, advisor decision, owner delegated):
  - **R493-1: hold both:** a self landing over a shared header's pick-any copy of its own new name is the LNK2005 / LNK4006 debt that
    held 11 Codex rows. A byte-equal copy that makes a new duplicate (0x009D5410), and copies that differ in bytes (the CUserProfileManager
    rows: the header body is wrong), both go to the header-port agent.
  - **R493-2: yes:** 0x005836D2's current name is proven wrong, so it takes its LEAN name (IsLoadMenuReceivingInput) as a registered best
    guess, in one unit with 0x005826FA, when the new-name census is clean.
  - **R493-3: hold under R488-5** (a secondary-vftable slot, 0x0049E350).
  - **R493-4: accept:** b2's fastcall-with-unused-edx -> PDB thiscall respell (`? true : false`), and R487-1 by analogy for plain loser class
    renames (0x00A66ED0, 0x007DF3D0, 0x008F5EE0): bytes equal and names PROVEN.
  - **R493-5:** a libpk loser takes a PDB symbol only if it passes NF492's controlled discriminators; otherwise it takes a registered
    descriptive name. Any name that does not collide frees the proven owners' units.
  - **R493-6: release nf296** for 0x00A67420 + 0x00A67770 and 0x0079DCB0 (`--release-t3 nf296`; hand-edit a multi-address line).
  - **T3 reason text:** an address named only in a T3 line's reason text (0x00AB6240 in nf374) is not reserved; land_scripted reads the
    address and unit columns.
  - **Coordinator fix after landing:** nf493 b4's census missed the caller 0x0081E7B0 (a stand-in struct CGameMapGrid). The call is now
    respelled to CHeightMap / CGameMap (batch `2026-11-29_landing_nf493_b4fix`). Census old spellings from reloc_bindings.tsv witnesses
    too, not only from sources.
- NF494 / HP1 / NF495 / HP2 (2026-11-29, advisor as the expert game reverse engineer; journal 2026-11-29_naming_round4.md):
  - **R494-1:** a libpk loser whose callees are stand-ins under the wrong class waits for the libpk wave.
  - **R494-2:** a row may land without co-definers of its new name that are not callers of the old spelling.
  - **R494-3:** a one-source PDB name with a failed bracket test is a registered best guess.
  - **R494-4:** a const-accessor remangle of an unreferenced local COMDAT is accepted on 0 new splits.
  - **RHP1-1:** a "Fidelity: scaffolding" anonymous-namespace helper whose only effect is a pick-any COMDAT is an accepted nf86 / nf88
    form when every leaf is raw-equal to HEAD and the row grades its own leaf under LANDVERIFY_STRICT_LEAF=1.
  - **RHP1-2:** a line edit `#ifdef X` -> `#if defined(X) || defined(X_FACTORY)` counts as add-only when equiv_check finds 0 rows
    differing.
  - **RHP1-3:** extra pick-any copies from a header class are accepted on pk_all 0 NEQ.
  - **R495-1:** a pick-any copy against a strong landed owner (LNK4006) holds the row until the owner is ported.
  - **R495-2:** a binding a landed object already has but reloc_bindings.tsv never recorded is a table repair: add it as a hand line
    and let the split show.
  - **R495-3:** a `friend` line in a shared header is a header edit (HP pass).
  - **R495-W (wchar_t family):** the PDBs spell native wchar_t `_W`; the lane's VC7.1 default builds `unsigned short` `G`. Land the PDB
    name in the `G` spelling, registered `best-evidence:pdb-name-wchar-mangling`. The exact spelling is one flag decision, not a T3
    line per row.
  - **RHP2-1:** an out-of-line operand-order opt-in plus local copier edits that turn NEQ copies EQ are accepted.
  - **RHP2-2:** a local class model is accepted where no shared header exists; book the header.
  - **RHP2-3:** Ego_d (demangling lines) + FableWin is two sources.
  - **Coordinator:** land_scripted releases only addresses named in column 2. An address named only in another line's unit column
    (0x004A3740) needs that line pulled for the run and restored after.
  - **R496 (NF496):**
    - R496-1: a respell that would turn a TU-mate's out-of-line copy into a second strong definition goes as an Option S unit owned by
      that TU-mate.
    - R496-2 / R495-W: no per-row `__wchar_t`; the flag goes as one gated wave.
    - R496-3: a no-RTTI script vftable whose only code reference is the class's own ctor / Alloc names the slot's class, but only once
      the storing row reads agree_pdb, the address sits in exactly one vftable, and the rule agrees on proven rows (pilot first).
    - R496-4: an access letter is identity-neutral.
    - R496-5: rows with no vftable pointer are identity research, recorded in the triage file, not as queue lines.
    - R496-6: regenerate rtti-vtables.tsv from its generator before confirming any identity by hand.
    - R496-7: name_gate counts after landing are accepted on 0 new splits per address.
    - R496-8: a callee stand-in that only sibling rows still spell is a census exception, recorded as hand table lines.
  - **RHP3 (HP3):**
    - RHP3-1: a copy that differs only by its TU's optimisation mode is not "a different function" (R491-6). It is exempt when its body,
      built in the owner's mode, is EQ at the owner and pk shows it unreachable from its row's leaf. Build census copies with each row's
      catalog flags: an unoptimised census object gives false BYTES_DIFF.
    - RHP3-2: a local-model respell that swaps a different-function copy for a mode-only one is accepted under RHP3-1.
    - RHP3-3: a landed row that grades DIFFER on HEAD holds every unit it is in (FINDINGS_LOG).
    - RHP3-4: an extra pick-any NOADDR copy that is not leaf-reached is accepted (RHP1-3).
  - **R497 (NF497):**
    - R497-1: a binder's own spelling is never a name source. Where two PDB sets give the real name at the address (object, size and
      order agreeing), take it: 0x00557960 is IsRedefinableKey.
    - R497-2: R496-3 needs the storing row agree_pdb. Class-scope agreement alone is not enough, so retype the owner ctors first. Control
      rows count only when their names have a source other than vftable placement. An owner known from FableWin alone makes its slot
      names registered best guesses.
    - R497-3: pull a multi-address T3 line for the run, then restore it without the answered address, naming what is left.
    - R497-4: a scoped census (`--no-hdr-waive`) is proof when a planted old spelling outside the unit flags.
    - SAL_ROUND: an S member may grade a static leaf, once s_unit_check's DEF test is changed under a planted control. A TU-local
      callee keeps one table line in the object's spelling. The unit goes through the SalMath.h opt-in and covers the whole SalFrame
      object (0x00C6B240 / 260 / 3A0 / 490 / 5D0). Test first that every table witness of 0x00C6B240 lies inside that object.
  - **R498 (NF498, Phase 0 measurement):**
    - R498-1: commit the full RTTI slot list (`rtti-vtables-full.tsv`, 74,922 vftable x slot pairs) with the `FABLE_EXE` / `RTTI_OUT`
      patch of `crawl/rtti.py`, as one `tools:` commit, after the coordinator reproduces the committed file byte for byte. The R488-3 /
      R490-4 inherited-slot checks read the full list.
    - R498-2: a `_$E<n>` self (dynamic initializer / atexit thunk) counts as done only when the datum's own address is agree_pdb in the
      tracker, not when the catalog label merely reads right. A planted stand-in datum must stay open.
    - R498-3: toolchain_library stubs get no Leaf lines. The tracker reads the symbol from the `// Toolchain-library:` line, only for
      rows graded `toolchain_library`.
    - R498-4: two import thunks for one import are exempt from the shared-name rule, only when both jump through the same import slot.
    - R498-5: no fold sampling. Compile every split_pdb_multi pair, and accept a fold only where the two bodies grade equal. Identity
      conflicts and 0x0052C7E0 go to the research holds.
    - R498-6: an SDK symbol is one source. With the retail caller's binding (not a name source), it is a registered best guess
      (`one-source:gamecoda-sdk`), not proven.
    - R498-7: the T1 tier stays. SUMMARY gains a T1-ready count.
    - R498-8: close the 304 `stale:done_binder` T3 lines once every named address is checked absent from OPEN.tsv at HEAD. The closed
      lines are kept in a file so a close can be undone. The 98 `stale:done_other` lines wait for a per-line check.
    - R498-9: widen the stand-in pattern only where the hex digits equal the row's own address or its bound target's. trkcmp must show
      only agree_unverified addresses moving.
    - R498-10: a landed row that grades DIFFER on the lane holds its Leaf. Before any repair pass, check the 24 were graded with their
      catalog flags and toolset (FINDINGS_LOG).
    - The tracker changes (R498-2, -3, -4, -9) land in one `tools:` commit, apart from any landing, with a per-rule trkcmp in the journal.
  - **RHP4 (HP4):**
    - RHP4-1: a row that still grades DIFFER never replaces a landed row, even a closer one. 0x00BF8810's 912 B attempt is filed in
      pending with its residue. bgtree_private stays held. This is byte-matching work, outside the naming plan.
    - RHP4-2: pick-any copies in HP1's 0x00430370 form and comment Leaf lines are accepted (RHP1-3 / RHP3-4, with strict-leaf
      passing). A scaffolding helper that is not a retail function (MakeOne) may move into an anonymous namespace to clear a link
      duplicate.
    - RHP4-3: the 539-row MakeOne family is a Phase 6 link-hygiene pass, booked in the plan, and gets no T3 lines (a T3 line reserves
      its rows).
    - RHP4-4: a new header that removes real duplicate strong definitions lands even when its presence flips other rows from strict
      PASS to HEADER_POLICY. The flipped rows are the next header pass's first item. This holds only when their land grade is
      unchanged with the header in place.
    - RHP4-5: a header copy that is shorter than its owner's is tested under RHP3-1 first (the owner's catalog flags), then routed to
      Option S owned by that owner. Never edit a shared type on a guess.
    - RHP4-6: a wchar_t header-edit T3 line closes once its R495-W registry line is applied. A line whose address stays split because
      of a caller keeps its line, with the reason naming that caller.
    - RHP4-7: a departure from the brief (over-cap compile batches, combined calls, lock takeovers from a finished agent) is accepted
      when it is recorded in the landing README.
  - **R499 (NF499, the split_fixable generator):**
    - R499-1: when a pilot passes under 60%, scaling inside the generator-ready subset only is accepted. The pilot rate goes in the
      README.
    - R499-2: an alloc (`X::Alloc`) identity is proven when the exact symbol is in both PDB sets, there is one Alloc overload, and the
      retail call target is the agree_pdb constructor. Two more conditions: the constructor spelling the row's own object binds must
      equal that constructor's self (else it is a constructor split the table does not show, so hold), and no constructor appears
      twice. The coordinator held 30 of NF499's 63 rows on that first check.
    - R499-4: a pointer / reference cast between a PDB class and the row's local model of it, or of a class derived from it, inside the
      PDB signature is accepted as recorded debt. Equal bytes prove there is no adjustment. The debt is kept in one file by class (the
      header lane's backlog), not as T3 lines.
    - R499-3a: two PDB sets prove a flatten row's spelling, not its address. A flatten row needs the PDB object-order check (R497-1,
      `naming/order_match.py`) as a generator gate. Rows re-emit through it; verdicts are never flipped by hand.
    - R499-3b: name_gate compares like for like. Every symbol the new object carries that HEAD's lacks must be a PDB name.
    - R499-5: namespaced alloc rows get no T3 line. Taking the scope from the PDB spelling is a generator feature.
    - R499-6: a deleting destructor may land as an Option S member of its retail owner TU, with a declaration-only `virtual ~X();` in
      the owner. Conditions:
      - the set of objects that define `??_7X` is unchanged, with a planted control;
      - the owner's new undefined `??1X` binds an agree_pdb address under the same spelling;
      - the owner's leaf bytes stay equal.
      "Slots match retail" is the claim; there is no COL without `/GR`, and `/GR` is booked beside `/Zc:wchar_t` in Phase 6. Pilot it
      on 3 classes, then generator only.
    - R499-7: stream E is about 63 landable addresses by the generator, not 1,244 (NF499's measurement).
    - R499-8: a target's own T3 line holds its wave unless its tag is released for the pass after reading the reason. Release it when
      the reason is about the self row's form; keep it when it questions identity.
    - The stop rule never sends a split_fixable or rtti_identified family to state 2: a best guess never goes over a known PDB name. A
      failing generator there splits its family by sub-shape, each with a route or a header-lane item.
  - **RHP5 (HP5):**
    - RHP5-1: a self respell that a header port forces is accepted when both PDB sets give the name and no landed row outside the unit
      binds the old spelling. 0x00A674B0 GetDimensions and 0x00A67730 operator= are the two cases.
    - RHP5-2 / RHP5-6: a row that needs both a header port and a self rename (0x009F36E0, 0x009D5440) is one header-lane unit that does
      both edits together.
    - RHP5-3: an accessor duplicate is first tried in the plain-inline form the caller expands (CVolume `DESC_ACCESSORS`). If that
      moves a caller's leaf, the duplicate is booked as link debt; there is no Option S for a single duplicate.
    - RHP5-4: scaffolding outside the leaf may follow the PDB layout (0x009FCD10's `new CVolume` allocates 8 bytes).
    - RHP5-5: a friend unit whose private members are inline bodies in one branch takes a body opt-in in the Lock form, not Option S.
    - RHP5-7: made-up-class rows (877 over 445 classes) are row regeneration by generator, wherever the shared header already declares
      the member. They are not header work.
    - RHP5-8: a departure is accepted when recorded. Running `rm` on a variable path is never accepted; this was the second such
      call (HP4, HP5), and briefs now say so in bold.
    - RHP5-9: when a landed census of rows emits pick-any copies of a self's name, pk decides. If the copies are EQ, land the self as
      pick-any (RHP1-3). If any copy is NEQ, port those rows first (R491-6).
    - A unit that touches ctor, dtor or virtual rows is gated on the set of `??_7X` definers being equal HEAD v new (R487-1), and on
      R499-2's callee check.
  - **R500 (NF500, vftable units):**
    - R500-1: a byte-NEQ `??_GX` copy in X's own destructor row (where `~X` is inlined) is accepted as recorded debt, per class. The
      conditions: the copy is at HEAD, outside the unit, and the definer set is unchanged, and pk shows it is not reached from that
      row's leaf. A copy whose row models the class wrongly (C3DClothPrimitive) holds its unit.
    - R500-2: a byte-equal non-leaf copy that binds the base destructor at the class's own `~X` address (0x00A12CC0) is booked for the
      landing. It is the R499-2 defect in a non-leaf copy; giving every `??_GX`-emitting row the class's `virtual ~X();` fixes it.
    - R500-3: an Option S unit's strict and name_gate verdicts are the owner's, HEAD v new. A thin row's own PASS is not a gain. A
      follow-up should make both checks follow the include, as purity.py does.
    - R500-4: the tracker counts a PDB `??_E<tail>` as its `??_G<tail>` twin (landed alone: 46 agree_std -> agree_pdb, no shared name).
    - R500-5: an alloc row's constructor declaration is respelled to the constructor's own self. That is the R499-2 fix.
    - R500-6: the census of old constructor stand-in spellings elsewhere is a report, not a gate. The unit changes no constructor's
      self, so those bindings are HEAD debt it neither creates nor hides.
  - **RHP6 (HP6):**
    - RHP6-1: a row graded strict HEADER_POLICY both before and after is "not worse", and is listed as debt by class.
    - RHP6-2: a text census settles a self respell only where the old self's scope is a made-up name that no other landed source or
      header mentions together with the member. Where the grep has hits, compile exactly those sources and read what they bind at the
      target (`coordinator/defcheck.py`).
    - RHP6-3: a plain `inline` accessor body in a row's own text is accepted when its copy is EQ at the accessor's address and the
      row's leaf is raw-equal. It moves into a header opt-in when the accessor's row is ported.
    - RHP6-4: a NEQ pick-any copy that the row emitted at HEAD, that is not leaf-reached, and whose count falls is accepted as not
      worse, and is booked as debt by class.
    - RHP6-6: a unit carried through three briefs without running, and under the 25-address rule, goes to research holds with its
      design. This covers the friend units 0x00A02140 and 0x009D52D0 / 0x009D5440.
    - RHP6-7: a catalog Module relabel from a stand-in class to the real class goes through the catalog; source files keep their names.
    - The plan re-rank (advisor, 2026-11-29): four generators passed under 5%, and their hold reasons point at rows' local class
      models. The header lane's standing order is scripted local-model ports (HP7).
  - **R501 (NF501, the table blind spot):**
    - R501-1: a second witness of an existing (symbol, target) pair goes in a sidecar file the tracker reads
      (`rebuild/oracles/datum_witnesses.tsv`), not in reloc_bindings.tsv. apply_table's `replace` / `rewitness` assume one witness per
      pair. A sidecar line lists one row's datum binding, with a hash of the row's text. A covered `_$E` row closes only when every
      datum listed for it is agree_pdb under that symbol. A line whose hash no longer matches the row is ignored.
    - R501-2: an `_$E1` that only registers its atexit thunk closes as a chain (initializer -> thunk -> datum). The rule lands with the
      thunk respells, since today it would move 0.
    - R501-3: a split_pdb_multi address whose PDB-named bodies grade equal at it is folded by a fold list the tracker reads; 0x00A01C10
      is the first.
    - R501-4 / R501-5: a TU-local name bound at many targets is not a binding. Neither file-static datums nor `_$E<n>` thunk
      references go in reloc_bindings.tsv.
    - R501-6: R498-2 is not loosened for agree_std datums. `is_std()` accepts any `@std@@` name, including a game class static with an
      std type. Such names are checked against Ego_r / FableWin by scope and member (a spelling family, like wchar_t).
    - R501-7: a table-only batch is capped at 500 lines, with rows uncapped.
    - Relocations for callee and witness checks are read with `reloc_identity.check`, not `nf.py xr`. `xr` keeps the addend, so a data
      reference at an offset is looked up at the wrong address.
  - **RHP7 (HP7, scripted local-model ports):**
    - RHP7-1: a held unit whose census rows sit in T3 lines is pulled for the run and restored unchanged, but only once the unit is
      complete. Its census rows alone move nothing.
    - RHP7-2: a row whose source fails the clang precheck outside the toolchain headers may use cl /Zs instead, once
      `vland --recheck-landed` grades it MATCH at HEAD.
    - RHP7-3: a NOADDR pick-any copy that is not leaf-reached and has the same hash as landed copies is accepted (RHP3-4).
    - RHP7-4: a respell may reorder a wrapper's null test when the copy turns EQ and the leaf is unchanged. Wrapper texts that still
      differ from each other are booked as debt: retail has one inline body.
    - RHP7-5: a coordinator tool that writes into the repo on a dry run (`retype_landed.py` appends to `rebuild/backlog/retype_log.tsv`)
      is replaced by an agent tool, not run.
    - RHP7-6: add-only member declarations go in one `#ifdef FABLE_RETAIL_<CLASS>_HP7_DECLS` block per class, non-virtual members only.
      Later passes extend the same macro and re-prove its users.
    - RHP7-7: catalog relabels are applied before the tracker compare. A narrowed address (fewer spellings, still split) is counted as
      narrowed, not closed.
    - RHP7-10: a vftable-slot name is confirmed only when its address sits at one slot index in every vftable that holds it, and every
      such class descends from the slot's class (checked in rtti-vtables-full.tsv).
    - A "callee check" that compares HEAD v new relocation pairs is differential. It shows a port adds no wrong binding, not that the
      bindings are right. Report both the differential and the absolute check.
  - **R502 (NF502, the scope route and the initializer anchor):**
    - R502-1: the 40 generator-ready scope rows run in one batch (R499-1). The other 106 go to holds with NF502's routes; the scope route
      is not briefed again.
    - R502-2: a local model inside its PDB namespace is accepted when every symbol the new object gains is a PDB name (R499-3b). Rows
      graded strict HEADER_POLICY on both sides are booked as debt by class.
    - R502-3: when the mangling cannot tell a namespace from an outer class, N is an outer class when any PDB set has a layout,
      constructor, destructor or vftable for it, and a namespace otherwise. The choice changes no symbol; record it in the row.
    - R502-4: the initializer anchor lands as its own `tools:` commit. A row is anchored only when its proc is in that object and no
      other object in both PDB object lists, the row binds exactly one datum, that datum is the proc's X, and the row's text hash
      matches.
    - R502-5: the chain rule (initializer -> thunk -> datum) lands now. A thunk is done when the tracker's own status at the thunk's
      address is done.
    - R502-6: the anchor's X names the initialized datum only, never a stand-in input the initializer reads.
    - R502-7: a stand-in thunk self is never done. The thunk becomes an `_$E<n>` self, as an Option S thin row on its initializer where
      the source form would otherwise define a datum twice.
  - **RHP8 (HP8, header health):**
    - RHP8-1: HP7's 0x009F2E50 NAME_FIXES line is withdrawn: both PDB sets carry both Unswizzle overloads. The add-only
      `Unswizzle(CSurfaceLockedRect &)` and `Swizzle(CSurfaceLockedRect &)` declarations are accepted.
    - RHP8-2: a "contract default" block (`#if defined(<branch>)`, then `#ifndef M / #define M / #endif` and the prerequisite includes
      every landed includer of that branch already supplies) is an add-only guard, proven by equiv_check over the closure. Owed control:
      including the configured prerequisite first, without the branch macro, must still fire the header's `#error`.
    - RHP8-3: the block is gated only on a macro the header's own text tests on that branch. CTCStealth.h and CTCTavernGameCardBase.h,
      gated on FABLE_RETAIL_DEF_CLASS_BASE, stay out with their rows.
    - RHP8-4: virtual declarations go under `FABLE_RETAIL_<CLASS>_VIRTUALS`, one macro per class that turns on the whole named slot list
      in retail order up to the last named slot, never a single slot.
    - RHP8-5: RELOCATION_MATCH PASS counts as MATCH for RHP7-2. The cst_wrap_t3 selves stay held until the three rows with NEQ copies are
      ported.
    - RHP8-6: the definer link is a gate: every landed row that names a new self's member, compiled and linked with the unit, 0
      duplicates, with a planted copy.
    - RHP8-7: catalog lines are applied before the tracker compare.
    - RHP8-8: HP8's three departures are accepted; the 4 census rows go to HP9.
  - **R503 (NF503, thunks / fold / scope):**
    - R503-1: a thunk unit is a respell, so ALL_EQ is not its gate. In its place: both leaves grade at their own addresses with
      reloc_identity absolute; `.drectve` equal; the datum keeps its section and size; every symbol gained is a PDB name; every function
      copy gained is pk EQ or NOADDR.
    - R503-2: a template-static thunk is accepted when the only `.drectve` delta is `/include:` of the datum's own PDB symbol (compare
      0x01229400's object).
    - R503-3: thunk units go per pair; no name set records the `_$E<n>` number.
    - R503-4: a fold line needs neither name claimed at another address. The fold tool is spent (0 of 44) and is not briefed again.
    - R503-5: CParticleEmitter's 6 rows wait for a header opt-in branch that puts the class in NParticleEngine with a using-declaration.
    - R503-6: a thin row's hash in the hash-keyed lists covers the thin file and every `../src/compiled/` file it includes
      (`naming_status.row_sha1`).
    - R503-7: the hold on 0x00B21C90 and the RHP6-4 debt for the other three strict rows are confirmed.
  - **RHP9 (HP9, header health measured):**
    - RHP9-1: header health paid once (the pool's ceiling went from about 30 to 53 of 252). Header-alone work stops as a stream, the
      remaining headers stay in debt, and gen_port gets one bounded item.
    - RHP9-2: a header's own guard may narrow a contract-default gate; as the whole gate it acts on the default branch. Test a bare
      include HEAD v new: accept if it failed at HEAD or preprocesses the same; otherwise use an explicit per-header opt-in that
      gen_port defines.
    - RHP9-3: an extra STL copy is gated by pk against retail at the address the leaf's relocation names. EQ or NOADDR, with a std or
      PDB symbol, passes; NEQ and leaf-referenced stays a hold.
    - RHP9-4: no shared-header declaration that no PDB set names. A pick-any self needs its copies EQ: respell only the in-class body.
    - RHP9-5: T3 lines on a unit's census rows are saved, pulled for the run and restored, each read against the new rows (R499-8).
    - RHP9-6: vftable slot lists go base first; one base's list serves every class under it.
    - RHP9-7: a hand edit to a generated header under an opt-in is accepted; equiv over its closure is the gate.
    - Locks: a compile-only census, link set or pk read takes no lock. Agents lock only what they edit.
  - **R504 (NF504):**
    - R504-1: the access route is spent on the letter-only pool (0 of 64). The 261 virtual-only rows with a vptr are respells; the
      other 40 are debt by class.
    - R504-2: an identity swap between two rows lands on two sources: object order and size in both PDB object lists, plus one content
      source (the def name or string each body tests, or Aeon's Lua port). If they disagree, both rows hold.
    - R504-3: a unit-column T3 line on a unit's rows is read. If its reason is what the unit answers, it closes into the batch's
      T3_CLOSED.tsv; otherwise pull and restore (RHP9-5).
    - R504-4: an added NOADDR pick-any copy is accepted when its symbol is character-for-character in a PDB set and the test diff
      changes only the datum's declaration.
    - R504-5: a census scoped by type is accepted for the old spelling. The new name's census is not scoped.
    - R504-6: a one-PDB-set member name is one source: a registered best guess, proven later by an agree_pdb member of the same
      instantiation that binds the address.
    - R504-7: a tracker rule that moves nothing at HEAD lands with its first rows.
    - R504-8: the expected count for a planted link copy is its strong external definitions, stated before the run.
    - R504-9: gen502's scope route stands in for a header opt-in the rows never include; strict debt by class, with the R502-2 test.
    - R504-10: a hand table add that surfaces a hidden binder is landed after the binders are compiled with reloc_identity.
  - **RHP10 (HP10, slot lists base first; coordinator, 2026-11-29):**
    - RHP10-1: a base header that already declares its whole retail slot list under an existing macro set (with its prerequisites)
      is that base's list. No second `_VIRTUALS` block duplicates it, and a `_VIRTUALS` macro never defines cross-header macros.
    - RHP10-2: the base lists pay only through the derived headers, which are generated flat. The next slot work is a derived-class
      route by script (a retail branch `: public <Base>` with the base's macro set, then the class's own override list), piloted on
      CGameScriptThing; under 60%, write the routes and stop.
    - RHP10-3: 0x00DA7830 and 0x004AAB30 stay held (R502-2: the IsAlive copy at 0x004AB130 is NEQ and leaf-referenced). They go as
      one unit after a compile-only census of the 257 MsgIsHitBy namers, every copy EQ.
    - RHP10-4: a rival binder's local stand-in may be respelled to the PDB class and member when the row stays strict HEADER_POLICY on
      both sides (not worse); the strict debt is booked by class (0x00664CB0).
    - RHP10-5: gen_port's bounded item ends with no fix (no reason covers half its group). The padded-field route goes by class, with a
      stop rule: CPlayerGui first (13 rows; stop if fewer than 8 land).
    - RHP10-6: a twin a unit's fix also turns OK may land beside the briefed row when it passes the same gates (0x009F2E40).
    - RHP10-7: the `??_7` proof for an override list is the probe table of a destructor-only derived class (`FableVt7Probe`). VC7.1
      emits a class's own table only in a TU that defines its constructor or destructor. The row's slot must be one that flips HEAD v
      new; the table must have exactly retail's slot count; the control drops one declared override, and that slot must turn DIFF.
    - RHP10-8: object order in both PDB object lists names twins whose bodies are identical only when the pair is bracketed by landed
      agree_pdb rows at the adjacent retail addresses. Otherwise the names are registered best guesses
      (`best-evidence:pdb-object-order`), promoted once the bracket lands (0x009F2E40 / 0x009F2E50: 0x009F2E70 is still a stand-in).
    - RHP10-9: a run dir without `head/payload.json` gets one from its `orig/` files at landing, after each is checked equal to HEAD.
  - **R505 (NF505; coordinator, 2026-11-29):**
    - R505-1: a T3 line on a unit row whose reason the unit does not touch is pulled for the run and restored, and the queue ends
      byte-identical (nf340 on B2). The new spelling's census is unscoped (R504-5); a unit whose new-name census was scoped waits.
    - R505-2: a derived rename (a function-local static, its guard, anything embedding the self's mangled name) is like for like when
      swapping the old self substring for the new one in the HEAD symbol gives the new symbol exactly; storage class, section, size and
      offset are unchanged; and its table line is a replace at the same target. Otherwise it is a new name.
    - R505-3: a non-PDB inline COMDAT that HEAD already carries, re-scoped with bytes equal and not referenced by the leaf, is not
      worse. That is not R504-4, which needs a PDB symbol. The accessor is debt by class (0x00AEDDC0 `IsEmitter2D`; FableWin, a Debug
      build, has no out-of-line copy, so the name is probably made up).
    - R505-4: a self whose PDB name a FORCEINLINE copy also defines goes as an Option S thin row on that definer (R496-1). It needs:
      the thin row graded at its own Leaf under strict leaf, s_unit_check, and 0 definer-link duplicates. Until then it is held (F2).
    - R505-5: a stray `.pyc` under a gitignored `__pycache__` needs no action.
    - R505-6: an anchored initializer's thunk address comes from the owner's compiled `push offset _$E2` relocation and the retail push
      operand (einitev505.py), never a body match. The coordinator reruns it on the landed tree before admission, and checks for a
      duplicate key in einit_thunks.tsv.
  - **RHP11 (HP11, derived-class slot headers; coordinator, 2026-11-29):**
    - RHP11-1: inside a `_VIRTUALS` block, a slot that another opt-in of the same header already declares sits under `#ifndef <that
      opt-in>`, proven by a probe with all the header's opt-ins defined. That is RHP8-4's form; folding the single-slot opt-ins in would
      be a body change.
    - RHP11-2: a slot name in one PDB set only is registered when a row self lands at that address, not before (`one-source:fablewin-pdb`).
      For an override, the basis adds that the name is forced by the base slot's two-source name.
    - RHP11-3: R490-3 covers a test that binds the row's symbol or includes its file. A self-contained flat test copy that passes stays,
      as debt by class.
    - RHP11-4: when RHP10-3 needs every copy EQ, a census row with a NEQ copy joins the unit, as required rather than extra (0x00F09950).
      A T3 line the unit answers closes into T3_CLOSED (R504-3); otherwise pull and restore.
    - RHP11-5: replacing a row's local helper model by a shared header's instance (`typedef CCountedPointer<CScriptThing>`) touches
      only the row and is accepted. RHP9-4 protects shared headers. The definer link must include every landed row whose self is a
      symbol the unit gains.
    - RHP11-6: vtproof's scope check stands. An override slot must carry a symbol scoped to the derived class, and an inherited slot
      must not.
  - **R506 (NF506; coordinator, 2026-11-29):**
    - R506-1: s_unit_check treats an owner's inline / `FABLE_FORCEINLINE` member as implicit, DEF-checked under `--objdir`. It lands
      with its first row, 0x00B7EEC0, and is rerun by the coordinator:
      - the same unit count and 0 failures on the tree, with and without the patch;
      - without `--objdir` it never passes;
      - a thin row whose Leaf names a FORCEINLINE member the owner's object does not emit fails.
    - R506-1b: 0x00B7F3B0 holds. As a thin row it gains its owner's NEQ `vector<CPreTransposedBoneMatrix>::resize` copy, and its leaf
      references it (R503-1, R502-2). Route: make that copy EQ in 0x00B751F0.
    - R506-2: no exemption keyed on "vendor". One name at two addresses is legitimate only for a file-static. Read the storage class of
      `_vorbis_ftoi@8` in 0x00CA3B10's object and in F3's owner.
      - If it is external, that spelling is the defect; fix it first.
      - If it is static, the exemption is an admitted list (like einit_anchors.tsv) with a tracker compare, and the s_unit_check
        `extern "C"` fix lands with F3.
    - R506-3: "unscoped" (R505-1) means every row or test naming the CLASS, plus the includer closure of headers naming it (B2's recipe).
      It does not mean every row naming the member.
    - R506-4: pkgate438's HEAD side read the wrong function when the leaf was renamed. Rows that passed the old version get the
      absolute R502-2 test (pk_all on the landed objects of their strict-debt rows) before the next regen.
  - **RHP12 (HP12; coordinator, 2026-11-29):**
    - RHP12-1: the Swizzle twins' descriptive lines stay while 0x009F2E70 is split (RHP10-8 needs a landed agree_pdb neighbour). The
      route is its one stand-in binder 0x0082CD00 (`SMember10_14`), respelled to CSurface if the Ego_r layout of its containing class
      puts a CSurface at that offset. The lines' removal and its +2 land with that unit.
    - RHP12-2: a class in `ghidra_out/struct_layouts_egor.tsv` gets its header from gen_class_headers.py; that is not inventing one.
      Every row that models the class locally is ported in the same pass, or the header flips it to HEADER_POLICY. A class with no
      layout line keeps the local model copied from a landed row, booked as debt by class. CCombatSequenceDef has a layout (25 lines).
    - RHP12-3: the MiniMap route is add-only declaration blocks, one opt-in per header, each declaration character-for-character in a
      PDB set. Two selves are respelled first, as units with their callers: 0x00644179 (QBE) and 0x00643E52 GetRingAlpha. Re-pilot
      with the 8-of-13 stop rule.
    - RHP12-4: a parameter retype that includes the type's engine header is accepted (the shared-header rule), with leaf raw-equal,
      only the self renamed, and no NEQ copy. The member name must be the PDB's (RenderLayer).
    - RHP12-5: a planted copy that adds less than stated is accepted only when the HEAD link output shows the missing duplicate already
      at HEAD.
  - **R507 (NF507; coordinator, 2026-11-29):**
    - R507-1: a unit may carry two selves (a caller whose own self flips with the base edit) when each grades at its own address under
      its own new symbol and both are in both PDB sets. lint499's "self unit is" objection is not a gate.
    - R507-2: a destructor letter (virtual `~X`) is a class unit, not a row unit. The unit is the class's rows, every derived `??_7`
      emitter, and every row naming the old `??1`. In place of ALL_EQ:
      - the probe table all-retail with slot 0 flipped;
      - each added `??_G` copy pk EQ at its slot-0 address;
      - 0 definer-link duplicates.
      
      A class a shared header declares is a header-lane unit. Pilot the class with the fewest namers; brief the rest only after it lands.
    - R507-3 (replaces R506-3's closure clause): the new-spelling census compiles every row or test whose own text names the class. The
      rows that reach the class only through a header are grouped by the class's declaration as each row preprocesses it (equiv_check's
      cpp pass), and one row per group is compiled. State the group count before compiling. Control: on a class with a full census, the
      grouped census returns the same hits. Censuses already run in full stand.
    - R507-4: self_symbols.tsv is a fallback and can lag the tree. Take a row's self from its `// Leaf:` line, or from the tracker's rec
      dump, never from self_symbols.tsv alone.
  - **RHP13 (HP13; coordinator, 2026-11-29):**
    - RHP13-1: a new header may land while rows that are already HEADER_POLICY at HEAD only gain one more SHARED_HEADER_AVAILABLE line
      for it. "Not worse" is per verdict, and none of them flips. They go to DEBT_BY_CLASS, and their ports go to the next header brief.
    - RHP13-2: R502-2 stops a row gaining a claim on an object with a non-retail leaf copy. A port whose new object is byte- and
      symbol-identical to HEAD's (sections and `.drectve` included, rechecked by the coordinator) and whose tracker rec does not move
      gains none, so it lands. The copy's hold line stays, with the copy's route.
  - **RHP14 (HP14; coordinator, 2026-11-29):**
    - RHP14-1: a header edit that moves existing lines under a new macro's `#else` / `#ifndef` is a body change, not add-only. It lands
      with its includers proven: the coordinator's own equiv_check over the whole closure finds 0 rows differing, and a planted token
      that every non-flagging row is explained for.
    - RHP14-2 (narrows RHP10-1): a second copy of a base's slot list is allowed in a flat-view opt-in when the rows on that view cannot
      use the retail branch without a port. Its declarations must be character-identical, in order, to the retail branch's (extract and
      diff them). A debt line records that the flat list goes when the flat-view rows port.
    - RHP14-3: no descriptive_names line is owed for a one-set spelling that is only declared. A line is owed when it becomes a landed
      self or a symbol a landed object binds (RHP11-2).
    - RHP14-4: a row may define a cross-header opt-in (here `FABLE_RETAIL_CTCBASE` beside `FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS`) on
      the layout and object proof. A generator writes both defines together, above the first include.
    - RHP14-5: a new-spelling census scoped to the text namers is enough when no inline body in `rebuild/include` names the members
      (grep). A hit means running R507-3's grouping.
  - **R508 (NF508; coordinator, 2026-11-29):**
    - R508-1: the new-spelling census compiles row sources only; R507-3's "or test" is dropped. Table witnesses and definer links are row
      objects. A test outside the unit that includes a unit row's file makes that row regrade.
    - R508-2 (replaces R507-3's grouping): compile every row whose preprocessed text (with its own defines) names the class. The rows
      whose preprocessed text has no token of the class need one control row. A match that also counts string literals only adds rows, so it is safe.
    - R508-3: a destructor letter may complete the class's local slot list with retail slots it lacks, named in both PDB sets, as part of
      the class unit. Each added slot's retail target needs a landed row whose Leaf is that name, and that row goes in the definer link.
    - R508-4 (sub-shape D-e): a destructor letter whose `??_G` row defines the same destructor strongly (one retail TU in two rows)
      becomes an Option S unit. The dtor row owns it and the `??_G` row is its thin row, with the Option S gates. The definer link must
      not exceed HEAD's named duplicates.
    - R508-5: a pk_all verdict whose `# leaf` line does not name the row's self is void. Rerun it with `--leaf`; a leaf-referenced NEQ
      copy that this finds in a landed row is an R506-4 revert.
  - **RHP15 (HP15; coordinator, 2026-11-29):**
    - RHP15-1: a one-set spelling is owed its descriptive_names line, keyed on its address, when that address's self lands with it
      (RHP11-2). A landed binder of it makes the gap visible; book the move from a tracker run that has the line.
    - RHP15-2: a new-spelling census scoped to the text namers is enough for an override when the header hits call the member only
      through the base type (here `CScriptThing Me`), so none can bind the override's symbol.
    - RHP15-3: a T3 line keyed on a callee address that a unit closes may be closed by hand (R504-3), once the tracker run shows that
      address at one spelling.
    - RHP15-4: an identical-object port (RHP13-2) needs no `??_7` probe. The coordinator's objeq must show that the symbol difference is
      exactly the stand-in out and the PDB name in, with no `??_7` / `??_G` name among them.
    - RHP15-5: a row may forward-declare an enum that no header defines for the VC7.1 build (`_MSC_VER` branches count).
    - RHP15-6 (brief rule): new declarations go in a new opt-in, never in one that landed rows define. HP15's HP13_DECLS additions land
      on proof: equiv gives exactly the two defining rows differing, and both are object-identical HEAD v new.
  - **R509 (NF509; coordinator, 2026-11-29):**
    - R509-1 (corrects R507-2's vorbis note): `_vorbis_ftoi@8` stays external on the lsp.c side, because three landed lookup rows bind it
      from their own TUs. Only the vorbisfile half goes static:
      - 0x00C8BB20 owns a static `vorbis_ftoi`, and 0x00C89BE0 becomes F3's thin row;
      - 0x00C8BEE0's definition goes static with them;
      - the admitted list holds 0x00C89BE0 alone.
      
      Gate: the lookup rows linked with 0x00CA3B10 and 0x00CA4570 still resolve `_vorbis_ftoi@8`, with no more duplicates than HEAD.
    - R509-2: a one-set self gets its descriptive_names line keyed on its address (RHP15-1), and so does a landed twin with the same
      shape. Grep the three name files for each spelling first.
    - R509-3: a destructor class unit may land while the class's ctor row still emits its own stand-in `??_7`, when that object is
      unchanged and in the link set, the unresolved list is no longer than HEAD's, and slot 1's named target is a landed row in the link
      set. The ctor row is `vtable_definers_not_switched` debt (RHP8-4), ported next.
  - **One-set descriptive lines suspended (coordinator, 2026-11-29):** RHP15-1 and R509-2 are suspended. Do not add one-set
    (`one-source:<pdb>`) descriptive lines at landing, and expect agree_pdb where a dry run with such a line says agree_descriptive. 9,514
    agree_pdb selves are in one PDB set only (`audits/2026-11-29_oneset_agree_pdb/`), so the question is the owner's, not a per-landing rule.
- **HP16 (2026-11-29; coordinator via the advisor):**
  - **RHP16-1:** a row on a shared header calls a virtual slot by the name of that slot's landed self (one address, one name), even where
    the old row text used another name. Example: 0x00724010's slot 52 is `IsImmoveable()` (0x00724C40). The leaf must be raw-equal.
  - **RHP16-2:** CDrawStatUpdates stays row-local for now. The header route is not hand-written offsets: put the Ego_r member names,
    types and order on the retail-sized `NPlayerGui_CDrawBase.h`, which should give +0x28 / +0x2c by construction. Pin each offset to
    retail code (the ctor 0x0064E0A1 plus one reader), follow the sibling drawer headers' form, then port the ten local-model rows.
  - **RHP16-3:** the GetSubDef route-2 pilot (0x007275C0) gets one retry with the header's signed `GetNoEntries()` / `GetEntry(i)`
    accessors. The stack adjust must clear too. If the leaf still differs, the family holds with the difference written: no third
    spelling, no new header.
  - **RHP16-4:** a `??_7` gate is met when both objects have no `??_7` / `??_R` / `??_G` by symbol-table read, the object diff is
    explained relocation by relocation, the leaf is raw-equal, and a new-side plant shows the reader is not blind.
- **NF510 (2026-11-29; coordinator via the advisor):**
  - **R510-1:** a ctor whose class's dtor and `??_G` already form an Option S unit joins that unit as a second thin row. A standalone ctor
    that emits a pick-any `??_G` NEQ copy is worse. This follows the Ego_r object grouping (one object for ctor, dtor and `??_G`).
  - **R510-2:** a row driver under `rebuild/tests/portable/rows/` may be retired when its row becomes a thin member. Conditions:
    portable_twins_check gives the same result less that one step; another driver or test covers the helper; purity grades the rows as at
    HEAD.
  - **R510-3:** a datum unit that leaves another binder lands as a narrowing. The brief's expected move was wrong.
  - **R510-4:** lint499's "self unit is" objection is not a gate for a shared multi-binder unit, provided the lander reports held 0. If
    any row is held, the unit's table delete is restored.
  - **R510-5:** a tracker rule that moves nothing at landing is filed in the batch dir with a HOLDS line saying when to apply it, not
    landed.
  - **R510-6:** a non-PDB NOADDR inline copy from a row-local container model, not leaf-referenced, is class debt (DEBT_BY_CLASS).
    The reloc_bindings count of the name must not change.
  - **Overlay:** set `FABLE_HDR_OVERLAY` for the new-side compile only (GOTCHAS).
- **HP17 (2026-11-29; coordinator via the advisor):**
  - **RHP17-1:** a copy made EQ may keep HEAD's spelling when HEAD already carries the name. Condition: the lander object's defined
    symbols gain nothing outside the PDB sets. The respell to the PDB spelling is a separate census and unit.
  - **RHP17-2:** a row-local model of a class that has a shared header is new strict debt even when the owner models it locally, so
    the TransferIn units hold. HP18 ports the copy body onto engine/CPersistContext.h and engine/CSymbolMap.h, with the owner 0x0040F7E0
    and its `QBE..PAM` -> `QAE..AAM` respell, under a two-spelling stop rule. If that fails with the difference written, HP17's units
    land as they are, with one DEBT line per class.
  - **RHP17-3:** a new `NPlayerGui_<Class>.h` header lands with its rows even though r449d cannot see it. Teaching r449d the mapping
    waits for a count of what it would newly flag.
  - **Agents write only to absolute paths under their folder:** env.sh changes directory into the repo (GOTCHAS).
- **NF511 (2026-11-29; coordinator via the advisor):**
  - **R511-1:** before respelling the binders of an address whose catalog label may be propagated (0x00693EF0), build an identity
    table: label_trust.py, every PDB name at the address, and the destroyed member's type from each binder's class layout.
  - **R511-2:** an inherited slot whose name is in one set only satisfies R508-3 when its retail target is a landed row whose Leaf is
    that exact spelling. One-set status does not gate a slot.
  - **R511-3:** no standing extension of R509-3. A class with several local-model `??_7` emitters goes to the header lane first.
  - **R511-4:** a class with no PDB names (CLHFile) waits; HOLDS line.
  - **R511-5:** an ungraded variant row is never in a landing; 0x00CA3EF0 goes to NF512 with the full gates.
  - **R511-6:** a row whose TU now defines a shared asm helper's body grades `retail_asm`. Its `// Retail-asm:` line cites its own
    copy's instruction addresses.
  - **R511-7 (and R510-2's third condition, reworded):** a row driver retires when portable_twins_check shows it failing on the owner's
    unresolved callees after the landing, and the helper's dual-path test passes in both runs. No row loses `retail_asm`, and a row that
    gains it carries its citation line.
- **HP18 (2026-11-30; coordinator via the advisor):**
  - **RHP18-1 (scope of RHP5-9):** RHP5-9 holds a self when a census row emits a **pick-any** NEQ copy of its name, because the linker
    could choose it silently. A **strong** NEQ copy in another row is HEAD debt that the link already reports, and it gets its own
    HOLDS line (0x00686240). The owner may land when pk_all shows that row's copy strong with col 8 = y, the census shows no other NEQ
    emitter, and the link names that row as the only duplicate left.
  - **RHP18-2:** a scoped census (a clang screen confirmed by VC7.1 on the hits) is accepted with a recall control. Every
    reloc_bindings witness of the spellings must be in the hit list, and every header defining the template must be in the closure seed.
  - **RHP18-3:** an owner whose landed census has NEQ copies of its PDB name stays as it is until that census reads 0 NEQ. Port the rows
    by size group first (CCreatureDef, 0x00485815).
  - **RHP18-4:** a pure callee respell of a row whose object keeps a leaf-referenced NEQ copy stays held (R502-2), even when the copy
    is HEAD-identical. Its unit lands as a narrowing.
  - **RHP18-5:** RHP13-2's "identical" means no linkage-visible difference. An llvm-nm diff where only `$L<digits>` names differ, at
    the same section, value and class, counts as identical.
- **NF512 (2026-11-30; coordinator via the advisor):**
  - **R512-1:** a respell's new-spelling census may be scoped to the member's text namers (RHP14-5) on a recall control:
    - rebuild/include has declarations only, with no inline body and no macro that calls the member;
    - the coordinator's own grep over rebuild/src and rebuild/tests gives exactly the namer list;
    - every reloc_bindings witness of either spelling is in that list.

    A miss means R508-2's census.
  - **R512-2:** a static member (`SI`, no `this`) that moves from a flat branch to the shared header's retail branch passes the layout
    gate when its object is ALL_EQ. Count the fields that exist in one branch only, in the README.
  - **R512-3:** the 0x00693EF0 family is header-lane work, one destructor class per unit, under the existing destructor gates
    (R507-2, R508-3, R511-2), so `??_7` emission needs no new ruling.
    - Read each binder's landed self first: vftable slot 0 suggests `??_G` rows with the destructor inlined, not C3's shape.
    - A one-source class identity (0x008ABAA0) goes last and needs a second source (the vftable its body stores, or its caller's slot
      in rtti-vtables-full.tsv).
- **HP19 (2026-11-30; coordinator via the advisor):**
  - **RHP19-1:** a destructor pair may land without a held sibling when the census of every landed emitter of its `??1` / `??_G` names
    shows no pick-any NEQ copy (RHP5-9 as narrowed by RHP18-1).
  - **RHP19-2:** a self that is in one PDB set (FableWin `??_GCDrawStatUpdates`) lands under the owner's one-PDB ruling with no
    descriptive line. Its identity is read from its leaf: 0x00442CC0 calls `??1CDrawStatUpdates` = 0x00441B90.
  - **RHP19-3:** 0x0043B570 ports on CDrawBase's retail branch (`_IMPLICIT_DTOR` + `_HANDLES`) after the 11 sibling drawers whose local
    one-line models flip their DeleteData copies to NEQ move onto their real members.
  - **Side effects of the shared-name rule** (0x00443080 standin -> agree_unverified) are not evidence. Such a row lands with a HOLDS
    line and is identified on its own.
- **One PDB (owner, 2026-11-30): "One pdb, use the name but note that it is one".**
  - RHP15-1 and R509-2 are **withdrawn**, not suspended.
  - A one-PDB self needs no descriptive line, and the expected move is agree_pdb.
  - The tracker records the set count (`pdb_sets` field, `naming/status/ONE_PDB.tsv`, the SUMMARY line).
  - The 23 descriptive lines that only said "in one PDB set" are removed. Lines with an identity caveat stay.
- **NF513 (2026-11-30; coordinator via the advisor):**
  - **R513-1:** a construction link counts as a second source for a destructor's class. Each caller destroys the stack object it just
    built with that class's ctor, which stores the class's RTTI vftable. The condition: no caller stores another vftable into the object
    between the two calls; a later store means a derived class, and the identity reopens. (SitDown 0x008ABAA0 / ctor 0x008AB9D0.)
  - **R513-2:** a respell whose last binder needs a header opt-in lands as a narrowing, with a HOLDS line naming the header item. The
    binder's stand-in is unresolved before and after. (0x006AFDE0; 0x00724010 goes to HP21.)
  - **R513-3:** a base class's stand-in slot selves are step 0: they land before any derived class unit. A class that overrides one of
    those slots does not wait on it. (Seven CCreatureActionBase slots, NF514 item 1.)
- **HP20 (2026-11-30; coordinator via the advisor):**
  - **RHP19-1 narrowed:** a pick-any NEQ copy holds a unit only for a name the unit newly lands or newly makes pick-any. A HEAD
    pick-any NEQ copy that goes EQ only on a branch waiting for this unit (0x0043B570's `??1CDraw*` copies) is RHP6-4 debt, not a hold:
    the hold would be a cycle.
  - **RHP20-1:** porting a drawer's `??1` + `??_G` pair satisfies RHP19-3 when that drawer's DeleteData, `??1` and `??_G` copies read EQ
    in a scratch 0x0043B570 on the retail CDrawBase branch. Its ctor and ClearEffects rows are debt.
  - **RHP20-2:** an opt-in lands with its first definer. HP20's STC ctor declaration waits in pending for the 0x0043B570 unit.
  - **RHP20-3:** the drawer sort counts local-model rows as a second column. Pick the next drawers by the gate's needs.
  - **A landed row with a leaf-referenced NEQ copy** (0x00444050): read the version before its last change. If that version is NEQ
    too or none exists, it gets HOLDS and DEBT lines; if it was EQ, revert the change (NF506's form).
- **r449d NPlayerGui mapping live (2026-11-30; coordinator via the advisor):**
  - verify_and_land's shared-header check maps a local class X to `engine/NPlayerGui_X.h` when no engine/X.h or libpk/X.h exists.
    HEAD v HEAD: 216 rows gain a line and 68 flip strict PASS -> HEADER_POLICY (research R449D_LIVE.tsv; the 68 equal NF513's LIST68).
  - Strict "not worse" is HEAD v new, so recompute any HEAD-side strict result cached before the commit.
  - The 10 flipping rows with leaf-referenced NEQ copies (24 distinct copies; R449D_NEQ.tsv) have HOLDS lines, and each header has a
    DEBT_BY_CLASS line. name_gate's fail count does not change (a flipped class moves from LOCAL_CLASS to SHARED_HEADER_AVAILABLE).
- **NF514 (2026-11-30; coordinator via the advisor):**
  - **R514-1:** a row that moves onto an already-landed explicit-instantiation form (0x00443640's DeleteData form) is graded by
    R503-1's gates plus RHP19-1 in place of ALL_EQ and the `??_G` definer set. The conditions:
    - every gained copy is pick-any and EQ or NOADDR (pk_all `--leaf`);
    - the own row of each gained `??1` / `??_G` copy is landed;
    - the definer FAIL is exactly those pick-any copies;
    - gained names are PDB or std.
  - **A respell that removes a stand-in's table line:** run pk_all `--leaf` on every object that still emits the old spelling. A
    leaf-referenced copy keeps the name's address: add the pair as a table line and land as a narrowing. A copy that is not
    leaf-referenced is a DEBT line (0x00692DB0).
  - **Lanes:** the drawer `??1` respells (2DText, QuickAccessIcons, AbilityButtons, MiniMap) and F514-5's two FableWin names go to the
    header lane (HP22). For F514-5, the address-to-name mapping needs two sources (neighbour order and the caller's call order), or
    the names are registered descriptive.
- **HP21 (2026-11-30; coordinator via the advisor):**
  - **HP21-1:** a header unit may add rows that its new header would flip strict PASS -> HEADER_POLICY, when their objects are byte- and
    symbol-identical to HEAD (RHP13-2; the coordinator runs objeq). (0x004378F0 / 0x00437900.)
  - **HP21-2:** a table `replace` that leaves a proven pair with two witness lines is fine; keep what was gated.
  - **HP21-3:** an enum that appears in no mangled name and no source with a scope is forward-declared at global scope. Correct it when
    evidence gives a scope.
  - **HP21-4:** a callee respelled to a compiler-derived std spelling at the same reloc target needs no descriptive line.
  - **After a new drawer header lands,** count the landed rows that `shared_header_redefinitions` flags for it, on the landed tree. Any
    flip beyond the unit's own DEBT line is a hold.
- **NF515 (2026-11-30; coordinator via the advisor):**
  - **R515-1:** removing a pick-any copy stands in for ALL_EQ when nothing is gained, the copy is in no PDB set, and no table line or
    landed object names it. (0x00692DB0.)
  - **R515-2:** a sizeof change is fine when the HEAD model was a truncated stand-in and the new one is the PDB-sized header class, with
    the leaf raw-equal, 0 named fields moved, and the gained copies pick-any EQ or NOADDR. (0x00692870.)
  - **R515-3:** a letter respell of an inherited member, bound only from a row's emitted vftable, may ride a letter unit when the object
    is ALL_EQ and the spelling is in a PDB set. (InitialiseActionMovement MAE.)
  - **R514-1 covers NF428's Reset form too**, when the form has a landed agree_pdb sibling (0x004441A0).
  - **Rows whose self does not change** put the self in RESULTS.tsv's old and new columns, not `-`; land_scripted checks the graded
    symbol against `new`.
  - **A vftable binding the table never recorded** (R495-2) gets a hand line, with the target from rtti-vtables-full.tsv, and the split
    shows. (0x008C74F0's slots 61 / 64.)
- **HP22 (2026-11-30; coordinator via the advisor):**
  - **RHP22-1:** a unit may carry four selves when each is its own row in UNITS.tsv: the `unit` column is the row's own address,
    never the run name. A row under another row's unit is a binder, and the lander skips its symbol check.
  - **RHP22-2:** a row the new header would flip may land as a self-respelling port (not only HP21-1's identical object). The
    conditions: the new self is in a PDB set, the function is byte-equal, and the test keeps every assertion.
  - **RHP22-3:** 0x0043B570's pick-any `??1` copies of drawers a unit lands are DEBT, not holds (RHP19-1's cycle clause).
  - **RHP22-4:** a unit newly defining a vftable another landed row already emits identically (same one slot, same table line) needs no
    override probe.
  - **Vftable binders of a respelled virtual:** run llvm-nm / llvm-objdump on every row that emits the class's `??_7`. A slot symbol
    with no table line gets an R495-2 hand line, with its target from rtti-vtables-full.tsv. (0x0064DA8A's `?v00@CDraw2DText`.)
- **NF516 (2026-11-30; coordinator via the advisor):**
  - **R516-1:** 0x008C74F0's GetTrollBattle copy takes route (b): move it, with its manager call, onto engine/CDefPointer.h's
    CDefPointer<CDefClassBase> / CDefinitionManager::GetPDefFromGlobalIndex (the PDB name 0x008C78F0 binds). Route (a) would put
    another non-PDB spelling on 0x009ADA10.
  - **R516-2:** a self respell that replaces a stand-in with the PDB name, with the spelling count unchanged, is a narrowing (R513-2),
    not a new split. (0x00856240 rtti_identified -> split_fixable.)
  - **0x008C74F0's letters stay held under RHP18-4.** A letter-only edit is a pure callee respell, and the row's object keeps a
    leaf-referenced NEQ copy.
  - **Next census (plan):** two R495-2 repairs came from vftable slots. A count-only census of landed `??_7` slot symbols against
    rtti-vtables-full.tsv and reloc_bindings.tsv finds the rest.
- **HP23 (2026-11-30; coordinator via the advisor):**
  - **RHP23-1:** a drawer's DeleteData row stays in the naming lane, but a local stand-in binding it carries is a table repair
    (R495-2), not "no split". The coordinator's re-witness adds it, and the drawer's `??1` shows split until that row lands.
    (0x004439C0, 0x004454E0.)
  - **RHP23-2:** a row-local declaration-only explicit specialization of a std destructor (`template<> std::deque<...>::~deque();`,
    the 0x00846410 form) is accepted to keep a NEQ shared-header body out of a row's object. The conditions:
    - the link set includes the definer row, with no new non-CRT unresolved references;
    - the landed objects carry the name as UND only.

    The header body gets a DEBT line.
  - **A body change to an existing header** (an `#ifndef` around a user declaration) lands only after the coordinator recompiles every
    includer on HEAD and on the landed tree, with equal grades and objeq equal.
- **NF517 (2026-11-30; coordinator via the advisor):**
  - **R517-1:** a row whose copy needs the row-local CDefinitionManager declaration (protected GetPDefFromGlobalIndex, friend of the
    caller) lands with the one strict `SHARED_HEADER_AVAILABLE CDefinitionManager` line booked as class debt (RHP17-2 / RHP6-1), not
    held. This needs strict HEADER_POLICY on both sides and name_gate not worse. (0x008C74F0, the 0x008C78F0 form; it retires with the
    GetSubDef family respell, F517-1.)
  - **RHP18-4 is lifted for 0x008C74F0:** its GetTrollBattle copy reads EQ 182 by route (b), leaf-referenced, with 0 NEQ in both
    objects of the unit.
  - **Vftable slots a row's new form adds** (K1, slot 1 of `??_7CDraw2DText@NPlayerGui@@6B@`): a slot whose (symbol, target) pair the
    table already records under another witness needs no hand line. apply_table keys a binding on (symbol, target) and reports the add
    as a duplicate.
- **HP24 (2026-11-30; coordinator via the advisor):**
  - **RHP24-1:** the RHP20-1 scratch-0x0043B570 gate is met when every copy the unit owns reads EQ, except one whose NEQ comes from a
    TU-wide define of 0x0043B570's own, not the header shape. The coordinator diffs the with / without-define pk TSVs over every copy:
    only that copy may change status, and nothing may go EQ -> NEQ. The define's scope becomes 0x0043B570 debt (RHP22-3's sense).
    (Melee `??1`, `FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF`.)
  - **RHP24-2:** never land a parallel definition of a class that an existing header already defines under an opt-in. Land the rows on
    the existing opt-in (MiniMap: engine/CDrawMiniMap.h `_TYPED_PASS26`). An objeq-equal object carries the pk, link and tracker results
    over, but rerun the source-level gates (strict HEADER_POLICY, name_gate) on the landed text. The unused header stays in the
    hand-back. Consolidating the header is later header-lane work.
  - **Vftable slots as a class:** HP24's partial census, and a 10-slot sample whose symbol equals the target's self (all 10 absent from
    reloc_bindings), show that the table never recorded `??_7` slot bindings. Do not hand-add them or finish the census by compiling.
    The plan item is a mechanical slot derive in the witness tool, piloted on HP24's 1,200 objects. The before / after agree_pdb count
    goes in HANDOFF before it is applied, because the 4,676 slots whose symbol differs from the target's self are splits the tracker
    cannot see today.
- **NF518 (2026-11-30; coordinator via the advisor):**
  - **R518-1:** a compiler-generated pick-any helper (`??_G<element>`, `??1<element>`) that follows its element class's rename in a
    self respell is not a new definer, and is accepted with a DEBT line. Check first how the PDB sets spell the element's destructor.
    If a PDB spells it virtual, or a known retail address reads the copy NEQ and leaf-referenced, the row is a hold. NOADDR means
    unchecked, not clean. (0x00440770's `??_GCEnginePrimitive2DText`; FableWin spells `??1CEnginePrimitive2DText@@QAE@XZ`.)
  - **R518-2:** a binding that landed objects already carry but the table never recorded gets its R495-2 hand line, even when it raises
    a split's spelling count. The README states both counts (the respell alone, and with the repair). (0x00440EC0 / 0x004422F0's
    `list_T_` clear -> 0x00440770: 4 spellings, split_unknown either way.)
  - **land_scripted holds a row whose address appears in an open COORDINATION_CLAIMS line.** Set the agent's claim to done before
    running the lander. (B1, B2 and C1 held "open claim" on the first run; A1's addresses were not in the claim text.)
- **HP25 (2026-11-30; coordinator via the advisor):**
  - **RHP25-1:** opt-ins that waited for a first definer land with it when that unit lands (RHP20-2). The coordinator checks that the
    header diff is insertions only (plus `FABLE_STATIC_ASSERT_AT(<HEAD line>)` pins), and that each waiting block equals its original
    hand-back. (HP20_DECLS, HP21_DECLS, HP25_DECLS with 0x0043B570.)
  - **RHP25-2:** "leaf-referenced NEQ" is pk_all column 8 (leafref), per R502-2. A NEQ copy reachable from the leaf but not referenced
    by it is debt when HEAD's object carries it NEQ too, and a hold when it is new to the object. Each gets a DEBT line with its route.
  - **RHP25-3:** a table line whose symbol hashes the source path (`?A0x<hash>` anonymous namespaces) is accepted when the lander's
    re-witness control reproduces it both before and after landing. If it fails both times, the cause is the tool's compile path. If it
    fails only after, compare the hash with llvm-nm before touching the line.
  - **RHP25-4:** when RHP10-7's override probe has nothing to drop, HEAD's object with the old slot order is an accepted negative
    control. The coordinator also reads the landed slots with llvm-objdump and lists every `??_7` the object defines.
  - **RHP25-5:** nothing from the slot-derive pilot is applied yet. SELF_SAME and `??_E` / `??_G` alias pairs land only with a
    witness-tool slot reader, which the leaf-only control lacks, plus a 0 NEW_SPLIT proof that covers alias-only targets.
    - The 752 PDB-name pairs are a naming queue (each respell unit adds its own slot line).
    - Group (a) and the 450 base-name pairs (the -1,230) go in only from a full witness pass with the slot reader, with the before /
      after in HANDOFF first and `apply_table --dry` on a table copy.
    - The 235 unclassified (b) pairs need classifying.
- **HP26 (2026-11-30; coordinator via the advisor):**
  - **The slot reader is adopted.** It is HP26's witness501 patch, installed beside the old tool as `witness501s.py`; the coordinator's
    re-witness driver now calls it. The coordinator's own control:
    - identical leaf pairs;
    - the known R495-2 slot lines NOT_REPRODUCED with the old tool and REPRODUCED_SLOT with the new;
    - a planted wrong slot line NOT_REPRODUCED.
  - **RHP26-1:** slot pairs land through two channels only.
    - At a landing: a missing slot pair of a listed row is an R495-2 repair, classified with its expected moves stated before applying.
    - In bulk: only pairs whose symbol equals the target's self after the `??_E` fold, from fresh HEAD compiles and a rec dump taken at
      apply time, in their own batch dir, with multi-target 21 -> 21 and 0 tracker moves.
    - Everything else waits (RHP25-5).
  - **RHP26-2:** a slot whose target is the emitting row itself is skipped only when the slot symbol equals the row's own Leaf;
    otherwise the pair is emitted.
  - **RHP26-3:** a declaration-only explicit specialization of a std destructor in a shared header is allowed as an add-only opt-in
    under RHP23-2's conditions. Try the plain STLport instantiation first, and apply NF518's guard (the FableWin spelling, and a census
    of the retail call sites).
  - **RHP26-4:** equiv_check's HEAD tree is a per-entry mirror, never a symlink to the repo include tree, so `__FILE__` expands the
    same on both sides. A comparator patch is acceptable only if a planted change in a `__FILE__`-bearing includer still flags.
- **NF520 (2026-11-30; coordinator via the advisor):**
  - **R520-1:** a ctor that needs an override its header lacks waits for the header lane, which adds an add-only opt-in in the MiniMap
    `_HP26_VIRTUALS` form. Read the target override row's own Leaf first; its self may be a stand-in. (QuestInfo 0x0064F659 / 0x00644D0E,
    to HP28.)
  - **R520-2:** a slot respell on a row-local model with no engine header is accepted in these shapes. Each class gets a DEBT line.
    - (i) `virtual` with a pad shrunk to keep the offsets. The layout evidence must show sizeof and every named offset unchanged, with
      the vftable at offset 0.
    - (iii) the R488-2 drop of an unreferenced field.
    - (ii) putting the vfptr in a row-local model of a class that HAS an engine header needs a stated, checkable reason the header
      cannot serve. Without one, the row goes to port_onto_header. (0x00477288 was held.)
  - **R520-3:** unrecorded stand-in callee bindings that landed objects carry go in (R518-2); the re-witness emits them. (Three
    `?Xfer_*@CPersistContext` lines.)
- **The rules digest:** `briefs/RULES_DIGEST.md` (one page) replaces "read the rulings from NF487 to the end" in agent briefs. Keep it
  current when a ruling changes a rule.
- **Recipe rounds:** naming rounds run one mechanical recipe in 50-row batches until the yield drops, from a status file under
  `naming/recipes/` (the first: T1_BINDER_RESPELL.tsv, 1,923 lines over 1,361 targets). Claim lines name the recipe file, not
  addresses.
- **NF521 (2026-11-30; recipe round 1, coordinator via the advisor):** lines 1-50 of T1_BINDER_RESPELL.tsv gave 0 respells (11 held, 40
  not rename-only), so the yield stop fired on the first batch. The pool is mostly ports, not renames.
  - **R521-1:** whether a row is rename-only is decided by the object test, not by the shape of the edit. A stand-in-alias -> real-class
    respell may be tried only when the row already includes the engine header and the header already declares the member. Otherwise
    the declaration goes to the header lane.
  - **R521-2:** T1 is retired as a file-order recipe and kept as a census. The reduced gates are not usable until ten rename-only rows
    have passed the full gates.
  - **R521-3:** a T3 line that records the same respell may be pulled at landing (as nf378 was for HP26). T3 line 404 (nf296) for 0x00646010
    qualifies: its "skipped-held: NF295 entry" hold is long done. Regenerate any recipe pool only after a census, screened for T3-held
    binders and stale lines.
- **HP27 (2026-11-30; coordinator via the advisor):**
  - **RHP27-1:** no port may add references that no landed row defines. The stat-bar DeleteData copies wait for the naming lane to
    respell 0x0043FD40, 0x0043FD80 and 0x004407B0. Apply the folded-address rule on 0x004407B0 first (14 call sites under several
    element spellings).
  - **RHP27-2:** a self-target `??_E` slot that folds to the row's own `??_G` Leaf is skipped, as the row's own self. The remaining
    contradictions go to HOLDS for the naming lane.
  - **RHP27-3:** HP27's 1,842 SLOT_SELF_SAME lines are applied in their own commit after HP27 lands. Before that, the coordinator checks:
    - every symbol equals its target's self in a fresh rec dump;
    - apply_table `--dry`;
    - a tracker run that expects 0 moves;
    - a control on about ten emitters.

    SLOT_OTHER stays unapplied (RHP25-5). Its sandbox figure (2,400 of the 3,551 `??_7`-witness rows derived): agree_pdb 31,996 ->
    30,477, NEW_SPLIT 3,263.
- **NF522 (2026-11-30; coordinator via the advisor):** three T1 rows landed. Over two rounds, T1 has yielded 3 rows.
  - **R522-1:** a header that declares the member only under an opt-in may be used. Defining an existing opt-in is a row-side edit, but
    it is a port under full gates, and the signature is compared to the PDB spelling first (the census matched names only).
  - **R522-2:** calibration rows are counted as they occur, not hunted. The volume is in ports by header (census c), not renames.
  - **R522-3:** 0x0043CB60 takes `??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z` (Ego_r only: one PDB, used as proven).
    The inline empty virtual dtor opt-in goes to the header lane (HP28).
  - **R522-4:** 0x00444F20 `??_GCPlayerGui@@UAEPAXI@Z` goes as an Option S thin row of 0x0043B570 only if that object emits a copy. HP27's
    landed pk output for 0x0043B570 has no 0x00444F20 or 0x0043CB60 line, so it is held (HOLDS).
  - **R522-5:** the CFadeInFadeOutBase ctor duplicate (0x00436560 v 0x0082A460's local inline ctor) is debt, plus an inline-ctor opt-in
    request for the header lane.
  - **R522-6:** a binding that a landed object still emits is rewitnessed, never deleted. Deleting would hide a live spelling (R495-2,
    R518-2). Where the witness is a DIFFER row, the line's note says the target is carried over, not re-derived. The coordinator
    confirms the symbol is undefined in the witness's own HEAD object. The line goes when no landed object emits the spelling.
  - **R522-7:** respelling a declaration already in a row-local model (name, access, qualifiers) with no new member, vfptr or layout
    change is a rename; the model's debt stays. Anything more is port_onto_header (R520-2 ii).
  - **R522-8:** the reduced gates include a census of the old spelling's emitters (NF514's rule). T1's three rows count toward the R521-2
    calibration (3 of 10) only with it.
- **HP28 / NF523 (2026-11-30; coordinator via the advisor):**
  - **RHP28-1:** an undefined symbol that only an unreferenced pick-any copy references (pk `reach n`) is debt, not a RHP27-1 hold.
  - **RHP28-2:** a slot that needs a whole new class branch on a flat generated header (three NUISystem::CHoverable rows, 155 slots) is
    not a header round. It goes to the naming lane as a local-model respell with debt; the flat generated header is the checkable reason
    R520-2 (ii) asks for.
  - **RHP28-3:** a declaration that cannot change in place add-only takes an opt-in, and the default line stays as debt (CTCHaste).
  - **RHP28-4:** a type swap under an opt-in is accepted when:
    - the default branch is HEAD's line verbatim;
    - the size assert holds in both branches;
    - the PDB layout gives the member that type;
    - the type is defined once per TU under rebuild/include.

    Ego_r offsets can differ from retail where Ego_r's STL is larger (CDrawBase 0x2C v 0x28): take the type from Ego_r and the offset
    from retail.
  - **Old-spelling census at landing:** the coordinator censuses every old spelling a hand-back's TABLE_CHANGES drops.
    - HP28's delete of `??0CIntelligentPointer_CThing@@QAE@PAVCThing@@@Z` -> 0x004A96F0 became a rewitness to 0x005C3947, because
      0x005C3947 and 0x004DB3DB still bind it (R522-6).
  - **R523-1:** `??1` / `??_G` binder rows of a class with an engine header go to the header lane, not to a naming-lane respell.
  - **R523-2:** a naming agent's proposed headers land only after the coordinator's includer proof: the closure including
    header-to-header includes, every includer compiled before and after, and a grep for another definition of a new class.
  - **R523-3:** moving a class into a namespace changes defined symbols, so it is a port under full gates.
  - **R523-4:** a batch may land before a header port when the copies it leaves NEQ are NEQ in HEAD too (RHP25-2).
- **HP29 / NF524 (2026-11-30; coordinator via the advisor):**
  - **RHP29-1:** porting a row onto a header that still leaves a pick-any copy in its object lands as is. The duplicate stays as debt
    until the strong definer is ported (0x00436560, HP30).
  - **RHP29-2:** the vptr may replace an opaque `UnknownNN` / dummy field at +0x00 in an opt-in branch when all of these hold:
    - the default branch is HEAD's text;
    - the size and offset asserts hold in both branches;
    - the PDB gives the virtual.
  - **RHP29-3:** asserts are pinned to their HEAD lines when an opt-in shifts them.
  - **A DIFFER row lands by hand** (the lander holds anything not MATCH / RELOCATION_MATCH), when:
    - the grade counts are identical HEAD v new;
    - the object diff is only the intended symbol, its relocations and renumbered compiler labels;
    - the coordinator applies the table lines itself.
  - **R524-1:** pick-any copies a unit gains are decided by pk's reach column, not by objgate. `leafref n, reach n` may land, NOADDR
    included. A gained `reach y` copy must read EQ (give pk its address with `--addrs`) or the row is held. `__fltused` needs no line.
  - **R524-2:** the table keys on (symbol, target). Delete a line unless a landed object still binds that spelling to that target; read
    the candidates' targets with the slot reader.
  - **R524-3:** a namespace move may replace the base's `v00` with a virtual dtor in the same unit (NF522's 0x00BDE860 form: no new
    vfptr, same size and offsets), when:
    - PDB / RTTI shows slot 0 is a virtual destructor;
    - the slot reader reads slot 0 as the namespaced `??_E`;
    - no other table line of the row reads NOT_REPRODUCED.
- **HP30 (2026-11-30; coordinator via the advisor):**
  - **RHP30-1:** a header opt-in a naming agent proposed lands in R523-2's shape, after the coordinator's own includer proof.
  - **RHP30-2:** a row's self-contained HEAD test that copies the old models stays as debt; the lane cannot run tests. Before landing,
    grep: a test that includes its row's source must land with the row.
  - **RHP30-3:** header_lane pairs whose member is declared under any existing opt-in (161), or unconditionally (56), are naming-lane
    work.
    - A base-class macro switches the whole base branch for a TU, so probe one row per macro with VC7.1 before batching the group.
    - HP30's clang screen classifies; the VC7.1 probe decides.
  - **Owner, 2026-11-30, naming first:** HP30's slot went to a second naming agent, NF526. Header items are queued in
    `naming/HEADER_QUEUE.tsv` and run as one header round when the list is worth it.
- **NF525 (2026-11-30; coordinator via the advisor):**
  - **R525-1:** a NEQ pick-any copy of a run row's new self in a landed row the run does not edit is debt (RHP25-2), not a hold, when
    the row's own object and another landed copy read EQ. A hold applies only if the row's own object shows the NEQ. 0x0043CB60 lands,
    and 0x0043B570's `??_G<CPlayerGui>` copy (30 v 31 bytes) is debt; its fix is FABLE_RETAIL_SINGLETON_INLINE_DTOR in 0x0043B570
    (NF527 item 2).
  - **R525-2:** never add a table line that makes a symbol two-target (multi-target 21 must stay 21). 0x004B6AA0 / 0x009A6B70's
    stand-in `??_7CTBaseSingletonNoDefaultAlloc@@6B@` pairs are not added. Those rows port onto the template header instead (NF527).
  - **R525-3:** a port_onto_header pair whose slot symbol binds more than one retail address is screened out as inherited_slot, unless
    a PDB set names the slot symbol at that exact target. The rest route by whether the derived header declares the override: naming
    lane if it does, HEADER_QUEUE if not. Class-mismatch candidates are read by hand, never batched.
  - **Calibration (R521-2):** 0x00647AB4, 0x008DB030 and 0x00991C10 are rename-only rows that passed the full gates with the census.
    The count is now 6 of 10.
  - **Post on a self respell:** land_check's rename-only stage applies to rename-only rows. A row whose defined self changes (a
    full-gate port or respell) fails it by design, so post runs pk, then witness, for such batches.
- **PLAN2 adopted (2026-11-30; coordinator via the advisor):** `naming/plan2/PLAN.md` replaces the old plan's sections 3 to 6.
  Rulings:
  - **RP-1:** a funclet thin row closes as agree_std (kind funclet, on its own SUMMARY line) only when its parent is closed.
  - **RP-2:** the slot-honest count is printed as a lower bound beside the plain one, and RHP25-5 stands.
  - **RP-3:** deferred to phase 7.
  - **RP-4:** a no-hint unverified name is registered after the scripted search and a name screen (placeholders go to P13), with a
    read of a random 30 first.
  - **RP-5:** deferred to phase 6.
  - **RP-6:** near-PDB unverified addresses join the queue.
  - **RP-7:** the `CF` header split between the two naming agents starts in phase 2.
  - **RP-8:** a derived `??_G` folded onto its base is a fold_list line after the five-pair sample, and each name must be in a PDB set.
  - **RP-9:** no local-model respell for the NUISystem emitters; it is a HEADER_QUEUE item.
- **NF526 (2026-11-30; coordinator via the advisor):**
  - **NF526-1:** for a class whose only constructor is out of line, the `??_G` harness may use the implicit copy constructor
    (`new T(*p)` in the anonymous namespace) only if:
    - the leaf stays raw-equal;
    - every gained copy reads `leafref n` / `reach n` or EQ (R524-1);
    - the definer link adds 0;
    - the harness never defines a constructor the header only declares.

    Probe one row first. Otherwise the row waits for its constructor row's port (PLAN2 P7).
  - **NF526-2:** a test that no longer links must change with its row (RHP30-2), in the test form of HP29's landed harness rows. A
    self-contained test that no longer touches its row is a DEBT line.
  - **NF526-3:** a slot pair whose target's self is a stand-in is not added (RHP25-5). It lands with that target's respell
    (0x004784E4 is NF528's first row).
  - **Measured:** P1's "yes" pairs gated 5 of 41, against PLAN2's estimate of about 38. Of the 41: 14 abstract on the screen config,
    15 with no vftable emission (out-of-line ctor), 3 with a differing leaf, 3 held, 1 false pair. Screen yields must be measured
    with VC7.1 before they are priced.
- **NF527 (2026-11-30; coordinator via the advisor):**
  - **R527-1:** the slot reader's other-spelling pairs at stand-in targets outside the run are not added (RHP25-5, NF526-3). Each
    lands with its own target's port, routed by what the target needs: a header member to HEADER_QUEUE, a callee respell to the next
    naming brief.
  - **R527-2:** an anonymous-namespace hash line left unreproduced by a row's edit stays as is, with no table change, when the
    coordinator's control on HEAD's object gives the same GONE set and post reproduces every other line the row witnesses.
  - **R527-3:** R525-3's exception ("a PDB set names the slot symbol at that exact target") can never fire, because the PDB name sets
    carry build addresses, not retail ones. The test is RTTI instead: a target is a candidate when a retail vftable whose RTTI class is
    the slot symbol's class points at it, and it is the only target of that symbol that passes. It applies to NF527's 14
    same_class_multi_address targets, with survivors read by hand.
  - **pk's `# leaf` line is not a byte check** (0x0040FBA0: pk OK, vland DIFFER 37v37). A probe passes on the vland grade.
  - **Carried twice, so first in the next naming brief:** NF527 item 3 (the 8 `??_E` rows, 0x0069B790, 0x008571A0, the namespace
    rows 0x0056E3E0 / 0x0069DF50 / 0x007650D0), plus 0x00B1DB00 (CPSCDecalRenderer::Update, two PDB sets).
- **Owner, 2026-11-30 (restated):** "i thought we agreed we were doing 2 naming agents not one naming one header". Both slots run
  naming agents. Header items wait in `naming/HEADER_QUEUE.tsv`, and a header round runs only when the owner asks for one. HP31 ran and
  is landing; HP32 was stopped at its start, holding no locks, and NF529 (naming) took the slot. PLAN2's schedule line "a header round
  every 6 to 8 naming rounds" is overridden.
- **HP31 (2026-11-30; coordinator via the advisor):**
  - **HP31-1:** a row may land with HEAD's own NEQ stand-in copy as debt when nothing the leaf references or reaches changed except the
    self's name, and that copy's bytes and relocations are identical HEAD v new. A swapped pick-any helper reading `leafref n, reach n`
    passes (R524-1), as does a COMDAT reorder. The pk stage stops on it by design; witness runs by hand.
  - **HP31-2:** a port whose callee spelling is already in the table, bound by another landed row, may land while the callee's own
    self is still a stand-in. No line is added, and the callee's respell goes to the next naming agent (0x00730C00 `Open`, NF529).
- **NF528 (2026-11-30; coordinator via the advisor):**
  - **NF528-1:** NF526-1's four conditions are tests on each row's own object, so they apply per row, not per family. 0x00A0A920 lands.
  - **NF528-2:** the implicit copy-ctor `??_G` harness is accepted for the 13 classes. Run 1's duplicate is still a finding: `delete new
    T` defined `??0T` because, on that config, the header gives the class an inline or implicit default ctor where the landed row has
    it out of line. It is queued in HEADER_QUEUE (the CBossDef pattern); the harness sidesteps it but does not fix it.
  - **NF528-3:** the 71 other-spelling slot pairs are not added (R527-1). They are NF530's pool: self respells of the targets.
  - **Measured:** P1's opt-in pool gave 15 rows from 161 pairs, against PLAN2's 64 to 129, and the pool is exhausted. The misses: 69
    header-lane, 47 waiting on ctor ports (P7), 4 leaf differs, 2 pk holds, 5 timeouts.
- **Owner, 2026-11-30:** "once naming only work is done, do the rest". Both slots run naming-only work (no header edits) until those
  pools are exhausted. A pool counts as exhausted when an agent's screen finds no candidate, or a full batch ports fewer than 15 rows.
  Then the rest follows, in this order:
  1. header rounds from `naming/HEADER_QUEUE.tsv`, largest unblock first;
  2. ctor ports (PLAN2 P7), which the copy-harness rows wait on;
  3. the remaining PLAN2 packages.
- **NF530 (2026-11-30; coordinator via the advisor):**
  - **NF530-1:** a callee respelled to a non-PDB template spelling lands only if the new object defines that copy and pk reads it EQ at
    the target. 0x00458C66's `_Rb_tree` dtor copy reads EQ (23 bytes) at 0x00451763, so I3 lands. 0x00451763 keeps 3 spellings.
  - **NF530-2:** an explicit "not yours" list beats the overlap tie-break.
  - **NF530-3:** the T3-held targets of a screen go first in the next brief. A line is pulled and closed only when the respell answers
    its own text (R504-3).
  - **NF530-4:** no sidecar line, unless a hash-keyed list already names the row.
  - **NF530-5:** a layout DIFF only in member names and types is the port itself. R484-1 guards size and offsets.
  - **NF530-6:** a copy harness whose gained copy ctor collides with a landed strong ctor is held (the link must add 0). The landed
    ctor rows go to HEADER_QUEUE.
  - **NF530-7:** a symbol entering the table must be in a PDB set, std-scoped, or registered with its basis. 0x009B2130 / 0x009B20D0's
    `CVectorMap<...>::LowerBound` spellings are registered (best-evidence: template instance, pk EQ).
  - **Finding:** the tracker's `is_std` treats any spelling containing `@std@@` as std, including one where std appears only in a
    template argument (`?LowerBound@?$CVectorMap@...@std@@...`). agree_std is overcounted by an unmeasured amount. A registered line
    wins over that test (the registry is read first).
- **NF529 (2026-11-30; coordinator via the advisor):**
  - **NF529-1:** no two-target (R525-2), and `~set` is never picked by preference. One image cannot hold one pick-any symbol at two
    addresses, so 0x0052E050 and 0x0052E1E0 are two symbols. Check whether the two copies differ in relocation targets: a difference names
    the instantiation. 0x0052E2F0 lands only when its new object defines the copy, pk reads it EQ at 0x0052E1E0 (NF530-1), and the
    spelling is not the one bound to 0x0052E050. Held until then.
  - **NF529-2:** the 7 other-spelling slot pairs of I1 are not added (R527-1). They go to NF532 with F529-7: 0x0056E2F0 UAE -> MAE and the
    five CGenericVar `Init` rows 0x009EA190-0x009EA210.
  - **NF529-3:** 0x00AA7440, 0x00B38870 and 0x00BA92B0 stay held until a fold line exists. Without one, the second spelling turns an
    agree_pdb address into a split. They are P3 fold proofs under RP-8 (both names in a PDB set; the destructor bodies byte- and
    relocation-equal) and start NF532's five-pair sample.
  - **Shared-header check at landing:** 0x007650D0 (`??_GCTrack@NShape@@`) was pulled from I1. Its base `NShape::CShape` is defined in
    `engine/NShape_CClosedShapeBase.h`, so a row-local CShape model breaks the shared-header rule; the row goes to NF532 to port onto the
    header. The two NCameraModes rows stay: no header defines their direct base `NCameraModes::CCameraPointModeBase`.
  - **Measured:** the `??_E` / `??_G` destructor pool gave 15 rows from 93, and it is exhausted. Most misses wait on ctor ports (P7: 37
    rows) or a header declaration. 0x00730C00 was not a naming-only row: it needs CTCDoor's `PlaySoundW` declaration (F529-4).
- **NF531 (2026-11-30; coordinator via the advisor):**
  - **NF531-1:** NF303 Q2 stands (a `.drectve` change is T3 work, never a rename), and this narrows it. A full-gate port may gain a
    compiler-emitted `/alternatename` line when:
    - the declaration is already in the shared header;
    - nothing in the table or `rebuild/src` defines or binds the line's right-hand side;
    - no `drectve unit` T3 line names the callee.
    0x00478827 (I1b) qualifies: its right-hand side is `?Transfer@CPersistContext@@QAEXAAW4EHeroAbility@@@Z`. The landed 0x00469AB3
    carries the same line from land1011by; that is a byte precedent, not a ruling.
  - **NF531-2:** a row-local view truncated short of the header class becomes that class (the port itself) when:
    - the header's size is asserted or retail-proven;
    - no touched member changes offset;
    - no row depends on `sizeof` (new, copy, arrays).
    P6a's 12 -> 16 bytes qualifies: `CScriptGameResourceObjectScriptedThingBase.h` asserts 0x10, and +0x08 is equal.
  - **NF531-3:** 0x009F2EC0 / 0x009F2F10 stay held. An EQ pick-any copy does not remove a duplicate definition (NF530-6). Open question
    (HEADER_QUEUE): can the landed 0x009F2E20 itself emit the header's inline Uninitialise and read EQ? If it can, the three rows are one
    naming unit that links with 0 added; if not, a declare-only opt-in.
  - **Measured:** the P4 `_Methods` shape is dead as a rename (0 of 16 compiled without the class's retail opt-in); those rows go to P5a.
    P6 slot forwarders on a family whose landed siblings are on the header gave 9 of 9 (P6a). Name gate: 0x009F9DE0 keeps a LOCAL_CLASS
    (IDirect3DTexture9) HEAD also had, FAIL(3) -> FAIL(1), "no worse" (R489-2); DEBT.
- **NF532 (2026-11-30; coordinator via the advisor):**
  - **NF532-1:** the row-carried inline `~CShape` on 0x00764F70 passes RHP5-9: the census emitters 0x00765080 / 0x00765370 define the same
    symbol, and pk with `--addrs` reads both EQ (43 v 43) at 0x00764F70. It is still held with 0x007650D0 (NF532-4).
  - **NF532-2:** not needed.
  - **NF532-4 (coordinator; the advisor timed out):** unit 00764f70 (0x00764F70 + 0x007650D0) is held. 0x007650D0's `new CTrack` harness
    gains a 40-byte pick-any `??0CTrack@NShape@@QAE@AAVCTCShapeManager@@ABV?$vector@VC3DVector@@...@Z`. The table binds that spelling to
    0x00761F40 (retail 208 bytes) through binder 0x007624E0, which only declares the ctor, and the landed 0x00761F40 defines another
    spelling. So the harness copy would become that symbol's only definer and the binder's call would link to the wrong body. pk lists it
    `leafref n, reach n`, which R524-1 passes, because reach counts only from the row's own leaf. A gained copy that is the sole definer of
    a symbol another landed row binds is a hold whatever its reach. The first landing run was reverted before commit and the unit went to
    NF534 (a harness that does not define the ctor). 0x00764F70 stays with it: the stand-in line it replaces is witnessed by 0x007650D0.
  - **NF532-3:** 0x0056E2F0 is held under RHP5-9 / RHP18-1. NF529's landed 0x0056E3E0 / 0x0069DF50 emit a pick-any
    `??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z` of 30 bytes against retail's 49, and the respell would make that name the self, so
    a link could pick either body. R525-1 covers copies of a name the run does not touch, not a name the run makes a self. The unit
    (0x0056E2F0 + the two NF529 rows) is NF534's item 0.
  - **Measured:** P3 fold proofs gave 0 of 5 and leave the naming lane. The three NF529-3 rows are header items (F532-11: the derived
    dtor must be implicit), and the two G2 rows are respells to their own class's FinishAction (F532-10). The CCreatureAction / CCombatAction
    ctor family gave 3 of 53 (P7 shape).
- **NF533 (2026-11-30; coordinator via the advisor):**
  - **NF533-1 and NF533-4 share one test: what the class's engine header declares.** A row-local respell of access or a parameter type
    lands when no header declares the member, or when the header's declaration mangles to the new self. It holds when the header declares
    the old access or type (header-lane work).
    - NF533-1: `engine/CPlayer.h` declares the nine mode handlers `private:` with `EPlayerMode`, so C1 lands. NAME_FIXES land1123nf286's
      "T3" label is not a bar for rows that took the full gates; it names only the held 0x00633BF0 / 0x00633CB0.
    - NF533-4: `engine/CMemoryAllocator.h` declares `~CMemoryAllocator()` protected, so 0x009F2310 lands. Census: the table has no line
      for the old `QAE` spelling (0x009F2B20 binds `IAE`). The only other public declaration, in 0x00A02610's local model, is never
      called.
  - **NF533-2:** yes, under R489-3; no new ruling. The 16 no-header filter retypes (`T*` -> `const T&`) land per row when the new self
    string-equals a PDB name, the body never null-tests, reassigns or indexes the parameter, and the census covers every landed row that
    models the filter locally. One DEBT line. They are NF535's item 1.
  - **NF533-3:** C2's layout DIFFs land: 0x00A66B60's view grows to CMouse's asserted 0x3414 bytes (NF531-2, no `sizeof` use); the rest
    are names and types only (NF530-5).
  - **land_check `stage_pk` (NF532-4 made mechanical):** a gained copy that reads NEQ at a table address is a finding, not a note.
- **NF534 (2026-11-30; coordinator via the advisor):**
  - **NF534-1:** 0x0056E2D0 drops its `#pragma optimize("s",on)`. This is RHP5-9 / R491-6 (port the NEQ emitters first), so no new
    ruling.
    - With the pragma, its file emitted a third 28-byte NEQ copy of `??_GCCameraPointModeBase@NCameraModes@@MAEPAXI@Z`. Without it, the
      leaf is still byte-equal (28 bytes) and the file emits the 49-byte copy that reads EQ at 0x0056E2F0: retail compiled 0x0056E2F0 in
      the destructor's own TU.
    - Leaving the 28-byte copy as R525-1 debt was not available (NF532-3).
    - No reason for the pragma was recorded (GOTCHAS, batch READMEs).
    - The census of the 14 other landed rows that model CCameraPointModeBase (pk `--addrs`) found no other emitter of the MAE
      `??_G` / `??_E`.
  - **The camera case, root cause:** a size-optimisation pragma on the destructor row made its copy call the destructor instead of
    inlining it.
  - **The NF532-4 fix:** 0x007650D0's harness only destroys (a qualified `p->X::~X()` in an anonymous namespace), so no ctor copy is
    emitted. The two NF529 rows use the same helper, which also removes HEAD's two strong `MakeOne` duplicates.
- **NF535 (2026-11-30; coordinator via the advisor):**
  - **NF535-1:** E2 lands under RHP5-9's EQ branch (RHP1-3), in NF532-1's form: 0x00633BE0 and 0x00A5C5C0 define their self inline in the
    row plus an anonymous-namespace `inline_depth(0)` use, so each owner emits its self pick-any. 0x009F2E20 uses CSurface.h's existing
    PASS26 inline body.
    - Checks: every landed definer of each name reads EQ at the owner (0x00A5C570's SetCapacity copy EQ, 19 bytes); no other row sets
      PASS26; only the thin 0x009F2E70 includes an owner's file; the pragma sits after the includes in all three.
    - DEBT: the two row-carried bodies. That retail compiled GetCurrentMode / SetCapacity inline is unproven. F535-4 (header inline
      bodies) is queued.
  - **NF535-2:** no hand line for 0x0050EF30's GetBoundingInfo stand-in (as NF529-3); it goes with that row's own port (NF537 item 2).
  - **NF535-3:** moving 0x006AF180 / 0x006AF280's event class onto `engine/CMessageEvent.h`, with Ego_r's member names, lands: it is the
    shared-header rule, and NF530-5 covers the layout.
  - **NF535-4:** 0x00830320 lands with its unit 006a7430 (R499-2: the callee check failed 0x006A7430 without it).
  - **NF535-5:** Ego_r's layout decides a row-local member's type. CTCRandomAppearanceMorph has `ulong Seed` at +0x18, so 0x00728460's
    `void*` -> `unsigned long` lands. The engine header declares Seed but not SetAppearanceSeed; the declaration is queued so the row can
    move onto the header.
  - **F535-3:** the three filter classes in shared group headers are declared there with the PDB spellings, so NF533-1's test passes for
    those rows.
- **NF536 (2026-11-30; coordinator via the advisor):**
  - **NF536-1: no.** R1 (0x00761F40 with slot 0 as the virtual dtor) holds: its object gains a 30-byte pick-any `??_GCShape` that reads
    NEQ at 0x00764FC0 (63 bytes), and the NF532-4 rule fails it. How retail compiled the base dtor decides:
    - **Inline in retail** (`~CShape`: three copies, no Ego_r out-of-line `??1`): the ctor's TU inlined it, so R1 is redone in NF532-1's
      form (row-carried inline `~CShape`) by NF538.
    - **Out of line in another TU** (0x0056E2D0 for the camera ctors 0x0056E330 / 0x0069DF80): the calling copy is real and retail's
      linker discarded it, so no model change removes it. They stay held. Every such ctor port in P7 hits this. It needs a design item
      before P7: owner-first resolution in the definer link, with a registry line per copy.
  - **NF536-2: yes.** The CEnginePrimitiveManager ctors' slot pairs to the folded stand-in targets 0x00B38810 / 0x00B38820 stay out of the
    table (R527-1, RHP25-5). Apply the destructor test before probing that family.
  - **NF536-3:** three to four spellings at an already-split address is not a new split (NF529-3 concerned an agree_pdb address), but it
    lands only when a landed object defines the new spelling and pk reads it EQ there (NF530-1). Nothing defines the CDraw ctors'
    `?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@...` (0x00657037's self is the global,
    allocator-less spelling). So 0x0064E1E4 / 0x0064E24F hold for 0x00657037's own respell, in one unit (HP28's unit correction).
  - **NF536-4:** 0x00B2AE60 + 0x00B2B9B0 is one unit (NF538 item 2): pk the owner's copy, R491-6 if NEQ, else demote it or NF535-1's form.
  - **At landing:** 0x00950A30 holds. R489-3: an enum comes from its engine header or holds, and the row models `EDragonState` locally,
    although `engine/CAIStateGroup_JackDragon.h` defines it.
- **NF537 (2026-11-30; coordinator via the advisor):**
  - **NF537-1: hold, not blocking.** 0x00809210's PDB name `??RCThingFilter_ShotFiredByThing@?A0x<hash>@@QBE_NABVCThing@@@Z` exists and is
    table-bound, so neither a descriptive name nor an invented named namespace may replace it. Design item (HEADER_QUEUE): measure what
    cl 13.10.3077 hashes into `?A0x` by compiling a two-line TU at two paths, two basenames and two contents. If the hash follows the
    path alone, it is a build-layout question, not a row.
  - **NF537-2: no.** Header changes are add-only; removing the two inline `operator()` bodies of `engine/CThingNoiseFilters.h` goes to the
    header lane as an opt-in (F537-1), even with one includer (HP29's tempbuf header had one and still took an opt-in).
  - **NF537-3: yes.** 0x0050EF30 lands in NF535-1's row-carried pick-any form with its four emitters as one unit: all ten emitters read EQ at
    0x0050EF30 after G2, and a strong owner adds exactly the self as a duplicate (G2 control 2).
- **NF538 (2026-11-30; coordinator via the advisor):**
  - **NF538-1: accepted, on two checks.** NF536-4's demote form applies to a strong same-TU copy too (a strong duplicate forces the unit):
    the owner's object (graded with its catalog flags, `/GS` for 0x00AA8830) differs from HEAD only by that symbol going from defined to
    undefined, and no T3 line's reason is the removed body (T3 317 concerns 0x00A98AF0's ReadFromFile: pull and restore).
  - **NF538-2: R1 lands.** NF532-3's test: R1 neither makes `??_GCShape@NShape@@UAEPAXI@Z` a self nor edits 0x007634E0, whose NEQ copy is
    HEAD debt (DEBT line; F538-1 goes to the next agent below `CF`).
  - **NF538-3: F3 lands.** `engine/NPlayerGui_CStatBar.h` declares `ClearPrimitiveHandles`, so the respell of 0x0065431D's row-local slot 1
    is the header's spelling. T3 795 is pulled and restored; HEADER_QUEUE 72 (F536-7) stays queued, with a note.
  - **0x00B59C70 lands under HP31-1:** the leaf-referenced NEQ InsertGrow copy is HEAD's own and identical HEAD v new; the pk stop is checked
    by hand, as in HP31's tc_overrides landing. The same rule decides 0x0055EF00 (NF537 held it under R502-2): it goes to the next agent at
    `CF` and above, to hand back if its copy passes HP31-1.
  - **Disk-full gates:** both agents ran gates while the disk was at 0 MB, and a census compile that failed to write reads as "no definer".
    The coordinator re-runs the censuses behind a table change or a new pick-any self before landing.
- **NF540 (2026-11-30; coordinator via the advisor):**
  - **NF540-1 / NF540-6: deferred with U2.** If 0x00657037's leaf stays raw-equal without `optimize("y", off)`, drop it (NF419 /
    NF534-1); otherwise the trailing `optimize("y", on)` restore has 48 landed precedents. U2's 5-byte `??1` jmp thunk (NEQ at the
    fold address 0x00A01C10, leafref n / reach n) is debt, not an NF532-4 hold: fifteen landed objects already define the identical
    copy, so U2 does not make it a sole definer.
  - **NF540-2: U2 holds.** NF536-3 applies as written: the respelled two-argument STLport `resize` callee at the folded 0x00656F6D lands
    only when a landed object defines that spelling and pk reads it EQ there; U2's object only declares it. Route (NF541): make
    0x00657037's object define it from the STLport header and pk it at 0x00656F6D. HOLDS line 150 stays open.
  - **NF540-3: accepted.** A strong same-TU owner copy whose demotion moves the owner's leaf (0x005502E0: 1300 v 1288) takes NF535-1 /
    NF537-3's pick-any form, with the owner's body `__declspec(noinline) inline`: landed practice in six rows (0x00E158F0's
    `CTimer` ctor has the same shape). The failed demote is the evidence that retail's TU saw the body. The owner object may change
    only from strong to pick-any for that symbol. 0x0064E978 keeps the same ctor out of line with plain `inline`, so NF541 probes that
    form for 0x005502E0.
  - **NF540-4: refused.** Growing 0x00BB6B50's row-local CEngineWeatherRenderer beyond a rename while `engine/CEngineWeatherRenderer.h`
    exists is header-lane work (R522-7, NF537-2). The 0x00B50C80 unit is pulled; 0x00BB6B50's own respell on HEAD's body goes to NF541
    with the enum from an engine header (R489-3). HOLDS line 157 stays open.
  - **NF540-5: accepted by NF533-1's header test.** `engine/CAIStateGroup_EnemyCreatureBase.h` declares `Initialise` virtual in the PDB
    spelling and the HoverHornetQueen header does not declare it, so `virtual` on the row-local declarations is a qualifier respell;
    layout SAME.
- **NF539 (2026-11-30; coordinator via the advisor):**
  - **NF539-1: the elimination test.** Ego_r object order and size is a layout predictor: one source, which keeps a descriptive line.
    What the body does is judgment. The independent second source for a registered self respelled to a PDB name is elimination: within
    the class, exactly one unbound PDB name with that signature and exactly one address with that signature that lacks a proven name.
    Rows that pass land with their descriptive REMOVE line; the others are pulled. (b) A PDB field name the member names, whose offset a
    landed agree_pdb accessor pins, is retail-side evidence (0x00802650 lands). Where the field only shows what the body does
    (0x0077F7E0, 0x006C59A0), the elimination test decides.
  - **NF539-2: confirmed** (NF537-3, NF540-3): all three copies must read EQ at 0x006238A0 in the landing's own pk.
  - **NF539-3: confirmed** for 0x00548590 (header-emitted pick-any copy, EQ). 0x005485D0 stays strong; the latent strong + pick-any
    duplicate with `engine/CUserProfileManager.h` joins F539-6 in the header queue.
  - **NF539-4:** (a) the stale GetPlayer line is deleted only on the coordinator's own token census of every source that declares
    `GetPlayer` on CPlayerManager. (b) T3 1028 closes if HEAD's 0x00449CB0 object binds the `AAVCPlayer` form.
- **NF542 (2026-11-30; coordinator via the advisor):**
  - **NF542-1: the working reading stands.** A screen pool excludes the rows earlier agents probed, held or gave a verdict on, not every
    address their screen listings name. NF542's planted control (174 of 176 header-new passes flip under a self / target swap) shows the
    text header test discriminates. S4 is in scope.
  - **NF542-2: a call target read in the PDB builds (Ego_r.exe, FableWin.exe) is the listed call-target kind**, per unit, when the
    retail caller is itself proven (agree_pdb) and the call sits at the same point in a matching callee sequence. 0x00449CB0 is
    `?UpgradePlayerToMainPlayer@CPlayerManager@@QAEXJ@Z` (CTCCoopSpirit::SwapToHero's call; the body calls Kill and
    GetPControlledCreature twice, as Ego_r's Upgrade does), not NF539's SwapInPlayerToMainPlayer. (Withdrawn by NF543-1: 0x00449B40 is
    RemovePlayerCharacter, so SwapInPlayerToMainPlayer has no retail candidate; the elimination test never licensed naming a leftover address.)
  - **NF542-3: accepted under NF540-3**, on three checks: each owner object differs from HEAD only by the ctor going from strong to pick-any
    and the anonymous placement-new helper; no gained `??_G` / `??1` / `??_7` reads NEQ at a table address (else NF536-1: pull); and no
    owner's `// Leaf:` is the same ctor spelling as its partner's new self (one name, one address).
  - **F539-5's three rows** (0x00A64C10, 0x007BA4F0, 0x0099BDB0) were left unprobed by three agents: HOLDS, no longer re-issued.
- **NF541 (2026-11-30; coordinator via the advisor):**
  - **NF541-1: no; U3 lands in form G.** NF536-3 governs spellings that enter the binding table. A callee of a non-leaf pick-any copy
    (here `_M_fill_insert`, called by the two-argument `resize` copy) enters none. Checks: no `_M_fill_insert` line in TABLE_CHANGES or the
    derived adds, and the landing's own pk reads the two-argument `resize` EQ at 0x00656F6D and `??_G` EQ at 0x006548A5. The `??1` thunk at
    0x00A01C10 is NF540-6's debt (compared with 0x00645F8D's copy).
  - **NF541-2: decided per row by the HP31-1 objdump compare** on the lander's objects (selfs from `self_symbols.tsv`): identical, or only
    swapped `leafref n / reach n` helpers, lands.
  - **NF541-3: the units stay.** Each unrecorded relocation pair is classified: a symbol equal to its target's self, with multi-target
    unchanged, is added under R495-2 (as NF538 P4 and NF540 W3); another spelling stays unapplied (RHP25-5) with a DEBT line.
  - **T3 reading:** land_check's own `t3_mentions()` (columns 2 and 3, where column 3 can be reason text); a hit the unit does not
    answer is pulled and restored (R505-1).
  - **The below-`CF` half is not exhausted:** NF541's header-tested screen ported 21 of 23, so the owner's test (no candidates, or a batch
    under 15) is not met. The 40-row screen line in NF541 / NF542's briefs is withdrawn; the stop rule is the owner's.
- **NF543 (2026-11-30; coordinator via the advisor):**
  - **NF543-1: confirmed.** 0x00449B40 is `?RemovePlayerCharacter@CPlayerManager@@QAEXJ@Z`: the table binds it from the agree_pdb caller
    0x0087C580, whose Ego_r / FableWin twins call RemovePlayerCharacter at the same point, and the body (GetPlayer, then UninitCharacter)
    matches Ego_r's. The SwapInPlayerToMainPlayer candidate is withdrawn: an unbound PDB name need not have a retail body (F543-3), and
    NF539-1's elimination test never names a leftover address. 0x00449CB0's Upgrade stands (Ego_r's Upgrade, like Swap, calls
    SwitchPlayerCharactersWith; only Upgrade calls Kill and GetPControlledCreature). R3 holds for F543-2 (header declarations).
  - **NF543-2: lands (NF535-5).** 0x00A762F0's row-local +0x10 / +0x14 become float, as `engine/CNavQuadTree.h` declares MapWidth /
    MapHeight; same size and offset.
  - **NF543-3: accepted.** HEAD's owner 0x007AAC50 already emits FinishMove pick-any, EQ at 0x007AA840 (coordinator's pk `--addrs` on HEAD's
    object), so the row's pick-any form adds no strong copy. The name_gate swap (self FAIL for a TU-local helper class's LOCAL_CLASS FAIL)
    is like for like.
  - **NF537-1 progress:** NF543's same-path, two-content compile shows the `?A0x` hash does not follow the content. Two compiles remain:
    the same file in two directories, and two basenames in one directory.
- **NF544 (2026-11-30; coordinator):**
  - **NF544-1: lands (NF535-5, as NF543-2).** E1's row-local CActionEventBase fields +0x0C / +0x10 become `CThingCreatureBase*` /
    `CGameCameraManager*`, which is what `engine/NCreatureActionEvents.h` declares (PThing, PCameraManager); no member added or moved,
    no vfptr or sizeof change. A row-local retype that agrees with the engine header is a respell; one that disagrees is header-lane work.
- **NF545 / NF546 (2026-11-30; coordinator via the advisor):**
  - **NF545-2: RHP29-1 governs.** 0x00744950 lands. Its EQ pick-any `GetTimeBasedVisibilityMultiplier` copy gives the definer link one more
    LNK line against the strong 0x00744580, but adds 0 duplicates by symbol: HEAD's 0x007448F0 already carries the same symbol's line
    (`batches/C1/evidence/link/unit.txt`).
    - The test is the added-by-symbol count against HEAD, not the line count. NF530-6 / NF531-3 hold a row only when its link adds a
      symbol HEAD's link lacks.
    - The extra line is DEBT. The likely fix is a unit of 0x00744580 with its two inlining rows: retail has one strong body that the
      same translation unit inlines later.
  - **NF545-1: 0x009BA170 is held this round.** The caller clause of F543-5 is waived: retail has no reference to 0x009BA170 (NF545's
    E8 / E9 and absolute-word scan), so it cannot have call-target evidence. The second source is not waived.
    - The coordinator's elimination test over the NF544 post dump passes. In CStringParser,
      `?ReadAsStringUntilWholeString@CStringParser@@QAE_NABVCCharString@@AAVCParsedItem@@@Z` is the only unbound PDB name of that
      signature, and 0x009BA170 is the only unproven CStringParser address of that shape.
    - The name is therefore proven (Ego_r order + elimination, NF539-1) and takes no descriptive line.
    - Two caveats are recorded. The match is by shape, because the current spelling (PAV / PAV, in no PDB set) is not the PDB
      signature. A name-keyed census misses unattributed addresses, so the next agent lists the dump's entries between 0x009B9530 and
      0x009BA900 that carry no CStringParser name before it ports.
    - It is a self-change, full-gate row with a catalog relabel (NF547 item 2).
  - **0x00581DDB (F543-4): the hold is right.** Its respell makes a 63-byte pick-any copy that reads NEQ against 0x00581E33's 60-byte
    strong body, and the link adds a duplicate HEAD's lacks (RHP25-2 / R523-4). Route: unit or header work.
  - **C3 0x005E9B70 lands under NF531-1 and NF531-2.** The coordinator checked these from the objects:
    - its new `/alternatename` line's right-hand side, `?GetSubDef@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z`,
      is in no table line, no self line and no `rebuild/src` file;
    - the member template is declared in `engine/CDefClassBase.h`;
    - no "drectve unit" T3 line names it;
    - `engine/CTCTavernGame.h` asserts sizeof 0xF0;
    - the row has no `sizeof`, `new` or copy dependence.
    land_check has no `.drectve` stage, so the agent's plain gate is not a landing stop.
  - **NF546-1: the 46 own-vftable slot pairs land as R495-2 / NF541-3 adds.**
    - 43 have the symbol equal to the target's `self_symbols` line.
    - The other three targets are landed rows whose `self_symbols` line is missing: 0x008B8CB0, 0x008CDD40 and 0x008F2FB0, with
      `// Leaf:` lines equal to the symbols. Each passes R495-2's original evidence:
      - `rtti-vtables-full.tsv` gives the target at that vftable slot;
      - the symbol is in Ego_r and FableWin;
      - the table binds no other spelling to that address.
    - The missing self lines are a separate repair (FOLLOWUP).
    - The 13 pairs that sit only in a base vftable and the 6 `??_E` pairs are not added; they are DEBT.
- **NF547 / NF548 (2026-11-30; coordinator via the advisor):**
  - **NF547-2: accepted; U1 lands.** NF540-3's test is the owner's leaf staying raw-equal while its object changes only strong ->
    pick-any for those symbols. The owner's qualifier follows the bytes:
    - `__declspec(noinline) inline` where retail called the body out of line;
    - plain `inline` where retail inlined it. 0x00744ED0 OnCreate stays 157 bytes raw-equal.
    The landing's own pk reads both copies EQ at 0x00744500 / 0x00744540 (NF539-2).
  - **NF547-1: held this round; routed as an Option S unit.** One retail .obj slice is one TU (GOTCHAS 528 / 529).
    - The owner 0x00A02DF0 PartialDefragment holds all four bodies strong, in retail address order, on `engine/CHandleBasedMemoryPool.h`.
    - The three addresses become thin rows.
    - To land, it must show the owner's leaf raw-equal, each body EQ at its own address, and a link that adds 0.
    - "PartialDefragment unchanged, rows thin" is refused: no object would define the thin rows' PDB selves.
    - If no owner form is raw-equal, it becomes a design item beside P7's.
  - **NF548:** no ruling needed.
    - F1 (F544-13) is one unit per class: each definer with its vftable emitters.
    - Its Option S thin includers 0x00AAB6E0 / 0x00AC1E90 change only through the include. The coordinator regrades them by hand
      before the commit (vland, pk `--leaf` against HEAD's, slot witness), since land_check covers only `rows.txt`.
- **NF550 / NF549 (2026-11-30; coordinator via the advisor):**
  - **NF550-1: accepted under NF543-3.** 0x00993E50 lands in the pick-any form. The coordinator's own pk `--addrs` on HEAD's 0x00996BE0
    object reads its WriteUBYTE copy EQ at 0x00993E50 (15 / 15). The compiled census shows no other definer (NF532-3), and the link adds 0
    by symbol (the strong form added 1).
    - DEBT: retail's shape is a strong self. The row goes strong when 0x00996BE0 moves onto `engine/CDataOutputStream.h`.
  - **The below-`CF` screen is exhausted**, not the half: NF550 ported 8 rows. Correction (advisor, same day): the 30 F548-1 rows nobody
    gave a verdict are unissued naming work and go to NF552.
    - F548-1's family: 19 of 49 looked at; the 33 without a verdict are NF552's pool.
    - F544-1..6 / 8..11 went unprobed through three agents. They go to HOLDS and are not re-issued (the F539-5 precedent).
    - F544-7 (the CDraw ctors) is HEADER_QUEUE F550-10.
  - **NF549-1: 0x00A02C00 stays held.** It is the shape of 0x009FC4F0 (R499-2): its four callee pairs are PDB CHeader spellings whose
    targets keep stand-in selves, and the hand-back's own tracker run shows that landing it moves four other addresses. Route: F549-1
    (the DEFRAG branch declares InsertFreeArea / ResizeArea / RemoveFreeArea), then one unit with the four callees.
  - **NF549-2: accepted; 0x009F2F60 lands strong.** It is the name's own address, so a strong self is retail's shape, and the link adds 0
    by symbol (NF545-2). The coordinator's `llvm-nm` on HEAD's 0x009F3390 object shows it still *defines* the old self, so no object is
    left with an unresolved reference. The two TU-mate strong definers (F549-3) and 0x009F3390's old self (F549-4) are debt, issued to NF552.
  - **Agent briefs from NF551 on** drop the count: every pool row gets a verdict in VERDICTS.tsv, and the coordinator applies the
    owner's under-15 test. NF547, NF548 and NF549 each handed back exactly 15 rows with rows left unprobed.
- **NF552 (2026-11-30; coordinator via the advisor):** no ruling needed. **Below `CF`, naming is exhausted as of NF552**: 14 rows ported
  and all 33 pool rows have a verdict. The 21 no_time rows are 16 `??0` / `??1` rows (R523-1, the base-dtor design item; not naming-only)
  and 5 method rows, which go to NF553 with NF551's no_time rows.
- **NF551 / NF553 / NF554 (2026-11-30; coordinator via the advisor):** no ruling needed for NF551 (0x004887C0 under HP31-1: hp31cmp
  IDENTICAL; 0x00681500 pick-any under NF550-1).
  - **Correction: below `CF` is NOT exhausted.** NF550 and NF552 were only issued the 49-row F548-1 family. NF548's screen
    (`pool548.tsv`) still holds 717 rows below `CF` with no verdict, 132 of them `pass_hdr_new`. They go to NF554. (**Corrected after NF554:** the recount dropped `??0` / `??1` but not `??_G` / `??_E`; 430 of the 717 are deleting destructors, so about 287 were naming rows.) The NF550 / NF552
    "exhausted" lines above are withdrawn.
  - NF553 takes the 107 no_time method / binder rows of NF551 and NF552. The 30 `??0` / `??1` rows wait for the base-dtor design item
    (R523-1).
- **NF553 (2026-11-30; coordinator via the advisor):**
  - **NF553-3: accepted.** 0x00418C3B's `__cdecl` -> `__fastcall` on a no-argument static is a qualifier respell (NF540-5's kind): both
    conventions compile to the same bytes, so the PDB spelling decides. Its catalog flags carry `/GS`, and GFMain 0x00402510 already
    binds the `SIXXZ` spelling.
  - **NF553-2: accepted for 0x00584EDC only.** A class-type retype is a respell when the row uses the type only as a pointer and never
    dereferences or sizes it. It is not a pilot for 0x00760870 / 0x008EFA00, which reach into the type and stay held.
  - **NF553-1: the three rtti_conflict rows stay held; this gates slot-named rows.** The coordinator runs a slot-label control on that
    vftable before any row named only from its slot labels is issued:
    - compare each slot label with a target proven on other evidence;
    - if all agree, the three rows' own names are suspect (identity research);
    - if the mismatches start at one slot and continue, the label table is shifted from there.
    - For CGameScriptInterface, `refs/fse_api_manifest.json` is the second source. NF553's 16 `_Methods` virtual class moves wait in
      HOLDS until then.
  - **Pools:** a verdict brief on a large pool produced 113 and then 91 `no_time` lines. NF555 gets a 41-row pool with no `no_time`
    allowed. Rows a third agent leaves unprobed go to HOLDS (the F539-5 precedent).
  - **B1 (0x0084CF60):** named by NF539-1's elimination test and by (b): the proven SetRightStickLookAround writes RightStickVector at
    +0x90, and Ego_r's layout places LeftStickVector right after it, which is where the row writes (+0x98).
  - **NF553-1 slot-label control (coordinator, 2026-11-30): run on CGameScriptInterface's vftable 0x01260F0C (918 slots).**
    - **Whole table:** of the 851 slots whose target is agree_pdb, 850 carry a label equal to the target's name. The one exception is
      slot 0's `??_E` / `??_G` twin, which the tracker treats as equal. So the label table is not shifted as a whole.
    - **The three rtti_conflict rows (0x00890040, 0x00891AC0, 0x00891BB0):** each defines a name that is already the proven self of a
      neighbouring slot's target (0x0088FF30, 0x00891B20, 0x00891BF0), so their current names break one address, one name.
    - **The labels are contradicted locally by the bodies.** 0x00891AC0 takes (CTimer, CCharString, float) like its neighbour
      AddQuestInfoTimer, while its label AddQuestInfoBar takes seven parameters (FSE manifest and PDB). So neither name is proven.
    - **Ruling:** a vftable slot label is not a second source on its own; most of the 850 agreeing slots were named from those labels.
      - A slot-named row (an rtti_identified self with no other evidence) needs a body or signature check as well: argument bytes
        (`ret N`), the FSE manifest's parameters, or a callee.
      - The three rows go to identity research (HOLDS).
      - NF553's 16 `_Methods` virtual class moves stay held until each has that second check.
- **NF554 and the non-circular NF553-1 control (2026-11-30; coordinator via the advisor):** NF554 landed 7 rows, no ruling asked.
  - **E1 0x00886160 GetThemeWeight:** BSim and the catalog label are predictors. The second source is NF542-2: retail, Ego_r and FableWin
    StartThemeTransition each call GFGetTime then GetThemeWeight, and 0x008861D0 is table-bound from 0x006B37A0, outside the unit.
  - **NF554's 644 held rows were held on my "control first" message, not probed.** Re-binned (`pending/2026-11-30_nf554_handback/HELD_BINS.tsv`):
    430 deleting destructors and 13 implicit `operator=` (deleting-dtor lane: their name comes from the vftable's RTTI class, not a
    slot label; a target in more than one class's vftable is a folded address), 121 slot-named `pass_hdr_new` rows (the next below-CF
    pool), 71 `pass_nodecl` (header lane), 22 manual.
  - **NF553-1 control, second run** (`pending/2026-11-30_nf553_1_control/README.md`): each slot target's retail `ret N` (through a tail
    `jmp`) against the label's parameter bytes. CGameScriptInterface 907 / 907 resolvable slots match; the 159 classes of NF554's held
    rows 965 / 965; NF554's held rows 190 / 190; NF553's 16 virtual class moves 15 / 15. **Zero mismatches: no label table is shifted.**
    A match does not prove one row (688 of CGSI's matches are 0, 4 or 8 bytes); it is the signature check NF553-1 asks for.
  - **Ruling NF554-1: a slot-named row is issuable when its own `ret N` matches its label.** The held rows it cannot resolve
    (`jmp [reg+N]` thunks: NF554's 0x00BCFCB0 and 0x009357F0, NF553's 0x00B2B820) need a callee or FSE check instead.
  - **The first control's "bodies contradict the labels" is withdrawn:** it read the landed rows' stand-in callee spellings. Retail
    settles all three rtti_conflict rows for their labels: 0x00891AC0 AddQuestInfoBar (jumps to `CDrawQuestInfo::AddBar`, `ret 28`),
    0x00891BB0 UpdateQuestInfoTimer (jumps to a `ret 8` stub, as Ego_r's 3-byte `CDrawQuestInfo::UpdateTimer`), 0x00890040
    SetEnvironmentThemeWeightAllInternals (calls the proven `CEnvironment::SetThemeWeight` 0x006B3600, as Ego_r's does). **The landed
    rows are misnamed: NAME_FIXES** (respell each self to its label; fix the `AddCounter` line bound to 0x0064F7FC, the
    `UpdateTick_00643f79` placeholder and the junk `?Hook@T@@QAEXHH@Z` self at 0x00643F79 with them). Not identity research.
- **NF555 (2026-11-30; coordinator via the advisor), five rulings, each on one coordinator check:**
  - **NF555-1 (0x0041D03C): accepted.** NF553-2 (class-type respell) and R489-3 (pointer -> reference) combine in one step when the
    parameter is only forwarded. Check: the row includes no header and only forward-declares `CIEngine`, so it compiles against an
    incomplete type and cannot reach into it.
  - **NF555-2 (0x00820F80): accepted on the same test.** The forward-declared `CScriptedMapBrushInit` comes from 0x0082E600's landed
    self `??0CScriptedMapBrush@@QAE@ABVCScriptedMapBrushInit@@@Z`, which is in Ego_r and FableWin.
  - **NF555-3 (0x0066EA46): accepted.** A landed header opt-in (FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS) beats copying a row-local form.
  - **NF555-4 (0x0047034B): accepted as debt.** Borrowing FABLE_RETAIL_CCREATUREDEF_TRANSFER: the row's include closure (21 headers,
    every branch) holds none of the other five headers the macro gates. HEADER_QUEUE: CDefString.h gets its own opt-in as an OR
    alternative; DEBT line.
  - **NF555-5 (0x00812F20): accepted.** The row reaches 0x00812790 by the std member-template `??$_M_find@_K@...` spelling, character
    for character the line 0x00813010 already binds to 0x00812790. Follow-up (non-blocking): 0x00812790's self is the non-template
    `_M_find`; neither PDB signature set lists a CGroupMemberData `_M_find`, so which form retail used is open.
  - **"held: not reached" is `no_time` renamed.** NF555 probed 20 of 41. Pools are now 20-24 rows (NF557: 22).
  - **NF554-1 amended:** the `ret N` compare has power only where N varies along the class's slots (CGameScriptInterface). In a class
    whose matching slots all share one N, a shifted label table is invisible: 52 of the 159 classes, holding 57 of NF554's held rows.
    **Every slot-named row also needs the NF542-2 check:** its Ego_r (or FableWin) twin calls the same named callees at the same
    points. A leaf with no calls needs a slot neighbour with a different N that also matches, or it holds.
  - **The virtual class moves are per-class ports, not respells** (NF555 F555-9): NF557 pilots 0x008A03F0; the other 26 (NF553's 16,
    NF555's other 10 incl. CWorldMap 0x004FF490; NF553's 0x00B2B820 also needs a callee check) wait for the pilot.
- **NF557 (2026-11-30; coordinator via the advisor), three rulings, each on one coordinator check:**
  - **NF557-1: 0x00891AC0 / 0x00891BB0 land as narrowings (R513-2) while their callees' own selves wait** (F557-1 / F557-2). R499-2
    governs the spelling the row binds, and after B1 both rows bind the PDB name; it does not reach the callee's self. Holding would
    keep one name on two addresses (each row defined a neighbour's proven self). Check: both new callee spellings are character for
    character in Ego_r and FableWin.
  - **NF557-2: 0x00643F79 (UpdateTimer) is header lane:** `engine/NPlayerGui_CDrawQuestInfo.h` declares neither UpdateTimer nor AddBar,
    so 0x0064F7FC (F557-2) is header lane too.
  - **NF557-3: the B2 rows keep HEAD's row-local helper-class models.** A naming port's scope is the self's class; strict vland reads
    FEWER on all 16. Check on two rows: 0x00B44EB0's remaining name_gate lines are all HEAD's; 0x00BD27F0's swap a local
    `CRetailVector_dword` model for a local `CEnginePrimitiveTypeList` model (no header exists), like for like and fewer in total.
  - **Coordinator checks before landing:** the NEQ pick-any `push_back` copy at 0x00485FF3 is defined by its landed row (NF532-4 rider
    met; R524-1 leafref n / reach n); NF542-2 reproduced with pe.py on 0x00BAA820 (operator new + the base ctor, as Ego_r 0x00A61050)
    and leaf 0x00B24000 (`ret` 0, as Ego_r 0x009AE3D0; slot neighbours 78 / 80 match at N 4).
  - **Thunk-callee audit (coordinator):** comparing each CGameScriptInterface tail-jump slot's bound callee spelling, the target's self
    and the Ego_r twin's target found 9 more slot rows binding a wrong callee and 7 more targets with a wrong landed self
    (`pending/2026-11-30_nf553_1_control/thunk_audit.tsv`). They are NF558's pool. Placeholder spellings (`_<8 hex>@`) remain in
    up to 3,081 reloc_bindings lines and 4,263 self_symbols lines (a raw `_[0-9a-f]{8}@` count; not yet sorted from legitimate names).
- **NF556 (2026-11-30; coordinator via the advisor), four rulings, each on coordinator checks:**
  - **NF556-1 (R1): accepted. NF557-1 is general:** R499-2 reaches the spelling a row binds, not the callee's own self. Checks:
    WritePadding and InitPos are in Ego_r and FableWin; `vector<CMeshInfo>::reserve` is FableWin-only (one PDB, used and noted); the
    STLport `list<CBoast>::clear` is `@std@@`-scoped and reads EQ at 0x004B8C00; NF542-2 reproduced with pe.py: retail 0x009CCCD0's last
    call is 0x009CCB20 and Ego_r's InternalWriteEntryData ends with WritePadding; 0x009CCB20 is WritePadding with MakeWritable inlined
    (`ret 4`, the same virtual-call run as Ego_r's WritePadding), so the signature file's "MakeWritable" label there is wrong.
  - **NF556-2 (R2): accepted.** 0x004B19F0 gains only a NOADDR non-virtual `??_GCBoast` (leafref n / reach n); 0x00D80BA0's gained
    `??_G` reads EQ at 0x00CDD250 and its gained `??_7` of CLevelScriptBase<CQ_SunnyvaleMasterData> has the same five slots as the
    landed TU-mates' copies (0x00D80C00, 0x00E81EB0); the definer link adds 0 (planted control +1).
  - **NF556-3 (R3): accepted.** Each thin row's new object equals its owner's HEAD object in every non-debug section (bytes, flags,
    relocations by name): 0x005CD6B7 = 0x005CE0E6 outright, 0x0059B79A = 0x005A04F7 up to the anonymous-namespace hash (it follows the
    source file name). The owners' NEQ copies are the owners' debt (R525-1 / RHP13-2); the pk stage lists them by design.
  - **NF556-4 (R4): yes**, the six R499-2 rows reopen as NF559 pool rows, each with its NF542-2 tie; not landed now.
  - **Layout gate (R484-1) is not waivable:** NF556 skipped it on 17 rows ("leaves raw-equal" proves displacements, not fields); it was
    sent back to run it.
  - **0x0071DE20 pulled before landing** (NF532-4): its gained NEQ pick-any push_back at the table address 0x005B3325 is the NF557
    case; D556-4's "accepted rider" is withdrawn. The coordinator's pre-landing NEQ scan now lists every gained NEQ copy at a table
    address, not only leaf / reach ones.
  - **Layout (NF556's re-run, R484-1):** 39 member pairings over 13 rows, all SAME_OFFSET; three rows read no data member. Accepted:
    0x00A5ACA0's first spec paired HEAD's `field_d` with the container and read CHECK; HEAD passes its +0 base subobject (the
    container) to BaseCopy and `field_d` (+0x0D) is that container's CVectorMap Dirty flag, so +0 pairs with
    NavigationContainmentVolumes (SAME_OFFSET) and Dirty reads 13 / 13 on its own line.
- **NF558 (2026-11-30; coordinator via the advisor), five rulings, each on coordinator checks:**
  - **Identity (pe.py, the thunk audit is only a pointer):** 0x008901E0 (slot 674) tail-calls 0x006B8390, which sits where Ego_r's
    DisplacementMonochromeEffectColourFadeOut does in CEnvironmentSpellEffectInterpolator's run (retail 0x006B8310 61 B, 0x006B8350
    28, 0x006B8370 29, 0x006B8390 24, 0x006B83E0 11, 0x006B83F0 24 = Ego_r RadialBlurSetCenterWorldPos 61, GetRadialBlurParam 28,
    ...FadeTo 32, ...FadeOut 27, ScreenFilterSetFlags 11, ScreenFilterFadeOut 27; the three FadeOuts share one shape); 0x006BD890 is a
    bare `ret 4` like Ego_r's `CMusicManager::CacheMusicSet` (0x006FA110), called from the CacheMusicSet slot as in Ego_r, bound by one
    table line and in no fold_list line; retail 0x008907D0 and Ego_r's CGSI IsConversationActive both tail-jump straight to the callee
    (Ego_r: `CScriptConversationManager::IsConversationActive`).
  - **NF558-1 (B2, 0x008907D0): accepted** (NF557-1 + NF557-3): the callee spelling is in Ego_r; the row keeps HEAD's row-local
    model (DEBT line).
  - **NF558-2: accepted** (0x004AFDB0 / 0x004B14F0 to the header lane, not new row-local std models).
  - **NF558-3: accepted.** 0x008901E0's swapped RELOC_NAME names the same target with the PDB spelling. 0x00892030's HEAD line was
    a stand-in global (`?g_obj@@3PAUCObj@@A`); its new line is a label mismatch on 0x00437CE0, a folded getter already bound as
    `?GetMiniMap@CPlayerGui@@QAEAAVCMiniMapDisplay@@XZ` from 0x00603000 (retail 0x00892030: load the PClass, call 0x00437CE0, jump
    0x0082A300). 0x00891310's new line is the label `sub_006bd890`.
  - **NF558-4: accepted.** No family row calls only CScriptThing virtuals (all call LowerBound); F557-6(b) is met row-locally (HEAD's
    CThing view with LowerBound out of line), and B3's callee spellings are all real classes, all tabled. Family rows without F557-6
    (a) / (c) are issuable on B3's recipe (NF560).
  - **NF558-5: the gated 0x00891310 lands.** R524-1 (a gained pick-any copy reading leafref n / reach n may land) supersedes NF320 Q2
    for such copies; `?GetMusicManager@CWorld@@QAEAAVCMusicManager@@XZ` is FableWin-only (one PDB). The direct-read sibling form
    (0x00891320's, which also retires F558-11) is a follow-up; an ungated draft cannot land (R521-2).
- **NF559 (2026-11-30; coordinator via the advisor), rulings on coordinator checks:**
  - **Identity (pe.py):** retail 0x0055AC90 calls 0x0055B880 first, then copies +0x30 to +0x190. FableWin's
    `CClickable::Initialise` (0x022B9990) calls `?Initialise@CHoverable@NUISystem@@UAEXXZ` (0x022BA880, through an incremental-link
    thunk) at the same point (FableWin only: one PDB). Retail 0x0084D8B0 calls 0x00661AA0 last; Ego_r's
    `CBase::GetObservedThingCurrentMeshHeight` (0x00845420) tail-jumps to `?GetCurrentMeshHeight@CThingCreatureBase@@QBEMXZ` (0x0053C850)
    there.
  - **NF559-1 (RN559-1): NF532-4 governs; 0x00BD27F0, 0x00BA6EF0 and 0x0071DE20 stay held.** NF558-5 superseded NF320 Q2 only for
    copies R524-1 already passes; NF532-4 is the narrower rule. A gained pick-any copy that reads NEQ at a table address can be the body
    the link picks for that address, whatever its reach, and the address's own landed row defining it too does not remove that.
    land_check's pk stage is unchanged. The unblock is a form whose object emits no push_back copy at all (declaration only, as NF534's
    CTrack harness and NF558 B3's out-of-line LowerBound did).
  - **NF559-2 (B3, 0x0084D8B0): the strict "WORSE" is accepted.** HEAD's strict grade stops at HEADER_POLICY before its reloc warns.
    The coordinator's own non-strict HEAD grade reads 3 warns (two SHARED_HEADER_AVAILABLE, RELOC_NAME `?GetCurrentMeshHeight@CThing@@QAEMXZ`
    -> 0x00661AA0 'CThing::ComputeDistanceToMorphDummy'); the new grade reads the same RELOC_NAME under the PDB spelling only. The warn
    is 0x00661AA0's wrong label (F559-7, NF561).
  - **NF559-3: the two unpredicted tracker moves are accepted.** 0x0055B880 and 0x00661AA0 go split_unknown -> split_fixable because
    their table lines now carry a PDB spelling against a stand-in self (n stays 2, 0 new splits). NF561 respells both selves.
  - **NF559-4 (F559-12): the row-local GetBrainCreature helpers are debt only.** 0x009212C0 and 0x00928E20 each gain one 8-byte
    pick-any global helper (`?GetBrainCreature@@YAPAVCThing@@PAVCAIBrain@@@Z` / `...PAVCThingCreatureBase@@...`): two different names,
    one definer each, in no table line, NOADDR leaf=n reach=n (R524-1).
  - **0x009A6610 stays held:** its identity, not just its name, is untied (the Ego_r twin has no sound-manager construction at that
    point), so the best-guess name rule does not apply.
  - **EXPECTED_MOVES:** the coordinator dropped B2's `00958c00 split_fixable split_fixable` line (a narrowing, not a move).
  - **B1 spot check (coordinator, after landing; pe.py):** 0x00921270 = Ego_r 0x00944100
    `CAIStateGroup_MinionFollowThing::Initialise` (both call the base Initialise, both `ret 0x14`). The leaf 0x008565D0 has the same
    body as the agree_pdb 0x008565C0 (IsMeleeFlourish), and so do their Ego_r twins 0x00836490 / 0x00836480, so the slot decides: in all
    six vftables of each exe the IsKnockdownStrike body sits two slots before IsMeleeFlourish (retail 0x01259C20 / 0x01259C28, Ego_r
    0x01053920 / 0x01053928, ...). Both hold.
  - **NF561 pool correction:** 8 of its 16 slot rows were NF554 `nodecl` rows (header lane); the coordinator swapped them for 8
    `hdr_new_slot` rows before NF561 locked them. Pool builders filter on `nf554_held_bins.tsv` bin `hdr_new_slot`.
  - **push_back rows, next probe:** NF559 tried pragma and placement forms only; a no-copy form (e.g. VC7.1's `extern template`
    declaration of the `vector<long>` instance, or a declaration-only push_back) is untried.
- **NF560 (2026-12-01; coordinator via the advisor), four rulings, each on a coordinator check:**
  - **Identity (pe.py):** retail 0x00896D20 and Ego_r `CGameScriptInterface::KickOffDeathScreen` (0x008D6A50) make the same call
    sequence and push 3 (HERO_DIED) before the Activate call (Ego_r 0x006471F0, the PDB spelling). E1: retail vftable 0x012A5A54 and
    Ego_r 0x010B76B4 agree slot by slot (3, 5, 6, 7, 8 by name); slot 5 is 0x00BB6D70 = `Update`. HEAD's 0x00BBA1E0 object puts
    `?Update@CEngineInternalPrimitiveParticleDecalGroup@@UAEXABVCEnginePrimitive@@K@Z` at +0x14 of that vftable, so E1's HAND add is
    compile-witnessed. C1's deleted stand-in is spelled by no other rebuild/src row (its test keeps its own copy, as NF558 B3's did).
  - **NF560-1 (0x008A0A20): lands; the data spelling is debt.** R499-2 / NF557-1 cover spellings a unit introduces or changes. The
    unchanged data reference 0x0129D25C (`?g_InvalidSoundHandle@@3KA`, one of three spellings at that address, none in a PDB set) is
    also in HEAD's object. DEBT line + one-address-one-name sweep item.
  - **NF560-2 (0x00B90390): the NEW_SPLIT label is a narrowing** (R513-2, NF559-3's logic): 2 -> 2 spellings, the self moves to the PDB
    name, the other spelling is 0x00BC6130's stand-in binding (F560-10, header lane). SUMMARY's split count rises by one until then.
  - **NF560-3 (S1): the owner edit is accepted.** POOL named the owner unit; HEAD's and the new 0x00637FC0 objects hold the same 37
    functions with identical sorted disassembly (order only). S1's witness was re-run with the includers 0x00637B10 / 0x00637E70
    (4 of 4).
  - **NF560-4: the seven CCombatSequence rows are header lane** (NF558-2); the landed 0x00909A00's row-local CCombatSequenceBase is
    DEBT. F560-1 ranks first in HEADER_QUEUE (it unblocks 7 rows).
  - **Supply:** 17 hdr_new_slot multi-N rows remain after NF562's pool. When naming-only supply falls below two pools, the header round
    (F560-1 first) is next, per the owner's order.
- **NF561 (2026-12-01; coordinator via the advisor), rulings on coordinator checks:**
  - **Identity:** 0x0055B880 (`jmp 0x0052C730`) is referenced by one retail vftable only: slot 43 of CHoverable's CComponentRoot
    vftable (0x0124BFB4; the only non-code dword between it and 0x0124C060 is its own locator), so it is no fold and
    `CHoverable::Initialise` stands. 0x00661AA0 = Ego_r 0x0053C850 `CThingCreatureBase::GetCurrentMeshHeight` (same shape, same
    "EYE_SET_L" string, member +0x64 v +0x74). B3's `/alternatename` meets NF531-1 (declared in stlport position_algorithms.h; the RHS
    in no table, self or source; no drectve-unit T3 line); `CIsCreatureIsIntersecting` is in Ego_r and FableWin (Dinkumware
    `_Find_if` / `_Remove_if` instances), so the std:: selves need no descriptive line. 0x009365E0's "differs from HEAD" is HEAD's
    grade having compared the GetInterface helper (86 v 75 bytes); the new leaf is instruction-identical to retail.
  - **NF561-1 (RN561-1): 0x00979260 / 0x0097AAE0 stay held.** A TU-hashed `?A0x...` spelling in a caller is not a PDB spelling, and a
    made-up named namespace would respell two landed selves. An anonymous-namespace comparator means caller and sort instance were one
    retail TU: the route is one unit that emits both (NF563's probes).
  - **NF561-2 (RN561-2): 0x00960760 pulled at landing.** engine/COpinionDeedEffectsDef.h, COpinionReactionManager.h and
    CTCHeroOpinionDeedLog.h exist and declare what the row calls (LogDeedReactionPlayingSpeech, PeekPDeedEffectsDef), so the row's
    row-local models under those PDB names are the shared-header rule's case, not NF557-3's (HEAD's stand-in names dodged it). The row
    goes back for the includes; its two table deletes and T3 743 / 819 go with it.
  - **NF561-3: 0x00958CB0 pulled at landing (R499-2, consistent with F560-6 / F560-7).** Its unit keeps the stand-in call to 0x006610C7,
    which has a real name to move to (the FindMostRecentDeed template); the template respell needs NF531-1's header path, a header-lane
    prerequisite, as F560-6 / F560-7's did. Its three deletes, the R495-2 add for 0x006610C7 and T3 lines 9 / 1467 go with it; the add
    itself is a valid R495-2 / R518-2 repair and returns with F561-8 (NF563). NF560-1 restated: R499-2 / NF557-1 cover spellings a unit
    introduces or changes AND stand-ins that have a real name to move to; only a spelling with neither (no PDB name anywhere) is debt.
  - **NF561-4 (F561-9): a missing slot pair whose spelling is in no PDB set gets no table line** (it would open a non-PDB split); a pair
    with a PDB spelling gets its R495-2 add (NF560's E1). 0x0091EB60's `?IsRunnable@CIsRunnableModuleCarryingProjectileWeapon@...` ->
    0x00982890 (self `IsSatisfied`, agree_pdb) is the former, identical in HEAD's object: DEBT.
- **NF562 (2026-12-01; coordinator via the advisor), rulings on coordinator checks:**
  - **Checks (pe.py / objects):** 0x00744440 / 0x00744450 read +0x3C / +0x48 exactly as Ego_r's CTCPerceiveThing::GetSoundRadius /
    GetSmellRadius (0x00756EC0 / 0x00756ED0). HEAD's 0x00AA75C0 object puts `?InitNewInstance@CChunkedFileChunk@@MBEPAV1@PAV1@@Z` at
    +0x28 of `??_7CChunkedFileChunk@@6B@`, and retail +0x28 is 0x00AA7690: the HAND add is compile-witnessed. 0x00AA7690's 19 retail
    vftable references are inheritance (Ego_r / FableWin define InitNewInstance only on CChunkedFileChunk and CChunkedFileSuperChunk),
    not a fold. 0x007CA160 is a full push_back body in no fold_list line. HEAD's self for 0x0048D400 is the CThingSearchToolsMethods
    stand-in (RN562-6's premise holds).
  - **NF562-1 (RN562-1, 0x00AA7690): accepted** under RHP1-1 / nf88 (out-of-class `inline` of the header-declared virtual plus a
    qualified-call helper in a never-instantiated anonymous derived class; the helper reads NOADDR leaf=n reach=n). HEADER_QUEUE: the
    in-class body opt-in in engine/CChunkedFileChunk.h retires it and three row-local bodies.
  - **NF562-2 (RN562-2): 0x007CA160 lands alone as a narrowing** (3 -> 2; NF557-1).
  - **NF562-3 (RN562-3): 0x004E24BA is not a naming row;** its self is already the std spelling; the stand-in is 0x008A9020's binding.
  - **NF562-4 (RN562-4): fine as is.**
  - **NF562-5 (RN562-5): R527-1 governs; 0x009CBC50 pulled with its six slot adds** (the five targets' selves are stand-ins and the
    bindings are gained by this port, so R495-2 does not apply). **NF561-4 amended:** a PDB-spelled slot pair gets its line only when the
    target's self already is that spelling, or its self respell lands in the same run. The unit (0x009CBC50 + 0x00401670 / 80 / B0 +
    0x0099ABD0) is NF564's; 0x00401690 is NF563's plain respell.
  - **NF562-6 (RN562-6): 0x0048D400 held (NF532-3, the 0x0056E2F0 case).** Making the GetAllThings spelling a self while the landed
    binder 0x00501450 emits a NEQ pick-any copy of it lets a link pick the wrong body; port the NEQ emitter first (F562-9, NF564).
    0x008A7F60 (its own unit) lands with its callee line under HP31-2; its GetAllWithTC delete stays; the PeekAllThings rewitness went
    with 0x0048D400.
  - **NF562-7 (RN562-7):** (a) is moot with 0x009CBC50 pulled; (b) accepted on NF558-3 (template-label text for the same function).
  - **NF562-8 (RN562-8): yes for the reissue.** The header's one-argument TransferVector spelling may bind 0x004720C3 as a registered
    best guess (DESCRIPTIVE line), after a body comparison with sibling 0x00466A47 and with the target's self respelled in the same unit.
  - **Coordinator slip (relabels):** relabel.tsv's third column is the bare method name and the second the full class (as functions.tsv
    stores them); NF561's four relabels used qualified names and produced doubled prefixes in auto-re-candidates.tsv. This landing's
    relabel.tsv repairs them.
- **NF563 (2026-12-01; coordinator via the advisor):**
  - **NF563-1 (RN563-1), provisional: the RN561-1 callers may port with their own token's std::sort spelling, once pk_all merges tokens.**
    NF563's probe shows the `?A0x` token is set per compile path, so a same-TU unit cannot reproduce a landed token and NF561-1's route
    is withdrawn. Of the four conditions, three hold: token-only differences are one name (naming_status.py 481-491, witness501s.py's
    merged table lookup, reloc_rename.py); the comparator `CThingCompare_InDirectionOfAndNearestToHeuristicBitch` is in Ego_r and
    FableWin; a declaration-only use gains no sort copy. The fourth fails today: pk_all's `--leaf` does not merge tokens (FINDINGS_LOG
    2026-12-01 A), so the caller's and the sort rows' pk readings cannot be trusted. The four rows stay held until that tools item lands.
  - NF563 handed back ungated after an instruction the coordinator never sent; it was resumed to regate S1 / F8 on b235edf632.
    0x00401690 moved to NF564's CDiskFileWin32 unit (R527-1 needs every slot target's respell in the same run).
  - **Checks (coordinator):** F8's `/alternatename` right-hand side is the const QBEPBV non-template FindMostRecentDeed; 0x00930A70
    defines only the QAEPAV form, so NF531-1 holds (F563-7 tracks that row's stand-in). 0x0087EBD0 tail-calls
    CCombatActionBase::FinishAction (Ego_r 0x00838670). F8's three GONE lines match its three table deletes.
  - **NF563-2: a slot-order tie is accepted for a leaf when agree_pdb neighbours bracket it** (advisor). Coordinator's reading, as
    S1 applied it: the PDB build's vftable is read slot by slot and both neighbouring slots are agree_pdb.
  - **NF563-3 (RN563-2): 0x00BEAA50 pulled.** The quarantined `engine/_quarantine/CEngineLandscapeMap.h` counts as an existing header
    that declares the member, so NF561-2 applies (no row-local model under that PDB class name). Reissue with the quarantine include
    (NF565). The three landed rows with the same model (0x00BFD390 / 0x00BFDDB0 / 0x00BF7F70) are debt (DEBT_BY_CLASS, F563-5).
- **HP33 (2026-12-01; coordinator via the advisor):**
  - **Checks (coordinator):** 0x0092D7C0's new `??_7CAnimFilterAnyGroup` order matches retail 0x0127261C (slot 0 0x00834CC0, slot 1
    0x008350D0 Clone); the Clone add's target 0x008350D0 is already agree_pdb; the `??_E` slot is HEAD debt (its `??_7` line is
    witnessed by landed 0x008350D0). nf293 0x008424F0 (FAMILY) is a relocation target of a unit row, so it was pulled and restored
    (HP31-2's premise holds: the AAV spelling is tabled from 0x00842DB0). Layout: 35 pairs SAME_OFFSET. Includer sample: see journal.
  - **RHP33-1: yes** (NF557-1 / NF559-3). A call-site table line may move to the PDB spelling while the target's self waits, given an
    NF542-2 tie per callee, only when this row is the stand-in's sole emitter, with the split moves stated. 0x00909BA0 / 0x009064B0 go
    to HP34 (item 3) under it.
  - **RHP33-2: 0x0089CD70 lands.** NF561-2 covers only models a port introduces or renames; HEAD's unchanged row-local CThing /
    CThingNative view and CVectorMap specialization are debt (DEBT_BY_CLASS), retired by HP34 item 6.
- **NF564 (2026-12-01; coordinator via the advisor):**
  - **RN564-1 (0x00960760): pulled.** Landing under NF562-1 (nf88) needed the new object to define no helper symbol; llvm-nm shows
    `?WorldOf@CTCBaseWorldAccess@?A0x13ccde60@@SAAAVCWorld@@PBVCTCBase@@@Z` defined (T). F564-1 (the inline ResetLastOpinionReactionFrame
    opt-in, HP34) goes first; the two table deletes and T3 nf303 lines return with the row.
  - **RN564-2 (0x00501450): allowed, as RHP25-2 extended to leaf-referenced copies**, when all four hold, checked by land_check's pk
    stage itself (tools commit 47a70874b8): HEAD's object has the symbol NEQ and leaf-referenced; the copy's disassembly with relocations
    is identical in HEAD's and the new object; the new object's NEQ symbols are a subset of HEAD's; the run gives the symbol no self and
    no table line. Coordinator census before landing: of 51 landed objects that could emit the GetAllThings<..., CThingFilter_HasTC>
    instance, two do (0x006C6040, 0x008A7F60) and both read EQ at 0x0048D400; 0x00501450's new copy reads EQ too.
  - **RN564-3: yes in principle;** the three plain CDiskFileWin32 self respells (0x00401670 / 80 / 90) are new pool work with full
    gates (NF566), not this landing. 0x004016B0's self is `??_GCDiskFileWin32@@UAEPAXI@Z` (Ego_d, one PDB), not `??_E`.
  - **Checks (coordinator):** 0x004720C3's TransferVector<EOpinionAttitudeType> one-argument spelling is a registered best guess (the
    PDBs have the two-argument PBD form only; body compared with 0x00466A47); the 0x004720F1 add is FableWin's
    ??$GFSerialiseVectorBinaryOut@W4EOpinionAttitudeType@@ (one PDB), tied by 0x004720C3's call where 0x00466A47 calls 0x00466A75;
    the `/alternatename` gains meet NF531-1 (no `drectve unit` T3 line names 0x004720C3 / 0x004720F1 / 0x00472123); no other landed
    source emits TransferVector<EOpinionAttitudeType>; catalog modules already right (one relabel).
  - **Coordinator slip:** the PeekAllThings re-witness (witness 0x004ACF90, outside the run) was left in TABLE_CHANGES.tsv, so the lander
    stopped before writing; it moved to HAND_TABLE_CHANGES.tsv. land_check's hand check then read the same-symbol `replace` as unapplied;
    it now checks the witness for that case (tools commit).
- **HP34 (2026-12-01; coordinator via the advisor):**
  - **RHP34-1 (0x00A00940): held.** The add would give `?CalcCRC@CBankStateBlock@@IAEKPAXK@Z` a table address (0x00A00950) where the
    landed 0x00A25040's pick-any copy reads NEQ (NF532-4 / NF559-1); the CBankStateBlock.h opt-in leaves with it. Route, one unit:
    0x00A00950's self (identity first), 0x00A25040 onto a declaration-only CalcCRC, then 0x00A00940.
  - **RHP34-2 (0x00834CD0 + 0x008350D0): a same-run port is enough for the new spelling** (unit 0048d400 the precedent), **but held:**
    llvm-nm shows both new objects still define `??_GCAnimFilterBase@@UAEPAXI@Z`, which reads NEQ at 0x00429A45 once 0x00834CD0 stops
    carrying that name (HEAD's pk had it EQ_AMBIG). They return with 0x00429A45's respell to `??_GCAnimFilterNoGroup@@UAEPAXI@Z`, after
    which the Base spelling has no address. No exemption for this.
  - **RHP34-3: a four-row unit yes, the two OnCreate rows alone no** (that would split 0x00905FD0 across landed rows). Conditions:
    0x00905FD0's self respelled in the same unit if landed; every landed emitter of the PDB Reset spelling reads EQ there (`--addrs`);
    0x009064B0's two ctor spellings get the same treatment.
  - **RHP34-4: HP34's scope accepted.** An in-class InitNewInstance body does not retire 0x00AA7690's nf88 helper (GOTCHAS nf88 / nf387);
    the item is the three chunk rows' port onto their engine headers, with 0x00AA7690 unchanged. HEADER_QUEUE NF562-1 corrected.
  - **Checks (coordinator):** `?GetFrame@CWorld@@SIJXZ` (0x007712F0's callee) is the Ego_r / FableWin spelling and 0x0049D870 is
    agree_pdb (6-byte getter as Ego_r 0x004A6BD0); HP33's HOLDS line calling it a stand-in was wrong. CDriveManager.h's assert lines are
    pinned with `FABLE_STATIC_ASSERT_AT` (rebuild_abi.h; 1,452 headers use it); its includers were graded before and after.
- **NF565 (2026-12-01; coordinator via the advisor):**
  - **NF565-1 (layout form for class moves): accepted.** A row that moves from a row-local model onto the engine class reads FIELD_MOVED in
    layout541 by construction; R484-1 is met when laymove548 (unmodified) reads SAME_OFFSET on every field the HEAD body reads, every
    bitfield pair matches in byte, bit offset and width, and NF531-2's conditions hold (asserted sizeof, no `sizeof` / `new` / by-value
    use of the moved class). FIELD_MOVED on such a row is not a departure. Checked here on S1: 49 SAME_OFFSET, one bitfield matched.
  - **RN565-2: no; NF563-2 stays as written** (a neighbour counts only at status agree_pdb). Close the neighbour instead: 0x008421C0
    binds the stand-in ?CCreatureAction_Base_FinishAction@@YIXPAVCCreatureAction_GetOutOfBed@@@Z to 0x00694430; porting it to the PDB
    spelling makes 0x00694430 agree_pdb, and a neighbour that reaches agree_pdb in the same run counts (as R527-1's same-run clause).
    Sent to NF566 as a unit with 0x008492B0 / 0x00848DB0.
  - **RN565-1 (0x00BABF70, header lane): leaning the RepeatedZSprite overflow spelling** (the instance of the member's own type); before
    the port, read the tabled line whole (target 0x00BAC720?) and check fold_list (pointer-vector overflow bodies fold, NF529-1).
    F563-4's route took its name from a stand-in's text, which is not evidence.
  - **Lander hold:** 0x00BF7F70's leaf line / self (EAE, private virtual) differ from what its object defines (QAE), HEAD's object
    included; the recheck graded the largest function and the lander held the row. It moves no status; F565-11 owns the fix.
- **Coordinator notes (2026-12-01, after NF565):**
  - **NF563-1 is active.** Its tools condition is met: land_check runs pk_all with `--merge-anon` (tools commits 5bfa122ae4, 6a8628c66f),
    and pk names the sort instance as `# leaf` on regraded 0x00979870 and 0x0097B660. The four RN561-1 rows go to NF567.
  - **RN564-1 reworded (advisor):** what failed there was a helper inside the leaf's own code path standing in for a missing header
    body. A helper that only forces emission of an owner's copy is nf88's owner form, which RHP35-1 accepts for 0x006CEAE0; "no helper
    symbol in the object" was too broad.
  - **RHP34-2 corrected:** after 0x00429A45's respell `??_GCAnimFilterBase@@UAEPAXI@Z` still has an address, since 0x0041CCE4's self is
    that spelling (HP35, RHP35-3). The RHP34-2 route is withdrawn until HP35's two facts are in.
- **HP35 (2026-12-01; coordinator via the advisor):**
  - **RHP35-1: accepted.** 0x006CEAE0 on the header's inline body in nf88's owner form (an address helper only forces the owner copy);
    checked: its `# leaf` names the member and the helper reads NOADDR leaf=n reach=n; 0x00960760's object has no helper or `?A0x`.
  - **RHP35-2: no as handed back, for both units.** A kept row-local view that gains a base or a retyped member is more than a rename
    (R522-7); RHP33-2 covers only views unchanged from HEAD. 0x00960760 was re-ported on engine/CThing.h and landed; 0x00932990's engine
    form failed twice and is held with 0x00933250 and the CIntelligentPointer.h opt-in.
  - **RHP35-3: the hold stands.** 0x0041CCE4 keeps `??_GCAnimFilterBase@@UAEPAXI@Z`. HP35's facts: 0x0041CCE4 / 0x00429A45 are the same
    23-byte body ending `pop ecx` (size-optimised); 0x00834CD0 ends `add esp,4`, which is the emitted copy's form. pk_all does not fold
    `??_E` to `??_G` (FINDINGS_LOG 2026-12-01 B).
  - **RHP35-4: yes.** A declaration added to the shared header by the same run satisfies NF531-1's first condition.
- **NF567 (2026-12-01; coordinator via the advisor): nothing ported** (3 header_lane, 2 not_naming, 2 held).
  - **RN567-1: no cast; F567-1b goes with F567-1.** An opaque `unsigned char[8]` pointer member the body reads goes to the header lane
    as a typed member under a new opt-in (as F565-2..4); the landed casts (0x008CEB50, 0x00698B50, 0x00636270) are HEAD debt, not
    precedent. The typed member brings a vftable and dtor, so pk must read the port's gained ctor / dtor copies.
  - **RN567-2: hand back the two SortCoverThings deletes only.** A tokened add line cannot be reproduced by string on another compile
    path; the witness stage derives it at landing, applied only on a 0-move tracker re-run (as NF564's self-equal pairs).
  - **RN567-3: cause first.** Run name_gate against a table copy with the two deletes applied: a pass means the FAIL came from the
    target's HEAD status (like for like); a fail means name_gate lacks pk_all's token merge (tools item).
  - **Sort unit, required check:** 0x00979870 / 0x0097B660's selves differ only in the token, so the merge makes them one name at two
    addresses; the item states both targets' expected status and the tracker dry run must show both closing (not split_pdb_multi).
  - **F567-2 carries F559-5:** 0x009A6610's own self stays (identity untied); the unit makes `??_GCDriveManager` / `??1CDriveManager` selves,
    so census their landed emitters with `--fold-eg` first (NF532-3).
  - **0x008424F0 (F567-4):** a 26-row unit (self + 23 PAV + 2 PAVCThing binders), its own pool (NF568).
- **NF566 (2026-12-01; landed by the coordinator from the saved partial, via the advisor):**
  - **Resume check (new session):** the saved batches had no `rows/` / `orig/` / `head/`. The coordinator rebuilt both run dirs from
    `drafts/` and proved each draft is the gated source: at HEAD 5c6c15eccf every draft grades MATCH / RELOCATION_MATCH + PASS on its own
    `// Leaf:` line, and its HEAD -> new defined / undefined symbol diff equals NF566's `evidence/objcmp` (anon `?A0x` hashes and `$L`
    labels normalised; 17 of 17; `.drectve` as recorded). R2's source is `drafts/008cafa0.cpp` (`008cafa0_ov.cpp` needs an overlay).
  - **RN566-2: accept.** `__purecall` at CEngineSimulationBase's own slot 3 is the pure GetDeltaTransform (CParticleContext.h, Ego_d:
    slot 3 GetDeltaTransform pure, slot 4 GetMaximumIterations), not a counter-neighbour; the derived cloth tables bracket 0x00B806C0 with
    agree_pdb names of a different ret N (NF554-1 amended).
  - **RN566-3: hold as written.** 0x0084A350 / 0x0084A4A0 / 0x00848730 stay held while their objects keep HEAD's leaf-referenced NEQ
    GetSubDef<CCarryableDef> copy (0x005CC10E): R502-2 / RHP18-4. The drafts land unchanged once that copy reads EQ (F566-11; HOLDS).
- **HP36 (2026-12-01; coordinator via the advisor):**
  - **RHP36-1: land, as debt.** Retail inlines CalcCRC into 0x00A25040 with CCRC::Calc's loop expanded, so retail's form is most likely a
    header-inline CalcCRC over an inlinable CCRC::Calc; the out-of-line declaration (`FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE`) and
    0x00A00950's hand-expanded loop are lane devices. Each of the two rows carries a DEBT line, and HEADER_QUEUE gets an item for a
    CCRC::Calc form VC7.1 expands. Condition: 0x00A25040's object defines and references no CalcCRC copy (post pk).
- **HP37 (2026-12-01; coordinator via the advisor):**
  - **RHP37-1: accept, scoped.** NF531-2's sizeof bar guards against a truncated view growing into the header class. It does not apply
    when every moved class's clang sizeof pair reads equal (compiled with the rows' own opt-in defines) AND the leaves are raw-equal
    (the `new` operand and the stack frame sit inside retail-equal bytes). An unequal pair stays barred. Checked by hand on hp37_u2's dumps.
  - **RHP37-2: not accepted as worded; interim rule.** laymove548.py is lost. HP37's re-implementation (laymove_hp37.py), calibrated by
    the coordinator against saved laymove548 outputs: HP36 u1 1 / 1, NF566 R1 14 / 23, R2 1 / 2 equal; every value it produced agrees,
    the rest are NO_FIELD (members inherited from a base subobject are not resolved) or, in `-complete` mode, NO_RECORD (clang 18
    segfaults on 17 of 23 sources). Interim: a layout line counts only when the tool returns offsets; NO_FIELD / NO_RECORD = gate not met,
    never dropped from the spec. Acceptance: line-for-line on `$S/laycal/{r1,r2,u1}.spec` (26 lines), then the tool is committed under
    lane_tools as the single layout tool; every agent's layout tool must pass the same set.
  - **RHP37-2 accepted (later the same day).** HP37's r2 tool resolves members through base subobjects and falls back to forcing mode when
    `-complete` crashes; the coordinator's own rerun: 26 / 26 on the calibration set, hp37_u3 22 / 22. Committed as
    `lane_tools/layout/laymove.py` (748dcd5d96), the single layout tool; any change re-passes the calibration set.
  - **RHP37-3: the hp37_u5 landing stands; the strict flips are debt.** The new engine/CShaderBankStateBlock.h makes the strict check flag
    six landed rows that keep a row-local CShaderBankStateBlock model (0x00A61F20, 0x00A61F40, 0x00A62020, 0x00A620D0, 0x00B24690: already
    HEADER_POLICY on other warns; 0x00B50C60: RELOCATION_MATCH -> HEADER_POLICY). No bytes or tracker statuses change; the r449d mapping is the
    precedent. Coordinator census (row-local `class|struct CShaderBankStateBlock` over rebuild/src and tests): exactly those six outside u5.
    0x00B50C60 is identity-suspect (its catalog name CShaderBankStateBlock::Set is also 0x00A61F40's agree_pdb name; label_trust: 0 trusted;
    its model writes at +0x12F8 on a 0xC-byte class): HOLDS "identity first, never port_onto_header". New rule for header units: a unit that
    adds a NEW header runs the same-named-local-class census, grades those rows strict HEAD v new and states the flips before landing; a
    flip is debt with a queue line, not a hold.
  - **RHP37-4: accept, scoped (hp37_u6).** A kept row-local model may retype one member to an engine class the same unit moves onto its
    header when: the member is declared with the moved class, T is proven from the PDB member type (Ego_r: PHero is
    CIntelligentPointer<CThingPlayerCreature> at +0x14), the offset and the class sizeof stay (laymove: +0x14, 28), and the edit changes no other
    text. Coordinator checks: struct_layouts_egor line, the diff hunks (moved classes, the PHero line, includes, body), the callee pairs
    (only the operator== spelling and the vftable leaf move), and the five byte-identical `@Is_94b330@8` copies (0x0084A950, 0x005CBDFA,
    0x0094B330, 0x00654CB9, 0x00933250) each defining it at its own address, so one `replace` line is right. Relabel fixed to NF566's form
    (module `_global`, name `operator==<CThingPlayerCreature>`). Includers: stratified sample of the 6,663-row closure (8 rows that define
    other CINTELLIGENTPOINTER opt-ins, 6 that compare pointers, the four other Is_94b330 copies): 18 / 18 grades equal both sides, 35 / 36
    objects SYMS_EQUAL / SECTIONS_EQUAL, the other differs only in an anonymous-namespace hash; pin_asserts 0.
- **NF569 (2026-12-01; coordinator via the advisor): 2 ported (P1, P2), 15 header_lane, 4 held, 7 not reached (budget).**
  - **RN569-1: accept as a respell (NF544-1 / R522-7).** A row-local forward declaration of a std template (`namespace std { template<class
    T> class allocator; template<class T, class A> class vector; }`), used only by reference or pointer, has no layout that can disagree
    with the header; only its spelling can, and the object and tracker decide that. Not resting on the 48 landed uses (RN567-1: HEAD debt
    is not precedent). A row that needs the complete type includes the STLport model header.
  - **RN569-2: confirm, debt.** P1's three kept stand-in callees (DestroyCTestQuestRange 0x004ABD90, DestroyFactionRange 0x004AD9E0,
    CAtmosCopyList::clear 0x004AC270) have identical pairs in HEAD's and the new object (callee evidence) and no PDB name in any set.
    Follow-up: if those targets are STLport instances, their right self is the std-scoped spelling the compiler emits (agree_std), not a
    descriptive guess: a later unit reads the three bodies first.
  - **Yield note:** the top of the one-binder closure bin is mostly header work (15 of 21 probed rows). The next closure pool is screened
    by script first (does the target class's engine header declare the PDB member?), calibrated on NF569's verdicts.
- **NF568 (2026-12-01; coordinator via the advisor): U1 (26 rows, F567-4 PlayAnimation ctor unit), C3 (sky unit, 2 rows), C2 (0x00659EA9) land; C4 held.**
  - **RN568-1: narrow reading, debt.** R499-2 binds the spellings a unit introduces or changes. Conditions met: U1's callee differential
    is exactly the PlayAnimation pairs (49 gained / lost lines, 0 others), and none of the 8 kept stand-in pairs gains a table line
    (multi-target 21). The 8 pairs are DEBT lines (`pending/2026-12-01_nf568_handback/DEBT.tsv`).
  - **RN568-2: accept the cast as debt.** The header route is blocked (CThingAICreature's derivation from CThingCreatureBase is not visible
    to the binders); the 308 landed uses are not the reason (RN567-1). HEADER_QUEUE line "RN568-2 CAIStateGroupBase::GetCreature". The two
    U1 table deletes (PAV / PAVCThing ctor spellings) were re-censused at HEAD: no source changed since NF568's census (6a897337fb) mentions
    PlayAnimation, and the only pointer-form PlayAnimation ctor declarations outside U1 are the three other overloads (0x0056A980,
    0x00842570, 0x008425E0). A->B log entry written.
  - **RN568-3: land C2.** A respelled `/alternatename` line is a weaker change than the gained line NF531-1 already allows. Checked at
    HEAD: the template is declared in engine/CTCVillage.h; no table, self_symbols or PDB-set line (Ego_r, FableWin, Ego_d) holds the
    non-template right-hand spelling `?RemoveThingFromTaskList@CTCVillage@@...`; no `drectve unit` T3 line names the six targets; the one
    landed target (0x00660980) already has the template spelling as its self, the other five have no landed row. nf312's six lines close.
  - **RN568-4: rejected; C4 held.** Unlike RN568-2 the class has a header; the only obstacle is the data symbol. Census: the global
    `?g_GlobalCountedPointer@@3UCCountedPointer41915a@@A` has one emitter (0x004175E5) and one table line witnessed by it, so the retype is
    in-row work: HOLDS line, C4 is the gated draft. Rule: a `this`-cast inside a kept row-local view is accepted as debt only when the view's
    type is shared by other landed rows or blocked by a header gap; when the row alone owns it, retype in the row.
  - **Follow-ups:** F568-1..6 and F568-10 in HEADER_QUEUE; F568-7..9 and 0x004175E5 in HOLDS; F568-11 (0x0061AB30 / 0x0061AC60, binders of
    0x00414C90) and F568-12 (0x00B662F0, the PBV RenderSky binder) are naming items for a later pool.
  - **Correction (coordinator, same day): the C2 / C3 derived table adds are applied.** The landing README called them self-resolved; seven of the
    eleven targets (0x00660787..0x00660A6C, 0x00B64FA0, 0x00B65A20) have neither a self line nor a table line, so the PDB bindings were untabled
    (R495-2). The 11 adds were applied in a `fix:` commit: apply_table misses 0, multi-target 21 -> 21, tracker 0 moves. U1's adds stay
    unapplied (stand-ins: NF530-7; slot lines: their targets' selves differ).
- **HP38 (2026-12-01; coordinator via the advisor): hp38_u1 landed (F569-1..3); hp38_u2 held.**
  - **RHP38-1: hold hp38_u2 (0x004E284B).** The gained pick-any `??_GCFlammableDef@@UAEPAXI@Z` reads NEQ (46 v 44 bytes, `add esp,4` v
    `pop ecx`) and is landed 0x004E2869's self: new in this unit, so not debt (RHP25-2); the ctor-port rule needs a gained `??_G` to read EQ at
    its address; R524-1's "leafref n, reach n" does not cover another row's self (link order would pick, NF532-4; NF569's 0x0065EE66 is the same
    case). Coordinator read of 0x004E2869: a row-local CFlammableDef model under `#pragma optimize("s")` with a MakeOne construction device;
    retail size 0x4C. So F-HP38-2 is a row rewrite as much as header work: one unit that moves 0x004E2869 onto engine/CFlammableDef.h with
    hp38_u2's opt-ins and compiles the pair the way retail did. It passes only if the ctor object's copy reads EQ at 0x004E2869 under `--addrs`
    and the definer link shows 0 new duplicates (NF531-3). Also note: hp38_u2's own layout evidence reads CFlammableDef sizeof 60 -> 76 (HEAD's
    view is truncated; retail 0x4C = 76), so NF531-2's conditions must be stated in that unit.
  - **RHP38-2: accept.** laymove.py r3 (aeae632ff7) names empty-class members; coordinator calibration: r1 / r2 / u1 26 / 26 identical to the
    accepted r2 outputs, plus a 27th line (0x004E284B `CFlammableDef m_member`: r2 NO_FIELD, r3 56 / 56 SAME_OFFSET).
  - **Pool check correction:** the NF570 / NF571 pool subtraction matched only `0x`-prefixed addresses, so HOLDS and HEADER_QUEUE (bare hex)
    were not subtracted. Rerun with bare-or-prefixed matching: no pool binder or target is in HOLDS, HEADER_QUEUE, FOLLOWUPS or an open claim;
    two binders (0x006E11F0, 0x00434F60) are named in T3 lines, and their agents were told to list them in T3_PULL.
- **NF570 / NF571 (2026-12-01; coordinator via the advisor): screened one-binder closure pools. NF570 14 ported of 20 (B1, 16 rows with two census
  rows), NF571 11 ported of 20 (N571, 12 rows with one census row). Both batches went through a read-only adversarial verification workflow
  (six lenses + completeness critic) before landing.**
  - **RN570-1 / RN570-2: hold**, as the proposed family units (0x00F274D0 self-port unit; 0x00AF1600 bank-family unit).
  - **RN570-3: no.** The T3 witnesses 0x0078954D / 0x0078971D stay off-limits to a naming unit; 0x007FDB10 held.
  - **RN570-4: not landable as proposed.** RHP37-1 bars an unequal sizeof pair (CDecal 0x74 v the header's NO_CONTAINERS 0x5C), and landed
    0x00AF7C80's same form is HEAD debt, not precedent (RN567-1). 0x00AF7CA0 lands only through a full-view CDecal branch reading 0x74 = 0x74
    with the object still equal; otherwise it returns with F570-2.
  - **RN570-5: rewitness (R522-6) with a DEBT line**, provided the slot reader / re-derive reproduces the pair from 0x0098EFF0's object;
    otherwise 0x0098F0F0 keeps the old declaration.
  - **RN571-1: hold.** name_gate gets worse and the reason offered is the port itself (R520-2): the row's CCharString / CWideString /
    CBaseClassNonCopyable / CDiskFileWin32 models must move onto their headers first. HEADER_QUEUE line.
  - **RN571-2: keep, unless the address is folded (NF520).** Checked by the verification workflow against the three PDB sets.
  - **RN571-3: once-per-unit definer link for an Option S unit**, unless R503-1 / R500-3 / R508-4 say otherwise: the thin row's object is
    symbol-identical to its owner's, so linking both counts the one TU twice.
  - **RN571-4: NF531-2 (a stub record growing into the real class): accept when** the retail sizes are proven (struct_layouts_egor:
    CPlayerManager 44, the CCountedPointer datum 8), and neither body accesses a member or uses sizeof / new / arrays of the class.
  - **Gotcha (NF570):** a `#error` in a header makes cl.exe under Wine hang for minutes instead of failing; clang-precheck drafts first.
  - **Verification workflow outcome (coordinator):** RN571-2's 0x009F1760 is not folded (no PDB set holds ?Copy@CMemoryBuffer@@QAEXKPBX@Z):
    0x00438310 kept. 0x00405350's /alternatename right-hand side ?Transfer@CPersistContext@@QAEXPBDAAEABE@Z is in no PDB set, table or source: NF531-1
    met. Pulled before landing: **0x00AF7CA0** (RN570-4: no full-view CDecal branch; 116 v 92), **0x0044C030** (its Option S object gains eleven
    `??_GCCharString@@QAEPAXI@Z` copies at table addresses, two NEQ at landed selves 0x004509F8 / 0x00CD22A4; an NF532-4 exemption for an Option S
    thin row whose copies equal the owner's was never asked: RN571-5, open), **0x0044C71F** (its second layout line, CAllocator 1 v
    CGameDefinitionManager 0xE0, rests on the header assert, not on a PDB record: RN571-4's condition not met; its two R495-2 datum adds were
    stand-in spellings, NF530-7). Their table / T3 / expected lines were pulled with them. Fixed in the hand-back: 0x00EDC720's RESULTS old
    self, nf404's T3 address, the 42 MB tracker dumps left out. Derived adds not applied: slot lines whose targets' selves differ, `__purecall`
    slots, and ??_7CSpawnedFuncAmbush (not a PDB name).
- **wfh1 header-port workflow (2026-12-01; coordinator via the advisor): F568-10 and F568-6 landed; F568-1 and F568-4 held.** Each item ran
  porter -> adversarial verifier (the verifier grades includers the porter did not sample).
  - **RWH1A-1 (F568-1, 0x00734320): hold.** NF531-1's second condition exists for this case: the four gained `/alternatename` lines' right-hand
    side is the row's own new self, a real function. "Every instance has a definer today" is not a gate (a later respell or a B row can remove
    one). Route: a `_BODY` opt-in that defines the template in the header (as HP37 did for operator==); it passes only if the four gained copies
    read EQ at 0x00739030 / 0x00739140 / 0x00739250 / 0x00739360 under `--addrs` and `.drectve` gains no line.
  - **RF568-6-1 / -2: defaults (hold).** 0x00BDC000 is mislabelled: its body is CEngineLandscapeMap::ReleaseLoadingPatchTreeBase (Ego_r
    0x009B47A0 / FableWin 0x02CC8540) while at HEAD it shares the self ?ReleaseFileBlockLoad@CLandscapeBackgroundLoadTask@@QAEXXZ with 0x00BF6410
    (one name on two addresses): its own HEADER_QUEUE item. F568-6's premise (a CLandscapeBackgroundLoadTask base) was wrong; the queue text is
    corrected. 0x00BF62E0 needs CEngineLandscapeMap's CMovableResource base in the quarantine header (with the ReleaseLoadingPatchTreeBase item).
  - **RWH1D-2 (F568-4): hold.** T3 nf297 (line 412) declined exactly this construct, a cast on the stand-in `Layer` member type: that is
    RN568-4's case (the row owns the view). F568-4 goes to the next header round with the CEngineComponentRenderParams.h port as step one.
    RWH1D-1 (scoped capture block port, 0x013CB508 respell), RWH1D-3 (pointer-only sizeof DIFFs under NF531-2, asserted sizes) and RWH1D-4
    (0x00B847B0 narrowing, R513-2) are accepted for when the unit returns.
  - **Correction to the NF570 / NF571 note:** RN571-4's "retail-proven in struct_layouts_egor" was stricter than NF531-2 ("asserted or
    retail-proven"). 0x0044C71F's pull stands on its NF530-7 datum adds and the stale descriptive line, not on the layout line; it can return to
    a naming pool.
  - F568-10's four respelled `/alternatename` lines: their non-template right-hand side `?LoadVerts@CPatchTesselationEdgeStrip@@...` is in no
    PDB set (coordinator grep), so NF531-1 holds.
- **wfh2 header-port workflow (2026-12-01; coordinator via the advisor): F571-2, F571-3, F571-5, F571-6 and F568-4 landed; F568-1 held.**
  Each item ran porter -> adversarial verifier. Landing: `batches/2026-12-01_landing_wfh2_ua/README.md`.
  - **RWH2F-2 (F568-4): confirmed.** Row-local CCamera 0x79 v CEngineComponentParams 0x80 is a pointer-only sizeof DIFF with the size
    asserted (0x80), PDB-proven (128) and the leaf raw-equal: NF531-2 (truncated view grows to the header class), not RHP37-1. Same
    conditions as RWH1D-3.
  - **RWH2F-1 (F568-4): default.** The unit lands as verified; T3 nf297 line 412 (0x00B32AD0) is restored. Its remaining step is the kept
    row-local `PreRenderLayer(long)`. engine/CEnginePrimitiveRenderer.h already declares `PreRenderLayer(EEngineRenderLayer)` (NF68
    opt-in), so the follow-up is R520-2's port onto that header (F-WH1D-1), not a row-local parameter retype.
  - **RWH2C-1 (F568-1, 0x00734320): hold stands.** NF559-1 reads "whatever its reach, and the address's own landed row defining it too does
    not remove that": the gained `_M_increment` copy that reads NEQ at 0x004292C0 (54 v 44) is a hold, with no carve-out for the four
    instance rows that already define the same copy. One probe is authorised in the next round: the row-level define of the repo's
    0x004292C0 size-owner `_M_increment` block. If it reads EQ, run the definer link next, before any closure work: how the four instance
    rows' own definitions of the four instances resolve is still unanswered, and it decides whether they join the unit.
  - **RWH2C-2: allowed** (six headers, all add-only, new opt-ins), on the gates not yet run. fable_map.h (closure 6,909) needs the token
    equiv over its closure plus an objeq sample led by rows defining the sibling `_NOINLINE` opt-ins. The four
    `StatGetTypeName` spellings are FableWin-only, so they are used as proven one-PDB names.
  - **RWH2C-3: noted.** Five compiles were spent against a budget of two. The next F568-1 brief makes the budget one probe, hard.
  - **Coordinator fixes at landing:** UD's TABLE_CHANGES note and UF's PeekSceneData attribution now say FableWin.pdb only (one PDB set);
    the new CEngineShadowRenderer.h comment says so too. HOLDS line 00b33010 (RWH1D-2) is retired, and UA's datum_witnesses `row_sha1`
    line is replaced, checked against the unit row's raw sha1. No tool applies HASHLIST_CHANGES.tsv: the coordinator applies it by hand.
