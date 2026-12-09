# Agent NFB30 (2026-12-09): the CSalOpenAL platform class cut, then the leftovers (resume after NFB29)

Read `BRIEF_NFB29.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB30`; `W=$S/w23/wt_BEH69` (read-only, no git at all, at the main HEAD named in your start message; it has
  `batches/2026-12-09_landing_nfb29_{stop,spc,pq,create,release,update}` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb29/` (AGENT_NOTES.md, stage/README.md, stage/evidence with the SDK relocation leads,
  AGENT_HELD / FLAGS / DEBT). The work dir `$S/w23/agentNFB29` (tools, runs) is read-only for you; copy its tools and repoint them.
- **Agent DEF72 (or its successor) runs at the same time** in `$S/w23/wt_T1B2`: do not touch it or its agent dir.
- Ruling RN-NFB29-1: a body that is the SDK's instruction sequence once the compare is bounded to the row length (`RLEN=` of sdkcmp2.py)
  takes basis `one-source:gamecoda-sdk`. Always pass the row length: without int3 padding after the row the tool reads into the next function.
- Disk is tight (about 1 GB free): never keep a sandbox after its gate pass; keep your dir under 300 MB.

## Scope, in order (small closed runs; hand each back at once)
1. Audit (F-NFB29-1), no row change unless a basis is wrong: re-run the SDK compare with `RLEN=` for every landed row of this family whose
   descriptive_names basis says `body differs`. Hand back one table (address, symbol, old verdict, bounded verdict) and, where the bounded
   compare is SDK-identical, a run that only replaces the descriptive_names line (basis `one-source:gamecoda-sdk`).
2. The two voice members reached through row-local binders (D-NFB29-1): 0x00C72E00 = `?CalcParams@CSalOpenALVoice`, 0x00C72C40 =
   `?UpdateQueue@CSalOpenALVoice` (leads from SDK call-site relocations: prove them by body compare), then respell the callers pq / update.
3. The CSalOpenAL platform class cut (F-NFB28-1, D-NFB29-2): vftable 0x012B8C18 = `??_7CSalOpenAL@@6B@` under two stand-in bindings
   (witnesses 0x00C55CD0 / 0x00C56370); members SourcePause 0x00C72560, SourcePlay 0x00C575F0, ALGetProcAddress 0x00C4D740, global g_OpenAL
   0x0143BDB0 (the last two already carry B's real spellings beside the stand-ins). About 12 rows: cut it into runs of at most 4 rows, each
   closed (one name per address after the run, or a moved witness and a stated debt). engine/CSalOpenAL.h is B's header: add-only opt-ins,
   ppid over every includer, B's rows regraded read-only in a sandbox root (never through an overlay).
4. 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (probably CSalOpenALReverb: prove it or leave it), then 0x00C4E1B0 (F-NFB28-4).
5. Scope 3 of BRIEF_NFB26 (F-NFB25-2, F-NFB24-7, F-NFB24-1) if context remains.
Not yours: B's rows 0x00C72D00 / 0x00C6AD10, 0x00C5CA00 and 0x00C330F0 (no landed row), the mixer-kernel cut behind 0x0143BC2C.
