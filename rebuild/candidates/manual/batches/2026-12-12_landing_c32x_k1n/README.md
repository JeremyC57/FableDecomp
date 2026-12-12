# Landing c32x_k1n (2026-12-12): four Codex pass 32 rows on top of the S1A respells (k1 / k2)

Agent C32X (slice S1A, new-row run k1n); coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32
wrapper gates (`tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_c32.sh`), on top of `batches/2026-12-12_landing_c32x_k1` /
`_k2` (same commit), whose respells the rows bind. Codex's sources; tests ported. Agent README: AGENT_README.md.

| address | row (names in Ego_r + FableWin) | grade (strict + plain) | test |
|---|---|---|---|
| 0x0072FB70 | CTCDummyVillager::FrameUpdate | RELOCATION_MATCH | PASS (row source + fixtures) |
| 0x0091B570 | CAIStateGroup_SeekPerceivedThing::Update | RELOCATION_MATCH | PASS (row source + fixtures) |
| 0x009F73C0 | OnPostSwapScreens (CVsyncCallbackTimer statics) | RELOCATION_MATCH | PASS (row source + fixtures) |
| 0x00CBF7FE | PlayCutsceneSound | RELOCATION_MATCH | PASS (model-only, R-HOSTMODEL) |

## Gates
- **Agent (evidence/):** strict (headers + leaf) and plain on each row's own `// Flags:`; tests PASS; purity genuine; no banned token;
  objcheck9 0 bad; full-definer link 0 duplicates; a real VC7.1 link of all S1A objects without LNK2005 (s1a group evidence in AGENT_README).
  pk_all replayed with k1 / k2 landed (postpk): 0 failing rows; the four gained copies (push_back, for_each, ~_List_base,
  GetAllTCsInRoughArea) read EQ once k2's selves are in, each byte-identical to its definer (k2 0x0062E7E0 / 0x0091B890 / 0x0091B910, landed
  0x0091BA40). Seven table adds that k1's replaces already create were dropped before landing (evidence/TABLE_DUPS_DROPPED.tsv).
- **Coordinator landing (logs/):** vland --land 4 wins of 4; objcheck 0 bad; manifest relabel 0x0091B570; multi-target 20 -> 20; one table
  `add` already present (MISS dup add, an `_Rb_tree::_M_find` pair).
- **Tracker:** exactly the 2 expected moves (0x0072FB70, 0x0091B570 `-` -> agree_pdb), 0 new splits.
- **Coordinator note:** the wrapper's flags step first stopped on 0x009F73C0 / 0x00CBF7FE (`// Flags: /O2 /Oy /W3`, catalog none): a check
  defect (the catalog omits the lane default BASE_FLAGS), fixed in c32book.py; the remaining steps (flags, manifest, tracker) were then run
  by hand with the same commands. BOUNDS.tsv here is a length note (0x0091B570 498 B, then 14 bytes of int3), not a new start: kept in the
  record only.

## Debt
- R-HOSTMODEL: 0x00CBF7FE's test models the macro lookup and the per-item dispatch and does not link the row object (DEBT.tsv).

## Bookkeeping
The rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
