# T1B13 held rows (2026-12-08)

Agent T1B13 (brief `pending/2026-12-06_alloc_factories/BRIEF_T1B13.md`). No row landed. 4 of the 12 rows in `T1B13_ROWS.tsv` were worked.

- **0x00D0FE80 and 0x00D109F0** are proven compile-order residue (R-T1B13-1), held for object mode. Evidence: `pending/2026-12-08_t1b13_objmode`.
- **0x00D767F0 DoConversations:** size 2884 and frame 0x94 match. 8 slot pairs differ: retail ranks the string-temp slot above `talkingPoint`.
  - 6 spellings left the slots unchanged; 3 changed the code size.
  - Forcing every callee onto the budget path (or only the accepted ones) gives 4140, so this is not the all-budget order.
  - A plain-inline `operator=` forced onto the budget path keeps 2884 with the same 8 pairs.
- **0x00D27D20 DoTheCoolEffects:** oracle only. Its plain terminate-check form is 4107; `~CScriptThing` forced to budget at every site gives 6296.
  A mixed per-site order is untested.
- **Not attempted:** 0x00E8D2D0, and the seven T1B3-held rows.

## Tool: binl/ (account B's c2 inline-decision hook, plus a force)
- `binlf.py` sets esi=0 at c2 0x1078CFCA (`test esi,esi ; je 0x107284A3`) for the callees named in `BINLF_CFG`. That is c2's "callee not yet
  compiled" state, so those callees take the budget path. Run it with `hostf.py`. Oracle only: never a build.
- Gotcha: c2 logs inline decisions BEFORE their function's pipe event. A caller filter keyed on the current pipe name therefore hits the
  previous function.
- Limit: FABLE_FORCEINLINE callees are accepted at 0x1078CFC1, before the hook point, so they cannot be forced.

Next (the agent's suggestion): a mixed per-site budget / heuristic oracle on 0x00D27D20 and 0x00D109F0, then 0x00E8D2D0.
