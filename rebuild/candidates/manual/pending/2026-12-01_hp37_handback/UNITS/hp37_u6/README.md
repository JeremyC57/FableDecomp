# Unit hp37_u6 = unit 00932990 (item 4, F564-4 / RHP35-2; graded at HEAD 4595ddac5e, inputs re-checked unchanged at 90331a5f27; tracker base l569)

Rows (2): 0x00932990 CAIStateGroup_MinionGuardReactToCriminal::IsRunnable (self unchanged, `?IsRunnable@...@@QAE_NXZ`; the PDB virtual UAE is
HP35's NAME_FIXES / F-HP35-2, not this unit), 0x00933250 -> FableWin `??$?8VCThingPlayerCreature@@@@YI_NPBVCBaseObject@@ABV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z`
(one PDB set; was the free `@Is_94b330@8`).
0x00932990's row-local CThing (+ interface-map typedef, empty ETCInterfaceType), CBaseIntelligentPointer / CIntelligentPointer and CBasicString /
CCharStringData / CCharString move onto engine/CThing.h (FABLE_RETAIL_CTHING + _GETTC_EXPANDED: GetTC(TCI_VILLAGE_MEMBER, &villager) and
PeekTC(TCI_PERCEIVE_THING, &perceive)), engine/CIntelligentPointer.h (CIntelligentPointer<CThingPlayerCreature>, FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN)
and fable_string.h (FABLE_RETAIL_CCHARSTRING + FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ: the probe RHP35-2 / HP35 named; it resolves HP35's
DIFFER(407v435), the `== ""` now binds the inline CCharString::operator==(const char*)). The other kept row-local models are HEAD's text, except: the kept
CAIStateGroup_MinionGuardReactToCriminal's PHero is now typed CIntelligentPointer<CThingPlayerCreature> (the moved class; +0x14 and sizeof 28
unchanged), CTCVillage's CBaseIntelligentPointer member now names the engine class (text unchanged, +0xDC), and the body's `perceive` is const
(the engine PeekTC is const): RULINGS_NEEDED RHP37-4. HP35's held drafts were lost with the old scratchpad: both rows were redrafted here; first probe RELOCATION_MATCH.

Header (HEADERS/, HEADERS_u6.diff): engine/CIntelligentPointer.h, new FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST (declaration) /
_BODY (the owner row's body), after the EQUAL_RAW block; add-only, pin_asserts 0. NF564 FOLLOWUPS F564-4 text.

Gates (evidence/):
- vland HEAD v new (overlay new side only): non-strict RELOCATION_MATCH 2/2 both sides; strict 0x00932990 HEADER_POLICY both (warns not worse:
  the unit's SHARED_HEADER_AVAILABLE count 10 -> 8, CThing and CIntelligentPointer leave; the rest are HEAD's kept views), 0x00933250
  RELOCATION_MATCH both.
- objcmp: leaf raw-equal 435 / 435 and 21 / 21. New 0x00932990 object: only pick-any copies besides its self (engine GetTC / PeekTC instances,
  HasTC, bitset helpers, __stl_throw_out_of_range, CIntelligentPointer<CThingPlayerCreature> ctor / operator= / dtor / ??_G / ??_7, CCharString
  ::operator==); it gains UND _abort / _puts through the STLport throw helper, as the landed 0x00960760.
- pk (--tsv --merge-anon --fold-eg --leaf=<self> --addrs pk/addrs_u6.tsv): no NEQ. EQ: LowerBound 0x0040F020 / 0x004365B0 (and the HEAD-same
  ADDR_CONFLICT(EQ) 0x006804C0), ctor 0x0048BD00, operator= 0x0048BD20, ??_G 0x0044AA60, bitset::test 0x00410DE0, HasTC 0x004118C0; others NOADDR
  leaf=n reach=n, none bound by a table line or a self (pk/nf532_4.txt).
- .drectve: 0x00933250 EQUAL; 0x00932990 DIFF by one compiler /alternatename for the declared-only template instance (??$?8... = ??8@...),
  NF531-1 met (nf531_1.txt; RHP35-4: the shared-header declaration added by the same run meets condition 1).
- NF532-3 census (census/self_emitters.txt): no landed source spells or defines the new self; 0x0095EF80 only declares the same template.
- Layout (repo laymove.py): 11 / 11 SAME_OFFSET (CThing m_presentBits -> UsingComponents +0x20, m_interfaces -> Components +0x44, the pointer
  PData +4 and sizeof 8, CCharString PStringData +0 and sizeof 4, PHero +0x14, class sizeof 28, CTCVillage PCriminalHandler +0xDC).
- Equiv (exact, gcc cpp): CIntelligentPointer.h closure 6,663 rows; real 0; token tree 5,203 rows (the others reach the header only through
  unselected #if branches). pin_asserts 0.
- name_gate (base lhp37d): 0x00932990 FAIL(21) -> FAIL(14) (the rest: HEAD splits of LowerBound / IS_THING_ALIVE / CanSeeOrSmell and the self's
  QAE v PDB UAE, F-HP35-2); 0x00933250 -> PASS.
- Table: pairs differ only by the operator== spelling (-> 0x00933250) and the vftable leaf pair 0x01231C4C (-> ??_7?$CIntelligentPointer
  @VCThingPlayerCreature@@@@6B@, already tabled); control 3 / 3; TABLE_CHANGES 1 replace; apply_table --dry misses 0, multi-target 21 = 21.
- Census of old spellings: ??8@YI_NPBVCThing@@ABUCIntelligentPointer@@@Z only in the one table line; @Is_94b330@8 also defined by four other
  landed rows (DEBT), unaffected.
- Hash-keyed lists 0. T3: 16 pull_and_restore (relocation targets, pairs unchanged).
- Tracker (sandbox base = l569 at 90331a5f27, 0 diffs): 0x00933250 split_unknown -> agree_pdb; agree_pdb 32,663 -> 32,664; 0 NEW_SPLIT.
- relabel.tsv: 0x00933250's catalog module / name (CVillageTaskCarryCrate::IsCreatureAssignedToTask, a propagated label) -> global / operator==.
- Definer link (EXPECT.txt stated first; re-run at 90331a5f27 after a first run was voided because the landing marker was up): set 0 has 4
  `@Is_94b330@8` duplicates (HEAD debt), set 1 has 3 (0x00933250 no longer defines it); added 0. Control: +1 exactly the 0x00932990 self.
- No NEW header (CIntelligentPointer.h exists), so the RHP37-3 same-named-class census does not apply.
- Locks: taken at 4595ddac5e with the marker absent; released at hand-back. HEAD tests (orig/*_test.cpp) are self-contained; kept.
