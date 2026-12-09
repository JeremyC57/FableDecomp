# Agent NFB23 (2026-12-09): the SalSw wave from step 04 (`PRIORITY nfb6`, resume after NFB22)

Read `BRIEF_NFB22.md` in this folder first: its environment, rules, gates and hand-back form apply to you unchanged, with these differences.

- Your dirs: `A=$S/w23/agentNFB23`; `W=$S/w23/wt_BEH69` (read-only, at the main HEAD named in your start message, which has every landing so far).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb22/` (stage/README.md first, then AGENT_NOTES.md, AGENT_HELD / FLAGS / DEBT) and the
  wave README (every ruling, last R-NFB22-1). NFB22's work dir `$S/w23/agentNFB22` (tools, shim, stage, evidence, runs) is read-only for you;
  its tools are the newest. Its closure oracle (x/refgraph.tsv, x/cuts.tsv) was deleted with its sandboxes: regenerate it.
- Already landed, not yours to redo: `batches/2026-12-09_landing_nfb22_{flipa,flipb,srcv,cur}`.
- **Agent DEF65 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF65`: do not touch either. Its addresses are the beh71 rest
  (script Mains, CModeHoverBase rows, 0x008E3720, beh66..60) and the nfb21 rest (CCrimeSet rows, 0x0055FC90, 0x0070A570, 0x00519F50).
- **SDK names:** before you write a descriptive line with basis `one-source:gamecoda-sdk`, compare the retail body with the SDK COMDAT
  (NFB22's evidence/SDKCMP_six.txt method). Same length with displacement-only differences keeps that basis; a different body takes
  `slot-position (SDK 2.10 fork; body differs)` (R-NFB18-1, R-NFB22-1). Say which in the note.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. Steps 04-06 of the wave, by the cuts that close alone (nfb22/stage/README.md), working toward the held ctor unit 0x00C5B1A0: the 10
   CSalSwBaseVoice selves its vftable emitter still lacks (dtor, ??_G, Create, Release, PlayQueue, Update, SetPlayBuffer, InitParams, Mix,
   StartRunOut), then the CSalBaseVoice / CSalVoice level, the respells of 0x00C59BA0 / 0x00C5CE00 / 0x00C6B9A0 and the binder ports of
   0x00C3F600 / 0x00C3F760 / 0x00C555E0. Land the ctor unit when its closure is complete; it retires g_mixRing / g_monoRing.
2. F-NFB22-2 (0x00C5C290 as `?InitPlay@CSalSw2DVoice@@MAEXXZ`, with the 0x00C5CE00 cut), F-NFB22-3 (0x00C3C4A0: one spelling), F-NFB22-1
   (drop the unused `extern g_mixRing` lines only in rows a run already ports).
3. 0x00C5ACB0, the g_OpenAL family, slot 19, as far as context allows.

B's 0x00C5B7C0, 0x00C724F0, 0x00C71E10 / 0x00C71E90 stay users only: regrade them read-only on your final tree, never port.
