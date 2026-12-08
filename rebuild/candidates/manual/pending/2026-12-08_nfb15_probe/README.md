# NFB15 do-while oracle probe (2026-12-08): 0x00D75060 / 0x00EB8900 stay as landed

Agent NFB15 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB15.md`). Its run q592 landed (`batches/2026-12-08_landing_nfb15_q592`).
- The probe is evidence only; no row was edited. Details: AGENT_PROBE_README.md, CLASSIFY.tsv, drafts/.
- The rig was checked first: both landed do-while forms compile byte-identical to retail (4044 and 2964).

## Results
- **0x00D75060: source.** The plain form is 3481, and no forced set reaches retail.
  - At the post-spawn site, retail expands 8 dtors. Only 589 of the budget share is left there, so at most 4 of the 8 fit.
  - Closest: 3753, cs 19.
- **0x00EB8900: one-site only.** The plain form is 2948. It reaches EQ 2964 only when ~CScriptGameResourceObjectMovieBase is forced at one site
  (ordinal 3).
  - Forcing that callee at all 15 sites, as compile order would, gives 3060: the 47-byte dtor fits the share (>= 4743) everywhere, so the budget
    never binds.

## Ruling R-NFB15-1 (coordinator)
- The 0x00EB8900 one-site EQ only reproduces the do-while's own effect. It is not compile-order evidence: compile order cannot select one site
  when the budget never binds.
- Unlike 0x00EEA240 (R-T1B14-2: its forced set mixes an all-sites callee with one site; whether the running total binds there is not measured), the row keeps its per-site "unproven" note. The debt-line draft is not
  applied.
- Both rows stay landed (advisor ruling relayed by B, 2026-12-08). Object mode may still revisit them; both are in its control-set list
  (`pending/2026-12-08_t1b13_objmode`).
