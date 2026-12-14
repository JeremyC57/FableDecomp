# 2026-12-14: Codex pass 33, headers, held units and naming changes (Account A)

The owner asked for Codex's pass 33 return to be verified, its held rows prepared by agents and landed here, its headers applied, and all of
Codex's naming changes applied with a filtered regrade. All of that is landed on FullDecomp. Agents prepared and gated every hand-back. The coordinator
landed each one with `tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_naming33.sh` or the hand-back's own `land_check.sh`.

## Landed
- Headers: 317 files, equivalence-proven; 0 landed rows change (`batches/2026-12-14_landing_c33_headers`, spot check of 100 random reaching rows).
- Held units: headunit63, deedunit63, allocatorunit63 (`batches/2026-12-14_landing_c33_held3`). The CSoundEvent unit (`..._c33_csoundevent`) and
  its vftable slots 1/2/3/11 as rows (`..._csoundevent_slots`).
- Naming: 29 groups (905 rows, 902 of 1,351 respell units; g18 / g19 / g31 withdrawn) and table fixes fix1-fix3 (`batches/2026-12-14_landing_c33n_*`).
  653 tracker status moves gross. Closing notes: `pending/2026-12-14_codex_pass33_return/naming/SUMMARY.md`, `RECONCILE.md`, `NOT_APPLIED.tsv` (449 units).
- Follow-on naming from the LHA::CEngine records in Ego_r and FableWin: 25 engine vftable 0x012B2748 rows and seven CSoundEvent renames
  (`batches/2026-12-14_landing_nfo_g01`, `..._nfo_g02`).

## Gates per landing
- Rows + includers regraded under strict leaf.
- pk_all: no gained NEQ copy against the same rows built at HEAD.
- Tracker equal to the agent's EXPECTED_MOVES.
- Residual-binder census with the lane env.
- Real VC7.1 link, vftable and Option S unit checks where the group touched them.

## Problems met (GOTCHAS 2026-12-14)
- A census run without the lane env counted NO_OBJECT as zero binders (fix1).
- The catalog's CRLF was lost through relabel_tab.
- `| tee || stop` never stops.
- Pathspec commits and index.lock waits are needed with two agents on one checkout.
- FABLE_ROOT in a HEAD worktree build.

## Open
- The census limit: 190 deleted table lines were checked only against sources citing their address.
- The owner decisions in naming/SUMMARY.md.
- 15 strict-leaf LEAF_MISMATCH witness rows.
- Follow-on NAME_FIXES.
- 0x00ADE080 (asm header).
- Six extent rows.
- The 128 pass 33 rows of buckets A-D.
- The w23 worktrees (owner).
