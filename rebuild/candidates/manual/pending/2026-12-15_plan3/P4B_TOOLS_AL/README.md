# P4B_TOOLS_AL: gate step 7d accepts an alignment-only leaf difference, measured and improvement-only (ruling R1c)

Tools kit (PLAN4, agent B), from the coordinator's ruling R1c (advisor). The coordinator applies it in an idle gap. **Tracker moves: 0.**
It lets the stand-in thunk rows at unaligned retail addresses become Option S pairs. Right now that is 3 P1 pairs (0x0122A20A,
0x0122AE74, 0x0122AE7E); in all, 56 of the open thunk rows sit at addresses that are not multiples of 16 (the P4B screen,
`pending/2026-12-15_plan3/P4B_EP5/logs/THUNK_SCREEN_REPOOL.tsv`, column aligned16).

## Why

P4B_EP3's first gate stopped at 7d on pair 0x0143E91C / 0x01224CA5 / 0x0122AE74 (`P4B_EP3/logs/gate_P4B_EP3_run1_leafeq_stop.log`).
- The thin row's `_$E2` sits in `.text$yd` with alignment 1: the initializer TU is `#pragma optimize("s", on)`.
- The HEAD stand-in's `.text` has alignment 16.
- Size, raw bytes and relocations under the map are equal.
- Retail's thunk sits at 0x0122AE74, which is 4 mod 16. So the new alignment agrees with retail and HEAD's did not.

## The existing mechanism, read first

leafeq.py and LEAFEQ.tsv have no accept path. LEAFEQ.tsv only carries the leaf pair and the optional callee map, and leafeq.py compared
`(size, characteristics, raw)` as one tuple. So the kit extends leafeq.py and the step-7d caller; it adds no second file or table.

| Patch | File | What |
|---|---|---|
| `patches/01_leafeq_r1c.patch` | `coordinator/kit/leafeq.py` | optional first argument `--retail-addr HEX`. When size, raw bytes and every characteristic bit except IMAGE_SCN_ALIGN (0x00F00000) are equal, and relocations are equal under the map, an alignment difference is accepted only if the retail address is a multiple of the new alignment and not of HEAD's. It prints `LEAFEQ_R1C ALIGN_ACCEPT head align H, new align N: retail 0x... mod N = 0, mod H = r` before PASS. Any other alignment difference fails with its reason (no flag; relocations also differ; not an improvement). Without the flag, behaviour is unchanged. |
| `patches/02_land_check_7d_r1c.patch` | `coordinator/kit/land_check.sh` | step 7d passes the row address as `--retail-addr`. On an accept, it also requires the row's step-4 grade (the strict vland log) to equal HEAD's grade in `git show HEAD:rebuild/oracles/reloc_audit.tsv`, else it stops. It prints `leaf equality <addr>: LEAFEQ_R1C ... step-4 grade X = HEAD X (R1c, measured)` and appends that line to `OUT/LEAFEQ_R1C.txt`, which the kit README lists. |

Both patches pass `git apply --check` at 74d39c86d9. land_check.sh keeps its 100755 mode.

## Tests

- **Fast test** (`test_p4b_tools_al.sh LEAFEQ_PY [WORKDIR]`, `logs/test_p4b_tools_al.log`): **7 passed, 0 failed.** The fixtures are
  synthetic: one tiny TU compiled with cc.py, then its leaf section's characteristics or bytes patched.
  - identical: PASS, no accept line;
  - 16 -> 1 at 0x0122AE74: ALIGN_ACCEPT and PASS;
  - no `--retail-addr`: FAIL;
  - both alignments fit (0x0122AE70): FAIL, not an improvement;
  - the new alignment does not fit (1 -> 16 at 0x0122AE74): FAIL;
  - a byte differs: FAIL;
  - another characteristic bit differs (MEM_WRITE): FAIL.
- **Measured replay on the real pair** (`logs/replay_0122ae74.txt`): the HEAD stand-in row and the Option S thin row compiled with cc.py,
  under the pair's map.
  - The tip's leafeq.py gives `LEAFEQ FAIL` (characteristics).
  - The patched one gives `LEAFEQ_R1C ALIGN_ACCEPT head align 16, new align 1: retail 0x0122AE74 mod 1 = 0, mod 16 = 4` and PASS.
  - Step-4 grade: HEAD's (reloc_audit.tsv) is RELOCATION_MATCH, and the thin row regrades RELOCATION_MATCH PASS. So the 7d grade check holds.

## Not covered (by design)

- 0x0122A460 (P4B_EP5's held pair) differs in raw bytes: a relocation addend moves into the instruction because the stand-in symbol sat at
  the array end. That is not alignment, so R1c does not accept it.
- No other characteristic bit is ever waived, and the accept is never used without the retail-address test.

## Landing

- Subject: `tools: apply P4B_TOOLS_AL, gate step 7d accepts an alignment-only leaf difference when retail's address agrees with the new alignment and not HEAD's (ruling R1c)`
- Apply both patches in `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/`; no landing-script change. After that, the 3
  unaligned P1 pairs ride in the first pool (3) kit.
