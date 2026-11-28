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
