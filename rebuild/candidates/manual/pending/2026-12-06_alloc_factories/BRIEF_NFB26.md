# Agent NFB26 (2026-12-09): SalSw unit U1 (Release / destructors / `??0CSalBaseVoice`), then U2 (the Sw ctors) (`PRIORITY nfb6`, resume after NFB25)

Read `BRIEF_NFB22.md`, `BRIEF_NFB23.md`, `BRIEF_NFB24.md` and `BRIEF_NFB25.md` in this folder first: environment, rules, gates and hand-back
form apply to you unchanged, with these differences.

- Your dirs: `A=$S/w23/agentNFB26`; `W=$S/w23/wt_BEH69` (read-only, no git at all, at the main HEAD named in your start message).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb25/` (stage/README.md is the step list; AGENT_NOTES.md, AGENT_HELD / FLAGS / DEBT,
  evidence/IDENT_00c3f600_00c3f760.txt) and the wave README (every ruling; newest R-NFB25-1..4). The work dirs `$S/w23/agentNFB25` and
  `$S/w23/agentNFB24` (tools, runs, stage/ctor_core, stage/HEADERS) are read-only for you; NFB25's tools are the newest (catflags.py; thin
  rows need their CATALOG_CHANGES flags in the sandboxes, F-NFB25-5).
- Already landed, not yours to redo: `batches/2026-12-09_landing_nfb25_{salvoice,delobj}` and everything before.
- **Agent DEF68 runs at the same time** in `$S/w23/wt_T1B2` / `$S/w23/agentDEF68`: do not touch either.
- **Account B is running again** (hand-authoring unmatched rows; pools in `pending/2026-12-09_b_authoring/`). engine/CSalSw*.h is claimed by
  A and read-only for B. Before each run, check every row against UNMATCHED_ROWS.tsv, the B pools and `batches/*acctB*/rows.txt`.
- Budget: your predecessors ran out of context before this unit. Spend none on re-deriving what stage/README.md and the IDENT file already
  state; start compiling early; hand back each closed run by message at once.

## Scope, in order
1. Unit U1, following stage/README.md steps a to f, cut into the smallest closed runs (headers with ppid can be the first run if closed):
   0x00C59BA0 (natural TU; 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 become thin rows of it and `FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR` is
   retired, R-NFB25-3), 0x00C3F3D0 + thin 0x00C3F470 / 0x012151E0, 0x00C59710, 0x00C5A1F0, 0x00C3F490 + thin 0x00C3F5A0 / 0x01215200 /
   0x01215208 (release test in line, R-NFB24-3), binder ports 0x00C5B1A0 (self stays), 0x00C72600 (R-NFB24-1), 0x00C564B0 / 0x00C56850 /
   0x00C568E0, 0x00C3F620 / 0x00C3F630, 0x00C55130. Regrade B's 0x00C724F0 / 0x00C5B7C0 read-only on the final tree.
2. Unit U2 (R-NFB25-4 releases T3 nf370 and nf334 for this cut): `??0CSalSwBaseVoice` 0x00C5B1A0 with its funclets, `??0CSalSwVoice`
   0x00C3F600, `??0CSalSw2DVoice` 0x00C3F760, `??0CSalSw3DVoice` 0x00C555E0, `??0CSalSwFilter` 0x00C6B9A0 and the two statics (retires
   g_mixRing / g_monoRing). T3_PULL.tsv carries the nf370 and nf334 lines.
3. If context remains: F-NFB25-2 (0x00C330F0 / 0x00C33110), the listener-class cut (F-NFB24-7; regrade 0x00C33100 after it), F-NFB24-1.

When your context is about two thirds used, stop starting new runs and write the hand-back (stage/README.md with exact resume steps).
