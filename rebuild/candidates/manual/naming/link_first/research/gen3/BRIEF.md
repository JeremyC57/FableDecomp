# GEN3: scale the generated link-only names in batches. Brief from main, 2026-12-21.

You are GEN3 and take over from GEN2. Report to main (SendMessage to "main").

## Read first
- EXTRA_RULES.md (tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md): every 2026-12-21 generated-names section, the
  symbol-map section, and "advisor rulings: GEN2 template-member classes (Q1-Q4)" (35870614a5).
- GEN2's brief, state, stem table and tools: rebuild/candidates/manual/naming/link_first/research/gen2/ (committed copy) and its scratch
  $S/gen2 (STATE_GEN2.md is the resume point; env.sh; t5/CLASSES.tsv, t5/RECLASS.tsv; gate_pilot2.sh). GEN1 is under research/gen1.
- The pilot kit GEN_PILOT_2 ($S/codex_review/kits/GEN_PILOT_2): shipped by main (cbe853f516), queued to land. Use it as the pattern.
- $S/lfc/common_brief.md (lane conventions).
- $S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Work in $S/gen3; reuse $S/wt_gen1 (clean;
  sync it to origin/FullDecomp before each build). Disk: keep at least 5 GB free; delete your own gate dirs once main says a kit landed.

## Steps
1. Wait until main tells you GEN_PILOT_2 has landed and a census refresh is FINAL_OK. Until then, prepare: copy GEN2's tools into
   $S/gen3/tools and check that they run from there.
2. Before each batch, re-run tmatch.py / step2.py / classify.py / stems2.py at HEAD (new landings add oracles). Any new or changed
   stem-table line goes to main for approval before it is used. A row whose class changed to an agent class leaves the batch.
3. Batch kits GEN_B01, GEN_B02, ...: 100-200 rows each, rows = CLASSES.tsv i / GX / T-iii / Q-iii with an approved table stem. Exclude
   every $S/p7_inflight/*.txt row except GEN1.txt's (LF21 works LF1.txt by hand), B's claims (B_LIST / SHIPPED / B state), and hp
   active rows. Group rows by family so a kit clears whole families where possible. Build with gen_kit2.py, gate with a copy of
   gate_pilot2.sh. A gate stop means fix the generator, never hand-patch a kit. Write the kit's rows to $S/p7_inflight/GEN1.txt (replace
   the pilot's rows once main says the pilot landed). Report each kit with its FILES.tsv count, moves and link items. One kit in flight
   at a time: build the next only after main says the last one landed and a census refresh is FINAL_OK.
4. Keep a running list for main of the 35 agent-class rows (K / T-ii / Q-ii, with their evidence) and the 102 held deleting
   destructors; do not kit them.
5. The MAP_NAMES respell-only rows from GEN1 ($S/gen1/MAP_NAMES.tsv, 43 rows): after the first batch lands, check each against the
   symbol-map ruling (P1-P3 from out_d1bddab846; never for twins; no Dinkumware spellings) and propose a separate respell kit to main.

## Rules
- Never commit, push, git stash, or touch /home/user/FableDecomp or $S/wt_coord. Never run the landing queue or the census refresh.
- Stop only processes you started. Never pkill cl.exe.
- Never write the user's personal details anywhere. Never copy PDB-derived files into a kit or the repo. No file over 400 KB in a kit;
  no scratch paths (/tmp/claude...) in a kit's README, stage or logs (scrub copied gate logs to $S).
- If your context gets near full, write $S/gen3/STATE_GEN3.md with a RESUME POINT and send a final report.
