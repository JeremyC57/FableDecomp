# GEN2: fix and re-gate the generated-names pilot, then scale. Brief from main, 2026-12-21.

You are GEN2 and take over from GEN1. Report to main (SendMessage to "main").

## Read first
- EXTRA_RULES.md (tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md). Read the three newest generated-names sections closely, especially the 2026-12-21 amendment "generated names and template-member bodies", plus "the symbol map outranks the old catalog labels".
- GEN1's brief, state and tools:
  - rebuild/candidates/manual/naming/link_first/research/gen1/ (BRIEF.md, STATE_GEN1.md, FAMILY_STEMS.tsv, tools/, probe/PROBE.tsv);
  - its scratch: $S/gen1 (CANDIDATES.tsv, EXCLUDED.*.tsv, MAP_NAMES.tsv, kitwork);
  - its gated but HELD pilot: $S/codex_review/kits/GEN_PILOT_1 (20 rows; README lists them).
- $S/lfc/common_brief.md (lane conventions). The symbol map: $S/codex_review/symbol_map/out_d1bddab846 (fixed rebuild), with out_7eefa5473e as the older map.
- $S = /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Use $S/gen2 and a fresh linked worktree $S/wt_gen2 at origin/FullDecomp. GEN1's $S/wt_gen1 may be reused if clean.

## Why the pilot is held
- Row 0x0040D850 `?Release@CIVCP@@` describes itself as `CIVCountedPointer<T>::Release`, and the PDB sets hold 30 `Release@?$CIVCountedPointer` instances. GEN1's evidence filter worked per address and never asked whether the body is a known template member whose instance type is the only unknown.
- Likely the same: 0x007BE66A and 0x0042A6C3 (CIVCP), 0x006D36F0 and 0x0072E630 (AutoTinyCountedHandle), 0x007E6CA0 (Clear@List), and the scalar deleting destructors (retail spelling ??_G<Class>).

## Steps
1. **Template-member check (blocking).** For every candidate body, mask-compare the retail bytes against every donor function (Ego_r, FableWin), keeping many-to-many hits. Check whether the symbol map's match_bytes.py output already has them ($S/codex_review/symbol_map/out_d1bddab846/bytes_pairs.tsv.gz) and combine.py drops them as ambiguous. For STLport shapes, compare against landed agree_std rows (census cache plus LANDED_STATE), because the donors use Dinkumware.
   - Classify each candidate:
     - (i) no template / known-member match: stays a generated candidate;
     - (ii) matches one template member X<T>::m and some evidence fixes T (callers' typed members, binders, element run, vftable): goes to the agent list with that evidence;
     - (iii) matches X<T>::m and nothing fixes T: a generated name under the amendment. The stem is the real member name, the note says "instance of X<T>::m, T not determinable", and the basis is `generated:link-only:template=X::m`.
   - Report the counts per family to main before step 3.
2. **CTCCarryable_OnKill (81).** Compare each body with 0x0079F070 / 0x00566BA0 / 0x00720130, which landed as `std::_Rb_tree<..>::clear()` in CX1_RTREECLEAR_1. Matching rows are tree clears: (ii) if their _M_erase callee is named, otherwise (iii).
3. **Stems keyed on body hash.** Rebuild FAMILY_STEMS.tsv keyed on (spelling, masked-body hash). The generator (gen_kit.py) refuses any row whose hash is not in the reviewed table. Send the new table to main and WAIT for approval.
4. **Rebuild and re-gate the pilot** as GEN_PILOT_2 (about 20 rows; may reuse GEN_PILOT_1's rows that stay in class (i) or move to (iii)). Use the template stems where they apply. Keep the class-rename path off. A census refresh is running now at f39d5cb805; gate after main sends FINAL_OK, because rows 0x00566BA0 / 0x0079F070 were stale and blocked 3b.
   - Report with the FILES.tsv row count.
   - A gate stop means fix the generator, never hand-patch the kit.
5. After main ships the pilot and it lands: batches of 100-200 rows per kit. Wait for main's go-ahead and a census refresh between kits.

## Rules
- Never commit, push, git stash, or touch /home/user/FableDecomp or $S/wt_coord. Never run the landing queue or the census refresh.
- Stop only processes you started.
- Never write the user's personal details anywhere. Never copy PDB-derived symbol-map files into the repo.
- Rows: keep $S/p7_inflight/GEN1.txt (GEN_PILOT_1's 20 rows) or replace it with your pilot's rows. Never take LF1.txt rows (LF21 works collisions by hand).
- If your context gets near full, write $S/gen2/STATE_GEN2.md with a RESUME POINT and send a final report.
