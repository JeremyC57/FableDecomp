# NF530 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF530 (M). Lock owner NF530.
Tools: NF528's tools/, hptools/, tracker/, hp18tools/ copied (NF528 -> NF530). hptools/witness501s.py equals the repo's coordinator copy.
New: tools/screen530.py (item 1 screen -> SCREEN.tsv), tools/job_probe.sh, tools/job_base.sh, tools/job_I*.sh, tools/job_L.sh,
tools/job_trkI.sh. job_bat.sh / job_ng.sh read work/trk/base1 (this session's base).

## HEAD
Brief: 6816a71fea or later. Coordinator "HEAD moved" -> 5711ecd51c (NF528 B1 + B2 landed). The ref file read cbc3a48661 from 11:12; the base
tracker work/trk/base1 (REPO_STABLE, agree_pdb 32,108) and every grade ran after that, and no header / source / oracle file changed since base1.
All orig/ files (src + test) cmp-equal to the repo at cbc3a48661.

## Item 1 screen (SCREEN.tsv; no compile)
Pool: NF528 NOT_ADDED (71 pairs) + R527-1 (8) + the coordinator's post-landing derives (post_B1 6, post_B2 46 other-spelling pairs; 3 new
targets 0x0045324F, 0x0090105E, 0x0099A410). 32 targets. Checks: landed row, OPEN status, T3 (any column), slot spelling in a PDB set,
other slot spellings at the target (fold), tracker emit, NF529 / not-mine / HEADER_QUEUE.
- out 20: T3 7 (nf324 x5, nf287 0x0045324F, nf476 0x008FCEC0, also a fold), not open 7 (agree_pdb already, 3 of them folds), tracker
  conflict 1 (0x00940BD0, F530-4), NF529 1 (0x004371F0), HEADER_QUEUE 4.
- pass 12: 0x0042D930, 0x004303E0, 0x009AD4A0, 0x009AD510 (ported, I1); 0x00458C66 (item 3, I3); 0x008FD29B, 0x0099A410 (probed, DIFFER:
  FOLLOWUPS F530-1 / F530-3); 0x0090105E (no header, F530-2); the four R527-1 TransferIn / TransferOut rows (callee units, F530-5).
- Folded-address check (NF520): 0x0042D930 is in 364 vtables at slot 1, 0x004303E0 / 0x009AD4A0 / 0x009AD510 in 118 at slots 24 / 14 / 15;
  every one of those classes derives from the self's class (ghidra_out/rtti_bases.tsv): inherited slots, no fold. 0x00458C66 is in no vtable.
- Stop rule: the pool has 12 screen passes, under one full batch; no batch of 15+ exists, so the stop rule never triggers. Yield: item 1
  4 of 6 probed ported (I1; 12 passes: 0x00458C66 is item 3, 5 not probed: no header or callee units), item 3 1 of 1 (I3).

## Batch I1 (4 rows, each its own unit): GATED, ready
- 0x0042D930 CIVCountedPointeeBase::Delete: engine/CIVCountedPointeeBase.h (FABLE_RETAIL_DEF_CLASS_BASE), `delete this`. The header's
  retail branch uses FABLE_STATIC_ASSERT_AT without rebuild_abi.h: the row includes it first (F530-7).
- 0x004303E0 GetPSubDefInfoMap: engine/CParentDefClassBase.h, typed members (engine/CDefString.h + engine/CVectorMap.h, as 0x009B00D0).
- 0x009AD4A0 / 0x009AD510 GetPSubDefInfo const / non-const: same header + the header CVectorMap::Find; the CRC written out
  (CCRC::Calc(0, GetAsCharArray(), GetLength()), engine/CCRC.h). Run 1 used FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE and the definer link
  read +2 (pick-any ?GetCRC@CCharString@@QBEKXZ v the landed strong 0x00404310); run 2 failed to compile (CCRC undeclared); run 3 is the
  graded one (work/I1_run1*, I1_run2* keep the earlier runs).
- vland strict (root_head both): HEAD MATCH / HEADER_POLICY x3 -> new MATCH x2, RELOCATION_MATCH x2, all PASS (the HEAD tests are
  self-contained and pass; no tests/). objcmp leaf raw-equal 11 / 4 / 98 / 98 B. .drectve equal 4/4.
- pk_all --leaf --addrs (new): leaf source_a=yes x4; gained copies: LowerBound EQ at 0x009B2130 / 0x009B20D0 (leaf=y reach=y, EQ:
  R524-1), GetLength / GetAsCharArray EQ, the rest NOADDR leaf n reach n. No NEQ.
- Definer link (EXPECT_link.txt first): X = 0x00456851 (emitter) + 0x009B2130 + 0x009B20D0 (gained :self). unit 0 -> 0; control +1,
  exactly the planted strong ?GetPSubDefInfo@...UBE.... As stated.
- name_gate: 0x0042D930 HEAD not gradable (extern "C" self) -> PASS; 0x004303E0 FAIL(3) -> PASS; 0x009AD4A0 / 0x009AD510 FAIL(12) ->
  FAIL(1) (the 0x009B2130 / 0x009B20D0 split as the tree stands before this unit's table change).
- Slots (witness501s slots_obj on a fresh HEAD 0x00456851 object; derive v base1): the 4 pairs missing / other_spelling -> 4 HAND adds
  (witness 00456851). The same derive also lists 0x009FBEF0 / 0x009FBF00 (T3 nf324, stand-in selves): not added (R527-1).
  Proposed-table check (evidence/slots/PROPOSED_TABLE_CHECK.txt): with the u_I1 sandbox table all 4 read same_witness / self; the plant
  (2 symbols replaced) reads exactly those 2 missing.
- R514-1 (0x009AD4A0 / 0x009AD510 move onto the landed explicit-instantiation LowerBound rows 0x009B2130 / 0x009B20D0): every gained copy is
  pick-any and EQ or NOADDR (pk --leaf); the own rows of the gained LowerBound copies are landed (the two rows, in the link set); the
  definer link reads 0 (no FAIL to explain). Gained names: CCharString::GetLength / GetAsCharArray (two PDB sets), CBasicString<char>::
  GetLength / PeekData (one set), std::vector begin / end (std); but ?Find@?$CVectorMap<...>@@QBE/QAEPBU?$pair...@ABK@Z (NOADDR: the header's
  inline Find, inline in retail) and the LowerBound copies carry the STLport pointer-iterator spelling of a Lionhead template, in no PDB
  set (the tracker files the LowerBound rows agree_std). RULINGS_NEEDED NF530-7. 0x0042D930 / 0x004303E0 gain nothing (objcmp: the stand-in
  out, the PDB name in, no other DEF change).
- Table: TABLE replace (0x009B2130 LowerBound stand-in -> the callee's own self; no other emitter), TABLE add (0x009B20D0 self spelling,
  witness 009ad510), HAND rewitness (the 0x009B20D0 stand-in, still emitted by 0x009B0170). apply_table --dry at cbc3a48661: TABLE
  {'replace': 1, 'add': 1}, HAND {'add': 4, 'rewitness': 1}, misses 0, multi 21 = 21.
- Census: evidence/census.txt (12 CSubDefInfoMap sources compiled fresh; pk on the remaining emitter 0x009B0170).
- Tracker (EXPECTED_MOVES.tsv first): base1 v u_I1, both REPO_STABLE: 4 rows rtti_identified -> agree_pdb, 0x009B2130 split_unknown ->
  agree_std (2 -> 1), 0x009B20D0 CHANGED witnesses only (2 -> 2); 0 NEW_SPLIT; agree_pdb 32,108 -> 32,112. As stated.
- Layout (R484-1, tools/layout523.py): sizeof and every touched offset equal; literal DIFF on names / types (RULINGS_NEEDED NF530-5).
- Datum: NullChar (DATUMS.md, NF530-4).

## Batch I3 (0x00458C66, 1 row): GATED, ready (rests on NF530-1)
- ~CMeleeCombatAbilityDef on engine/CMeleeCombatAbilityDef.h (B2 0x00458C4A's config), the implicit destructor emitted by a qualified
  `p->T::~T()` harness. vland HEADER_POLICY -> RELOCATION_MATCH PASS with a new test (tests/00458c66_test.cpp: the HEAD test called the
  stand-in; the new one links the row object and checks both free paths and the base destructor). Leaf raw-equal 33 B, .drectve equal.
- pk: leaf source_a=yes; gained _Rb_tree destructor / clear / _M_erase EQ (0x00451763 leaf=y reach=y EQ; 0x00450E92, 0x004506C0 reach=y EQ);
  ??1CHeroAbilityStatPackage NEQ leaf n reach n (R524-1); the rest NOADDR leaf n reach n.
- Definer link: X = 0x00458C4A (it already defines the leaf pick-any, EQ). unit 0 -> 0; control +1, the planted strong harness. As stated.
- R507-2 / R509-3: the class's ??_G row 0x00458C4A already landed and calls this spelling; no derived ??_7 binds ??1CMeleeCombatAbilityDef
  (slot 0 is ??_E / ??_G); no header edit. The unit is this row with 0x00458C4A's object in the link set.
- Table: TABLE replace of the callee stand-in @AssassinRush_Sub0x68_Method@4 -> the _Rb_tree destructor spelling (0x00451763, 3 -> 3;
  RULINGS_NEEDED NF530-1). apply_table --dry: replace 1, misses 0, multi 21 = 21. T3 nf298 0x00451763 answered (T3_PULL.tsv).
- Tracker: base1 v u_I3: 0x00458C66 split_fixable -> agree_pdb (2 -> 1), 0x00451763 CHANGED (3 -> 3); 0 NEW_SPLIT; 32,108 -> 32,109.
- name_gate FAIL(3) -> FAIL(2) (0x00451763's split, and a WARN RELOC_NAME from its catalog label `_global::StdList_Dtor`, F530-13).

## Item 2 (NF528 i3_copy_untried, 17)
- Out before probing: 5 no longer open, 1 T3 (0x0048D680). No NF529 overlap (work_cands, ITEM2_YIELD, HOLDS, batches, locks). None of the 11
  probed classes has CTCBase among its bases (ghidra_out/rtti_bases.tsv), so no CTC screen-out applied.
- VC7.1 compile screen (work/scr2, copy harness, tools/gen528.py): 7 of 11 compile with the leaf defined; 4 fail (C2514, C2259 x2, C2558).
- pk pre-filter: 3 held (leaf-referenced NEQ destructor copies). Batched 4 (held_rows/I2): 0x008FF22B vland DIFFER(38v28) (the class's implicit destructor inlined into ??_G); the other 3 pass
  vland, leaf raw-equal, .drectve equal, name_gate -> PASS, but the definer link adds 3 (landed strong implicit copy ctors 0x0062EBC0,
  0x0049CF80): all held (HOLDS.tsv, RULINGS_NEEDED NF530-6). Yield 0 of 4 batched.

## Hand-back
- Ready: batches/I1 (4 rows), batches/I3 (1 row). EXPECTED_MOVES.tsv covers both. relabel.tsv / CATALOG.tsv empty (catalog names already
  right). DESCRIPTIVE.tsv empty, DATUM_WITNESSES.tsv header only.
- Locks: released at hand-back (LOCKS.txt).
- Claim: the open COORDINATION_CLAIMS line `NF530 self respells ... 0x00458C66` names I3's address: the lander must close it, or it holds I3.
- I3 rests on RULINGS_NEEDED NF530-1; if that ruling holds I3, restore T3 nf298 0x00451763 (R505-1). I1's 0x009AD4A0 / 0x009AD510 rest on
  NF530-4 (datum), NF530-5 (layout) and NF530-7 (R514-1 names); 0x0042D930 / 0x004303E0 rest on NF530-5 only.
- Final check at hand-back: ref cbc3a48661 (unchanged since base1); orig/ src + test cmp-equal for all 5 rows; no include / src / tests /
  oracle file newer than base1. All NF530 locks released.
