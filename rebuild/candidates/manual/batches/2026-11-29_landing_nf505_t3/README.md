# nf505 T3 (2026-11-29): the 15 anchored initializers' atexit thunks as Option S thin rows, with the tracker rule (R505-6)

There are 15 anchored file-static initializers (`rebuild/oracles/einit_anchors.tsv`). Each registers an atexit thunk, and each thunk
is now an Option S thin row on its initializer: `// Leaf: _$E2` plus an `#include` of the owner's file. The 15 owners are listed
unchanged in rows.txt as the units' owners. Hand-back: `pending/2026-11-29_nf505_handback/batches/T3`, THUNKS.md.

- **land_scripted:** 30 accepted, 30 landed (S members graded under strict leaf), 0 held. Only the 15 thin files change.
- **Thunk addresses (R505-6):** the coordinator reran `einitev505.py` on the landed tree, with the owners compiled at HEAD. 15 of 15
  are OK:
  - the owner's `_$E1` holds exactly one dir32 `_$E2` relocation after a push opcode;
  - the retail push operand there is the thunk;
  - vland's reloc identity names `_$E2` -> thunk.
  
  The verdicts are the same as NF505's EINIT_EVIDENCE.tsv. A body match could not do this: 221 CCharString thunks look alike with
  relocations masked.
- **einit_thunks.tsv:** 15 lines. The owner hashes are rechecked with `naming_status.row_sha1`. No key repeats any of the 13
  existing lines.
- **Table:** 2 deletes, the stand-in datum spellings at 0x013BAD34 and 0x013BAD38 (witnesses 0x012299E0 / 0x012299F0). Those are
  file-static datums, TU-local and not table material (R501-4).
- **Catalog:** 30 relabels, each to its PDB object-list proc name character for character: the 15 thunks
  (`` `dynamic atexit destructor for 'X'' ``) and the 15 owners, whose landed labels ended in a stray backtick (F505-8).
  - Names in the anonymous namespace keep module `` `anonymous namespace' `` with the rest as the leaf. The others take module
    `_global`, as the landed CProgressDisplay initializer does.
  - The edit was made with a tab-safe script (functions.tsv name / module, auto-re-candidates name); build_candidates.ps1 is
    unchanged. All 30 rows regrade RELOCATION_MATCH after it.
- **Tracker rule** (naming_status.py, `anch_th`): a `_$E` thunk closes when its einit_thunks line names an anchored owner, the
  line's hash equals that owner now, and the thunk row includes the owner's file. Compare on today's tree:
  - the rule alone: 0 moves;
  - the rule plus the rows, catalog and lines: exactly the 15 thunks, standin -> agree_std;
  - control (owner 0x0121AB5A's anchor line removed, then restored): exactly 0x0121AB5A and its thunk 0x01228FE3 revert;
    nothing else moves.
- **Re-witness (witness501):** the 15 thin rows are RELOCATION_MATCH; they witness no table line; 0 missing pairs. 0x012299E0 and
  0x012299F0 are the two rows the witness pass left under NF505's locks, so they are done.
