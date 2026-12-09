# Agent NFB27 (2026-12-09): SalSw unit U2 (the software-voice constructors), then scope 3 (resume after NFB26)

Read `BRIEF_NFB26.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB27`; `W=$S/w23/wt_BEH69` (read-only, no git at all, at the main HEAD named in your start message; it has run
  `batches/2026-12-09_landing_nfb26_u1` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb26/` (AGENT_NOTES.md, `stage/README.md` with the exact U2 resume steps, AGENT_DEBT / HELD /
  FLAGS / RULINGS_NEEDED) and the wave README's NFB24 / NFB25 / NFB26 sections. The work dir `$S/w23/agentNFB26` (tools, shims, stage, runs) is
  read-only for you; its tools are the newest (pkrun.sh skips funclet self lines): copy them. Staged header opt-ins for U2 are in
  `$S/w23/agentNFB25/stage/HEADERS` (CSalSwBaseVoice.h, CSalSwFilter.h); do NOT take that folder's CSalVoice.h, it carries the retired
  FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR block.
- **Agent DEF70 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF70`: do not touch either.
- **Account B is running** (pools in `pending/2026-12-09_b_authoring/`). Check every row against UNMATCHED_ROWS.tsv, the B pools and
  `batches/*acctB*/rows.txt` before each run and put the row list in your hand-back message. B's rows 0x00C724F0 / 0x00C5B7C0 / 0x00C71E10 /
  0x00C71E90 may only be regraded read-only; engine/CSalPlatform.h and CSalRenderDisable.h are B's.
- Rulings answered (coordinator, 2026-12-09):
  - R-NFB26-1: EH-framed destructors of this family take basis `slot-position (SDK 2.10 fork; body differs)`; SDK-identical bodies take
    `one-source:gamecoda-sdk`.
  - R-NFB26-2: the forwarders 0x00C564B0 / 0x00C56850 / 0x00C568E0 / 0x00C3F630 are implicit derived destructors: name each with the class whose
    vftable slot 0 reaches it, as part of U2 or its own run, if the class can be shown; else leave held.
  - R-NFB26-3: a row that defines FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER may name SetBuffer / Release through CSalVoice.h (T3 nf445 annotated).
  - R-NFB25-4: nf370 (0x00C3F600) and nf334 (0x00C3F760) are released for the U2 cut: put them in T3_PULL.tsv.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context. Split U2 if it is large:
  the 0x00C5B1A0 respell to `??0CSalSwBaseVoice` first, then the 2D side, then the 3D side.

## Scope, in order
1. U2 per `stage/README.md`: 0x00C5B1A0 -> `??0CSalSwBaseVoice@@QAE@XZ`, 0x00C3F600 / 0x00C3F640, 0x00C3F760, 0x00C6B9A0, the 3D ctor 0x00C555E0
   (which closes 0x012B8AE0's second name) and slot 24 0x00C54F30 after an SDK compare (F-NFB26-2).
2. 0x00C72600: find its real class (F-NFB26-1); only then the `??_7... -> 012bee40` line. Flag, do not guess.
3. Scope 3 of BRIEF_NFB26 (F-NFB25-2, the listener cut, F-NFB24-1).
