NF484 tools (2026-11-29). NF483's tools copied in with agentNF483 / agentNF482 -> agentNF484 and the NF483 owner / comment strings -> NF484
(untouched originals in orig483/; NF483's README in README_NF483.txt). New scripts:
  port484.py        port483.py + the R483-1 (B-nobase) checks, per row, into work/port_<gen>.tsv and batches/<gen>/evidence/layout_<a>.txt:
                    (i) no dropped HEAD field straddles sizeof(base) (sizeof probe per field); an unused pad that does is dropped and
                    reported `unused-pad-straddle-split` (R484-3: NOT accepted without a ruling); (ii) each dropped field the row code
                    names binds a base-subobject field of the same name at the same offset (USE_MISMATCH otherwise); (iii) the derived
                    class adds no vftable slot (clang MS-ABI dump v `struct Z484 : Base {}`), its method is `Leaf::M` at the retail slot,
                    and clang's LLVM defines exactly the pool pdb_virtual. Verdicts LAYOUT_OK / EMPTY_MODEL_OK (HEAD model empty, R484-2) /
                    R483_FAIL / LAYOUT_FAIL / GEN_FAIL. Fixes over port483: the define / include block goes at FILE scope (outside an
                    open namespace or #pragma pack(push)), the base is laid out by a sizeof probe (a base no code needs is never dumped),
                    namespaced leaves use the TRIAGE qualified name in probes. Env switches: RENAME=1 (R483-1: code that named a dropped
                    field names the base header's member at that offset), CHAIN=1 (step 2: drop the row's local duplicate of a class the
                    base header's chain defines, the block moves up to the first dropped definition; layout of each dropped class HEAD v
                    header), PLACEHOLDER=1 (R484-4 variant: drop unused `virtual ... vNN(...);` stand-in slots).
  mkbatch484.py     gate batch from rows of several generator batches (addr:gen pairs) + CATEGORY.tsv.
  run484.sh         run482.sh + the r449d strict check (runpair484s.sh, tag <b>s, own LANDVERIFY_WORK dirs) at the end.
  runpair484s.sh    runpair480.sh with LANDVERIFY_STRICT_HEADERS=1 on both vland launches.
  namegate484.py    namegate438.py gating the NEW row against its NEW self (selfren.tsv) and counting `row does not match` as a FAIL
                    (namegate438 gave a vacuous NO_WORSE for self flips: R484-6).
  finalize484.py    finalize482.py with the B-nobase reason text, the strict check (hold PASS -> HEADER_POLICY) and namegate484's summary;
                    never writes the `; target` binder mark.
  bcheck484.py      step 3 (the (b) rows): `virtual` on the self declaration, VC7.1 HEAD v new census objects, ??_7 / ??_G / ??_E COMDAT diff.
  status484.py      STATUS.tsv for every pool row touched this round.
  pending484.py     ruling-pending batch: ACCEPT -> `HOLD pending R484-k (every gate passed; ACCEPT on a yes)`, SELF_SYMBOLS_PENDING / UNITS_PENDING.
  r1reason484.py    rewrites the B-nobase reason clause per r1 category (empty model / pad split / placeholder) so a flipped verdict is true.
