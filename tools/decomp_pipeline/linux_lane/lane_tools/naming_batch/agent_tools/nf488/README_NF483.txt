NF483 tools (2026-11-28). NF482's tools copied in with agentNF482/NF482 -> agentNF483/NF483 (README of NF482 below the line).
New scripts:
  triage483.py      Part B pass 1: per SELF_FLIP_POOL row, class / method, RTTI primary chain, where the model lives, engine-header
                    `virtual M(` lines + #if guards (landed opt-in check), landed includer define block (work/blocks.json), route
                    (B-stub-same / B-stub-renamed / B-nobase / B-MI / B-otherbase / A-own-header), flags (included-by, Option S,
                    local non-override virtuals, pdb_sets=one) -> work/triage_pass1.tsv.
  slots483.py       pass 2 (scan, nohup): clang MS-ABI vftable dump of `struct Z483 : X {}` under each define block; slot of M v the
                    pool's retail slot (R482-2) -> work/triage_slots.tsv.
  triagefin483.py   merges both -> TRIAGE.tsv (+ work/triage_counts.tsv).
  port483.py        generic route-B generator (port_inv482 generalised): stub removal, landed define block (or opt-in defines before
                    an existing include), re-base, re-qualify, field drop below the base end, MI-safe pad, clang layout HEAD == new.
  optin483.py       finds landed opt-ins declaring the members a generated row lacks (clang undeclared-identifier errors).
  mkbatch483.py     gate batch from generated rows (rows/, orig/, selfren.tsv, empty renames.tsv).
  censuscand483.py  self-census candidates (landed sources naming class AND method; reloc_bindings lines of the old self).
  census483.sh      compiles census HEAD objects (defobj.py), no locks.
  prelist483.sh     clang prechecks of a list of HEAD sources (and batch rows / tests).
  status483.py      STATUS.tsv for Part A + Part B.
----- NF482 README -----
NF482 tools (2026-11-28). Most files are copies of NF480's tools with `agentNF480` / `NF480` -> `agentNF482` / `NF482` (untouched
originals in orig480/); paths are this session's scratchpad. New scripts:
  classrank482.py   step 1: merge NF480 + NF481 port-blocked lines + COORD, drop lines fixed at HEAD (fresh OPEN.tsv; control = the
                    agents' `done` lines), expand to every open non-PDB spelling of the targets, stay-off column, bracket-aware PDB class;
                    -> ENTRIES.tsv, work/CLASS_RANK482.tsv.
  port_inv482.py    the CTCInventoryBase class-port generator (route B): global stand-in base -> engine/NInventory_CTCInventoryBase.h
                    under the landed _VTABLE opt-in, derived local model re-padded from 0x130, qualified base calls namespaced; SPEC per row.
  selfcensus482.py  object census: DEF / UND / .rdata relocations naming given symbols across compiled HEAD census objects; --refs writes
                    a finalize-format REFS.tsv (ref_scan rule for table deletes, and the self-flip census).
  gate482.py        gate438 + selfren.tsv (the row's own QAE -> UAE override flip: mapped for DEF set / section keys, not in the UND delta).
  run482.sh         run480.sh with gate482 (defobj -> runpair480 -> gate482 -> namegate438 -> pkgate438 -> linkgate438 -> xrcheck438).
  linkctl482.sh     planted duplicate control for the link gate (copy of a new object linked twice; must report >= 1 duplicate).
  finalize482.py    finalize480 for class ports: RESULTS old = HEAD self, new = PDB self; SELF_SYMBOLS new self; tests/ only if changed.
  sandbox482.py     sandbox480 + self_symbols.tsv copy with SELF_SYMBOLS applied (the tracker reads the self from it).
  trackdiff482.py   full rec.json diff HEAD v dry run (status, tier, pdb_spelling, self_leaf, spellings).
  status482.py      STATUS.tsv for every ENTRIES line (done from batch renames; per-row CTCInventoryBase reasons; shape classes).
  post483.py       after finalize482: new object must DEF the pool pdb_virtual (and not the QAE self); extra holds; held rows -> held/.
