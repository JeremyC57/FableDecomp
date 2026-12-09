# Agent NFB24 (2026-12-09): the SalSw wave toward the ctor unit (`PRIORITY nfb6`, resume after NFB23)

Read `BRIEF_NFB22.md` and then `BRIEF_NFB23.md` in this folder first: environment, rules, gates and hand-back form apply to you unchanged,
with these differences.

- Your dirs: `A=$S/w23/agentNFB24`; `W=$S/w23/wt_BEH69` (read-only, at the main HEAD named in your start message, which has every landing so far).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb23/` (stage/README.md first, then AGENT_NOTES.md, AGENT_HELD / FLAGS / DEBT, evidence/
  SLOT_STATE_after_nfb23.tsv) and the wave README (every ruling, last R-NFB23-2). NFB23's work dir `$S/w23/agentNFB23` (tools incl. sdkcmp2.py
  and qcmp.py, runs) is read-only for you; its tools are the newest. Use sdkcmp2.py, not NFB22's sdkcmp.py (F-NFB23-6).
- Already landed, not yours to redo: `batches/2026-12-09_landing_nfb23_{swleaf,bvleaf,bufsz,create}`.
- **Agent DEF66 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF66`: do not touch either. Its addresses are the script
  ScriptedThingBase rows 0x007E72E0 .. 0x007E7480, the CModeHoverBase rows, 0x008E3720, beh66..60 and the CCrimeSet rows.
- R-NFB23-1: a body with the SDK's exact instruction sequence keeps `one-source:gamecoda-sdk` even when disp8 / disp32 encodings change its
  length; say so in the note. Different instructions take `slot-position (SDK 2.10 fork; body differs)`.
- **0x00C72600 is not yours:** it is not a landed A row and B's notes name it. A unit whose closure needs it stays held; write the question
  in RULINGS_NEEDED.tsv.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. The InitParams cut: 0x00C5BD00 with callers 0x00C551D0 / 0x00C5C2D0.
2. The Create pair: 0x00C5A1D0 + 0x00C596E0 with callers 0x00C556E0 / 0x00C5C1B0 / 0x00C72930.
3. InitQueue 0x00C59BC0 (F-NFB23-1): cut {0x00C59BC0, 0x00C5B250, 0x00C72FE0}; clears D-NFB23-1.
4. The Release / destructor / ctor unit (0x00C5A1F0 / 0x00C59710, the destructors 0x00C3F490 / 0x00C3F3D0 with their ??_G, the ctor
   0x00C5B1A0 with its funclets, the 0x00C6B9A0 respell, binder ports 0x00C3F600 / 0x00C3F760 / 0x00C555E0), as far as its closure allows
   without 0x00C72600. Landing it retires g_mixRing / g_monoRing.
5. F-NFB22-3 (0x00C3C4A0: one spelling), the six F-NFB22-1 rows only where a run already ports them, F-NFB23-2 / -3 / -4, then 0x00C5ACB0's
   own re-author, the g_OpenAL family and slot 19, as far as context allows.

B's 0x00C5B7C0, 0x00C724F0, 0x00C71E10 / 0x00C71E90 stay users only: regrade them read-only on your final tree, never port.
