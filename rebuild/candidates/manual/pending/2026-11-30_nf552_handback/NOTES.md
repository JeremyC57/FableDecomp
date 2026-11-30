# NF552 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF552. Lock owner NF552.
Tools: NF550's tools/, hptools/, hp18tools/, input/ and the tracker scripts copied (agentNF550 -> agentNF552, W501_OWNER NF552). New:
tools/scr552.py (pool screen: each row's witnessed table lines with the targets' status), tools/job_all552.sh (job_bat per run dir),
tools/job_cen552.sh (census544 per list), tools/lk552.sh (definer link + planted control over a whole census dir, callee544, head payload,
non-strict vland), tools/job_ng552.sh (name_gate + laymove548 / layout541), tools/job_trk552.sh (tracker runs), tools/rederive547.py (NF549's,
path-retargeted).

## HEAD
- Read and screened only until "HEAD moved" (c101c500ea, NF549 + NF550 landed, agree_pdb 32,447).
- Marker checked absent before base1, before the locks / orig copies (all taken after HEAD moved), and before the tracker runs.
- base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,447 = the coordinator's figure. Every t_* run carries the same stability stamp as base1.
- Old-spelling re-grep (r29/nf549_550_spellings.tsv, column 3): no symbol of any new object (llvm-nm of the B1 / B2 / B3 objects; the F4 probe, which does emit ?GetPixelFormat@CSurface_Methods pick-any, is not for landing)
  and no row source names one.

## Run dirs (14 rows; every row full gates, R521-2)
| run | item | rows | units | tracker (measured = EXPECT) | table |
|---|---|---|---|---|---|
| B1 | 1 (F548-1 class moves) | 00985420 0084cf40 00435000 | own | +5: the 3 rows + callees 009852c0 / 00639e40 | TABLE_CHANGES: delete ?Method@CClass_00985420 (009852c0), replace GiveGold -> GlobalDraw (00639e40) |
| B2 | 2 (F548-5 binder respells) | 00644179 0064401c 006441be / 00a8e710 00a4beb0 00a8e770 00a8fd40 / 007795a0 007796b0 | 004a9210 / 00993e50 / 004349d0 | +3 with the HAND delete (004a9210, 00993e50, 004349d0); +2 without it | TABLE_CHANGES: 2 deletes; HAND_TABLE_CHANGES: 1 delete (EndLetterBox, witness 006e7290) |
| B3 | 3 (F549-3) | 009f31c0 009f2fc0 | 009f2f60 | 0 (selves unchanged) | none |
Not landed: 0x009F3390 (F549-4) needs the header lane (F552-1); the one-line interim probed in held_rows/F4 does not drop the old self (README there).

Tracker (EXPECT stated first: tracker/EXPECT_NF552.txt; catalog lines first; same tree as base1, REPO_STABLE stamp equal):
t_B1 32,447 -> 32,452 (5 SPLIT_CLOSED); t_B2X 32,450 (3, with the HAND delete simulated); t_B2 32,449 (2, without it); t_B3 32,447 (0);
t_ALL 32,455 (+8: 8 SPLIT_CLOSED); t_ALLnoH 32,454 (+7). 0 NEW_SPLIT in every run (tracker/out/trkdiff_*.tsv). Every row and callee the
EXPECT named closes; the B2 binder rows are not themselves moves (selves unchanged; 0x0064401C's own self is a stand-in, not this item).

## Gates (evidence/ in each run dir)
- vland strict (LANDVERIFY_STRICT_HEADERS=1) HEAD -> new: 00985420 RELOCATION_MATCH PASS both (warnings 3 -> 0); 0084cf40 HEADER_POLICY -> MATCH PASS;
  00435000 HEADER_POLICY both (warnings 4 -> 1: SHARED_HEADER_AVAILABLE CThingPlayerCreature stays, F552-8); B2 / B3 HEADER_POLICY both with
  identical warning sets (evidence B1/evidence/vland/warncmp_all.txt: no row has a warning new has and HEAD lacks).
- Non-strict vland: PASS HEAD and new for all 14 (MATCH / RELOCATION_MATCH), on the HEAD tests (all self-contained; none edited, so no
  tests/ copies).
- Leaf raw-equal 14 / 14: objcmp (B2 / B3 / 00985420 / 0084cf40); 00435000 by leafeq548 at each object's own leaf (98 / 98; objcmp reads HEAD
  at the new leaf, which HEAD's object does not define). .drectve EQUAL 14 / 14.
- objcmp DEF / UND deltas are exactly the intended ones: B1 the selves, the callee spellings and the PeekTC<CTCRegionDisplay> instantiation
  (NOADDR, leafref n / reach n); B2 one renamed UND per row (0x0064401C two: IsScreenFullyFadedOut, Open); B3 GetPixelFormat strong -> pick-any.
- pk_all --leaf --addrs (new): no NEQ anywhere. Leaf-reached copies: 00435000's LowerBound EQ at 0x004365B0 (as HEAD); B3's GetPixelFormat
  copies EQ at 0x009F2F60 (leafref n / reach n). Every other copy NOADDR leafref n / reach n.
- Definer link (EXPECT before each control, evidence/link): unit added 0 in B1 / B2 / B3.
  - B1: HEAD's set had 1 duplicate (?OnEngineSurveyLMBHeld@@YIX... strong in both 0x0084CF40 and 0x0084CF60); new 0 (F552-6).
  - B3: HEAD 12 duplicate lines -> new 2 (the two left are HEAD's: GetByteLength 0x009F40A0 v 0x009F2FC0, and 0x009F2F60's strong
    GetPixelFormat v the pick-any copies, NF549-2 / D549-1).
  - Controls: +1 each, as stated (strongdefs: one strong symbol in each planted copy).
- Callee pairs: differential = exactly the respelled pairs (callee_diff.tsv); absolute: every new pair TABLE or SELF (B2's 0064401c Start pair
  was NOT_BOUND in HEAD and is gone: respelled to the tabled Open).
- Table re-derive (rederive.txt): every line a row witnesses reproduces except the ones TABLE_CHANGES deletes / replaces; no NEWPAIR left.
- Census (compiled, 43 objects in work/cen_b1 / b2 / b3, 0 FAILED; filtered nm lines and the lists in each run dir's evidence/census; plus text census of rebuild/src and rebuild/include):
  - B1 old selves: ?CallWith2_00985420@CClass_00985420@@QAEXXZ and ?GiveHeroGold@CGameScriptInterface@@QAEXJ@Z are named by no other source
    (the 38 NScript GiveHeroGold lines are the CGameScriptInterface virtual `const` slot 126); ?OnEngineSurveyLMBHeld@@YIX... is still defined by
    0x0084CF60 (its own self; no table line binds it) and referenced by nobody. The stand-in callee spellings (Method@CClass_00985420,
    GiveGold@CTCHeroMoney) are named only by their rows.
  - B1 new selves: referenced (U) by the table witnesses 0x01221D20, 0x00697B10, 0x00435530; no other definer.
  - B2 old spellings: only these rows declared them (text census of every declaration); no census object emits them; 0x006E7290 binds
    EndLetterBoxMode.
- Layout: B1 laymove548 SAME_OFFSET (00435000 PlayerManager +0x0C); 0084cf40 by hand (RightStickVector +0x90 / X 144 / Y 148 v f90 / f94 144 /
  148; the tool's CHECK is a member-path parse: evidence/layout/LAYOUT_MANUAL.txt); 00985420 reads no field. B2 / B3 layout541 SAME_FIELDS on 12
  of 13; 0x007795A0 NO_DUMP (clang fails on an MSVC-only expression in HEAD and new alike; the edit is a method rename: LAYOUT_MANUAL.txt).
- name_gate: B1 00985420 FAIL(4) -> PASS, 0084cf40 FAIL(3) -> PASS, 00435000 FAIL(9) -> FAIL(2); B2 every row fewer failures (e.g. 0064401c
  13 -> 10); B3 like for like (7 / 7, 3 / 3).
- Names: every new spelling is in Ego_r.pdb and FableWin.pdb (FollowCloseUpdate, SetRightStickLookAround, RenderHeroFuckShit, GlobalDraw,
  WriteUBYTE, EndLetterBoxMode, IsScreenFullyFadedOut QBE, Open). No descriptive names.
- Vftables: no new object defines a ??_7 (witness501s slots_obj on the new objects: no SLOTS rows).
- Hash-keyed lists (datum_witnesses, einit_anchors, einit_thunks, fold_list, descriptive_names): none names any of the 14 rows.
- Includers (grep of each edited file name in rebuild/src and rebuild/tests): 0 for all 14 sources and for 0x009F3390, so there is no Option S
  includer to regrade.
- T3: line 11 (nf285 0x009852C0) is answered by B1 (close); lines 404 (nf296, "Left: 0x0064401C" in column 3) and 1352 (nf309, binder 0064401c
  in column 4) pull and restore (T3_PULL.tsv). HOLDS / HEADER_QUEUE: no line names a row. Locks: NF552 only.
- Catalog: 00435000 CGameScriptInterface::GiveHeroGold -> CDisplayEngine::RenderHeroFuckShit (B1/CATALOG.tsv, relabel.tsv); applied first in
  the tracker runs.

## Item notes
- Item 1: only the method rows whose callees already have PDB selves were cheap. 0x00435000's +0x0C is CDisplayEngine::PlayerManager and its
  interface 0x8e call is the landed CTCRegionDisplay::GlobalDraw(const CInterpolationInfo&) const; the row's by-value `long` parameter becomes
  `const CInterpolationInfo&` because that is the declared type of both the header member and the landed callee 0x00639E40 (same 4-byte
  stack word, re-read and pushed unchanged). The const GetMainPlayer 0x00449960 needs a const view of PlayerManager (a `const CPlayerManager&`
  local); the plain `PlayerManager->GetMainPlayer()` binds the non-const 0x00449970.
- Item 2: GetAlignment (0x009D6100) is not a rename (F552-2). EndLetterBox: the brief's "rewitness from 0x006E7290, then respell" collapses to
  one HAND delete, since after B2 no landed object emits the stand-in. 0x0064401C's model also respelled Start -> Open (the HEAD object carried an
  untabled stand-in pair; NOT_BOUND in callee_abs), rather than adding a hand line for a stand-in.
- Item 3: F549-3 lands as written. F549-4 needs the header lane (F552-1): GetPitch is declared only in the flattened branch. The interim probe (plain `inline` on the
  CSurface_Methods copy; lock taken and released, orig cmp-equal) keeps the leaf raw-equal but the object still emits the old self pick-any, so it
  answers nothing (held_rows/F4/README.txt).

## Pool verdicts (VERDICTS.tsv, 33 rows)
- ported 3 (B1), header_lane 4 (0x00643E9A F552-3, 0x006F8AA0 F552-4, 0x00963810 F552-9, 0x00B2FAC0 F552-5), held 5 (callee identity first:
  0x0064639C, 0x006B8350, 0x00856B10, 0x00BACDD0; wrong HEAD field model: 0x00970760), no_time 21 (the 9 ??1 rows: each header already declares
  the dtor, so they are destructor ports under R507-2 / R509-3, not declaration gaps; 7 ??0 rows; 5 method rows: 0x00958C00, 0x00984B40,
  0x009BE8F0, 0x00A37160 / 0x00A37300).
- Items 2 / 3 rows are not pool rows: B2's 9 binders and B3's 2 rows are ported; 0x009D6100 (F552-2) and 0x009F3390 (F552-1) go to the header lane.

## DEBT
- 0x00435000 keeps HEAD's row-local `class CThingPlayerCreature : public CThing { };` (F552-8).
- B2 rows stay on their row-local models (renames only, R522-7); their HEAD tests model the old names and are self-contained (kept, RHP30-2).
- 0x009F2F60's strong GetPixelFormat v the pick-any copies remains a link duplicate line (NF549-2 / D549-1).

## Departures / process
- A foreground probe compile of 0x0084CF40 ran past the Bash tool's 120 s and was moved to the background by the tool; its cl.exe then hung (no
  output after 3 min) and I stopped it with TaskStop (the tool's own stop, not pkill). The retry (one more define) compiled at once.
- B1 and B2 job_bat runs were each repeated once after a source fix (00435000's const GetMainPlayer; 0064401c's Open respell); the first runs'
  work dirs and evidence were cleared with clean.py first.
- B2's four bare `// Leaf:` lines (Update, SaveBinary, ??1CTCDRegionExit, FrameUpdate) were replaced by the full mangled selves (comment-only)
  after name_gate refused bare names; name_gate was rerun on B2; pk's `# leaf` lines had already resolved to those selves.
- The tracker's HAND delete was simulated by a tracker-only unit 0x006E7290 (its unchanged HEAD source; work/X6E): the sandbox drops the table
  lines that unit no longer witnesses. 0x006E7290 is not in any run dir.
- Nothing was written outside my folder: no git, no rm / rmdir (clean.py only), no sleep, no /dev/null file argument. Every grade ran under
  timeout 900, one compile job at a time, no clang tool beside a compile.
- B2 was graded a third time after the Leaf-line edit (job_bat + lk552 on the final sources): same results (vland strict / non-strict, leaf, pk,
  link, callee, rederive); its tracker runs used the second run's grade JSONs, whose relocation pairs the final objects reproduce (objects differ
  from the second run's only in comments: work leafline check, evidence/leafline_edit_check.txt).
- work/ was cleared with clean.py at hand-back (744 MB); the evidence each claim needs was copied into the run dirs first.
