# NF549 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF549. Lock owner NF549.
Tools: NF547's tools/, hptools/, hp18tools/, tracker/ copied (agentNF547 -> agentNF549, W501_OWNER NF549; NF547's tracker outputs cleared).
New: tools/cenlist549.py (census lists: sources naming class + method), job_linkS.sh (Option S definer link, one object per TU, optional
EXTRA_OBJS), chainP1.sh / chainG.sh / chainG2.sh / chainG3.sh (probe and gate chains), job_trk549.sh, mkspecall549.sh.

## HEAD
- Read / screen / drafts only until the coordinator's "HEAD moved" (c520c13128, agree_pdb 32,431). Marker checked absent before the base and the
  locks / orig copies. base1 (c520c13128): REPO_STABLE, agree_pdb 32,431 = the coordinator's figure.
- FullDecomp then moved c520c13128 -> e8ed2de005 with no marker visible to me. `find rebuild/include rebuild/src rebuild/tests rebuild/oracles
  rebuild/candidates/manual/naming rebuild/build_candidates.ps1 -newer work/base1.done` finds no file and every orig/ copy is cmp-equal to the
  tree; base2 (the tracker compare base) was taken on e8ed2de005 right before the u_* runs, ref the same before and after
  (work/head_at_base2.txt, head_after_trk.txt).
- The 25 changed spellings (r29/nf547_548_spellings.tsv, column 3) match no symbol of any new object (llvm-nm, S1 / U2 / C1).

## Run dirs (15 rows; all full gates; +11 agree_pdb measured = expected)
| run | item | rows | units | moves |
|---|---|---|---|---|
| S1 | 1 (Option S, NF547-1) | 0x00A01F50 (thin, S), 0x00A02020 (thin, S), 0x00A02DF0 (owner) | 00a02df0 | +2 |
| U2 | 2 (F547-2, NF547-2) | 0x00744470, 0x007444A0, 0x00744ED0 (owner) | 00744ed0 | 0 (selves unchanged) |
| C1 | 3 | 0x009F3FF0, 0x009F3470, 0x009F35D0, 0x009F2F60, 0x007E5D00, 0x008023C0, 0x009F9D80, 0x009F9DB0, 0x0078BF00 | own | +9 |
Held: held_rows/S1c (0x00A02C00, the third thin row: calleegate R499-2, RULINGS_NEEDED NF549-1; +1 contingent, measured u_ALLc +12).

## Item 1 (Option S unit)
- Finding: HEAD's owner 0x00A02DF0 already defined all four bodies strong, in retail address order, on engine/CHandleBasedMemoryPool.h
  (DEFRAG) -- the "moves onto the header" step of the brief was already done. The unit is therefore the thin rows plus a comment-only owner
  edit (the unit list); the owner object is byte- and symbol-identical to HEAD (objcmp: no DEF / UND / body difference; leaf 585 B raw-equal).
- pk `--addrs` on the owner TU: FindLargestFreeArea EQ at 0x00A01F50, TestIfAreaIsGrowable EQ at 0x00A02020, GrowFreeArea EQ at 0x00A02C00,
  PartialDefragment EQ at 0x00A02DF0 (each thin row's leaf raw-equal: 47 / 209 B). R500-3: owner strict RELOCATION_MATCH HEAD and new,
  name_gate FAIL (2) -> FAIL (2) like for like (thin rows' PASS is not counted as a gain).
- Includers of the edited owner (new GOTCHAS line): at HEAD none (`grep -rl` of the owner file name in rebuild/src and rebuild/tests: only
  two comment mentions in 0x00A03A50 / 0x007460E0, no #include). After the unit: the thin rows 0x00A01F50 / 0x00A02020 (graded HEAD v new
  in S1: MATCH / MATCH, PASS) and, with NF549-1, 0x00A02C00 (RELOCATION_MATCH, PASS). The thin rows include the repo owner path
  (`../src/compiled/...`); the owner edit is comment-only, so the compiled TU is the same either way.
- Definer link (one object per TU, GOTCHAS 528; EXPECT first in tracker/EXPECT_LINK.txt): v1 (4 rows) added 0, control +4; v2 (3 rows,
  HEAD 0x00A02C00 object in both sets) added 0, control +4 (the four strong bodies), as stated.
- 0x00A02C00 split out: its thin object binds CombineAreas / FindFreeArea / MoveArea / CombineAdjacentAreas in the PDB CHeader spellings,
  whose targets keep stand-in selves -> calleegate FAIL (NF549-1). HEAD's owner object carries the same four relocations
  (held_rows/S1c/evidence/head_owner_growfreearea_relocs.txt). Its table change (4 `replace`, Header -> CHeader, witness 0x00A02C00;
  apply_table --dry: 4 replaces, 0 misses, multi-target 21 -> 21) and catalog relabel travel with it. The old Header spellings are emitted
  by no other landed object (old-spelling census + text census: only that row defines a global `struct Header`). F549-1 is the route.

## Item 2 (U2)
- From the landed OnCreate (U1 form): SetSoundRadius / SetSmellRadius plain `inline` (NF547-2). Leaf 157 B raw-equal; the two copies
  strong -> pick-any; pk: all four setter copies EQ (0x00744470 / 0x007444A0 / 0x00744540 / 0x00744500).
- Rows: the renaming-include views move onto the landed 0x00744500 preamble, inline self + anonymous-namespace emit helper (41 B leaves
  raw-equal). Selves unchanged (already PDB): RESULTS old = new; no tracker move.
- Link: HEAD's two strong-v-strong duplicates (rows v OnCreate) are gone, added 0; control +1 (the plant's TU-local helper), as stated.
- Census: no other landed object defines either setter (6 census objects, llvm-nm).

## Item 3 (C1)
- CSurface: 0x009F3FF0 / 0x009F3470 on the landed 0x009F40A0 HP5 / HP6 preamble: gained pick-any Lock (leafref y) EQ at 0x009F33E0, Unlock,
  GetDimensions, GetPixelFormat EQ at their addresses. 0x009F35D0: v1 (header-inline GetWidth / GetHeight) left pick-any copies NEQ at
  0x00415BD0 / 0x00415BF0 (leafref y: a hold); v2 uses _SIZE_OUTOFLINE (calls out of line, as retail) and writes the one expanded first
  GetWidth as its body GetDimensions().X -- leaf 271 B raw-equal, no NEQ copy. 0x009F2F60: strong out of line (_PIXELFORMAT); all nine
  census objects that emit ?GetPixelFormat@CSurface... read EQ at 0x009F2F60, none leaf-referenced (evidence/pk_census); 0x009F3390 still
  emits the old stand-in self (non-leaf, no table line: D549-2).
- 0x007E5D00: v1 strong self added a definer-link symbol (the landed same-TU UpdateTints 0x007E6450 emits the plain-inline body pick-any,
  EQ at 0x007E5D00) -> v2 row-carried pick-any form (NF543-3 shape). C1 v2 link added 0 by symbol (line count 55 -> 61: GetPixelFormat /
  GetWidth / GetHeight symbols HEAD already duplicates, D549-1), control +1, as stated.
- 0x008023C0: the plain retail branch places the opaque 4-byte member at +0x3E (measured); _UPDATE_LIST gives the typed +0x40 member (F549-2).
- calleegate C1: callee PASS 9, definers PASS 9, control flags 9. rederive: no table change (every pair already in the table).
- Old-spelling census (exact llvm-nm, 90 census objects + row objects): every old self is emitted only by its own HEAD row, except
  0x009F2F60's (0x009F3390, D549-2).

## Gates (all rows)
- vland STRICT=0 MATCH / RELOCATION_MATCH, behaviour PASS 15/15; strict HEAD v new not worse (WARN sets: SAME 5, FEWER 10, MORE 0; 0x008023C0
  HEADER_POLICY both, D549-5). Leaf raw-equal 15/15 (objcmp). .drectve EQUAL 15/15. No row emits a vftable (witness501s slots_obj on the new objects: no SLOTS rows; llvm-nm: no ??_7 defined in any new object;
  calleegate DEFINERS PASS 15).
- name_gate: FAIL -> PASS on 9 rows (S1 2, C1 7); owners like for like (0x00A02DF0 FAIL 2 -> 2, 0x00744ED0 PASS -> PASS); 0x007E5D00 2 -> 1;
  0x008023C0 3 -> 1; U2 rows 1 -> 1 (HEAD: SHARED_HEADER_AVAILABLE for the renaming-include CTCPerceiveThing view; new: LOCAL_CLASS for the
  TU-local emit helper CTCPerceiveThingEmit -- the NF543-3 swap).
- Layout (layout523, clang, run with nothing else running): SAME on the two owners; DIFF on the 13 class moves by design (row-local view v
  the header class), sizeof equal on every row (CHandleBasedMemoryPool 1124, CTCPerceiveThing 88, CSurface 16, CTCOracleMinigame 236,
  CTCTargetingPlayer 248, CTexture 8, CTCBerserk 116); every touched member read at the same displacement (leaf raw-equal).
- Names: every new self in Ego_r.pdb and FableWin.pdb (evidence/pdbsets.txt). No descriptive line.
- Tracker (EXPECT first: tracker/EXPECT_NF549.txt, written for 16 rows (+12) before 0x00A02C00 was split out; the addendum is after the fact): base2 v u_ALL SPLIT_CLOSED 11,
  agree_pdb 32,431 -> 32,442 (+11), 0 NEW_SPLIT, REPO_STABLE; per run S1 +2, U2 0, C1 +9. With S1c (u_ALLc): +12 and the four
  CHandleBasedMemoryPool callees split_unknown -> split_fixable (no NEW_SPLIT).
- T3: no T3_PORT_QUEUE line names a row in columns 2 / 3. Line 3294 (nf417 `_Methods` debt) names 0x0078BF00 / 0x007E5D00 in its reason text
  (column 4): T3_PULL.tsv (pull and restore; C1 answers those two mentions). HOLDS line 174 (F547-3) is answered by S1 (+ S1c).
- Tests: HEAD tests are self-contained (no row-source include) and unchanged.
- pk R524-1 sweep: across all 15 new objects no copy with leafref y or reach y reads other than EQ (NOADDR included); each file's `# leaf`
  line names the new self (source_a=yes).
- Hand-back recheck on e8ed2de005 (evidence/recheck_handback.txt): HOLDS only line 174 (F547-3, answered by S1 / S1c); HEADER_QUEUE none;
  T3 columns 2 / 3 none (line 3294 column 4: T3_PULL); no other agent's lock on any row.

## Stop rule
- 15 rows ported and gated (11 address moves + 2 unit owners + 2 self-unchanged U2 rows): the floor is met with no margin. One more
  (0x00A02C00) is ready behind NF549-1; NF549-2 (0x009F2F60 strong self) is the one firm row that a ruling could pull (then 14). The rest of item 3 is heavier type_model work (F549-5) or header lane (F547-7, F549-1, F549-2).

## Process notes / departures
- Probe compiles ran before the gates were redone twice: C1 v1 -> v2 (0x009F35D0 NEQ GetWidth / GetHeight copies; 0x007E5D00 link +1) and
  S1 v1 (4 rows) -> v2 (3 rows, 0x00A02C00 held). v1 evidence: batches/C1/evidence/v1 (v1 link, the 0x009F35D0 v1 pk, and the pk of 0x007E6450's OutputsFiring copy EQ at
  0x007E5D00 that justifies the pick-any form), held_rows/S1c/evidence/link_v1.
- Departure: one stray `sed -i ... /dev/null` (a leftover no-op in a shell line) named /dev/null as sed's file argument. sed refused (not a
  regular file); /dev/null is still the character device (checked). Recorded as a departure.
- work/trk/base1 was cleared with clean.py after its rec.json had been used (fin543, name_gate HEAD leaves); base2, u_ALL and u_ALLc are kept.
- Every background job used run_in_background; no shell `&`, no rm / rmdir (clean.py only), one heavy job at a time. Each vland / compile /
  pk / link step ran under timeout 900; the foreground probe wrapper pr545.sh (NF545's) wraps probe543.sh in an outer `timeout 1800` (its
  compiles are each under 900): recorded as a departure from the letter of "every grade under timeout 900".
- drafts/ (pre-move drafts, including the v1 forms of 0x007E5D00 / 0x008023C0 / 0x009F35D0) cleared with clean.py; the run dirs hold the forms
  that were gated.
