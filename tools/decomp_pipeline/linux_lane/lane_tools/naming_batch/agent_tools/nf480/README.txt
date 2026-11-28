NF480 tools (2026-11-28). Paths are fixed to this session's scratchpad (S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-.../scratchpad,
agent folder w22/agentNF480). The copied NF438 / NF443 / NF479 tools had their hard-coded 40effb6c session paths, agent names (NF438 /
NF443 -> NF480) and the donor path fixed by sed; the untouched originals are in ../orig_tools/. libclang Python bindings: ../pylib
(pip --target, clang 18.1.8, matching /usr/lib/llvm-18/lib/libclang-18.so.1).

New scripts (NF480):
  entries480.py    ENTRIES.tsv (160-char cut spellings) -> work/census_f.tsv with FULL spellings (table + tracker OPEN.tsv; the PDB
                   spelling itself excluded from the candidates); unresolved prefixes -> work/entries_unresolved.tsv.
  rebind480.py     the generator: NF443's rebind443.py + S1 name screen (both PDB sets, or one set + the landed self Leaf), S2 code-changing
                   retype screen (scalar swaps other than 4-byte int / enum), S3 Dinkumware forms = done-equivalent (NF301), S4 target
                   stay-off (Codex RESERVED, other owners' locks), E1 in-place PDB access (access label + restore + friend), E2 forward
                   declarations decided by libclang declaration order (not bare tokens); writes <out>_BODILESS.tsv (r3 v r450b screen).
  triage480.py     every ENTRIES line -> TRIAGE.tsv (generated / residue + reason / unlocated / ast_error / unresolved) + counts.
  shape480.py      per line: how the wrong spelling differs from the PDB one (scope, name, per-parameter, return, const, access, storage, cc).
  prune480.py      take precheck-failing rows out of a batch (clean.py, lock release, work/pruned.tsv).
  mkb480.py        mkb438.py with locks claimed through naming_batch/lock.sh (owner NF480), never by writing owner files.
  runpair480.sh    runpair.sh without rm (clean.py), `timeout 900` on each vland line, PYTHONDONTWRITEBYTECODE, from work/rsroot.
  run480.sh        one background chain per batch: defobj (definers) -> runpair480 -> gate438 (objgate) -> namegate438 -> pkgate438 ->
                   linkgate438 -> xrcheck438 (each step `timeout 900` on its own line).
  tablescan480.py  ref_scan census prep for a batch's old spellings: candidates (ref_scan's identifier rule, cap 80 = TOO_MANY, kept),
                   locks for the compile, clang precheck of each candidate source + test (failure = excluded, line kept), held-out list;
                   `release` frees the census locks again.
  ref_scan480.py   lane ref_scan.py with an optional explicit candidate column.
  finalize480.py   land_scripted run-dir files in the NF479 layout (RESULTS with `; target`, 5-column SELF_SYMBOLS, UNITS, TABLE_CHANGES
                   only for run-row witnesses, HAND_TABLE_CHANGES for rewitness onto rows outside the run, head/payload.json; oracle kept
                   in work/).
  status480.py     STATUS.tsv for every ENTRIES line from TRIAGE + shape + pruned + batch RESULTS.
Reused unchanged (paths fixed): ast438.py (libclang locator), gate438.py (objgate), namegate438.py, pkgate438.py, linkgate438.py +
link377.py, xrcheck438.py, warncmp.py, defobj.py, nf.py, src.py, prefam.sh, screen438.py.
  raretok480.py    census pass 2: for a TOO_MANY symbol, the landed sources naming its rarest demangled name component that no
                   rebuild/include file names (a sound superset of the referencing rows) -> ref_scan480 explicit candidates.
  witness480.py    census pass 3: a sample (k per symbol) of landed rows that name the identifier AND whose retail bytes reference the target,
                   locked + clang-prechecked, so ref_scan480 can prove a binder (D5) for a rewitness. Never proves a delete.
  sandbox480.py    shadow repo (symlinks; batch rows copied into their shards; reloc_bindings.tsv a real copy) + apply_table copy with
                   FABLE_ROOT=<sandbox> + the tracker (--out <sandbox>/status --dump-rec) for the dry run.
  apply_table_copy.py  unchanged copy of naming_batch/apply_table.py, always run with FABLE_ROOT=<sandbox>.
Census passes for a batch (finalize480 merges them): 1 tablescan480 prep + ref_scan480; 2 raretok480 + ref_scan480; 3 witness480 +
ref_scan480; 4 held-out candidates (test precheck failed) with ref_scan480 --no-tests. Release census locks with tablescan480 release.
Round 2 changes:
  tablescan480.py  census candidates are no longer locked (coordinator 2026-11-28: census compiles take no locks); CENSUS_LOCKS=1 restores it.
  finalize480.py   accepts the data-respell link shape: 0 definers, old names unresolved at HEAD, only the PDB data names unresolved after,
                   duplicates not up (NF302 Q2); the reason carries a link note.
  sandbox480.py    batches without rows.txt (table-only, e.g. t1) are applied table-only.
  classrank480.py  groups port-blocked lines (STATUS + COORD_NEXT_ROUND.tsv) by PDB class -> work/CLASS_RANK.tsv (copied to CLASS_RANK.tsv).
