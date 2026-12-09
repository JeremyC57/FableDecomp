# Agent DEF73 (2026-12-09): DEF72's flagged name fixes, then the naming queue (resume after DEF72)

Read `BRIEF_DEF72.md` in this folder first (and the briefs it names): environment, rules, gates and hand-back form apply to you unchanged, with
these differences.

- Your dirs: `A=$S/w23/agentDEF73`; `W=$S/w23/wt_T1B2` (read-only, no git at all, at the main HEAD named in your start message).
- Resume point: `pending/2026-12-09_def72_held/` (README.md, AGENT_NOTES.md, AGENT_DEBT / FLAGS / HELD / NAME_FIXES) and the nine batch READMEs
  `batches/2026-12-09_landing_def72_*`. The work dir `$S/w23/agentDEF72` (tools, runs) is read-only for you; copy its tools and repoint them.
- **Agent NFB30 runs at the same time** in `$S/w23/wt_BEH69` / `$S/w23/agentNFB30` on the GameCODA sound rows: do not touch either, and take
  no queue line on a `CSal*` / `CCoda*` row.
- Disk is tight (under 2 GB free): delete every sandbox when its gate pass ends; keep your dir under 300 MB.
- Budget: hand each closed run back by message at once; stop starting runs at about two thirds of your context. Small runs first.

## Scope, in order (one run each)
1. 0x0099EC70: self `?GetSubString@CCharString@@QAEPAV1@PAV1@KK@Z` against the two-PDB `?GetSubString@CCharString@@QBE?AV1@KK@Z` that callers
   already bind.
2. 0x004A83A0 / 0x004A8380: probably `??_GCScriptInfoManager` / `??_GCAtmosProcess` (prove from both PDBs, the vtables or callers; else leave).
3. 0x009F7330: two spellings bound (`~CVsyncCallbackTimer`, `~CDynamicTextureList` witness 009c0e50); prove one, respell the other binder.
4. 0x009F03B0: self off the made-up `CodeSections::` namespace onto the global `CCodeSectionManager` (re-port plus its six table lines).
5. A shared header for CTCFineDialogue only if a PDB layout exists (gen_class_headers.py); then port 0x0093D580's two declarations.
6. The full re-port of 0x0070A570 (plan in AGENT_HELD.tsv; mind T3 nf311 on 0x006CB010: leave that line's binding if you cannot resolve it).
7. Then the next open lines of `rebuild/candidates/manual/naming/NAME_FIXES_QUEUE.tsv` after the PRIORITY blocks, cheapest first, A rows only.

Not yours: 0x0055F710 and the duplicate SetConnectionDetails line (asked of B), run lstpb 0x007C5080 (held behind B's T3 line), RN71-2 / RN71-3
holds, 0x00698840 (T3 nf300), 0x00C46860 (R-NFB16-2, owner), and every owner question listed in BRIEF_DEF64.
