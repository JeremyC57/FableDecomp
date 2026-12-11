# Landing c32x_d6a (2026-12-11): 0x0090EBE0 CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<...>> from the Codex pass 32 return

Agent C32X (unit REGATE:D6); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates.
Codex's source is used unchanged; the test is ported. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x0090EBE0 | CMessageEventManager::FindMostRecentMessage<CFilter_Bind3<CMessageEventFilter_IsOfType, ThingSearchFilter<CThingFilter_In2DRange>, ThingSearchFilter<CThingFilter_IsValidGossipee>>> | RELOCATION_MATCH |

## Test port
Codex's test used a bare `__forceinline` (NOT_PORTABLE). The port uses `fable_compiler.h` + FABLE_FORCEINLINE and defines
`FABLE_TEST_LINK_SUBJECT`, which selects Codex's own linked mode: the test links the row object (hostmodel `links-row`) instead of instantiating
its own copy of the body.

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on the row's own `// Flags:`; test PASS; purity genuine; pk_all 4 EQ, 15 NOADDR,
  0 NEQ, gained-copy check 0 holds; objcheck9 0 bad; full-definer /FORCE link 0 duplicates. The one retail caller 0x0090E5D0
  BanditGossip::Update emits the same 208-byte pick-any copy (same sha1, 0 duplicates; evidence/CALLERS_d6a.txt).
- **Coordinator landing (logs/):** vland --land strict 1 of 1; objcheck 0 bad; manifest relabel `FindMessage` -> CMessageEventManager
  `FindMostRecentMessage<...>` (sibling style; clears the STANDIN_LEAF warning); multi-target 20 -> 20.
- **Tracker:** 0 moves (already agree_pdb through the table), 0 new splits.

## Table
No change.

## Debt
None.

## Bookkeeping
The row leaves UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; its pass 32 RESERVED.tsv line reads `landed`.
