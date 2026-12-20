# Account B: paused 2026-12-20 ~23:05Z (owner's instruction)

Both producers finished their kit in progress, then stopped. Nothing is running.

## Committed on FullDecomp-B, not yet landed by A
B_CRCSYMINS_1, B_BONEHEAP_1, B_COMPSURF_1, B_TRACKROUGH_1, B_ALLOCLIGHTS_1, B_PEMITTER_1, B_HEAPPOP_1, B_STDCOPY_1, B_RTREECLEAR_8_2
(plus the earlier batch-3 kits listed in the coordination log). Kits that edit headers land last (batch-3 ruling 4).
Withdrawn (WITHDRAWN.md in the kit folder): B_RTREECLEAR_3, 4, 5, 6, 7 and B_RTREEDTOR_19; the held B_RTREECLEAR_9 is withdrawn too.

## Resume points
- Group 1 (tree audit), state/B1c/STATE_B1c.md: build the prepared kits in state/B1c/prep_kits
  (B_RTREEBASIS_1, B_RTREEDTOR_14_FIX, B_RTREEDTOR_19_2). Audit steps A and C are done; B is analysed.
- Group 2 split_unknown, state/B2/STATE_B2.md section "B2j stop point": next is the 0x00BEF580 port (unblocks 0x00BEE7B0),
  then 0x00B6BAB0 and 0x00B31A30, then the rest of uf2.a. Still deferred: 0x00A02170 / 0x00A02140, 0x00916D50, 0x00B833F0.
- Group 2 split_fixable, state/B3/STATE_B3.md: next are the 0x0098B2C0 port (unblocks 0x0098CF70 / 0x0098D360) and 0x00978250;
  scope 3 (layout-alias families) not started.

## Held, waiting on A (sources in state/B2/held, state/B3)
- B_OPTFACEVEC_1 (k92): per-kit allow line requested after the port failed (R-B2-5, log 9ef0aca557).
- B_SCENEGRIDVEC_1 (k93 / k93b_save): allow line asked for the untouched owner 0x00B94540 (R-B2-6, log 5c038c3ec8).
- B_RTREECLEAR_8_2: A may refuse the provisional reading of ruling (1) (log f557a786a6).
- B_KIDTAGRUN_1: waits for B_WAITMSG_2 to land. 0x009AE5F0 / 0x009B0170 / 0x009B4650 and the 0x009E6600 family: wait for B_SUBDEFRESERVE_1.
- 0x00BCD850 / 0x00BCD950: CArray operator= pick-any debt (log 9029a1b45d).

## Claims
state/inflight/B1.txt, B2.txt, B3.txt are the address claims at pause time (prepared, held, or committed and not landed).
