# Agent NFB25 (2026-12-09): the SalSw Release / destructor / ctor unit (`PRIORITY nfb6`, resume after NFB24)

Read `BRIEF_NFB22.md`, `BRIEF_NFB23.md` and `BRIEF_NFB24.md` in this folder first: environment, rules, gates and hand-back form apply to you
unchanged, with these differences.

- Your dirs: `A=$S/w23/agentNFB25`; `W=$S/w23/wt_BEH69` (read-only, no git at all, at the main HEAD named in your start message).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb24/` (stage/README.md first, then AGENT_NOTES.md, AGENT_HELD / FLAGS / DEBT,
  evidence/CTOR_PROBE.txt) and the wave README (every ruling; the newest are R-NFB24-1..5). NFB24's work dir `$S/w23/agentNFB24` (tools, runs,
  stage/objctor_00c596a0, stage/ctor_core, stage/HEADERS) is read-only for you; its tools are the newest.
- Already landed, not yours to redo: `batches/2026-12-09_landing_nfb24_{initp,createp,initq,objctor}`.
- **Agent DEF67 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF67`: do not touch either.
- 0x00C72600 is A's landed row: a calls-only port in the ctor unit is allowed (R-NFB24-1), with a read-only regrade of B's 0x00C724F0 after.

## Scope, in order (small runs; hand each back by message as soon as it passes its gates, do not wait for the whole unit)
1. Run salvoice: 0x00C596A0 respelt `??0CSalVoice@@QAE@XZ` (SDK COMDAT byte-identical; one-source:gamecoda-sdk descriptive line) with its
   calls-only port onto `??0CCodaObject@@QAE@XZ` (start from NFB24's stage/objctor_00c596a0). Per R-NFB24-5 the README must say that the T3
   nf370 line is to be narrowed to 0x00C3F600 at landing (T3_PULL.tsv stays header-only; write the narrowed line text in the README).
2. Run delobj: 0x00C33100 respelt `??3CCodaObjectBase@@SAXPAX@Z` with its table line (F-NFB24-10), if two-source or SDK evidence holds
   (compare the SDK COMDAT); else a finding.
3. The ctor unit itself, cut into the smallest closed runs its closure allows (headers first as their own run with ppid if that is closed):
   the Release pair 0x00C5A1F0 / 0x00C59710, the destructors 0x00C3F490 / 0x00C3F3D0 with their ??_G (release test written in line,
   R-NFB24-3), the ctor 0x00C5B1A0 with its funclets, the 0x00C6B9A0 respell, binder ports 0x00C3F600 / 0x00C3F760 / 0x00C555E0 / 0x00C72600.
   Before porting: read T3 lines nf285 / nf334 / nf445 / nf370, widen the staged `FABLE_RETAIL_CSALVOICE_PURE_SLOTS` to every retail
   `__purecall` slot of 0x012B8F78, find a header home for the inline empty `~CSalSwBuffer`, and look every unit row up in
   `batches/*acctB*/rows.txt` and UNMATCHED_ROWS.tsv (a B row is a user only: regrade read-only, never port).
4. If context remains: the listener-class respell cut (F-NFB24-7: 0x012B5A84 / 0x012B5A80 one spelling each), then F-NFB24-1.

A T3-held row never goes in a run unless a ruling in the wave README releases it. When your context is about two thirds used, stop starting
new runs and write the hand-back (stage/README.md with exact resume steps).
