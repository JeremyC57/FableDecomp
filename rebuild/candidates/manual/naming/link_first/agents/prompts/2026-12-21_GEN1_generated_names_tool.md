# GEN1: the generated-names apply tool, through to one gated pilot kit. Brief from main, 2026-12-21.

You are GEN1. The owner approved generated link-only stand-in names: "Allow generated names". Your job is to build the tool that applies them and take it as far as ONE pilot kit of about 20 rows that passes the full gate. Then stop and report. Report to main (SendMessage to "main").

## Read first
1. The ruling: tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md, the two newest sections: "2026-12-21 owner decision: generated link-only stand-in names" and the amendment that follows it. Read the whole file from "2026-12-19 night owner decision" on for context. Repo: a worktree you make (below), at origin/FullDecomp.
2. RP1's research: rebuild/candidates/manual/naming/link_first/research/pilot/ (REPORT.md, RECIPES.md, VERIFY20.md, FAMILIES.tsv, tools/*.py). The scratch copy with the index and EVIDENCE_ALL.tsv is $S/research/pilot and $S/research/rp1_work.
3. The link-first lane conventions: $S/lfc/common_brief.md (scratch layout, census, gate, kit layout, ship rules). It is binding where it does not conflict with this brief.
4. Worked kit examples: rebuild/candidates/manual/pending/2026-12-2*/*/README.md (landed link-first kits), the kit tool respell_batch.py (prep / build --headers) and the gate tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/land_check.sh.

$S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad.

## Steps, in order. Report to main after steps 4 and 6, and at the end.
1. **Worktree and index.**
   - Make a linked worktree $S/wt_gen1 of /home/user/FableDecomp, detached at origin/FullDecomp.
   - Rebuild RP1's index and evidence at HEAD with RP1's tools, pointed at the current census ($S/census/cache, out/trk/real.json; the census is at d1bddab846 or later). Write outputs to $S/gen1.
2. **Candidate list (tier B only).** Start from R9 plus the same-form R8b / R8c. Exclude:
   - every address in rebuild/candidates/manual/naming/link_first/agents/B/B_LIST.tsv (account B's band);
   - $S/hp_samples/active.txt, $S/p7_inflight/*.txt, and CX1_owned.txt (find it under $S/p7_inflight or the CX1 state);
   - every held pair named in rebuild/candidates/manual/naming/link_first/agents/state/LF19/STATE_LF19.md and LF18's;
   - any row with ANY name evidence (tier A / C);
   - **callee evidence:** R9 rows whose body calls a callee with a proven template / std name (census pairs → that callee's tracker status agree_std / agree_pdb). Those go to agents. Count them.
3. **The identical-object probe (blocking).** Pick about 30 candidate rows covering every symbol shape: free fastcall functions, members of a generic `T`, `extern "C"` stdcall (_Compare@8), VecDel / vector-deleting-dtor, `??1T` dtors, `Release@CIVCP`, `Reset@AutoTinyCountedHandle`. Respell each with a dummy unique name in your own worktree, compile with the catalog flags and toolset (the c32x/fx/cc.py helper or verify_and_land.parity_of), and compare the object to HEAD's.
   - Require identical .text bytes AND identical relocations other than the renamed symbol. Equal grades are not enough.
   - If any shape changes bytes, that shape is excluded and you report it.
4. **FAMILY_STEMS.tsv draft, for main's review.** One line per family / shape: current stand-in spelling (or shape key), proposed stem, the evidence for any class in the stem (vftable owner / RTTI / ctor-dtor table store / typed caller member; "none" means a class-less stem), member count. Keep the rules: descriptive, no propagated catalog label as class evidence, no placeholders. Send it to main and WAIT for approval before step 6.
5. **Tracker status.** Draft a patch to tools/decomp_pipeline/naming_status.py so that names whose descriptive_names.tsv basis is `generated:link-only` get their own status (e.g. `generated_linkonly`), counted apart from agree_descriptive. Test it against a scratch tracker run. Hand the patch to main (agents never commit). Main commits it before the first generated kit lands.
6. **Generator plus pilot kit.**
   - Write $S/gen1/tools/gen_kit.py: candidate list + FAMILY_STEMS.tsv → a kit via respell_batch prep / build. It writes the rename, the DESCRIPTIVE.tsv lines (basis `generated:link-only`), and in each row source a comment saying there was insufficient naming evidence and the name is generated link-only (see EXTRA_RULES), plus EXPECTED_MOVES and README.
   - For ctor / dtor / operator selves the class itself is renamed. That must be a 1:1 rename of the HEAD struct with an identical body. Also write a small check script that proves it (it will become a ship.sh test), and hand it to main.
   - Build ONE pilot kit, GEN_PILOT_1, of about 20 rows of mixed shapes (all shapes that passed step 3). Gate it with land_check (gate slot per common_brief) and run hpcheck ($S/p9_lf18/tools/hpcheck.py). Report the result with the row count from FILES.tsv.
   - A gate stop means fix the generator, never hand-patch the kit.

## Rules
- Never commit, push, git stash, or touch /home/user/FableDecomp or $S/wt_coord. Never run the landing queue or the census refresh. Stop only processes you started.
- Never write the user's personal details anywhere. Never copy PDB-derived symbol-map files into the repo.
- Use $S/gen1 and $S/wt_gen1. Another producer (LF20) works collisions by hand. Don't take its in-flight rows ($S/p7_inflight/LF1.txt), and add your pilot's rows to $S/p7_inflight/GEN1.txt before building.
- If your context gets near full, write $S/gen1/STATE_GEN1.md with a RESUME POINT and send a final report.
