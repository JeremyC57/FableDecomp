# Landing c32w_c3 (2026-12-11): 0x00766DD0 CTCObjectAugmentations::FrameUpdate from the Codex pass 32 return (ruling R-HOSTMODEL item)

Agent C32W prepared this run from the Codex pass 32 return; coordinator account A landed it with `session_kit/batch_template.sh` (route
R56-2) plus the C32 wrapper gates. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x00766DD0 | CTCObjectAugmentations::FrameUpdate (1067 B) | RELOCATION_MATCH |

## What changed against Codex's return (the coordinator's ruling)
"For 0x00766DD0, take the FABLE_TEST_AUGMENTATION_MODEL switch out of the row source and give it a test that links the row object."
- Source: the `#ifndef FABLE_TEST_AUGMENTATION_MODEL` / `#endif` pair around the header block is removed; nothing else changed. No landed row
  source carries a FABLE_TEST_* switch.
- Test: only Codex's link-subject branch is kept, unconditionally. It declares the classes, stubs every callee and links the row object
  (the link resolves `?FrameUpdate@CTCObjectAugmentations@@UAEXXZ` from the row). A 15-bit input mask covers every branch; it prints
  `00766dd0_TEST PASS`. Its inner `#ifndef FABLE_TEST_LINK_CONTAINERS` (stub vector erase / resize) is never defined, so the stubs always compile.

## Gates
- **Agent (evidence/GATES.txt):** RELOCATION_MATCH strict and non-strict on the row's own flags; test PASS under the repo contract; purity
  genuine / genuine; pk_all 11 EQ, 0 NEQ; full-definer link 11 definers, 0 duplicates; vtgate2 OK; objcheck9 0 bad.
- **Coordinator landing (logs/):** vland --land strict 1 of 1 on base flags (no swept tag); objcheck 0 bad; no table change; manifest
  line OK; multi-target 20 -> 20. The extent ends in padding (no BOUNDS line).
- **Tracker:** exactly the 1 expected move (the self to agree_pdb), 0 new splits (logs/tracker.txt).

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
