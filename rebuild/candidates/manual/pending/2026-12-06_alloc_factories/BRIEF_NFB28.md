# Agent NFB28 (2026-12-09): the OpenAL voice classes, the 3D Mix slot, then scope 3 (resume after NFB27)

Read `BRIEF_NFB27.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB28`; `W=$S/w23/wt_BEH69` (read-only, no git at all, at the main HEAD named in your start message; it has
  `batches/2026-12-09_landing_nfb27_{u2a,u2b,oal}` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb27/` (AGENT_NOTES.md, stage/README.md, AGENT_HELD / FLAGS / DEBT) and the three batch
  READMEs (rulings R-NFB27-1, RN-NFB27-1..4; the pk waiver kinds). The work dir `$S/w23/agentNFB27` (tools, runs) is read-only for you; copy its tools.
- **Agent DEF70 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF70`: do not touch either.
- **Account B**: its hand-authoring agents are stopped, but B still lands rows. Check every row against UNMATCHED_ROWS.tsv, the B pools and
  `batches/*acctB*/rows.txt` before each run. B's rows 0x00C724F0 / 0x00C5B7C0 / 0x00C71E10 / 0x00C71E90 are regrade-only. On a header that
  carries B's opt-ins (engine/CSalOpenALVoice.h, CSalPlatform.h, CSalRenderDisable.h, CSalRenderPan.h) only strictly add-only opt-ins, with
  ppid over every landed includer and B's rows regraded read-only; name each new macro in your hand-back so the coordinator can tell B.
- Standing rulings: EH-framed or compiler-generated members of this family take basis `slot-position`; SDK-identical bodies
  `one-source:gamecoda-sdk`; a T3 line about a row's self respell, when you only port its callee spelling, is set aside by the coordinator:
  say which lines. A header change that retires a macro a landed row defines: say so plainly.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context.

## Scope, in order (small closed runs)
1. The OpenAL 2D / 3D class cut (inferred by NFB27, not proven): vftable 0x012B8CC8 / ctor 0x00C564C0 = CSalOpenAL3DVoice, 0x012B8D48 /
   ctor 0x00C56810 = CSalOpenAL2DVoice, implicit destructors 0x00C56850 / 0x00C568E0 (R-NFB26-2), factories 0x00C56860 / 0x00C56CD0 (T3
   rename2 lines: their self respells are in scope here if the classes are proven). Compare slot bodies with the SDK first.
2. CSalOpenALVoice slots 1 / 2 / 3 / 8 / 9 / 11 / 13 / 14 of 0x012BEE40 still under stand-in selves (A rows only).
3. 0x00C54F30, slot 24 of the CSalSw3DVoice table (`?Mix@CSalSw3DVoice`, basis slot-position; check sibling 0x00C54EA0's identity first).
4. Scope 3 of BRIEF_NFB26: F-NFB25-2 (0x00C330F0 / 0x00C33110), the listener-class cut (F-NFB24-7), F-NFB24-1. Lead: pk shows
   `??3CCodaObjectBase` EQ at 0x00C33100 in the factory funclet objects.
Not yours: 0x00C5CA00 (no landed row; authoring), 0x00C6AD10 (B's unmatched row).
