# NF555 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF555. Lock owner NF555. Pool: POOL.tsv (41 rows).
Tools: NF553's tools/, hptools/, hp18tools/, input/, tracker scripts copied (agentNF553 -> agentNF555, W501_OWNER NF555; job_bat / job_ng /
callee544 / job_trk555 retargeted to my bases). New: tools/probe555.sh (screen compile HEAD v draft + objcmp, no bytes printed), setup555.sh
(base1), chainB2.sh (base2 + B2 job_bat), job_trk555.sh (spec + tracker + trkdiff against base2).

## HEAD
- Read and screened while NF553 landed. "HEAD moved" (dc376d0fba, 32,481): marker absent; base1 + root_head/inc_head taken (REPO_STABLE,
  32,481 = the coordinator's figure; head ref equal before/after); locks for B1's six rows taken one by one, marker checked before each.
- FullDecomp then moved dc376d0fba -> 776f3c0129 (20:54:55, no marker visible) before the B1 orig/ copies; `find -newer work/setup.done` over
  rebuild/include src tests oracles build_candidates.ps1 candidates/manual/naming tools/decomp_pipeline lists only BRIEF_NF_BATCH.md (the
  NF553 rulings). No gate input changed (batches/B1/evidence/head_move_note.txt).
- A landing marker appeared at 21:08 (NF554). From then on I took no base, copy or lock; I compile-probed drafts only (screening, work/probe),
  all regraded under the full gates after "HEAD moved".
- "HEAD moved" (418e337eaa, 32,488): NF554's old spellings are in none of my rows, drafts, orig/ copies or census objects
  (evidence/nf554_spelling_check.txt); none of its 7 addresses is in my rows or census lists. B1 orig/ re-checked 6 / 6 EQUAL at 418e337eaa.
  base2 taken (REPO_STABLE, agree_pdb 32,488); B2's two locks and orig/ copies after it. B1's gates (run on 776f3c0129) stand: NF554 changed
  no include and none of B1's census objects; the tracker runs are against base2.

## Run dirs (8 rows, all full gates)
| run | rows | units | route |
|---|---|---|---|
| B1 | 0066ea46 009b9570 0041d03c 0042dbfa 00820f80 0047034b | 0066ea46 -> 00434840 (binder); others own | F553-1 binder (DECLS opt-in); retypes (row-local R489-3 / NF553-2; header ports) |
| B2 | 006d4db0 00812f20 | own | type-model ports onto engine/CTCFollowed.h / CTCCreatureGroup.h with engine/CThingAICreature.h |

## Gates
- Leaf raw-equal 8 / 8 (objcmp); `.drectve` EQUAL 8 / 8 (B2 pass 2; pass 1's 0x00812F20 MFIND_DECL form gained an /alternatename whose
  right-hand side is 0x00812790's landed self, NF531-1: refused, re-done with MFIND_NOINLINE, B2/evidence/pass1_note.txt).
- vland non-strict: PASS HEAD and new on all 8 (MATCH / RELOCATION_MATCH, same grade). Strict: B1 HEAD 6 / 6 HEADER_POLICY -> new 3 PASS +
  3 HEADER_POLICY; warning sets FEWER (009b9570, 0042dbfa, 00820f80, 0047034b) or SAME (0066ea46, 0041d03c); B2 FEWER 2 / 2 (both PASS)
  (B1/evidence/vland/warncmp.txt, B2/evidence/vland_warncmp.txt).
- pk_all --leaf --addrs on every new object: no NEQ. Gained pick-any copies all leaf=n reach=n (EQ or NOADDR) except 0x00812F20's
  ??$_M_find@_K@... (leaf=y reach=y), which reads EQ at 0x00812790 (R524-1). No gained copy is a reloc_bindings name except the EQ
  STLport iterator copies 0x0041C780 / 0x0041C7A0 / 0x0041C7C0 / 0x0041C830 (landed selves, read EQ) and that _M_find pair (tabled from
  0x00813010).
- Definer link (EXPECT first, evidence/link/EXPECT_link.txt): unit added 0 in B1 and B2; planted control +1 each (one strong symbol in the
  copy). B2's link was widened twice: to the CGroupMemberData cluster (work/cen_b2c, 46 objects incl. 0x00813010, which also emits the _M_find
  copy), then (advisor) to the owner rows of every gained copy tagged binding / self_leaf (0x0041C780 / 0x0041C7A0 / 0x0041C7C0, whose
  Leaf is the gained symbol, 0x0041C830, 0x00526120; work/cen_b2d, 51 objects, EXPECT first in B2/evidence/EXPECT_link_b2d.txt): unit
  added 0 by symbol, control +1; HEAD's four ??0CGroupMemberData copy-ctor DUP lines are unchanged debt.
- Callee pairs (callee544): differential = exactly the respelled pairs (B1: 0x00434840 _Methods Open -> Open; 0x0082E600 C2DBoxI ctor ->
  CScriptedMapBrushInit ctor; B2: 0x00812790 FindNode -> ??$_M_find@_K@...); absolute: every pair TABLE or SELF.
- Table re-derive (evidence/rederive.txt): every witnessed line REPRODUCES except the three respelled stand-in lines: B1 delete (_Methods Open,
  PDB pair already tabled under 00787c35), B1 replace (C2DBoxI ctor -> ScriptedMapBrushInit ctor, tabled nowhere), B2 delete (FindNode;
  the std pair is tabled under 00813010). HAND_TABLE_CHANGES empty.
- Census: text census of rebuild/src for every old / new member token (evidence/census/text_census.txt) and compiled census (work/cen_b1
  56 objects, work/cen_b2d 51, 0 FAILED; evidence/census/old_new_spelling_census.txt): no other landed object emits any old spelling; the
  new spellings' other emitters are UND users or the callees' own selves (0x00434840 / 0x0082E600) and the header-inline Open copies
  (0x00434C00 / 0x00434CD0 / 0x0048E78E / 0x0082B7E0, HEAD's existing DUP lines, unchanged).
- Layout: header ports laymove548 SAME_OFFSET on every touched member (0042dbfa 6, 0047034b 2, 006d4db0 2, 00812f20 2 + the Dead bit at
  0x91 bit 0); header sizeofs asserted (CNewFrontendGameComponent 0x148, CEngineInterpolationInfo 0x70, CSoundMap 0x20, CTCFollowed 0x28,
  CTCCreatureGroup 36, CThing 0x98). Row-local rows layout541: 0041d03c / 00820f80 SAME_FIELDS; 0066ea46 FIELD_MOVED only for the
  dropped member-less _Methods wrapper base, every field at the same absolute offset, sizeof 84 both (B1/evidence/layout/LAYOUT_NOTE.txt).
- name_gate (evidence/name_gate/SUMMARY.txt): every row fewer FAIL lines, no new line (0066ea46 6 -> 4, 009b9570 2 -> PASS, 0041d03c
  3 -> 2, 0042dbfa 4 -> 1, 00820f80 11 -> 8, 0047034b 8 -> PASS, 006d4db0 6 -> PASS, 00812f20 6 -> 1).
- Vftables: no new object emits a ??_7 (slots_obj CENSUS_OBJ only; derive: 0 missing slot pairs).
- Names: all 9 new spellings (7 selves + 2 callee respells) in Ego_r.pdb and FableWin.pdb (evidence/pdb_names.tsv); no descriptive line.
- Hash-keyed lists: no line keyed to any row. Includers: none of the 8 sources is #included anywhere. Claims: none open on the rows.
- T3: nf287 line 94 (0x00434840) and nf304 line 1030 (0x0082E600) close; nf300 line 528 (0x0066E9E9, binder 0x0066EA46's CVector argument)
  pull and restore (F555-1). Matched by tag and address.
- Tests: only 0x0066EA46's test is edited (B1/tests: the same DECLS form; R490-3); the other seven HEAD tests are self-contained
  behaviour tests with their own models and are kept (NF553's precedent).

## Tracker (EXPECT first: tracker/EXPECT_NF555.txt; runs v base2, REPO_STABLE same hash as base2)
- t_B1: SPLIT_CLOSED 7 (009b9570 0041d03c 0042dbfa 00820f80 0047034b + 00434840 + 0082e600). t_B2: SPLIT_CLOSED 2 (006d4db0 00812f20)
  + SPLIT_NARROWED 1 (00812790, 5 -> 4 spellings: its FindNode stand-in line goes; R513-2, not a new split).
- t_ALL: SPLIT_CLOSED 9, SPLIT_NARROWED 1, 0 NEW_SPLIT; agree_pdb 32,488 -> 32,497 (+9 = EXPECT), split_fixable 3,833 -> 3,824.
  EXPECTED_MOVES.tsv = the t_ALL closes = the union of the run dirs' EXPECTED_MOVES. 0x0066EA46 stays agree_pdb (self unchanged).
- FullDecomp moved 418e337eaa -> f0e42a8108 (and at hand-back -> 60ea6919bc) during and after the tracker job with no marker visible to me; `find -newer work/base2.done` lists only
  BRIEF_NF_BATCH.md and HEADER_QUEUE.tsv (none of my addresses in HEADER_QUEUE); orig/ 8 / 8 EQUAL at 60ea6919bc (batches/*/evidence/origcheck_final.txt; evidence/newer_than_base2_at_handback.txt: HEADER_QUEUE.tsv and BRIEF_NF_BATCH.md only).
- apply_table --dry on both TABLE_CHANGES: 0 misses, multi-target 21 -> 21.

## Verdicts (41): ported 8, held 26, header_lane 7, not_naming 0
- ported: B1 0x0066EA46 0x009B9570 0x0041D03C 0x0042DBFA 0x00820F80 0x0047034B; B2 0x006D4DB0 0x00812F20.
- header_lane (exact lines in FOLLOWUPS F555-2..8): 0x00A15470, 0x00881820, 0x004C74B0, 0x00A646E0, 0x007509D0 (header layout +0x10 v
  retail +0x0D), 0x00B819E0, 0x00A87580.
- held with a compile result or a named rule: 0x0056E5DE (3 forms, 16 v 14 bytes), 0x004387F0 / 0x00829D90 (callee without a proven name,
  R491-2), 0x00798D90 / 0x0073ACC0 (by-value class, R489-3).
- **Not reached (no compile probe; the brief's "say so"; 0x008A03F0 read for the virtual family, F555-9):** the multi-class type-model ports 0x009FE550, 0x009E4470, 0x006BC510,
  0x007AA9E0, 0x00783380, 0x0079D020, 0x0074A260, 0x0057BB8D, 0x00789E60, 0x0065AC0E, and the 11 virtual class moves (10
  CGameScriptInterface + 0x004FF490). Each was read and its route recorded in VERDICTS.tsv (headers that declare the PDB form, the opt-ins,
  the landed siblings), but none was compiled. As the third agent on these rows, they go to HOLDS with those routes. The virtual rows'
  identity is no longer the block (NF554-1, landed during my run; my signature check evidence/virtual_rows_sigcheck.tsv and the FSE check
  evidence/virtual_rows_fse.tsv agree); the block is the per-class port with its vftable slot.

## Departures / process
- Screening compiles (tools/probe555.sh, work/probe/p7..p11) ran while NF554's landing marker was up (21:08 on). They took no base, copy or
  lock, and every row they fed was regraded under the full gates after "HEAD moved".
- 0x00812F20 took five compiled forms (p7 FIND_MEMBER_TEMPLATE 82 bytes; p8 CONSTFIND + MFIND_DECL 75; p9 operands swapped, cmp order;
  p10 local iterator raw-equal but .drectve DIFF in B2 pass 1; p11 MFIND_NOINLINE, all gates). B2 pass 1's outputs were cleared with
  clean.py and B2 rerun (pass1_note.txt).
- The B1 gates ran on the 776f3c0129 tree (base1 tools; NF554 changed no include, no B1 census object); its tracker ran against base2.
- name_gate runs as NF553's job_ng does (`python3 -B` with PYTHONDONTWRITEBYTECODE=1, repo module). clang layout dumps (laymove548,
  layout541, one ad-hoc CTCDiscovery dump in work/lay2) ran with no compile running.
- The head ref was read from .git/refs/heads/FullDecomp as a file (no git command). No rm / rmdir, no sleep, never /dev/null as a file
  argument of mv / cp / sed -i, every grade under timeout 900, one compile job at a time, no write in the repo.
- At hand-back: marker absent, FullDecomp 60ea6919bc, orig/ 8 / 8 EQUAL, all 8 locks released (LOCKS.txt), work/ cleared with clean.py (the work/ paths cited above, probes, census objects, layout dumps and tracker trees, are gone; their outputs kept in batches/*/evidence, tracker/out and evidence/kept).
