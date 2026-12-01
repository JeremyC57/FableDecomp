# NF566 notes (2026-12-01)

## Outcome
- 29 rows probed (26 pool + RN565-2's 0x008421C0 + NF565's 0x008492B0 / 0x00848DB0): 17 ported (batches/R1 16 rows, batches/R2 1 row),
  8 held, 3 header_lane, 1 not_naming. VERDICTS.tsv has each row's probe and evidence. R2 is separate only because 0x008CAFA0's port was
  found after R1's gates had run (the advisor's consistency check against 0x00845900's cast view); it shares no unit with R1.
- R1 units: every row its own unit, except 0x00466A75 with 0x004720F1 (identical 50-byte bodies, one name per address) and
  0x008492B0 / 0x00848DB0 / 0x00845900 with 0x008421C0: their NF563-2 right neighbour 0x00694430 reaches agree_pdb only through
  0x008421C0's table delete (RN565-2's same-run clause), so they must not land without it.

## R1 gates (HEAD 32e80dc364, base4)
- Strict vland HEAD v new (root_head): not worse on every row. HEADER_POLICY -> MATCH / RELOCATION_MATCH on 00401690, 00472095,
  00b806c0, 0087c8b0, 0087cd50, 0090e090, 008492b0; HEADER_POLICY both on 0069f4f0, 008448e0, 00848db0, 00845900 (HEAD's helper
  models kept, SHARED_HEADER_AVAILABLE warnings); MATCH / RELOCATION_MATCH both on the rest. Non-strict: every row MATCH or
  RELOCATION_MATCH with behaviour PASS, 008421c0 after its new test (below).
- Leaf raw-equal on all 16 (evidence/objcmp). `.drectve` EQUAL except 00472095 (+1 /alternatename, NF531-1 checked in B1: the right
  side is in no table, self or source and no drectve-unit T3 line names it).
- Leaf lines checked against llvm-nm of each new object (the 0x00BF7F70 lesson): every Leaf is a defined T symbol of its object.
- pk_all (repo version, --merge-anon --fold-eg --addrs, as land_check now runs it) on every new and HEAD object: no NEQ, no reach=y NOADDR. Gained pick-any copies are
  NOADDR leaf=n reach=n or EQ at their address (0x004CC340 IS_THING_ALIVE<CIntelligentPointer<CThing> >, 0x0090DF30, 0x0041C780,
  0x007180B0).
- Callee pairs: differential 8 lines (4 respells, each a lost stand-in and the gained PDB / self spelling), absolute 55 pairs, 0 NOT_BOUND.
- Table: rederive GONE x3 (00472095, 008421c0, 00845900) + NEWPAIR x1 (00845900) -> TABLE_CHANGES 2 delete + 1 replace;
  apply_table --dry: misses 0, multi-target 21 -> 21. Old-spelling census: only the rows themselves (and 0x008421C0's replaced test)
  name the three stand-ins (evidence/oldspell.txt).
- Layout (R484-1 / NF565-1): laymove548 unmodified on evidence/layout/spec.tsv: 23 / 23 SAME_OFFSET (evidence/layout/LAYMOVE.tsv); no
  bitfield is read. NF531-2 holds: every engine class R1 moves onto asserts its sizeof in the branch used (CCreatureAction_GetOutOfBed.h
  retail branch 0xB0, CCreatureAction_GetInBed.h retail branch 0xC0, DeclarePlayerACriminal 176, the VIRTUAL_MODELs 0xB0, ...), and no
  body takes sizeof, new or a by-value copy of a moved class (0x00848DB0's `new` is of the row-local CModeSleepBed).
- Behaviour: 0x008421C0 with its new test: RELOCATION_MATCH PASS strict and non-strict (evidence/vland/regrade_008421c0_*); every other
  row PASS with HEAD's test (004720f1 / 00466a75 with their new tests).
- Definer link (rerun after the census fix): unit 0 added duplicates; 11 plants +1 each as stated. The four landed rows whose Leaf is a
  pick-any 0x0090E090 newly emits (0x0041C780 / 0x0041C7A0 / 0x0041C7C0 / 0x0090DF30) were then added to the census (911) and the unit
  link rerun: 0 (evidence/link/RESULT_link.txt, EXPECT_link.txt amendment 3).
- NF532-3: every census emitter of a pick-any R1 leaf reads EQ at the row's address (28 for GetLength, 3 for IsOpen, 1 for the QBE
  FindMostRecentMessage; the two GFSerialiseVectorBinaryOut instances have no other emitter) (evidence/pk_emitters/SUMMARY.txt).
- Tracker dry run (base5 on aa96289278: agree_pdb 32,631 -> t_R1 32,646): 12 CHANGED + 4 SPLIT_CLOSED (004720f1, 00694430, 0084b100 to
  agree_pdb; 004720c3 to agree_descriptive) + 2 SPLIT_NARROWED (00466a75, 0090e090), 0 NEW_SPLIT; exactly the stated moves
  (tracker/out/trkdiff_R1.*). In the dry-run rec the NF563-2 neighbours 0x00692DB0 and 0x00694430 both read agree_pdb.
- T3: 18 lines name a unit row or a relocation target; 5 close, 13 pull_and_restore (T3_PULL.tsv). Grep: T3_PORT_QUEUE.tsv at
  266677671b, columns 2 / 3, every R1 row, every relocation target of the new and HEAD grades, the pool addresses and 0x004720C3
  0x00466A47 0x009CBC50 0x004016B0 0x0099ABD0 0x0099B720 0x00934920 (tools/t3hits566.py).
- NF531-1 rechecked at the current HEAD for 0x00472095's gained /alternatename (evidence/nf531_1.txt).
- name_gate (evidence/name_gate/SUMMARY.txt): NEW PASS on 10 rows; the 6 NEW FAILs are each a subset of HEAD's lines (HEAD 1..16 v NEW
  1..9): the live table's 0x004720C3 split that R1's own delete resolves, HEAD's NF560-1 data stand-in and local CGlobalObject (00b806c0),
  the pre-existing 0x0040F020 LowerBound split, HEAD's kept helper models (SHARED_HEADER_AVAILABLE / LOCAL_CLASS, CEventTalkedToBy ->
  CEventTalkedToAnyone like for like) and 0x01275760 ??_7CModeSleepBed@@6B@ (HEAD's, F566-10).
- warncmp (strict WARN lines): FEWER on 11 rows, SAME on 5, WORSE on none (evidence/vland/warncmp.txt).
- Slots (witness501s slots_obj / derive): 4 missing slot pairs, all in vftables HEAD's objects emit identically (??_7CEventOpenedChest,
  ??_7CIntelligentThingPointer, ??_7CModeSleepBed): existing debt, no slot add line (evidence/slots/missing_slot_pairs.tsv).
- NF563-2 neighbours of the R1 slot rows (evidence/vtcmp): 0x0087C8B0 46 / 48, 0x0087CD50 2 / 4, 0x0069F4F0 2 / 4, 0x008448E0 2 / 4 are
  agree_pdb at HEAD; 0x008492B0 / 0x00848DB0 / 0x00845900 have 0x00692DB0 (agree_pdb) and 0x00694430 (agree_pdb only after
  0x008421C0's delete, read in the tracker dry run below).

## R2 (0x008CAFA0) gates (HEAD aa96289278 / 266677671b, base5)
- Strict HEADER_POLICY both, warncmp FEWER (7 -> 4); non-strict RELOCATION_MATCH PASS (HEAD test); leaf raw-equal 188/188; .drectve EQUAL;
  leaf defined in the object; pk (repo, --merge-anon --fold-eg) no NEQ / no reach=y NOADDR; callee diff: CreateThing stand-in -> the PDB
  ?Create@CTCDExplosion@@SIPAVCThing@@JABVC3DVector@@@Z (0x0080C460's self, already tabled under 00788229), absolute 0 NOT_BOUND.
- Old-spelling census: the stand-in is still referenced by 0x008CB500 and 0x008CB940's objects, so its only table line is rewitnessed
  (HAND_TABLE_CHANGES.tsv, apply_table --dry clean), never deleted; TABLE_CHANGES.tsv is header only.
- Definer link: census 83, unit 0, plant +1. name_gate 12 -> 5 (subset). Layout 2/2 SAME_OFFSET. Slots: 0 missing.
- Tracker: the chain's dry run (t_R2) lacked the rewitness and read 0x0080C460 narrowed; rerun with the rewitness line as a table add
  (t_R2b): 008cafa0 rtti_identified -> agree_pdb, 0x0080C460 unchanged (3 spellings, the witness moves), 0 new splits.

## Departures and incidents
- One `sleep 1` early in the session (a rule slip); no other sleep or wait.
- A screening probe hit a header #error under Wine cl and hung; the outer `timeout 900` ended the probe script. A stray wine cl may
  have outlived it (I did not use kill). Since then every draft passes a cpp #error pre-pass (tools/pp566.sh) first, and each compile
  keeps its own timeout.
- The first B1 census ran while NF565's landing marker was up (the chain checked the marker only after the census step and stopped
  there). Its objects were not used: R1's census was recompiled at 32e80dc364.
- tools/vtfind566.py reads 0 slots for FableWin (is_code trusts the first section only); FableWin slot reads were taken with
  vtcmp566.py instead.
- R1's job ran 0x008421C0 with HEAD's test (LINK_FAIL: it called the free stand-in); the edited test (tests/008421c0_test.cpp) was then
  graded on its own (evidence/vland/).
- Three rows left R1 after the job (R502-2 / RHP18-4, below); the link chain's plant list was fixed at launch, so their plants ran
  against a new side without their objects: +0, vacuous, stated in EXPECT_link.txt before the link step.
- HP35 landed (aa96289278) while the R1 census compiled. Afterwards every census snapshot was compared with the tree: only 0x006CEAE0
  (an HP35 row) differed; it was recompiled at the current HEAD and the definer link rerun (EXPECT_link.txt amendment 2). orig/ re-compared
  at aa96289278: unchanged. No R1 row includes engine/CTCCreatureOpinionOfHero.h (cpp -M).
- The R1 census list was extended by one source (0x004CC340, whose Leaf is a pick-any 0x00848DB0 newly emits) while the census was
  running, before it reached the end of the list; EXPECT_link.txt says so.

- 0x00845900 gains a row-local inline helper ?IS_THING_ALIVE@@YA_NABVCBaseIntelligentPointer@@@Z (not a PDB name; it replaces HEAD's own
  made-up ?IS_THING_ALIVE@@YA_NABV?$CIntelligentPointer@VCThing@@@@@Z; leaf=n reach=n NOADDR, binds nothing).
- Two run dirs (R1, R2) instead of one: R2 (0x008CAFA0) was found portable only after R1's gates had run.
- R2 was graded on the inc_head / root_head mirrors built at 32e80dc364; HP35's only header change (engine/CTCCreatureOpinionOfHero.h) is not
  in R2's include closure (cpp -M), and the tools-only move to 266677671b changed no header.
- tracker/out/SUPERSEDED_trkdiff_R2_without_rewitness.* is the chain's first R2 dry run (no rewitness line): it shows a 0x0080C460 narrowing
  that does not happen; trkdiff_R2b is the real one.

## Held rows and why
- 0x0084A350 / 0x0084A4A0 / 0x00848730: ported drafts are raw-equal and name-clean, but their objects keep the leaf-referenced NEQ
  GetSubDef<CCarryableDef> copy (0x005CC10E) that HEAD's objects carry too: R502-2 / RHP18-4 (F566-11).
- 0x008F5060 / 0x008F5220 / 0x008C67A0: NF563-2 neighbours not agree_pdb (0x00859A20 split by five stand-in witnesses;
  0x008562F0 a stand-in self) (F566-9).
- 0x008C0FB0: HEAD's object has leaf-referenced NEQ copies (strong GetEffectFromString 0x00669D30, pick-any GetSubDef<CSpecialEffectsDef>
  0x00669580) that any port keeps: R502-2 / RHP18-4; the port is also a class move of the TU (F566-1). 0x008C55B0: R499-2 on the ScorpionChargeStrike ctor (F566-4).

## Rulings
- RN566-1 (slot neighbours that are split_fixable) is answered by RN565-2 and dropped from RULINGS_NEEDED.tsv.
- RN566-2 (0x00B806C0's neighbour read on the derived vftables) stays open; 0x00B806C0 is its own unit in R1, so the lander can hold
  it alone.
