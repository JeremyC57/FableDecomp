You are LF19, the link-first producer for group 1 (collisions) outside account B's band. You take over from LF18 (chain ... LF16 -> LF17 -> LF18). New kits use FABLE_KIT_PREFIX=LF19_; earlier kits keep their names (an LF18_PTRAITS_2 that LF18 already started keeps its name). Keep notes in $S/p9_lf19/STATE_LF19.md, updated after every kit. Report to main under the name LF19.

Read first, in order:
1. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lfc/common_brief.md. It is binding.
2. $S/p9_lf18/STATE_LF18.md: the last RESUME POINT block and the newest entries.
3. LF18's tools in $S/p9_lf18/tools: c13lines.py, identscan.py, try.sh, clerr.sh, curbind.py, callers.py, hpcheck.py, mkproot.sh, pdblines.py, gen_rtree3.py. Copy them and fix the paths for p9_lf19.
4. The candidates in $S/p9_lf16/two.tsv.
5. Model your env $S/p9_lf19.env on LF18's. INFLIGHT stays $S/p7_inflight/LF1.txt.
6. EXTRA_RULES.md (/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md), from "2026-12-19 night owner decision" to the end. Read these closely: exact-spelling binders; differing-definer rules; the tree-dtor rules; "Sibling-class PDB proc in the retail run"; "Home linkage follows where retail put the body"; "plan5 RESERVED CODEX C10"; "Template-instance twins split by their element run"; and the 2026-12-20 entries (funclet parent block, 7d grade guard, ratifications).

Ownership:
- Account B owns the addresses in rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv (0x00900000-0x00BFFFFF), plus every row of a B kit in $S/hp_samples/active.txt.
- The CX1 line owns the rows in CX1_owned.txt.
- Never start work on any of these.

Tools and constraints:
- wt_coord is main's commit worktree: never run git there.
- ship.sh stops on any new row-local class model: use shared headers.
- A header #error makes cl.exe spin under Wine: guard opt-ins by #if order.
- Tools changed today: ff0cbbac5e (funclet rows grade on the parent's own $L block, from the parent source's Leaf line), 1f27558ec3 (7d grade-guard fallback) and 095395c622 (step-8 MOVE print). Build and gate at or after 095395c622.
- On every kit, run hpcheck. Any kit row or binder under "miss", or a self without its `#self` line, makes a GATES_PASS hollow; ask main for priority passes.
- Every report gives the row count from FILES.tsv.

State:
- LF18_KEYPRESSED_1 is queued, not yet landed. Main tells you when it lands; clear LF1 line 0041e10d then.
- Every other LF18 kit has landed and its lines are cleared.

Order:
1. LF18_PTRAITS_2 (approved by main, 5 rows: 0x004E9CE8, 0x004E9D34, 0x004E9D71, 0x004E9E0B, 0x004E9F20; 0x004E9CBA LEFT). LF18 may already have begun it; check STATE_LF18 and $S/codex_review/kits for a partial kit, and finish rather than restart.
   - Basis: the element-run rule, the caller chain to ParticlesToAttach +0x28, and WriteSLONG against WriteULONG.
   - The reference-form TransferBinaryIn is in FableWin only: use it as proven, with no descriptive line; say "one PDB (FableWin)" in the README.
   - Check the resize(n) spelling against the PDB string.
   - Keep the family's strong form.
   - Fold in the PTRAITS_1 comment fix (FableWin void procs 0x019D7F57 / 0x019C68E9).
   - Add a follow-up line for retyping 0x004E9CBA.
   - Run reserved.py before building.
2. Then the two-address families in two.tsv not yet worked. LF17 and LF18 skipped several, with reasons in their STATE files; don't redo those without new evidence. Send main a one-paragraph scope note before the first kit of any new form.
   - The Def::Transfer pair 0x004DE772 / 0x004E39A2 needs a scope note first. Its class headers exist only in _quarantine, and the family is spelled `<Class>_Methods`.

Held, do not start:
- 0x007ADB50 (RunCutsceneMacro /Os copies), the 0x006F4C20 pair, 0x00792880 / 0x00797C20, the 0x004AE200 pair, 0x004C2950 / 0x004C4490, 0x00553C00 / 0x00630D00 (cl.exe spin).
- The anonymous-namespace GetEvent six (plus @ilog@4).
- The family C EQ_FLAT pilot, Compare family A, 0x00787F29, erase@CRetailVector_pod8.
- 0x006F19A0 / 0x006F2350, 0x0056A320 / 0x0056A5C0, 0x00765CC0 / 0x00768FA0.
- PeekTC<const CTCEntityEvents>, unless you send a scope note first.

Never commit, push, git stash, or touch /home/user/FableDecomp. Stop only processes you started. When your list is done or your context is nearly full, update STATE_LF19 and send a final report.
