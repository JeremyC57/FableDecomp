# NF527 notes (2026-11-30)

Setup: NF525's tools/, tracker/, hp18tools/ copied (agentNF525 -> agentNF527, lock owner NF525 -> NF527). HEAD f8b6cb5178 (read from
.git/HEAD ref file, no git run). Base tracker (tools/base512.sh) run at start: agree_pdb 32,045 (work/trk_base0).

## Item 1 re-check (R499-8), work/recheck.tsv + work/recheck2.tsv
322 candidates from NF525's PORT_SCREEN.tsv: 311 OK (old self = the base rec dump's self, no T3 line in any column, not in HEADER_QUEUE,
no foreign lock, not NF526's); 4 are NF525's P1 landing rows; 7 are named by a T3_PORT_QUEUE line (any column): 0x004582BA, 0x005DBE30,
0x0066126B, 0x007498E0, 0x00838740, 0x008571A0, 0x00A44A40 -> out of item 1 (0x008571A0 is also an item-3 row).

## Item 1.4: the 5 class-mismatch candidates (hand read, rtti-vtables-full.tsv) -> FOLLOWUPS F527-1..5
None landed this session. 0x0054E980 (RTTI: CViewport's own body, also in CScrollingViewport's vftable) and 0x005C2A5C (RTTI: the
TransferableVector<CItem> Resize; header CItem lacks a default ctor) are the row's own class by RTTI; 0x0083CF70 / 0x009D80A0 are
destructor units; 0x00B1DB00 is CPSCDecalRenderer's own Update (PDB name in egor + fablewin), not CPSCBase's.

## Item 1.5: inherited_slot (R525-3) -> INHERITED_ROUTING.tsv (tools/inherit527.py)
Exception check stated first (evidence/inherit_expect_stated.txt): 0 hits expected, 0 found -- the egor / fablewin sets carry their own
builds' addresses, egod has none, so no PDB set can name a slot symbol at a retail target; no pair is added back. Routing (64 lines):
naming 16 (derived override in a PDB set and the derived header text declares it), header_queue 34, same_class_multi_address 14 (the
vftable class is the slot class: one name at two retail addresses, e.g. 0x0042D930 / 0x0042D9A0, 0x0069B790 / 0x0069E790; neither route,
a fold / ruling case). The header check is a text match of `Name(` in engine/<Derived>.h (approximate; access and signature not compared).
The naming rows were not batched this session (budget).

## Item 1: batch B1 (CPersistContext_TransferableVector.h + CPersistContext_TransferableComponent.h), 16 rows
Probed per header first (tools/probe527.sh: HEAD + new VC7.1 compile, DEF / UND differences, pk_all --leaf): 0x005663C0 (TV) and
0x0040F870 (TC) first, then the rest. Attempted 28 (the 24 TV + 4 TC candidates of this family that are NF527's, 0x005C2A5C included, read by hand as a class-mismatch row),
ported 16: the 7 Size rows, TransferIn <float / long / unsigned long>, TransferOut TV <float / ETutorialCategory>, TC TransferOut
<float / unsigned __int64 / CWorld::ESaveType / EHeroCentreDoorType>. Every callee keeps its HEAD spelling (UND sets equal HEAD v new);
0x005663C0 declares the out-of-line float traits reader as a declaration-only explicit specialisation (as landed 0x00615920).
Misses (12, rejected on reading, before any compile; FOLLOWUPS F527-2 / 6..11): 6 callee-spelling rows (pointer stand-in or const/non-const traits callee the header cannot spell),
2 CItem rows (header CItem has no default ctor), 3 Resize rows (STLport out-of-line calibration; not probed), and 0x005C2A5C (Resize<CItem>, header CItem).
0x0040FBA0: the first port (a plain local copy) graded DIFFER(37v37) in vland (pk's `# leaf` source_a=yes is NOT a byte check); the
fix keeps HEAD's row-local long traits with its inline copy-and-forward writer (load order), vland RELOCATION_MATCH (work/old/B1b_vland_only).
Yield: 16 / 28 attempted. The family has no more candidates, so B1 is below the brief's 30-row batch size by construction; the stop rule
was not reached (16 >= 15).
Layout (R484-1): layout523 cannot name a template instance (NO_DUMP, as NF525 P1); tools/laymanual527.py dumps clang MS-ABI layouts
with codegen: every row sizeof 8 -> 8 and a 4-byte pointer member at +4 both sides (row-local pad / local vptr struct -> the header
class with its vfptr base): evidence/layout/LAYOUT_MANUAL.tsv.
B1 gates (chain524 re-run on tree c977677ff3-era base rec, agree_pdb 32,062; orig/ not stale after each HEAD move):
- vland HEAD = new 16/16 (7 MATCH, 9 RELOCATION_MATCH, tests PASS: self-contained mirrors, unchanged); leaf RAW_EQUAL 16/16 (leafraw515);
  .drectve / objgate: ALL_EQ 4 (the TC rows), NOT_EQ 12 only by gained pick-any vector<T> members (?size / ?begin / ??A: all NOADDR, leafref n,
  reach n, R524-1 / R514-1) and dropped row-local stand-in COMDATs; strict HEADER_POLICY -> PASS or equal both sides (not worse);
  name_gate NO_WORSE 16; newname 0 conflicts; rgate differential / absolute PASS 16, definers PASS (control flags), table: 1 REPRODUCED,
  14 sidecar (second witnesses of existing pairs), no GONE; pk_all --leaf: 0 NEQ copies (all gained copies NOADDR n n).
- Definer link (stated first, batches/B1/evidence/deflink_expect_stated.txt; extras the 11 vftable emitters, fresh HEAD work/wd_X1):
  duplicates 9 -> 0 (the shared stand-ins), 16 NOW_RESOLVED, 1 RESOLVED_TO_GONE (0x005E8CC0's old Unproven-enum self, referenced by no
  object now); plant (copy of the new 0x0040FB60 object placed FIRST, tools/deflink527.sh): +0 duplicates as stated, the self's definer moves
  to planted_copy.obj.
- Slot read (witness501s, 11 emitters): each of the 16 new selves is the emitter's slot symbol at its target, missing from the table ->
  16 HAND adds (apply_table --dry: add 16, misses 0, multi-target 21 = 21). 8 more pairs at non-B1 targets: RULINGS_NEEDED R527-1.
- Census: old spellings carry no table line (no delete / rewitness owed); ref_scan TOO_MANY (as P1). New-spelling source census (R508-2):
  no other source defines any of the 16 new spellings (one test-local specialisation of TransferableComponent<unsigned __int64>::TransferOut
  in 0x0083E1F0's test, not linked into the game).
- Catalog (CATALOG.tsv): 9 name relabels (7 vfunc_0 -> Size, 0x0057F6E9 / 0x005E8CC0 TransferIn with T read from the slot symbol); Module
  fields not changed (runpair applies them: FOLLOWUP F527-12).
- Tracker (EXPECT_B1 stated first): exactly 16 standin -> agree_pdb, 0 other changes, 0 new splits; agree_pdb 32,062 -> 32,078.

## Item 2: S2 (0x004B6AA0 CQuestManager, 0x009A6B70 CDriveManager) -- 2 rows ready
NF525 I2 recipe on engine/CTBaseSingletonNoDefaultAlloc.h + FABLE_RETAIL_SINGLETON_INLINE_DTOR; selves ??_G?$..@V<C>@@@@UAEPAXI@Z (egor + fablewin).
vland RELOCATION_MATCH both sides; objgate NOT_EQ by the template respell of the derived names (destructor unit, R507-2 / R509-3);
leaf RAW_EQUAL 2/2 (0x004B6AA0 by hand: leafraw515's rename map is global and both rows rename the same ??_7; evidence file); strict
HEADER_POLICY -> RELOCATION_MATCH PASS; name_gate NO_WORSE; pk 0 NEQ; layout SAME (sizeof 4, vfptr only).
R507-2 copies: the CQuestManager ctor 0x004B4770 (fresh) defines a ??_G<CQuestManager> copy: pk --addrs EQ at 0x004B6AA0; no landed object
defines a ??_G<CDriveManager> copy (0x009A6610 CSystemManager::Initialise, fresh: only Get / Set / PClass).
Table: the leaf pairs ??_7<CQuestManager> -> 01239370 (already in the table, witness 0x004B4770: duplicate, NF517) and ??_7<CDriveManager>
-> 0129AFEC (missing: TABLE_CHANGES add, witness 0x009A6B70 in the run; RTTI .?AV?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@, Ego_d
PUB32). rgate's differential / absolute FAIL for 0x009A6B70 is only that pair (target untracked, no tracker self). No stand-in pair added
(R525-2); multi-target 21 -> 21. Definer link (stated first): MakeOne duplicates 1 -> 1, plant +1 (strong MakeOne) as stated.
Tracker (EXPECT_S2 first): 0x004B6AA0 / 0x009A6B70 agree_std -> agree_pdb, 0x0129AFEC untracked -> agree_pdb; 0 new splits; +3.

## Item 2: S3 (0x0043B570, R525-1) -- 1 row ready
FABLE_RETAIL_SINGLETON_INLINE_DTOR defined in the CPlayerGui ctor row (one #define + comment). vland RELOCATION_MATCH both sides; leaf
RAW_EQUAL; pk_all --leaf with --addrs (??_G<CPlayerGui> -> 0x0043CB60): HEAD 478 lines (1 NEQ: that copy, 30 v 31) -> new 479 lines, 0 NEQ:
the copy reads EQ at 0x0043CB60, one gained ??1<CPlayerGui> NOADDR n n, every other copy unchanged (diff of the two pk tables).
Full re-witness: rgate507 re-derives the row's lines: 79 REPRODUCED, 17 sidecar, 3 GONE + 1 add that the HEAD object reproduces
identically (control: evidence/TABLE_DERIVED_HEADCONTROL.tsv; anon-namespace hash + two ??_E slot aliases): RULINGS_NEEDED R527-2, no
TABLE_CHANGES. Link: duplicates 0 -> 0 (linkgate's FAIL is only "old name still bound": the self is unchanged). strict HEADER_POLICY both
sides (not worse). T3 line 3549 (nf432) names 0x0043B570 in column 4: T3_PULL.tsv pull / restore. Tracker: no change (EXPECT_S3 was
written AFTER the run -- the only expectation not stated first; it states no moves).

## Not reached (budget)
Item 1 beyond the Transferable family (the other ~285 candidates, by header), the inherited `naming` rows, item 3 (the 8 ??_E rows,
0x0069B790 / 0x008571A0, the namespace rows). See FOLLOWUPS.
Departures: `cp <file> /dev/stdout` once (a mistyped copy; nothing written); otherwise none known (no git, no rm, no sleep, nothing written
outside my folder, every grade under timeout 900, one heavy job at a time).

## After the advisor review (final)
- .drectve EQUAL: B1 16/16, S2 2/2, S3 1/1 (tools/drectve517.sh; evidence/drectve.txt). B1 strict on the re-run (evidence/strict_table.txt):
  13 HEADER_POLICY / MATCH -> MATCH / RELOCATION_MATCH, 2 RELOCATION_MATCH both, 0x0040FBA0 HEADER_POLICY both (its kept local traits): not worse.
- Slot reads of given objects (witness501s slots_obj, work/objn_s: new 0x0043B570, new 0x004B6AA0 / 0x009A6B70, fresh 0x004B4770):
  S3's two ??_E lines (??_E<CPlayerGui> -> 0x0043CB60, ??_ECPlayerGui -> 0x00444F20) reproduce same_witness from the NEW 0x0043B570 object,
  so R527-2 reduces to the anon-namespace hash line (identical in HEAD and new objects). 0x004B4770's ??_E<CQuestManager> -> 0x004B6AA0 is
  missing from the table -> S2 HAND add (apply_table --dry add 1, misses 0, 21 = 21); the S2 tracker re-run with it: same 3 moves, +3.
- S2 definer sets (evidence/DEFINER_SETS_NM.txt): HEAD {??0/??_7/??_E/??_G CTBase..@@ in both rows; template <CQuestManager> in
  0x004B4770} -> new {template <CQuestManager> / <CDriveManager> in the rows} -> plant +1 copy; rgate's definers_FAIL is that intended
  respell (destructor unit, R507-2). After S2 no landed object defines the old non-template names (0x004B4770's source has a row-local
  TEMPLATE model; its object emits only the template names); no table line names them.
- S3 definer link (stated first; extras fresh 0x0043CB60 / 0x0043A570, work/wd_X3 at 06ec41b7): duplicates 0 -> 0; plant (new
  0x0043B570 first) +2 = its two strong definitions, as stated; the map's ??_G<CPlayerGui> definer moves to planted_copy.obj. One
  stated item did not occur: ??1<CPlayerGui> did not "become defined" -- 0x0043A570 already defines it on both sides (no diff line).
  No landed `// Leaf:` is ??1<CPlayerGui> (inline in retail). S3 layout: CPlayerGui record identical HEAD v new (sizeof 824).
- HEAD moved during the session: f8b6cb5178 -> de8e00603e -> d724e186 -> c977677ff3 -> 06ec41b7e5. The B1 / S2 / S3 chains ran on the
  base rec of c977677ff3-era (agree_pdb 32,062); orig/ of all 19 rows re-checked against the working tree at 06ec41b7: not stale. The
  last move came after the chains: B1 / S2 / S3 read none of its rows as far as checked (orig not stale), but the tracker / link were not
  re-run on 06ec41b7.
