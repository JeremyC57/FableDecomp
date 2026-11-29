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

----- NF486 (2026-11-29) -----
Copies of NF484's tools with agentNF484 -> agentNF486 and lock owner NF484 -> NF486 (untouched originals in orig484/). New scripts:
  pool486.py        recompute the pool's open rows v rebuild/oracles/self_symbols.tsv, lock owners, NF487 batch rows -> work/pool_open.tsv.
  reserved486.py    stay-off sets: pending/*/RESERVED.tsv + standing held rows -> work/reserved486.txt; T3_PORT_QUEUE mentions -> work/t3mention486.txt.
  mkbatch486.py     gate batch from generated sources in a directory (step 1: work/bcheck); rewrites a full mangled `// Leaf:` equal to the old
                    self into the pool pdb_virtual.
  blocks486.py      the distinct define sets landed includers use before `#include "engine/<h>"` (blocks.json entries).
  viaspec486.py     R484-5 specs: per via row the direct base's header and its landed includers' define sets FILTERED to the macros the header's
                    include chain tests; work/via_v<k>.spec. Its sets_for() is reused for the (d) rows and the re-parent check.
  scanspec486.py    step-3 scan spec over every open route-B row (stub from the TRIAGE reason, block from the reason's guards).
  port486.py        port484.py with NF486 / 2026-11-29 provenance comments (port484 hard-codes NF484).
  errscan486.py     every clang error of each failed row's last probe, classified (MISSING_MEMBER / ACCESS / CHAIN / INCOMPLETE / UNDECL ...)
                    -> work/blockers_<gen>.tsv + a per-class rank.
  rank486.py        merges the blockers, checks each wanted member against Ego_r / FableWin / Ego_d names and the PDB layout -> HEADER_RANK.tsv
                    (add-only candidates v stand-in names v access lines) and ROW_BLOCKERS.tsv.
  selfcensus486.py  self census: DEF / UND of the old and new self in compiled HEAD census objects (+ reloc_bindings lines of the old self).
  finalize486.py    finalize484.py with the route text from batches/<b>/route.txt (and the `%` precedence fix for a composed template).
  status486.py      STATUS.tsv for every pool row touched this round.
  track486.sh       tracker dry run HEAD v b1+b2+b3 (sandbox482 x2 + trackdiff482).
Pipeline per batch: test prechecks (absolute paths) -> lock.sh -> HEAD/new/test prechecks -> nohup run484.sh <b> -> namegate484.py <b> ->
censuscand483.py + census483.sh -> selfcensus486.py -> linkctl482.sh -> finalize486.py -> post483.py.

----- NF488 (2026-11-29) -----
NF486's tools copied with agentNF486 -> agentNF488 and lock owner NF486 -> NF488 (originals in orig486/); nf.py's grade lock check "NF484" -> NF488.
release438.sh is NOT used (it writes owner files directly): locks only through naming_batch/lock.sh. New scripts:
  bcheck488.py      bcheck484.py with the `virtual` insertion placed after an access label on the declaration's line (`public: bool F();`).
  bc488.sh          background VC7.1 census of work/b_rows.txt: HEAD (BH) and work/bcheck/<a>.cpp (BN) objects, then bcheck488 cmp (no locks).
  layout488.py      R484-1 layout condition: clang MS-ABI record layout of the self's class HEAD v <dir>/<a>.cpp (SAME / DIFF / NO_DUMP), dumps
                    in <dir>/layout_<a>.txt, <dir>/LAYOUT.tsv.
  split488.py       NF486's GENERATOR/LAYOUT rows (address rows of ROW_BLOCKERS.tsv only) split by cause -> work/gen_split.tsv.
  port488.py        port486.py + BASEDROP=1 (a B-nobase row's bodiless callee declaration of the direct base is dropped for the base header,
                    route B), STUBRENAME=1 (stand-in-member respell pilot: code naming a stub-base member names the header base's member at
                    the same offset, one candidate), TB=1 (traceback on a generator exception), NF488 provenance comments.
  linkgate488.py    linkgate438.py with the selfren.tsv old / new self in the watch set (new self DEFINED, old self not).
  link488.sh        linkgate488 then linkctl482 (planted duplicate control), background.
  pipe488.sh        the gate chain after the prechecks: run484 -> link488 -> censuscand483 + census483 -> selfcensus486 -> namegate484.
  finalize488.py    finalize486.py with NF488 provenance strings.
  access_fix488.py  access_fix.py + --dry (no compile: SKIP reasons + GENERATED rows into <work>/RESULTS.tsv) + per-row wide-stage reasons
                    (<work>/WIDE_WHY.tsv). Run from work/rsroot (repo symlinks) with an absolute <work> in the agent folder.
  acctriage488.py   step 4 triage -> ACCESS_TRIAGE.tsv (letter change bucket x access_fix reason, slot, RTTI label class).
  status488.py      STATUS.tsv for every pool row NF488 touched + TRIAGE.tsv (the 48 generator rows by cause and outcome).
  track488.sh       tracker dry run HEAD v b1+b2 (sandbox482 x2 + trackdiff482).
Pipeline per batch: test prechecks (nf.py pre, absolute paths) -> lock.sh NF488 -> HEAD/new/test prechecks -> nohup pipe488.sh <b> ->
finalize488.py <b> -> post483.py <b> -> layout488.py (b1) / port evidence (b2).
