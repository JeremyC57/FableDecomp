# Agent NFB31 (2026-12-09): the rest of the CSalOpenAL platform class cut (resume after NFB30)

Read `BRIEF_NFB30.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB31`; `W=$S/w23/wt_BEH69` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message; it has `batches/2026-12-09_landing_nfb30_{calc,pause,play}` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb30/` (AGENT_NOTES.md, stage/README.md, stage/evidence/SDK_PLATFORM_NAME_LEADS.tsv,
  AGENT_HELD / FLAGS / DEBT) and the wave README (rulings RN-NFB30-1 / -2). The work dir `$S/w23/agentNFB30` (tools, runs, its re-extracted
  SDK objects in x/sdk) is read-only for you; copy its tools and repoint them.
- **Size runs by caller, not by member**: the verifier refuses one retail address under two spellings in a row (RELOC_IDENTITY), so every
  platform member a caller uses moves in the same run. Keep runs at 4 rows or fewer where the caller graph allows; say so when it does not.
- A row reaches engine/CSalOpenAL.h through engine/CSalOpenALVoice.h (RN-NFB30-1). Never grade a direct includer through a header overlay.
- `FABLE_RETAIL_CSALOPENAL_SOURCE_INLINES` is laid out only where B's QUEUE_API_PASS31 is off; the two do not compile together.
- If a run is built on a base that a landing overtakes, do not hand-patch orig/ or the payload: rebuild the stage from the new base and say so.
- Disk is tight (under 2 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.

## Scope, in order (hand each closed run back at once)
1. The remaining callers of the row-local `CAudioContext` / `g_AudioContext` model, cheapest caller sets first (the leads file gives the SDK
   shape classes; the discriminator between siblings is the function-pointer slot offset matched to the loader strings at 0x00C4D740).
   Include the out-of-line copies 0x00C575A0 / 0x00C725B0 / 0x00C576E0 (debt D-NFB30-3) when their callers move.
2. vftable 0x012B8C18 = `??_7CSalOpenAL@@6B@` and its slots (two stand-in bindings, witnesses 0x00C55CD0 / 0x00C56370); SetCaps 0x00C56060 is
   SDK-identical when bounded.
3. 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (probably CSalOpenALReverb: prove it or leave it), then 0x00C4E1B0 (F-NFB28-4).
4. Scope 3 of BRIEF_NFB26 if context remains.
Not yours: B's rows 0x00C72D00 / 0x00C6AD10, 0x00C5CA00 and 0x00C330F0 (no landed row), the mixer-kernel cut behind 0x0143BC2C.
