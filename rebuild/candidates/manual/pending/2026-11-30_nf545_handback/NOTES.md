# NF545 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF545. Lock owner NF545.
Tools: NF543's tools/, hptools/, hp18tools/, tracker/ copied (agentNF543 -> agentNF545, W501_OWNER NF545). New: tools/screen545.py /
screen545b.py (item-1 screen v2: defining header by class body, the condition stack at the PDB declaration, landed siblings defining a member
under the same positive macros, row shape, other binders), tools/draft_player545.py, draft_hra545.py, draft_p3_545.py, draft_c2_545.py,
draft_c3_545.py (edit scripts on the tree file, exact-once), tools/pr545.sh (probe summary), tools/callers545.py (retail E8 call-site scan),
tools/chainN1.sh.

## HEAD
- At hand-back the FullDecomp ref reads b9ee1b0044 (not 12a3004075); no file under rebuild/src, rebuild/tests, rebuild/include, rebuild/oracles or
  rebuild/candidates/manual is newer than base1, and every orig/ copy is cmp-equal to the tree.
- Reading and screen only until "HEAD moved" (12a3004075, NF543 + NF544 landed, agree_pdb 32,362). Marker checked absent before the base and
  every lock / orig round. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,362 = the coordinator's figure; addrs / inc_head / root_head rebuilt.
- The 33 changed spellings (r29/nf543_544_spellings.tsv): no row of mine names any of their methods; every orig/ copy was taken after the
  message (cmp-equal to the tree at hand-back time; re-check before landing).

## Screen (screen/)
- item1_screen2.tsv: the 114 score-2 rows; 3 arity / callconv rows dropped (NF543's paper verdict), the other 111 still OPEN and in none of HOLDS /
  HEADER_QUEUE / T3 cols 2-3 / live locks / NF539..NF544 hand-backs. Of the 111: 75 have the PDB member declared inside the class body of an engine
  header (condition stack read from the header; includes 0x0082A270, which NF542 called nodecl: CMarkerInfo is declared in CMiniMapDisplay.h),
  3 are NF542 header passes my class-body reader did not resolve (CLevelLoader, NPlayerGui::CMultiStatBar, CNavigatorManager), 29 have no
  declaration and 4 no engine header (33: F545-5, screen/nodecl_followups.tsv). 52 of the 74 header passes are self-only closers with a landed
  sibling defining a member under the same positive macros.

## Run dirs (16 rows, +16 agree_pdb expected, all full gates)
| run | item | rows | units |
|---|---|---|---|
| C1 | 1 (score-2 class moves) | 0x00633420 0x00633700 0x006337C0 0x006338D0 0x006339B0 0x00633B10 0x00633B40 0x006B0130 0x006B0210 0x006D6470 0x007448B0 0x00744950 0x007899E0 0x00789B00 0x00789C90 | own |
| C3 | 2 (R489-3 drop) | 0x005E9B70 | own |
Held: held_rows/C2 (0x00581DDB, item 4 F543-4). F543-5 (0x009BA170): evidence only (NF545-1).

## Gates (C1 / C3)
- Strict WARN sets (warncmp537, evidence/warncmp.txt): SAME 7, FEWER 9 (SHARED_HEADER_AVAILABLE CAInputProcess x5, 0x00744950 x4, CTCHeroRangedAttacks,
  CTCTavernGame gone), MORE 0.
- vland strict HEAD v new: HEAD had HEADER_POLICY on 8 rows (0x00633420 / 0x006338D0 / 0x006339B0 / 0x00633B10 / 0x00633B40 / 0x00744950 /
  0x00789C90 / 0x005E9B70); new is MATCH / RELOCATION_MATCH on all 16 (not worse). STRICT=0: MATCH / RELOCATION_MATCH, behaviour PASS 16/16, HEAD = new.
- Leaf raw-equal 16/16 (objcmp). .drectve EQUAL 15/15 in C1; C3 gains `/alternatename:??$GetSubDef@VCTavernGameDef@@@CDefClassBase@@...=?GetSubDef@...`
  from the header's member-template declaration: NF531-1's three checks hold (declaration in the shared header; the right-hand side is in no
  table line and no rebuild/src source declares or defines it; no `drectve unit` T3 line names it), and the landed SetState 0x005E9B20 (same
  preamble) emits the identical line; llvm-nm over the 41 C3 census objects finds the right-hand side neither defined nor referenced. The plain
  .drectve gate will stop on C3: it lands under NF531-1.
- pk_all --leaf --addrs: `# leaf` names the new self 16/16. Gained copies: scoped_ptr operator-> (CPlayer rows), CDefPointer / CIntelligentPointer
  / CTCBase::GetParentThing / CWorld::PeekGameTimeManager inline accessors, all NOADDR leaf n reach n; 0x00744950's GetTimeBasedVisibilityMultiplier
  reads EQ at 0x00744580 (leaf n reach n). **No row keeps a leaf-referenced NEQ copy; no NEQ copy at all in C1 / C3.**
- name_gate: PASS on 13 rows (HEAD FAIL 2..6); 0x007899E0 3 -> 1, 0x00789B00 3 -> 1, 0x00789C90 6 -> 3 (the remaining FAILs are HEAD's own:
  RELOC_NAME DELTA_NOTIONAL_ZERO / LOCAL_CLASS of the def views); 0x005E9B70 2 -> PASS.
- Layout (layout523, clang): DIFF 16/16 by design (row-local carrier on the flat default v the header's retail branch); every member the rows touch
  sits at the same offset in both dumps (evidence/layout/TOUCHED_OFFSETS.txt: names / types differ only); sizeof equal on the 15 C1 rows (CPlayer 556, CTCPhysicsBase 64, CTCHeroExperience 96, CTCPerceiveThing 88, CTCHeroRangedAttacks 76). C3: the row-local view
  0xD0 becomes the asserted 0xF0 class (NF531-2: size asserted, TavernGameState .. StateTimer asserted at the same offsets, no sizeof use).
- calleegate502 v u_ALL rec: callee PASS 16, definers (??_7 / ??_G / ??_E sets) PASS 16, planted control FLAGS 16. No row emits a vftable (slot
  reader: 0 slot rows in either set).
- Definer link (EXPECT first: tracker/EXPECT_LINK.txt): C1 unit "added by set 1: 0", control +1 (0x00633420's self) as stated; C3 unit +0 (9 = 9),
  control +1 (0x005E9B70's self). C1's line count is 3 -> 4: 0x00744950's pick-any GetTimeBasedVisibilityMultiplier (EQ) against the strong
  0x00744580, the same symbol HEAD's landed twin 0x007448F0 already duplicates. RHP29-1 says debt, NF531-3 says hold: 0x00744950 is contingent
  (NF545-2). Expected agree_pdb: firm +15, contingent +1.
- Old-spelling census (compiled; 87 C1 + 41 C3 HEAD sources naming the methods, rc 0 all): no object outside the rows emits an old `_Methods` /
  `long` self. No old self had a table line.
- Table re-derive (evidence/table_rederive.txt): C1's one witnessed line (?RemoveFromInterface@CAInputProcess@@QAEXXZ -> 0x00A0D2D0) and C3's
  (?g_bTavernGameQuitRequested@@3_NA -> 0x013BAE1C) reproduce; no new pair. TABLE_CHANGES / HAND_TABLE_CHANGES empty.
- Tracker (EXPECT first: tracker/EXPECT_NF545.txt): u_C1 SPLIT_CLOSED 15, u_C3 1, u_ALL agree_pdb 32,362 -> 32,378 (+16), split_fixable 3,924 ->
  3,908, 0 NEW_SPLIT, REPO_STABLE. As expected.
- Names: every new self is in Ego_r.pdb and FableWin.pdb (evidence/pdbsets.txt). No descriptive name, no catalog relabel.
- Tests: every row has a self-contained HEAD test (old local models, no row-source include): unchanged, debt (RHP30-2).

## Item 4
- F543-4 (held_rows/C2): the respell is clean in the row (leaf raw-equal 88 B, RELOCATION_MATCH), but the respelled inline copy
  ?GetQuickAccessItem@CTCInventory@@QBEJJ@Z is emitted pick-any (63 B: the row's `optimize("y", off)` frame) and reads NEQ at 0x00581E33 (60 B),
  and the VC7.1 link adds it as a duplicate of 0x00581E33's strong body (NEWDUP). land_check's pk stage stops a gained NEQ copy at a table
  address; held. T3 line nf307 also names 0x00581DDB in column 2. Route: retail inlines the call, so the row needs a form that does not emit the
  copy (e.g. the declaration-only member plus the body expanded in GetQuickAccessItemDef), probed in a later round.
- F543-5: no E8 / E9 call and no absolute reference to 0x009BA170 anywhere in Fable.exe (evidence/f543_5_retail_callers.txt), so NF542-2's
  call-target evidence cannot exist; NF545-1.

## Stop rule
- 16 rows ported and gated (firm 15 + 0x00744950 contingent on NF545-2). The stop rule's floor (15) is met, but the half is not exhausted:
  item 3 has no probe yet and about 50 sibling-ready item-1 rows remain (screen/item1_screen2.tsv). First leads on headers this round proved:
  item 3's 0x00744500 / 0x00744540 (CTCPerceiveThing, definer 0x00744ED0) and 0x006AFE20 (CTCPhysicsBase, definer 0x006B0780), then the
  CRenderManagerCore / CSurface / CHandleBasedMemoryPool / CWorld class moves with their definers.

## Process notes / departures
- chainN1.sh was started with a shell `&` instead of run_in_background (it ran to completion alone; no compile overlapped it). Recorded as a departure.
- The first tracker runs failed (relative src paths in the spec, then a leftover sandbox); the failed sandboxes were cleared with clean.py and the
  runs redone; the figures above are from the redone runs (REPO_STABLE).
