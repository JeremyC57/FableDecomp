# NF535 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF535 (A). Lock owner NF535.
Tools: NF533's tools/, hptools/, tracker/, hp18tools/ copied (agentNF533 -> agentNF535, W501_OWNER NF535). New: tools/edit535.py (exact-once
specs + a TAIL replace-all after the LAST occurrence of a marker), tools/cen535.py (object census: which objects define / reference a symbol
list, with COMDAT kind), tools/job_cen1.sh (census compiles), tools/mkspec535.py (mkspec accepting a witness grade equal HEAD v new),
tools/fin535.py, tools/chain1..7.sh (the sequential heavy jobs), tools/foldcmp532.py (from NF534). Specs: work/spec1, spec1b, spec3, spec4.

## HEAD
- base1 (13:11) on fd99c9d9a6 (NF533 landed) read 32,178; superseded (work/trk/base1_pre) when NF534 landed.
- base2 (13:17) on 2494821bee (NF534 landed): REPO_STABLE, agree_pdb 32,184 = the coordinator's figure. Every grade, census, link and tracker
  run uses base2 (work/trk/base1 is a symlink to base2 for the tools). orig/ copies were taken from fd99c9d9a6's tree and are cmp-equal to the
  2494821bee tree (NF534's rows are not mine).
- At hand-back the ref reads f0febfc6d5 (mtime 13:20:57): no rebuild/include, rebuild/oracles, build_candidates.ps1, rebuild/src/compiled or
  pipeline .py file is newer than base2's stamp and every orig/ file is cmp-equal to the tree, so the compares stand (work/HEADNOTE.txt).

## Batch F1 (item 1, 15 rows): the no-header filter retypes + one callee self -- GATED, ready (NF535-3 for 0x006AF180 / 0x006AF280)
- 14 of the 16 F533-2 rows. Recipe (NF533-2 / R489-3): `T*` -> `const T&`, operator() const, `->` -> `.` in the body; where the body calls a
  row-local member on the parameter, that member's qualifier only (0x006A8630 inline GetTC(long) const; 0x006A75B0 slot 48 const, a vtable
  call). GetPhysicsTC rows take the header's const overload (`const CTCPhysicsBase*`). R489-3 per row (evidence/r489_3.tsv): no null test,
  reassignment or indexing of the parameter, 14/14.
- 0x006AF180 / 0x006AF280: the event class moved onto engine/CMessageEvent.h (was a local `int pad[13]` model / the stand-in CMessageEventCalls),
  the filter members take their Ego_r names, 0x006AF180 returns bool in the `&&` form (the if form read 26 v 29 B) -> RULINGS_NEEDED NF535-3.
- 0x006A7430's callee 0x00830320 respelled QAE -> the PDB QBE_NW4E: the callee gate (R499-2) failed against base2 (target self was the stand-in
  QAE_NJ), so 0x00830320's self row joined as unit 006a7430 (UNITMAP): its row-local model gets the enum + const; callee gate 15/15 PASS against
  the unit's rec (u_F1b); TABLE replace (witness 0x006A7430), apply_table --dry: replace 1, misses 0, multi 21 = 21.
- Held (held_rows/F1h, HOLDS.tsv, F535-1): 0x006A81F0 / 0x006A8240. The object census (220 landed objects: every source naming the 15
  classes, their four shared headers' includers (hclosure, recall control: every table witness of the 14 selfs is in the set), and the item 2
  census) found 0x00744FB0 emitting both PDB selfs pick-any, NEQ (reach y) at the two addresses.
- Gates: vland STRICT=0 HEAD = new 15/15 (MATCH x5, RELOCATION_MATCH x10); strict: identical WARN sets 13/15, 0x006AF180 / 0x006AF280 lose
  theirs; leaf raw-equal 15/15 (0x006A8B40 / 0x006A8C00 by foldcmp: objcmp's HEAD pick is the known prefix mismatch); .drectve equal 15/15; pk
  --leaf --addrs source_a=yes 15/15, 0 NEQ; gained: only the selfs and NOADDR pick-any GetPhysicsTC const / GetTC const (leaf n reach n; in no
  table line, no landed definer, no declaration-only use); name_gate one fail fewer 15/15; layout SAME 13, DIFF names / types only 2 (NF530-5);
  definer link: unit added 0 (X-only _M_insert_overflow pre-existing), control exactly +1; unit 006a7430 link added 0, control +1; table:
  re-derive (evidence/table_rederive.txt) only the replaced line; census: no landed object references any old spelling; the old
  NoiseCameFromThing pointer spelling stays defined by 0x00809210 (held row's sibling, F535-1).
- Tracker base2 v u_F1b: 15 SPLIT_CLOSED (0x00830320 split_unknown -> agree_pdb), 0 NEW_SPLIT, 32,184 -> 32,199. As stated (tracker/EXPECT_NF535.txt).

## Batch E2 (item 2, 8 rows in 3 units): strong owners -> pick-any emitters -- GATED, ready subject to RULINGS_NEEDED NF535-1
- Units (UNITMAP): 00633be0 {0x00633BE0, 0x00633BF0, 0x00633CB0}; 009f2e20 {0x009F2E20, 0x009F2E70 (Option S thin, kind S, file unchanged),
  0x009F2EC0, 0x009F2F10}; 00a5c5c0 {0x00A5C5C0}. BF0 / CB0 are NF533's held_rows/C1h rows, 2EC0 / 2F10 NF531's held_rows/P4m rows, A5C5C0
  NF533's C2h port, each unchanged except as below.
- Owners: 0x00633BE0 and 0x00A5C5C0 define the self `inline` out of class in the row (the header declares it non-inline; NF532-1's row-carried
  form); 0x009F2E20 takes the header's inline Uninitialise (FABLE_RETAIL_CSURFACE_COPYTOMEMORY_PASS26, + rebuild_abi.h for its assert). Each
  emits its self pick-any through an anonymous-namespace function compiled under `#pragma inline_depth(0)` (no local class: the first form, a
  local struct, read name_gate LOCAL_CLASS +1, work/E2_run1). The thin row's object (graded through a copy that includes the new owner by
  absolute path, evidence/thin) carries Uninitialise pick-any and ??4CSurface MATCH.
- Gates: vland STRICT=0 HEAD = new 7/7 (+ thin MATCH); strict-leaf (LANDVERIFY_STRICT_LEAF=1) MATCH 3/3 owners; strict not worse (0x00A5C5C0
  loses its warning); leaf raw-equal 7/7 (+ thin 76 B); .drectve equal 7/7; pk: every copy of the three selfs EQ at its owner (0x00A5C570's
  SetCapacity copy EQ at 0x00A5C5C0, census_pk); undefined sets HEAD = new 7/7 (evidence/undiff.txt); name_gate not worse (2EC0 / 2F10 3 -> 1,
  A5C5C0 2 -> 1, the rest like for like; BF0 / CB0 ungradeable both sides: DIFFER on the witness grade, as HEAD); layout SAME 4, DIFF 3 (CSurface
  names / alignment of the derived view, CSimpleMemoryPool 12 -> 28 truncated view grown: NF531-2); link: HEAD 1 duplicate (Uninitialise@CSurface_Methods)
  -> 0, added 0; control +1; control 2 (HEAD's strong 0x00633BE0 object beside the unit) exactly +1; table: every witnessed line re-derives
  (0x00633BF0's two lines by llvm-nm: its witness grade is DIFFER on both sides), TABLE / HAND empty.
- Tracker base2 v u_E2: 5 SPLIT_CLOSED (BF0, CB0, 2EC0, 2F10, A5C5C0), 0 NEW_SPLIT, +5. As stated.

## Batch G1 (item 3, 6 rows): GetBoundingInfo stand-in binders -- GATED, ready
- The row-local CTCPhysicsBase declaration `GetBoundingInfo(C3DVector*, float*)` -> `(C3DVector&, float&) const` (engine/CTCPhysicsBase.h
  declares the same), calls `(&c, &r)` -> `(c, r)`. Objects differ only by that undefined symbol (6/6); leaf raw-equal; vland STRICT=0
  RELOCATION_MATCH both sides 6/6, strict WARN sets identical; pk 0 NEQ (0x006698D0's reach-only NEQ IsIncludedInThingScans is HEAD's too:
  DEBT); 0x00669110's / 0x006698D0's OverlappingSphere copy EQ at 0x006689E0; name_gate one fewer 6/6; link 0 / control +1; table: the PDB pair
  is already tabled (witness 0x006A7050, NF517), the stand-in had no line: TABLE / HAND empty; tracker 0 moves (as stated).
- After G1 only the held 0x0050EF30 binds the stand-in (F535-2, RULINGS_NEEDED NF535-2).

## Batch R4 (item 4, 10 rows): different-name respells, probe 10 / 10 -> batched
- Picked from the 47 (NF533 screen533, same_name n): P6 same-class renames whose current self is in no PDB set and whose target is a PDB name
  the table binds at the address. 0x0059D9AD screened out (engine/CTCInventoryTrade.h declares the old name; F535-6).
- Per row: self respelled in the row-local model (name; const / private / static-private / reference parameter as the PDB spelling says; 0x00728460's
  +0x18 word respelled AppearanceSeed, same size). Checks: the new spelling maps to one target in addrs.tsv 10/10; header text: five headers declare
  the new member in that form, none declares the old; no other object binds an old spelling (text census; 0x0071A810's call is a different,
  global-scope stand-in: F535-5).
- Object census (advisor): no header carries an inline body of any of the ten new members, so the census is the 27 sources naming class +
  member (old or new), recall control: every table witness of the ten selfs is in the set (evidence/census_objects.txt). Result: no object
  defines any new self; no object references any old spelling; 0x0071A810 references the global-scope stand-in
  ?DestroyMapwhoNode@CThingMapManager@@QAEXPAVCTCMapwho@@@Z (F535-5), so 0x00637A10 goes alone. Six more binders already call the new
  spellings (0x0071A730 / A750 / A7C0, 0x0082A570, 0x008A0BC0, 0x008BC1A0; each pair already tabled under another witness, NF517).
- R489-3 for 0x00637A10's `T*` -> `T&` (evidence/r489_3.tsv); 0x00728460's member respell: DEBT + RULINGS_NEEDED NF535-5. Header access read for all
  five declaring headers (CTCAvoidRegionExit / CTCInventory / CMiniMapDisplay public; CInputProcessMain / CModeThunderLightningStorm private).
- Catalog: the ten catalog names carried the made-up members; CATALOG.tsv / relabel.tsv give the PDB names (NF534's 0x007650D0 form); u_R4c /
  u_ALL4 re-ran with the catalog lines first: the same moves.
- Gates: vland STRICT=0 RELOCATION_MATCH HEAD = new 10/10; strict WARN sets identical 10/10; leaf raw-equal 10/10; objects differ only by the
  self (undefined sets equal 10/10); .drectve equal; pk 0 NEQ; name_gate one fewer 9/10 (0x00687E70 DIFFER on the witness grade both sides);
  layout SAME 9, DIFF names / types 1; link 0 / control +1; table: every witnessed line re-derives, TABLE / HAND empty; tracker 10 SPLIT_CLOSED,
  +10, 0 NEW_SPLIT. As stated.

- The other 37 different-name rows: one-line dispositions in evidence/item4_dispositions.tsv (24 P4 class moves = P5a ports; 5 screened by
  T3 / HOLDS; 2 ??_G units; 1 header-declares-old; 12 P6 candidates, 5 of which keep a member name that is itself in a PDB set for the class
  (possible folds / swapped pairs, NF520), 7 plain candidates not probed this round).

## Other checks
- Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks / descriptive_names / fold_list carry no line for any of the 39 rows;
  self_symbols lines are replaced through SELF_SYMBOLS.tsv (current_line column).
- E2 thin-row link (stated first, evidence/link/EXPECT_thin.txt): HEAD 2 -> new 1 duplicate, added 0; the statement missed the Option S pair's
  own ??4CSurface duplicate (present HEAD and new).
- Callee gate (calleegate502, differential + absolute through reloc_identity): F1 15/15 against the unit rec (u_F1b), G1 6/6, E2 7/7, R4 10/10;
  definer sets (??_7 / ??_G / ??_E) equal with the planted control flagging, every batch.

## Combined
- u_ALL3b / u_ALL4 (F1 + G1 + E2 + R4, 38 spec units, R4 catalog lines first in ALL4; the thin row's file is unchanged): EXPECTED_MOVES.tsv
  (30 moves: 29 split_fixable -> agree_pdb, 0x00830320 split_unknown -> agree_pdb), 32,184 -> 32,214, 0 NEW_SPLIT.
- Departures (work/DEPARTURES.txt): one shell redirect wrote a small scratch file /tmp/x_<pid> outside the folder (EMITTERS grep output; not
  removed, no rm); one command named /dev/null as a cp destination (the cp failed: its source did not exist; nothing written).
