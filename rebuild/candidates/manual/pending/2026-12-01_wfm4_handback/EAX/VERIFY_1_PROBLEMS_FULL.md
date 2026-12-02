# verify_1 full problem list (coordinator copy)

may_land: 00c604e0, 00c4e2f0, 012160c0

- **block 00c52840**: Not landable as handed back. Its VERDICTS line says held (ruling R-WM4EAX-1 is pending), but the run dir has it as ACCEPT in RESULTS.tsv and lists it in rows.txt, UNITS, SELF_SYMBOLS, relabel, CATALOG, DESCRIPTIVE, TABLE_CHANGES and EXPECTED_MOVES. land_scripted would land it unless the coordinator edits the run first. On its own merits:
- Its strict vland is RELOC_IDENTITY, not RELOCATION_MATCH.
- It keeps the `_<addr>` spelling `SetEffectProperty_00c68f90`, which NAME_FIXES_QUEUE line 12016 (land1120nf165) already queues for the SDK name `?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z`.
  Evidence: verify_1/work/un2_st.log: `00c52840 RELOC_IDENTITY - Create` (ProcessChanges -> 00c51a20 labelled CEAXManager::QueueCommit). VERDICTS.tsv shows held while UNITS/EAX/RESULTS.tsv shows ACCEPT. NAME_FIXES_QUEUE.tsv:12016.
- **fix 00c4e2f0**: UNITS/EAX/EXPECTED_MOVES.tsv (and the README's 'if held' list) only describe configuration B: 00c52840 lands, and UNITS and NEW are combined. land_check.py post (stage_tracker, lines 348-355) requires the exact set of moves, so in the configuration VERDICTS actually hands back (00c52840 held) the tracker stage fails.
- There the moves are 00c604e0 standin->agree_descriptive and 012160c0 standin->agree_unverified, not agree_std.
- 00c4e2f0 does not move: it stays split_unknown at 2 spellings.
- After UNITS alone, 00c604e0 is agree_unverified, so a UNITS-stage check also misses agree_descriptive.

What to write: per-configuration and per-stage EXPECTED_MOVES. Also decide whether 012160c0 needs a DESCRIPTIVE line when it lands as agree_unverified; the porter dropped that line on the assumption of configuration B.
  Evidence: verify_1/work/trk.py sandboxes: HEAD (spec_H.json) v config A (spec_A.json, after wfn4-N2). MOVES 2: ('00c604e0','standin','agree_descriptive'), ('012160c0','standin','agree_unverified'). Changed, same status: 00c3c360 20->19, 00c4e2f0 split_unknown 2->2. New or wider splits: []. tools/decomp_pipeline/linux_lane/lane_tools/coordinator/land_check.py:353-355.
- **fix 00c4e2f0**: GATES.md and VERDICTS.tsv say name_gate goes from FAIL(6) to PASS for 0x00C4E2F0, but that is only true when 00c52840 lands too. In the held configuration it is FAIL(1): its self `?CreateEAXListener@CCodaEAX@@AAEHXZ` against binder 00c52840's `?Probe@AudioEnvironment@N00c52840@@QAEHXZ`. That split exists at HEAD with the same count (2), so it is no worse and not a hold. DEBT.tsv has no line for it, and the README calls it 'R-WFM4-4-type debt' without booking it.
  Evidence: verify_1/work/ng/b_A.txt: `FAIL 00c4e2f0 self split_unknown ?CreateEAXListener@CCodaEAX@@AAEHXZ [landed: ?Probe@AudioEnvironment@N00c52840@@QAEHXZ]`, NAME_GATE FAIL (1). verify_1/work/ng/b_B.txt: PASS.
- **note 00c604e0**: Between the UNITS landing and the NEW landing, 0x00C604E0 has only the binder's spelling, with no descriptive line, so it reads agree_unverified. Its name_gate PASS relies on NEW/DESCRIPTIVE.tsv. Land NEW straight after UNITS so the DESCRIPTIVE line travels with the binder's spelling.
  Evidence: verify_1/work/ng/new_A.txt: PASS (DESC self, 3 GUID DEBT lines). ng/new_repo.txt: FAIL(1) against `??0CProgress_00c4e2f0@@QAE@J@Z`.
- **note 00c604e0**: Bookkeeping to update at landing:
- T3_PULL.tsv (NEW/ and UNITS/) cites nf404 line 3059. After wfn4-N2 that line is 3051; it is a column-4 tests note naming only 0x00C3C830, so it is not a hold.
- rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv line 323 still holds 0x00C604E0 (wfm2) and should be closed when the row lands.
  Evidence: grep T3_PORT_QUEUE.tsv shows 3051:nf404 tests respell. HOLDS.tsv:323 shows 00c604e0 wfm2 held.
- **note 012160c0**: The funclet now binds `??3CCodaObjectBase@@SAXPAX@Z` at 0x00C33100, whose landed self is the stand-in `_Forward`. Funclet relocations are not derived into the table, so the tracker does not see this; HEAD bound the stand-in `??3CProgress_00c4e2f0` there. This is not new debt, and F-WM4EAX-3 covers it, including the folded-thunk check.
  Evidence: verify_1/work/pk_4e2.tsv and pk_all --funclet: EQ ??3CCodaObjectBase 00c33100. HEAD sandbox: 00c33100 standin ['_Forward'], unchanged in config A.
