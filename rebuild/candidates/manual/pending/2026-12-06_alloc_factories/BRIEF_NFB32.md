# Agent NFB32 (2026-12-09): the CSalOpenAL platform class cut, continued (resume after NFB31)

Read `BRIEF_NFB31.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentNFB32`; `W=$S/w23/wt_BEH69` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message; it has `batches/2026-12-09_landing_nfb31_{ool3,src3,lst3,eaxa,eaxb,alc2}` landed).
- Resume point: `pending/2026-12-08_nfb2_salsw_wave/nfb31/` (AGENT_NOTES.md, stage/README.md with the ordered next work and the traps,
  stage/evidence/PLATFORM_CALLER_TABLE.txt, AGENT_HELD / FLAGS / DEBT) and the wave README section NFB31 (rulings RN-NFB31-1..4).
  The work dir `$S/w23/agentNFB31` (tools, runs, shim, SDK objects in x/sdk) is read-only for you; copy its tools and repoint them
  (they name agentNFB31 and carry `--claim NFB31`). Use its fixed `tools/ownchk.sh` and `tools/dnafter.py`, not older copies.
- Rulings that bind you:
  - RN-NFB31-1: a per-member `FABLE_RETAIL_CSALOPENAL_<MEMBER>_OUTOFLINE` switch that wraps an inline B wrote is accepted (B's lines
    byte-unchanged in the `#else` branch, default off, ppid proof).
  - RN-NFB31-2: no consolidated layout branch until B answers in the coordination log; keep one add-only macro per run.
  - RN-NFB31-3: 0x00C4D9B0 is not B's (not in UNMATCHED_ROWS.tsv, in no `*acctB*` batch or B pool; landed 2026-11-08, before the account
    split). Account A may port it in the run that respells 0x00C56420. Still run the ownership check on every row before you touch it.
  - RN-NFB31-4: an out-of-run rewitness target proven by compiling its landed source and reading the relocations is enough; keep the
    REWITNESS_CHECK.txt in the run's evidence.
- Size runs by caller. Where the caller graph forces more than 4 rows (the buffer / error unit), say so and hand the unit back as one run.
- Disk is tight (about 1 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.

## Scope, in order (hand each closed run back at once by message)
1. Cheap sets of `nfb31/stage/README.md` item 1: {0x00C57640 SourceStop + caller 0x00C579C0}; 0x00C4D740 self respell.
2. Item 2: 0x00C56060 SetCaps (name its six globals from the SDK relocations first), then the no-caller virtual slots.
3. Item 4, now open through RN-NFB31-3: the create / release unit with 0x00C4D9B0, vftable 0x012B8C18, ctor 0x00C55CD0, dtor 0x00C56370.
4. Item 3: the buffer / error unit (about 17 rows).
5. Item 5: 0x012B8D98 / 0x00C56E40 / 0x00C56D60 (ends D-NFB31-1 through 0x00C56D70), 0x00C4E1B0, then scope 3 of BRIEF_NFB26.
Not yours: B's unmatched 0x00C72D00 / 0x00C733D0 / 0x00C6AD10, 0x00C5CA00 and 0x00C330F0 (no landed row), the mixer-kernel cut behind 0x0143BC2C.
