# Agent DEF75 (2026-12-09): the naming queue, continued (resume after DEF74)

Read `BRIEF_DEF74.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF75`; `W=$S/w23/wt_T1B2` (read-only, NO git at all, not even read-only commands; at the main HEAD named in
  your start message; it has all six `batches/2026-12-09_landing_def74_*` landed).
- Resume point: `pending/2026-12-09_def74_held/` (README.md with rulings RN74-1 / RN74-2, AGENT_NOTES.md, AGENT_HELD / FLAGS / DEBT). The work
  dir `$S/w23/agentDEF74` (tools incl. qcand.py, bchk.sh, rowchk.sh, allgates.sh; runs) is read-only for you; copy its tools and repoint them.
  `rowchk.sh` misses B rows landed in hand3c / landB batches: also run `bchk.sh` and grep every file of `batches/*acctB*` for each row.
- **Agent NFB32 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB32` on the GameCODA sound rows: do not touch either, and take
  no queue line on a `CSal*` / `CCoda*` row.
- A pk gate that reports a leaf-referenced NEQ pick-any copy as "not identical in HEAD and new" stops the landing: when a run respells a
  callee inside such a same-TU stand-in body, say so in the run README (which copies, why only the relocation symbols differ).
- Keep reading short; hand each closed run back by message at once; stop starting runs at about two thirds of your context. Small runs first.
- Disk is tight (about 1.4 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.

## Scope, in order (one run each)
1. 0x01436E24 GPEnvironmentDef: the seven A binders (RN74-2 (a): witness move; B's 0x00B53F60 untouched).
2. RN74-1: the research run on 0x013B7D70 (GRenderFrame vs GWorldFrame), then the respell of the losing binders.
3. The next naming-queue candidates from DEF74's NOTES.md / qcand.py: the NEngineInternal globals (GPPrimitiveOcclusionManager,
   GPDisplayManager, GPEngineWorldMap), 0x00859A20 FinishAction (read T3 nf374 first), 0x005D94B0 CacheDef (binder 0x005D97F0 has a T3 nf303
   census line), the 0x009E2560 TransferOut family (about 35 rows: split by caller into runs of at most 8), and why queue lines
   671 / 5192 / 5213 / 7484 still read partial after tin.
4. Small flagged fixes: 0x009F0240 and its binder 0x009F02C0 (non-PDB GetSectionDesc spellings); 0x009F0E30 / 0x009F0D90.
5. The full re-port of 0x0070A570 (plan in `pending/2026-12-09_def72_held/AGENT_HELD.tsv`; mind T3 nf311 on 0x006CB010).
6. A shared header for CTCFineDialogue only if a PDB layout exists; then 0x0093D580's two declarations.

Not yours: everything BRIEF_DEF74 lists as not yours, plus 0x00B03CA0 (T3 pickany_d2inlS15) and 0x01436E74 GPSubPrimitiveRenderer (T3 nf300).
