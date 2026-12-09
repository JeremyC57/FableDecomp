# run gpa (agent NFB32, 2026-12-09): the platform's resolver onto ?ALGetProcAddress@CSalOpenAL (1 row, self-only)

**Needs at landing:** relabel 1, DESCRIPTIVE_NAMES 1 (new line: the row had none), self_symbols by the lander. No header change.
TABLE_CHANGES, HAND_TABLE_CHANGES, CATALOG_CHANGES, T3_PULL and EXPECTED_MOVES are empty.
**Base:** wt_BEH69 = main 314484b834, no stack; independent of run stop (lands in any order).

| row | self (old -> new) | body |
|---|---|---|
| 0x00C4D740 | `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z` -> `?ALGetProcAddress@CSalOpenAL@@QAEPAXPAE@Z` | m_pGetProcAddress +0xE8, "alGetProcAddress" 0x012B877C, router flag +0x104; defined out of line on B's header as it stands (the header's inline copy is under DIMENSION_PARAMS_PASS31, which the row leaves off) |

## Stated debt (not closed by this run)
The address keeps two tabled spellings: the SDK one (already bound, witness 0x00C71870, now also the row's self) and the stand-in
`?GetProcAddress@CAudioContext@@QAEPAXPBD@Z` (witness 0x00C4D960), which the unported callers still bind. It ends when the last
caller on the row-local model is ported (the buffer / error unit and the create / release unit). Recorded as D-NFB32-1.

## Ownership note
ownchk reports ACCTB(b12b18) for this address: a mention in B's notes, not a landing (evidence/OWNERSHIP.txt). Not in
UNMATCHED_ROWS.tsv or B's pool. The brief names this row in scope item 1.

## Name (one source: inferred, not proven)
`one-source:gamecoda-sdk`: SDK COMDAT 78 / 78 bytes, 23 / 23 instructions, 0 structural, 5 layout-only; the SDK callers' relocations
name the symbol at the matching retail call sites (queue line dec1103 / q4404). The tracker sim shows no move.

## Not clean / inferred
- The HEAD source comment said 76 bytes; the catalog length and the SDK COMDAT are 78 (the row comment now says 78).
- Test is the HEAD standalone test, unchanged, PASS; it still spells its local model `CAudioContext`.

## Gates
evidence/GATES.txt.
