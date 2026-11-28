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
