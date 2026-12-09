# Agent DEF68 (2026-12-09): the staged MicroThread rows, the open beh lines, then the rest of `PRIORITY nfb21` (resume after DEF67)

Read `BRIEF_DEF64.md`, `BRIEF_DEF66.md` and `BRIEF_DEF67.md` in this folder first: environment, rules, gates and hand-back form apply to you
unchanged, with these differences.

- Your dirs: `A=$S/w23/agentDEF68`; `W=$S/w23/wt_T1B2` (read-only, no git at all, at the main HEAD named in your start message).
- Resume point: `pending/2026-12-09_def67_held/` (README, AGENT_NOTES.md, AGENT_DEBT / HELD / FLAGS, staged/mtdb), then the def66 / def65 / def64
  held folders. The work dir `$S/w23/agentDEF67` (tools, shims, runs) is read-only for you; its tools are the newest (two tool notes at the
  end of DEF67's report: check SELF_SYMBOLS.tsv is not header-only after mkres.py; fix mktab2.py's note text by hand).
- Already landed, not yours to redo: `batches/2026-12-09_landing_def67_{hover8,sdata,isstop,dsb,mtd}`.
- **Agent NFB25 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB25` on the SalSw sound rows: do not touch either.
- Rulings to know: RN66-1 (identity waiver with symeq proof), RN67-1 (a T3 line about another row's binder: say so, the coordinator sets it
  aside), RN67-2 (a vtgate2 BAD inherited from HEAD does not block; say which lines are inherited).

## Scope, in order (one run each; hand each back by message as soon as it passes its gates)
0. **Owner priority (2026-12-09, R-NFB16-1 answered: "yes, tell A to do it immediately"; COORDINATION_LOG and claim line `0x00C2CC60 granted`):**
   run evdtor: port B's landed 0x00C2CC60 `CEventScript::~CEventScript` (batch `_landing_acctB_b12b16`) onto `libpk/PKCTRRedblackTree.h`, so its
   tree destructor call binds the UAE spelling of 0x00C19250 like A's binders (see `pending/2026-12-09_nfb16_held/` and
   `batches/2026-12-08_landing_nfb16_pkctr2`). Self unchanged, bytes unchanged; regrade the row and every landed source that includes it;
   then the table line `??1PKCTRRedblackTree@@QAE@XZ 00c19250` is deleted (HAND_TABLE_CHANGES if its witness is outside the run) or
   rewitnessed. This is the one B row you may port; nothing else of B's.
1. Run mtdb: 0x009D8630 (`?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ`) and 0x009D85F0 (`??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z`)
   from staged/mtdb, graded and gated for real, with their table lines, relabels and the derived slot lines of the mtd record
   (`batches/2026-12-09_landing_def67_mtd/DERIVED_NOT_APPLIED.tsv`; leave the `??_E` alias line out and say so). vtgate2 should then read OK.
2. The open beh lines, cheapest first: 0x0091CDC0 label check, 0x0093D720 OnReadyToAttack (plan in AGENT_DEBT.tsv), 0x0090082B / 0x0090088F /
   0x009007C7, 0x00C26240, 0x00934100 / 0x008138E0.
3. nfb21 rest (D-DEF64-4, -5, -6: the CCrimeSet rows 0x00639590 / 0x0065C146 / 0x0065C2D0 / 0x0065CE56 and the made-up lines at 00512da0 /
   00639590 / 00638ee0). Mind the R524-1 trap in size-optimised TUs (def64_crime1 README, F-DEF64-5).
4. 0x0055FC90, 0x0070A570 and 0x00519F50, only if context is left. 0x00698840 stays held on T3 nf300.

Not yours: 0x00743DB0 and FollowThread 0x00EEA240 (new rows), Steal Main 0x00EEBDF0, and every owner question listed in BRIEF_DEF64.
When your context is about two thirds used, stop starting new runs and write the hand-back.
