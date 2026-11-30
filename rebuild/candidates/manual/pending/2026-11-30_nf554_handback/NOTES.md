# NF554 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF554. Lock owner NF554. Pool: POOL.tsv
(717 rows, klass < "CF"). VERDICTS.tsv: 718 lines (the 717 pool rows + 0x00886160, the unit callee of 0x008861D0).
Tools: NF551's tools/, hptools/, hp18tools/, tracker scripts copied (agentNF551 -> agentNF554, W501_OWNER NF554). Inherited departure:
tools/pr545.sh has no outer `timeout 1800` (NF549's; not used here). New: tools/scr554.py (pool screen: OPEN status, table binding of the
PDB spelling, exclusion columns HOLDS / HEADER_QUEUE / T3 cols 2-3 + any / live locks / NF553 pool / sibling FOLLOWUPS / claims),
tools/nodecl554.py (every pool row: the class's engine headers and any-branch declaration hits of the PDB member), tools/verdicts554.py
(VERDICTS.tsv from the screens + screen/overrides.tsv), tools/followups554.py, tools/post554.sh (link + control, calleegate, rederive,
vland evidence, warncmp, head payload, includers, llvm-nm census), tools/mkrun554.py (run-dir files from rows_meta.tsv), tools/job_trk554.sh.

## HEAD
- Read and screened only until "HEAD moved" (885b43795d, NF551 landed, agree_pdb 32,473). Marker absent before base1, every lock and
  every orig/ copy (checked each time). base1: REPO_STABLE, agree_pdb 32,473 = the coordinator's figure.
- FullDecomp moved 885b43795d -> ce111de785 (~20:35) with no marker and no message. `find ... -newer work/base1.done` over include / src /
  tests / oracles / naming / build_candidates.ps1 / manifest / tools listed only rebuild/manifest/landed_metrics.json (+ README.md,
  COVERAGE.*): no gate input changed (work/headmove_ce111de.txt). E1's orig/ copies were taken right after (ce111de785).
- The first root_head used a symlink of work/inc_head to the tree's rebuild/include (RHP26-4 forbids that). It was replaced by mkinc.py's
  per-entry mirror before any grade (the old link was moved aside as work/inc_head_treelink_unused; nothing was graded through it).
- NF551 old spellings (r29/nf551_spellings.tsv): no hit in any pool source, row, orig/, test or new / HEAD / census object.
- "HEAD moved" dc376d0fba (NF553 landed, agree_pdb 32,481): r29/nf553_spellings.tsv old spellings: no hit in rows/, orig/, tests/ or any
  object (new, HEAD, census); NF553's 8 changed source addresses (work/nf553_changed_addrs.txt) are in none of my rows or census lists; the
  other changed files are oracles / naming status / build_candidates.ps1 / functions.tsv (work/newer_base1_dc376d.txt): no include,
  census source or row changed, so no compile gate is stale. The E2 v2 chain ran across that landing (20:49); its inputs are unchanged.
  base2 retaken on dc376d0fba (head_at / head_after equal): REPO_STABLE, agree_pdb 32,481 = the coordinator's figure; every u_ run on it.
- orig/ re-checked against the tree at hand-back (work/origcheck_final.txt): 0 stale. At that read FullDecomp was 776f3c0129 (an
  unannounced move after base2; marker absent): files newer than base2 under the gate trees are only BRIEF_NF_BATCH.md and
  landed_metrics.json (work/newer_base2_776f3c.txt), so base2 and every gate stand.

## Run dirs (7 rows, all full gates, R521-2; +7 agree_pdb measured = EXPECT)
| run | rows | unit | what |
|---|---|---|---|
| E1 | 0x008861D0, 0x00886160 | 008861d0 | StartThemeTransition + its callee GetThemeWeight onto engine/CEnvironmentThemePriorityStackEntry.h (NEnvironmentInternal); 1 TABLE_CHANGES replace |
| E2 | 0x006E87D0, 0x006E8560 | own | CCombatRing::GetAttackerProng / CCombatWheel::Update onto engine/CDefendingCombatantInfo.h |
| E3 | 0x00E403D0, 0x00E72F00 | own | CBordelloLady::GetLHTSTag / CDF_ThreeSuits::DressedAsBandit onto the NScript level-script headers; one test rewritten |
| E4 | 0x009CC210 | own | CBankFile::GetEntryDataType onto engine/CBankFile.h, row-carried pick-any form (item 2 row: pass_nodecl, but the header declares it) |
Four run dirs rather than one per item: E1 was the pipeline shake-down and each later dir was gated as it was drafted; the units are
independent (no shared census object, symbol or table line), so the lander can take them in any order.
Tracker on base2 (EXPECT first: tracker/EXPECT_NF554.txt; catalog lines first): u_E1 / u_E2 / u_E3 +2 each, u_E4 +1, u_ALL 32,481 -> 32,488
(+7), 7 SPLIT_CLOSED, 0 NEW_SPLIT, split_fixable 3,839 -> 3,833, T3 18,877 -> 18,870 (tracker/trkdiff2_*.tsv / .txt; base1 E1 run in
trkdiff_E1). EXPECTED_MOVES.tsv = the u_ALL diff = the union of the run dirs' EXPECTED_MOVES (checked equal).

## Gates (evidence/ in each run dir)
- Leaf raw-equal 7 / 7 (objcmp). `.drectve` EQUAL 7 / 7.
- vland strict HEAD -> new: 008861d0 / 00886160 / 006e87d0 / 009cc210 HEADER_POLICY -> RELOCATION_MATCH PASS (warnings FEWER);
  006e8560 MATCH both (SAME); 00e403d0 / 00e72f00 RELOCATION_MATCH both (SAME). Non-strict: PASS HEAD and new on every row
  (00e403d0 on its rewritten test, the others on their HEAD tests, all self-contained).
- pk_all --leaf --addrs on every new object: no NEQ copy. Gained copies are NOADDR leafref n / reach n (vector begin/end, CArray
  operator[], CPackedUIntArray::GetSize, Get<CThingCreatureBase>, CProng::GetPOccupyingAttacker, E4's TU-local UseGetEntryDataType).
- E4 self is pick-any: pk --addrs on the five census emitters (0x009CC8B0 / 0x009CCEF0 / 0x009CDA70 / 0x009CEC60 / 0x009CF3A0) reads each
  ?GetEntryDataType@CBankFile@@QBEKK@Z copy EQ at 0x009CC210 (evidence/pk_census; their other NEQ lines are names this run does not touch).
- Definer link (EXPECT first: tracker/EXPECT_LINK_E*.txt): unit added 0 in E1..E4; planted control +1 each, as stated. E4 v1 (strong
  self, PASS31 owner switch) added 1 (NEWDUP v 0x009CC8B0's pick-any copy) and its control was vacuous (set 0 already held the dup):
  evidence/v1_strong, hence the NF550-1 form.
- calleegate: PASS all rows (E1 against the u_E1 rec, because 0x00886160's self changes in the same unit; the base1-rec FAIL log is
  kept as calleegate_E1_base1rec.log). Definers (??_7 / ??_G / ??_E): none, control flags.
- Table re-derive (evidence/rederive.txt): every witnessed line reproduces except E1's GetThemeWeight stand-in pair (GONE + NEWPAIR):
  TABLE_CHANGES replace ?GetThemeWeight@CEnvironmentThemePriorityStackEntry@@QAEMJ@Z -> the NEnvironmentInternal spelling, 00886160,
  witness 008861d0; apply_table --dry: misses 0, multi-target 21 -> 21. HAND_TABLE_CHANGES empty everywhere.
- Old / new spelling census (llvm-nm over compiled census objects: work/cen_E*_all.txt = every rebuild/src source naming the member):
  no other landed object emits any old self except 0x009D1320, which still emits ?GetEntryDataType@CBankFile_Retail@@QBEKK@Z pick-any
  (EQ at 0x009CC210; no table line binds it; DEBT D554-1). New selves: the census objects reference them (U) only, except E4's five
  pick-any emitters above.
- Layout (laymove548, clang): every touched member SAME_OFFSET (E1 7, E2 8, E3 2, E4 2); each header's sizeof asserted.
- name_gate: FAIL -> PASS on all 7.
- Vftables: no new object defines a ??_7; witness501s slots_obj / derive: 0 missing slot pairs.
- Includers: grep of each edited file stem over rebuild/src and rebuild/tests: none for all 7 (evidence/includers.txt).
- Hash-keyed lists (datum_witnesses, einit_anchors, einit_thunks, fold_list, descriptive_names): no line names any row.
- T3 / HOLDS / HEADER_QUEUE / claims / locks: no line names any run-dir row in any column; T3_PULL empty.
- Names: all 7 new selves are in Ego_r + FableWin (pdb name sets); DESCRIPTIVE.tsv header-only.
- Catalog: 6 relabels (all but 0x009CC210, whose label and module already read CBankFile): label and module take the PDB scope
  (NEnvironmentInternal::..., CDefendingCombatantInfo::..., NScript::CV_*Script::...), the form the landed same-class rows use.

## Row notes
- 0x008861D0: the duration is a float (PDB `JM`); the store stays an integer move (leaf raw-equal). 0x00886160 is not a pool row: it is
  in no sibling's POOL / VERDICTS / FOLLOWUPS / held_rows; its landed self was a const stand-in, the header declares the Ego_r.pdb
  non-const member (identity: Ego_r / FableWin ?GetThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEMJ@Z; the
  only call is 0x008861D0's, which E1 respells). NF547-2 reviewed: the const -> non-const change follows the header and the bytes.
- 0x006E87D0: v1 compared GetPItem() with `(const CBaseObject*)&attacker` (CThingCreatureBase incomplete). v2 (landed form) takes the
  landed 0x006F2C00 include set so the header's typed CProng::GetPOccupyingAttacker() serves (raw-equal, its copies NOADDR). v1 kept in
  work/E2_v1. R489-3: the pointer -> reference change is the header's declared signature; the body only takes the address.
- 0x00E403D0: needed FABLE_RETAIL_CCHARSTRING_CONCAT_STRING for the CCharString + CCharString operator (0x0099F570). The HEAD test links
  the row, so tests/00e403d0_test.cpp gives its model the PDB scope and private access (friend accessor) (DEBT D554-2).
- 0x009CC210: pick-any form (NF543-3 / NF550-1), DEBT D554-1.

## Verdicts (VERDICTS.tsv; screen/overrides.tsv for the hand lines)
ported 7, held 644, header_lane 40, no_time 27, not_naming 0.
- held 644 = NF553-1 (coordinator, 2026-11-30): every unported rtti_identified row (self named from a vftable slot label with no table
  binding from a landed caller) waits for the slot-label control; the screen reason is kept after the NF553-1 text. 430 of them are
  compiler deleting dtors (??_G / ??_E) whose class header declares no virtual destructor (header lane once released).
- header_lane 40: split_fixable rows with no declaration of the PDB member in the class header (FOLLOWUPS gives header, class and the
  demangled declaration), plus F554-1 (0x006E8790) and F554-2 (0x006EBEE0).
- no_time 27: 13 implicit operator= rows (0x006B63C0 and 12 pass_nodecl), 4 CBankFile pass_nodecl rows whose header declares the member
  under another branch (0x009CCCD0 / 0x009CBE10 / 0x009D0380 / 0x009CC410: many stand-in callees, or a self of another class at
  0x009CC410; not probed), and 10 split_fixable pass_hdr_new / manual rows not probed (0x006EC7D0 AddRing with the reason in its line,
  0x00E57530, 0x00DA2A20, 0x0084D8B0, 0x00A577B0, 0x0044F969, 0x009CBC20, 0x0070D100, 0x00A5ACA0, 0x0055AC90).

## Re-checks after NF553 landed (dc376d0fba, no compile except the E4 census addendum)
- T3_PORT_QUEUE, HEADER_QUEUE, HOLDS (pending/2026-11-29_research), COORDINATION_CLAIMS and live locks re-grepped for the seven
  addresses: no line; the seven nflocks owner files read NF554.
- apply_table --dry on E1 re-run against the current table: replace 1, misses 0, multi-target 21 -> 21. rederive547 re-run on E1..E4
  against the current table: unchanged (E1's GONE + NEWPAIR is its TABLE_CHANGES replace; every other line reproduces).
- scr554 / verdicts554 / followups554 regenerated on the current files (0x00886160's line comes from the generator).
- E4 census addendum: engine headers with inline callers of GetEntryDataType (CGraphicInfo.h IsBump / IsVolumeTexture,
  NGameText_CDataBank.h GetGroupInfo, CMeshDataBankEntry.h GetDataType) are included by no FABLE_RETAIL_CBANKFILE_FILENAMEINDICES source;
  the 13 FILENAMEINDICES sources outside the text census (work/cen_E4b_all.txt) were compiled: none emits ?GetEntryDataType@CBankFile@@QBEKK@Z.
  Without FILENAMEINDICES the header only declares the member (ENTRYQUERY), so no other includer can emit a copy.
- NF553-1: every held row's PDB target is virtual (??_G / ??_E or access letter E/F/M/N/U/V): 0 non-virtual held rows. FOLLOWUPS lines
  built from held rows (487 of 516) are marked "WAITS ON NF553-1".
- 0x00886160 address tie: ghidra_out/bsim_port_audit_final.tsv maps retail 0x886160 to
  ?GetThemeWeight@CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAEMJ@Z (BSim 0.81); the catalog / engine_api label is
  GetThemeWeight (__thiscall float (this, long)); its only caller is 0x008861D0 (the table line it witnessed), whose PDB body calls
  GetThemeWeight on the same entry; the landed sibling 0x00886D70's comment cites "the landed GetThemeWeight 0x00886160 model". The name
  itself is in Ego_r + FableWin.
- RULINGS_NEEDED is header-only: E4 follows NF550-1 as written (DEBT D554-1); 0x006E87D0 lands in the typed-accessor form, not the cast.

## Departures
- Four run dirs instead of one per item (above).
- One command at hand-back time contained `cp <files> /dev/null` (a stray no-op); the harness refused it and it did not run.
- No git, no rm (clean.py only), every grade under timeout 900, one compile job at a time, no sleep.

## Housekeeping
- Locks: the 7 run-dir rows, released at hand-back after the orig/ re-check (LOCKS.txt).
- Tracker sandboxes cleared with clean.py; base1 / base2 / u_* status (rec.json) kept in work/trk_keep.
