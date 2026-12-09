# Agent NFB29 (2026-12-09): the remaining CSalOpenALVoice slots, the CSalOpenAL platform class cut, then scope 3 (resume after NFB28)

Read `BRIEF_NFB28.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB29`; `W=$S/w23/wt_BEH69` (read-only, no git at all, at the main HEAD named in your start message; it has
  `batches/2026-12-09_landing_nfb28_{oal23,oal2d_gb,mix3d,oalv_gpc}` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb28/` (AGENT_NOTES.md, stage/README.md with exact resume steps and three traps,
  AGENT_HELD / FLAGS / DEBT, SDKCMP_slots.txt) and the four batch READMEs. The work dir `$S/w23/agentNFB28` (tools, runs) is read-only for
  you; copy its tools and repoint them (they name agentNFB28 and carry `--claim NFB28`).
- **Agent DEF72 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF72`: do not touch either.
- **Account B** still lands rows. Check every row against UNMATCHED_ROWS.tsv, the B pools and `batches/*acctB*/rows.txt` before each run.
  B's rows 0x00C724F0 / 0x00C5B7C0 / 0x00C71E10 / 0x00C71E90 / 0x00C4DE00 / 0x00C71870 / 0x00C4D9B0 are regrade-only; 0x00C72D00 (slot 3)
  and 0x00C6AD10 are B's unmatched rows: not yours. On a header carrying B's opt-ins only strictly add-only opt-ins, with ppid over every
  landed includer and B's rows regraded read-only; name each new macro in your hand-back.
- Trap (cost NFB28 a hung cl): never regrade includers of engine/CSalOpenAL.h through FABLE_HDR_OVERLAY; use a sandbox root with the
  headers at their landed paths (`sbx.py`, stage/README.md).
- Standing rulings: R-NFB26-1 (EH-framed / compiler-generated members and bodies that differ from the SDK take basis `slot-position (SDK 2.10
  fork; body differs)`; SDK-identical bodies `one-source:gamecoda-sdk`), RN-NFB28-1 (the same for `??_G`). Census before every table delete;
  RESULTS.tsv `old` / `new` always full symbols; a header change that retires a macro a landed row defines: say so plainly.
- When a delete is refused by the safety check, leave the directory and report it; do not route the delete through another tool.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context. Small closed runs first.

## Scope, in order
1. CSalOpenALVoice slots of 0x012BEE40 still under stand-in selves, one row per run: 0x00C727B0 Stop, 0x00C72800 SetPlayCursor, 0x00C72FE0
   PlayQueue (SDK-identical sequences), then 0x00C72930 Create, 0x00C72620 Release, 0x00C73050 Update (slot-position). Selves go onto
   engine/CSalOpenALVoice.h; the platform model may stay row-local unless you do scope 2 first.
2. The CSalOpenAL platform class cut (F-NFB28-1): vftable 0x012B8C18 = `??_7CSalOpenAL@@6B@`, bound under two stand-in spellings (witnesses
   0x00C55CD0 / 0x00C56370). Then 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (F-NFB28-2, class unknown: prove it or leave it).
3. 0x00C4E1B0 (F-NFB28-4): re-author onto engine/CSalOpenALBuffer.h so the last stand-in binding on 0x00C4DE00 goes.
4. Scope 3 of BRIEF_NFB26: F-NFB25-2 (0x00C33110; 0x00C330F0 has no landed row and is authoring: not yours), F-NFB24-7, F-NFB24-1.
Not yours: 0x00C5CA00 (no landed row), the mixer-kernel cut behind 0x0143BC2C (waits on B's 0x00C6AD10; debt D-NFB28-2).
