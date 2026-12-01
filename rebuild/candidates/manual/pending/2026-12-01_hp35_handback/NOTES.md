# HP35 notes, r2 (2026-12-01; HEAD 32e80dc364, base agree_pdb 32,630)

**Scope: items 4-8 go to HP36 (coordinator). Unit 00932990 (item 2) is HELD: RHP35-2's engine-CThing probe of 0x00932990 failed twice.
Item 3: the hold stands; facts below.** Unit 00960760 (item 1) is regated in full at 32e80dc364 in its engine form: UNITS/hp35_r1.
r1's notes (HEAD 5775df66ad, four rows) are in held/NOTES_r1.md; r1 evidence that no longer applies is in evidence/r1_superseded/ and held/.

## Rulings applied
- RHP35-1 accepted. Checks: land_check's pk (repo pk_all --leaf=<self> --tsv --merge-anon) on 0x006CEAE0's new object: `# leaf` names
  ?ResetLastOpinionReactionFrame@CTCCreatureOpinionOfHero@@QAEXXZ, the helper ?ReferenceResetLastOpinionReactionFrame@?A0x... reads NOADDR strong
  leaf=n reach=n (evidence/pk_lc/pk_new_006ceae0.tsv). llvm-nm of 0x00960760's new object: no helper, no ?A0x symbol, no ??_7 (evidence/nm).
- RHP35-2 refused for both units. Reprobed on the engine headers, every other kept model character-for-character orig/:
  - 0x00960760 (rows/fin, was rows/fin_r1): the CThing view -> engine/CThing.h (FABLE_RETAIL_CTHING + FABLE_RETAIL_CTHING_GETTC_EXPANDED;
    GetTC(TCI_*, &out) / PeekTC(TCI_*, &out) for the 0x4F / 0x51 / 0xD7 / 0x29 / 0x0F lookups, IsDead() for the +0x91 bit in IS_THING_ALIVE)
    and CWorldObject -> engine CWorld's flattened +0x74 member POpinionReactionManager_Data (the CCountedPointer's Data; the class that owns it).
    The kept CThingCreatureBase / CTCTutorial / CTCWife / CTCHero / CTCTalk / CAIBrain lines are unchanged. FIRST PROBE RELOCATION_MATCH 592, leaf
    raw-equal to HEAD's: regated in full below.
  - 0x00932990: probe 1 compile error (C2011: the row-local CCharStringData / CCharString collide with fable_string.h, which engine/CThing.h
    includes); probe 2 (the row-local CBasicString / CCharStringData / CCharString block replaced by fable_string.h, FABLE_RETAIL_CCHARSTRING_
    FORCEINLINE_TEXT_EQ) DIFFER(407v435): the `== ""` test binds ??BCCharString (operator const char*) instead of the inline operator==(const char*),
    which fable_string.h has only in a branch this row does not select (next probe for HP36: FABLE_RETAIL_CCHARSTRING). Stop rule: unit 00932990
    (0x00933250 + 0x00932990) held; CIntelligentPointer.h's opt-in left with it (held/HEADERS/; not in HEADERS.diff); drafts held/rows/.
- RHP35-4 noted (moot while the unit is held).

## Unit 00960760 gates at 32e80dc364 (evidence/; copied into UNITS/hp35_r1/evidence)
- Bases retaken: orig/ and work/base headers cmp-equal to the repo; locks retaken (LOCKS.txt) and released at the end.
- vland HEAD v new: non-strict RELOCATION_MATCH both rows both sides; strict 0x00960760 HEADER_POLICY both (SHARED_HEADER_AVAILABLE warns 12 -> 5,
  every remaining one in HEAD: CThingCreatureBase, CTCWife, CTCHero, CTCTalk, CAIBrain), 0x006CEAE0 PASS both. Leaf raw-equal 592 / 18 (objcmp).
- .drectve EQUAL both. name_gate 0x00960760 26 -> 8, 0x006CEAE0 PASS -> PASS.
- pk (land_check's command, evidence/pk_lc): no NEQ; gained copies EQ (ResetLastOpinionReactionFrame 0x006CEAE0; ?test@?$bitset@$0BBC@@std@@QBE_NI@Z
  0x00410DE0; ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z 0x004118C0; LowerBound 0x0040F020 / 0x004365B0) or NOADDR leaf=n reach=n (GetTC / PeekTC
  instances, IsDead, bitset helpers, __stl_throw_out_of_range).
- Layout (clang, evidence/layout/LAYMOVE_item1_r3.tsv): 18 pairs SAME_OFFSET, incl. m_presentBits -> UsingComponents +0x20, m_interfaces ->
  Components +0x44, m_flags91 bit 0 -> Dead 145:0-0, CWorldObject::PSpeech -> CWorld::POpinionReactionManager_Data +0x74; bit-field 124:7 both.
- Definer link r3 (EXPECT_item1.txt, stated first; extras recompiled at the new HEAD incl. 0x00410DE0): unit 0 added; control exactly 1 NEWDUP
  ?OnReplace@CAIStateGroup_DeedReactionRoot@@UAEXXZ.
- ??_7: neither row defines one either side (evidence/vt7/item1.txt).
- Callee pairs (evidence/table/rederive_item1.tsv): only the two stand-in callees change; every new pair tabled; table: 2 deletes
  (TABLE_CHANGES.tsv); apply_table --dry: misses 0, multi-target 21 = 21.
- Census (evidence/census/item1_old_spelling.txt, at 32e80dc364): the deleted spellings are only in 0x00960760's HEAD source and its test.
- Hash-keyed lists: 0 hits.
- Equiv (CTCCreatureOpinionOfHero.h, the only edited header): closure 64 rows at 32e80dc364 (0x00930A70 new): real 0, token 64 / 64.
  pin_asserts: 0.
- Includers from NF563 / NF565 (evidence/includers/NF563_NF565_includers.txt): 0x00930A70, 0x00930EE0, 0x00958CB0, 0x00958E20 graded without and
  with the overlay: strict HEADER_POLICY = HEADER_POLICY with equal warn counts, non-strict RELOCATION_MATCH both, objcmp symbol tables identical,
  leaves raw-equal. (CIntelligentPointer.h is no longer edited, so its includers need no regrade.)
- T3 (rescanned at 32e80dc364; line numbers moved by -1): T3_PULL.tsv, one close (nf303 line 740), the rest pull_and_restore.
- Tracker (base_r3 v u_r3, REPO_STABLE f21e486e... both): agree_pdb 32,630 -> 32,631; 0x00960760 rtti_identified -> agree_pdb; 0x006C5630 /
  0x006FEAE0 SPLIT_NARROWED 3 -> 2; 0 NEW_SPLIT (EXPECT met). EXPECTED_MOVES.tsv from trkdiff_r3.

## RHP35-3 facts (no ports)
(a) Bodies (llvm-objdump of Fable.exe, compared by instruction, no bytes kept): 0x0041CCE4 and 0x00429A45 are the same 23-byte deleting dtor:
    `test byte [esp+4],1 ; push esi ; mov esi,ecx ; mov [esi],0x0122FFCC (CAnimFilterBase's vftable) ; je ; push esi ; call operator delete
    0x00BFE9BC ; pop ecx ; mov eax,esi ; pop esi ; ret 4`. 0x00834CD0 is the same sequence with `add esp,4` in place of `pop ecx` (25 bytes; the
    speed-optimised form). The emitted ??_GCAnimFilterBase copy in HP34's new 0x00834CD0 / 0x008350D0 objects (and so in the AnyGroup emitters) is
    exactly the 0x00834CD0 form (`add esp,4`, vptr store of ??_7CAnimFilterBase, ??3 call): EQ at 0x00834CD0, NEQ at 0x0041CCE4 / 0x00429A45, which
    differ from it only in the size-optimised stack cleanup (0x0041CCE4's landed row is `#pragma optimize("s",on)`).
(b) pk_all takes a copy's candidate addresses from (a) the row's own leaf relocations, (b) reloc_bindings lines for the EXACT symbol and (c)
    self_symbols.tsv by exact symbol. 0x0041CCE4 has no self_symbols line, and its only table line is ??_ECAnimFilterBase@@UAEPAXI@Z (witness
    0x0070B4D0); pk_all does not fold ??_E to ??_G (witness501s normsym does), so a ??_G copy is never compared at 0x0041CCE4 (the tracker gets its
    ??_G self from the row's Leaf line). Same for 0x0044AA60: no self_symbols line, only the ??_E?$CIntelligentPointer@VCThingPlayerCreature... table
    line, so its ??_G copy read NOADDR until given with --addrs (then EQ).

## Departures
- r1: the ??_7 gate used llvm-nm plus landed emitters as the control, not an RHP10-7 FableVt7Probe compile (r2: no ??_7 is defined on either side).
- r1: one new-side vland ran on a stale include mirror (repointed with ln -sfn and regraded). Both superseded by r2.
- Otherwise: no git, no .git read, no rm (clean.py only), nothing written outside the folder, every grade under timeout 900, one heavy job at a
  time, long jobs through run_in_background, every lock released.
