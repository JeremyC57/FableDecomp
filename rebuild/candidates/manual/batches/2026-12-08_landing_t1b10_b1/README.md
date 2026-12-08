# Landing t1b10_b1 (2026-12-08): 0x00E83D50 CV_FisticuffsClubScript::ActivateFisticuffsAtNight

Agent T1B10 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B10.md`, queue `PRIORITY t1b10`), batch b1, landed after run fist
(`batches/2026-12-08_landing_t1b10_fist`), which gave its three callees their PDB selves.
- 0x00E83D50 (2,948 bytes): RELOCATION_MATCH PASS under strict headers and strict leaf; test PASS. No header changed, no opt-in, no pragma.
- Pick-any: pk_all 10 EQ / 0 NEQ, pvr 9 EQ / 0 NEQ (logs/). No T3 line.
- reloc_bindings: vland added the three callee lines (0x00E848E0 / 0x00E84980 / 0x00E84A20), each the callee's own self after fist; no RELOC_NAME
  warning. TABLE_CHANGES.tsv is header only.
- Tracker (naming_status dumps before / after): the one change is 0x00E83D50 landed n -> y (agree_pdb).
- Agent state at hand-back: AGENT_NOTES.md. Held so far: 0x00E8D2D0 GhostGrannyHints (27 stack-slot positions, 13 variants; AGENT_HELD.tsv).
  T1B10 continues with 0x00E4E800.
