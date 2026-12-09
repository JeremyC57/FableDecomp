# Agent DEF65 (2026-12-09): rest of `PRIORITY nfb21`, then the rest of `PRIORITY beh71` (resume after DEF64)

Read `BRIEF_DEF64.md` in this folder first: its environment, rules, gates and hand-back form apply to you unchanged, with these differences.

- Your dirs: `A=$S/w23/agentDEF65`; `W=$S/w23/wt_T1B2` (read-only, at the main HEAD named in your start message, which has every landing so far).
- Resume point: `pending/2026-12-09_def64_held/` (README, AGENT_DEBT / HELD / FLAGS / NOTES). DEF64's work dir `$S/w23/agentDEF64`
  (tools, shims, runs) is read-only for you; its tools are the newest.
- Already landed, not yours to redo: `batches/2026-12-09_landing_def64_{lf3a,lf3b,lf3c,crime1}`.
- **Agent NFB22 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB22`: do not touch either. Its addresses are the SalSw wave
  (CSalVoice / CSalSw* / CSalBaseVoice / CSalOpenAL* / Coda rows), 0x00C5ACB0, the g_OpenAL family, B's 0x00C5B7C0 / 0x00C724F0 (read-only
  regrade) and the libpk sound headers.

## Scope, in order (one run each; hand each back as soon as it passes its gates)
1. **beh71 rest** (scope 2 of BRIEF_DEF64, `pending/2026-12-09_def63_held` README): start here, since nothing of it has been tried.
   - The script Mains (Follow 0x00EEA020, Wait 0x00EEA460, Dig 0x00EEA7C0, Picklock 0x00EEB7B0, GiveChest 0x00EEC410, OpenChest 0x00EEC890)
     and WatchForHeroDeath 0x00EE8FE0: body re-ports onto the headers DEF63 landed.
   - The ~18 row-local CModeHoverBase rows (opt-ins in engine/NCreatureMode_CModeHoverBase.h; pin asserts with FABLE_STATIC_ASSERT_AT,
     re-wrap the joined comment lines if ppid stays identical).
   - 0x008E3720 and the beh66..beh60 lines, as far as the context allows.
2. **nfb21 rest** (D-DEF64-4, -5, -6: the CCrimeSet rows 0x00639590 / 0x0065C146 / 0x0065C2D0 / 0x0065CE56 and the out-of-run made-up
   lines). Mind the R524-1 trap in size-optimised TUs (crime1 README, F-DEF64-5).
3. D-DEF64-2 / -3 (0x0055FC90, 0x0070A570: full re-ports) and 0x00519F50, only if context is left. 0x00698840 stays held on T3 nf300.

Not yours: 0x00743DB0 and FollowThread 0x00EEA240 (new rows), Steal Main 0x00EEBDF0 (HEX_RUN screen), and every owner question listed in BRIEF_DEF64.
