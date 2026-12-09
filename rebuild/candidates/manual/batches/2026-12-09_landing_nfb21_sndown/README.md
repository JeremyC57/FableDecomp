# Landing nfb21_sndown (2026-12-09): the libpk sound-owner rows move onto libpk/CSoundEventManager.h (F-NFB17-2, R-NFB20-2 (b), R-NFB21-1)

Agent NFB21 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB21.md`), coordinator account A. Agent README: AGENT_README.md. Stacked on
`batches/2026-12-09_landing_nfb21_ares`.

- 0x00C13470 moves off its local models onto the header's owned-parts branch. Strict goes from HEADER_POLICY to RELOCATION_MATCH.
- 0x00C11D00 moves onto the same branch. Strict stays HEADER_POLICY on its local CSoundSystem only (`PRIORITY nfb22`). At HEAD it had 4 local
  classes.
- 0x00C25E90: the made-up `?M@C00c25e90` -> `??1CFader@@QAE@XZ` (MATCH; `style` descriptive line).
- 9 funclets are regraded; their sources are unchanged.
- Header opt-ins (add-only, default off):
  - libpk/CSoundEventManager.h: FABLE_RETAIL_CSOUNDEVENTMANAGER_OWNED_PARTS.
  - libpk/CSoundEventSet.h: FABLE_RETAIL_CSOUNDEVENTSET_AGGREGATE. Under R-NFB21-1 the 0x012B3EC8 list is a member, with asserts, and is not
    opaque.
  - libpk/CFader.h: FABLE_RETAIL_CFADER_CTOR_DTOR.
  - ppid (coordinator, old v new for all three): 29 + 9 files, differ_raw 0.
- Table: delete `??1CMember7D8_00c13470@@QAE@XZ 00c25e90 00c13470`, add `??1CFader@@QAE@XZ 00c25e90 00c13470`.
- Gates: pre PASS; lander 12 landed, 0 held; multi-target 21 -> 21; tracker exactly the 1 expected move (00c25e90 split_unknown ->
  agree_descriptive); pk --leaf OK, 0 NEQ; re-witness 13 of 13; post PASS.
- Flag F-NFB21-5 (agent): 0x00C222D0's self is `??0CSoundEventSet@@QAE@JJJ@Z` while 0x00C11D00 binds it as MMM. This goes with nfb22.
