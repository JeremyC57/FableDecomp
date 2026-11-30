# NF525 notes (2026-11-30)

Setup: NF524's tools/, tracker/, hp18tools/ copied (agentNF524 -> agentNF525, lock owner NF524 -> NF525); NF524's batches/I2, batches/I3 copied
(theirs untouched); its held_probes/ copied to held_probes_nf524/. Base tracker (tools/base512.sh) run at 09:06 (agree_pdb 32,022).
NF524's I3 census (work/rs_I3) had finished before I started (log: REFS 1, NONE 7, TOO_MANY 4); no second one was started.
HEAD moved to 5f2ef71edc (HP29) at ~09:04-09:06 (headers 09:04:23, table 09:06:15): every I2 object here was compiled at 09:11, after it.
origcheck506: I2 5/5, I3 2/2 not stale (re-run after each HEAD move).

HEAD moves seen: 5f2ef71edc (HP29) before my I2 compiles; NF524's I1 landed during the session (the screen's rec dump reads I1 selves as
fixed); HP30 landing announced (new 0x0043B570): 0x0043CB60's gates must be re-run after that message (they read 0x0043B570).

## Item 1: I2 (batches/I2) -- 4 rows READY; 0x0043CB60 fully gated, HOLD_PENDING R525-1 (re-gated on 612dcb5e1f, below)
Chain rerun here (tools/chain524.sh I2 at 09:11, tree 5f2ef71edc): vland HEAD = new 5/5 (MATCH / RELOCATION_MATCH both sides); objgate
ALL_EQ 4/4 (0x0043CB60 NOT_EQ by the template respell of its derived names: a destructor unit, R507-2 / R509-3 gates below); leaf RAW_EQUAL
5/5; .drectve EQUAL 5/5; strict: 0x0043CB60 HEADER_POLICY -> PASS, CHoverable x3 HEADER_POLICY both sides (debt, not worse), 0x00647AB4 PASS
both; name_gate NO_WORSE 5/5; newname 0 conflicts; mapeq522 0x00647AB4 UNDEF_ONLY / NM_EQUAL_UNDER_MAP (R521-1 object test).
- pk_all --leaf: 0 leaf-referenced NEQ. 0x00647AB4 neq=1 both sides = ??1?$CIntelligentPointer@VCParticleEmitter.. at 0x00A01C10, leafref n,
  reach n, unchanged by the respell: DEBT line (pre-existing, not gained).
- Layout: CHoverable 0x0055BAE0 / 0x0055BDE0 SAME; 0x0055BBF0 DIFF sizeof 1 -> 4 (empty local model takes the vfptr; no member offsets;
  the row cites R488-1 as NF520 B1); 0x0043CB60 NO_DUMP in layout523 (qual() of a ??_G name) -> manual clang dump
  (evidence/layout/manual_0043cb60_{H,N}.txt): struct CTBaseSingletonNoDefaultAlloc v class CTBaseSingletonNoDefaultAlloc<CPlayerGui>,
  both vfptr at 0, sizeof 4: SAME.
- Slot read of emitter 0x00558EC0 (witness501s, fresh HEAD compile, work/slots_I2_derive): slot 141 ?OnDeactivate@CHoverable@NUISystem@@MAEXXZ
  -> 0x0055BDE0, slot 143 ?OnHovered@..MAEXXZ -> 0x0055BAE0 (both the new selves, both missing from the table) -> 2 HAND adds; slot 133
  RemoveFromHoveredList UAEXXZ -> 0x0055BBF0 is the pair NF524's HAND add records under 0x0053E4E0 (no second line).
- Definer link (stated first: evidence/deflink_expect_stated.txt; extras 0x007FFFB0 (the 6th new name: QBEMXZ), 0x006655A0, 0x0055AEB0,
  0x00558EC0, 0x0043B570, 0x0043A570, 0x004B6AA0, 0x009A6B70): duplicates 2 -> 2 (the three ?MakeOne strong definitions, both sides), no
  NEW_UNRESOLVED, GetActionSpeedMultiplier QAE gone, QBE resolves to 0x007FFFB0. Plant (work/plantsrc/plant_cb60.cpp: the row's header +
  opt-in, helper MakeOnePlant525; strong defs 1, unique) placed first: duplicates +0 as stated; the map's definer of ??_G / ??_7 / ??_E
  <CPlayerGui> moves to planted_copy.obj; llvm-nm definer sets (evidence/cb60/DEFINER_SETS_NM.txt) HEAD {0043b570, 0043a570} -> new
  {+0043cb60} -> plant {+planted}: exactly as stated.
- 0x0043CB60 copies (R507-2): fresh 0x0043A570 defines a ??_G<CPlayerGui> copy, pk --addrs EQ at 0x0043CB60; fresh 0x0043B570 defines one
  NEQ at 0x0043CB60 (30 v 31 bytes: it calls an out-of-line ??1, built without FABLE_RETAIL_SINGLETON_INLINE_DTOR; leafref n, reach n;
  pre-existing at HEAD, whose table already binds its ??_E alias to 0x0043CB60). RULINGS_NEEDED R525-1; HP30 lands a new 0x0043B570: re-run.
- Slot read of the new 0x0043CB60 object (slots_obj): ??_7<CPlayerGui>#0 = ??_E<CPlayerGui> -> 0x0043CB60 (self_target).
- R524-2: fresh 0x004B6AA0 / 0x009A6B70 leaf pairs bind ??_7CTBaseSingletonNoDefaultAlloc@@6B@ to 01239370 / 0129AFEC, never 01231720 ->
  TABLE_CHANGES delete (evidence/cb60/R524_2.txt). Multi-target 21 -> 21. Their slot pairs are disregarded (the slot pass reads the
  vftable at the symbol's single table line, 01231720 = CPlayerGui's). The two leaf pairs the table lacks are not added (21 -> 22): R525-2.
- Table: TABLE_CHANGES delete 2 (QAEMXZ 0x007FFFB0; ??_7CTBase.. 01231720), HAND add 3; apply_table --dry (5f2ef71edc table) misses 0,
  multi-target 21 = 21 (evidence/apply_table_dry_5f2ef7.txt). T3: no line names an I2 row in columns 2 / 3. Hash-keyed lists: none.
- Tracker (EXPECT_I2.txt stated first; trkcmp_I2.txt): exactly as stated: 0x0043CB60, 0x01231720, 0x007FFFB0 split_fixable -> agree_pdb,
  0x0055BBF0 agree_unverified -> agree_pdb, 0x0055BAE0 / 0x0055BDE0 split_unknown -> split_fixable (the CHoverable_Retail stand-in binders
  0x0055AEB0 / 0x0055AF30 stay); 0 new splits; agree_pdb 32,040 -> 32,044.

## Item 1: I3 (batches/I3) -- 2 rows READY
Chain rerun here (tree after HP29 / at the I1 landing): vland HEAD = new RELOCATION_MATCH 2/2; objgate ALL_EQ 2/2; mapeq522 UNDEF_ONLY /
NM_EQUAL_UNDER_MAP 2/2 (rename-only object test); leaf RAW_EQUAL 0x008DB030 (leafraw515), 0x00991C10 by hand (its HEAD `// Leaf:` is a prefix:
objdump -dr of the full self equal under the map, evidence/LEAF_RAW_EQUAL_00991c10.txt); .drectve EQUAL 2/2; strict HEADER_POLICY both sides
(debt, not worse); pk_all: 0x008DB030 neq=1 both sides (??1CModeStandBase@@UAE@XZ at 0x0073D860, leafref n, reach n: pre-existing), 0x00991C10 0;
name_gate NO_WORSE 2/2; xrcheck 3/3 OK; rgate differential / absolute PASS 2/2, definers PASS (control flags).
- Old-spelling census (R522-6 / R522-8, scoped by type R504-5): no engine header declares CCharString(const char*, int), a non-const
  operator= or ConvertToCharString. Text census of rebuild/src/compiled: 39 other rows (work/x3_rows.txt) compiled fresh (work/wd_X3, 1 MATCH
  + 38 RELOCATION_MATCH); llvm-nm (evidence/CENSUS_OLD_SPELLINGS.tsv): ??0CCharString@@QAE@PBDH@Z is still referenced by 0x006AC910,
  0x00E1E530, 0x00E80D60, and their witness501s leaf pairs bind it to 0x0099EBF0 -> HAND rewitness 008db030 -> 006ac910; the non-const ??4
  and ConvertToCharString: no emitter -> TABLE_CHANGES delete 2. apply_table --dry: delete 2 + rewitness 1, misses 0, multi-target 21 = 21.
- Definer link (stated first; extras 0x0099EBF0, 0x0099EFB0, 0x0099B2C0, 0x006AC910, 0x00E1E530, 0x00E80D60): duplicates 0 -> 0; no
  NEW_UNRESOLVED; the old ??4 / ConvertToCharString GONE_UNRESOLVED; the three new names resolve to the extras; the old ctor stays unresolved
  (no definer anywhere) 4 -> 3 referrers. Plant (copy of the new 0x00991C10 object, strong defs 1): +1 as stated.
- Tracker (EXPECT_I3.txt stated first): 0x0099B2C0 split_fixable -> agree_pdb; 0x0099EFB0 3 -> 2 spellings (narrowing); 0x0099EBF0 11
  unchanged; 0 new splits; agree_pdb 32,040 -> 32,041 (trkcmp_I3b.txt). My first run (trkcmp_I3.txt) read 0x00991C10 agree_descriptive ->
  split_unknown: my own SELF_SYMBOLS line had copied the row's prefix `// Leaf:`; fixed (tools/selfsym525.py takes the rec dump's full
  self when the Leaf is its prefix) and re-run; the I2 file was regenerated with the same tool (no I2 Leaf is a prefix).
- T3_PULL: 1534 (nf314, 0x0099EBF0) pull / restore; 1316 (nf311) no lander hold. The namespace rows are not in I3's rows.txt.

## 0x0043CB60 re-gated after HP30 (HEAD 612dcb5e1f)
Fresh 0x0043B570 / 0x0043A570 (work/wd_X6, RELOCATION_MATCH both): unchanged verdict. 0x0043A570's ??_G<CPlayerGui> copy EQ at 0x0043CB60;
0x0043B570's still NEQ (30 v 31, out-of-line ??1; leafref n, reach n): R525-1 stands (evidence/cb60/pk_addrs_*_612dcb.txt). Definer link
re-run with the new objects (link_I2_def612 / link_I2_plant612): duplicates 2 = 2, the map's definer moves 0x0043B570 -> 0x0043CB60 ->
planted_copy as before. I2 tracker re-run on this tree: tracker/compare/trkcmp_I2b.txt. I2 / I3 / P1 orig/ not stale at 612dcb5e1f.

## Item 2: port_onto_header screen (no compile) -- PORT_SCREEN.tsv, PORT_SCREEN_COUNTS.txt, PORT_SCREEN_HEADER_LANE.tsv
tools/portscreen525.py over HP28's 532 port_onto_header pairs (510 targets), selves from my base rec dump (R507-4), demangled with
llvm-undname; the header check matches the member inside the class body (template parameters mapped, namespace qualifiers and default
template arguments normalised; access, const, return type and `virtual` compared; #if branch recorded). Screen-outs, first reason wins:
- t3 118 pairs (111 targets): the target is in T3_PORT_QUEUE column 2 / 3 (lander hold);
- inherited_slot 64 pairs (59 targets): the slot symbol binds 2+ retail addresses (e.g. ?FrameUpdate@CTCBase@@UAEXXZ at six CTC*
  overrides): an inherited base spelling in a derived vftable, not the target's own name (R525-3); all 32 CTCBase.h pairs are this;
- folded 12 pairs (2 targets primary; 14 targets carry 2+ slot symbols, e.g. 0x00BFEA08 with eight ??_E): one address, several names;
- fixed 11: NF524's I1 rows (landed: the self already is the slot symbol);
- header_lane 3 primary / 11 any (PORT_SCREEN_HEADER_LANE.tsv, hand-read): CANavQuadTreeNode.h lacks GetNeighbours x2 / GetRegion /
  GetPreferabilityCost (7 pairs); NUISystem_CComponent.h lacks LoadAndReturnDef (0x0054ECA0); access differs: ~CMiniMapDisplay (header
  private, PDB public), ~CShaderBase (public v protected), ~CPSCSplineBase (private v public). Text false negatives overridden by hand
  (default template args / const placement): 0x00B23430, 0x00B23440, 0x00A19CE0, 0x00A19CF0, 0x00A7F2A0 (HAND_DECL in the tool);
- stayoff 2 (0x0052EEC0 held, 0x00548790 header lane); 23 pairs carry an HP30 *Def.h header flag (not a screen-out: HP30's *Def list was
  empty at read; HP30 landed since).
- stale 0, fixed 11: planted controls fire (a pair with an altered self reads stale, one with self := slot symbol reads fixed, one with a
  made-up member reads header_lane:no; PORT_SCREEN_COUNTS.txt `controls`).
**Candidates: 322 pairs** (largest groups: CPersistContext_TransferableVector.h 25, NUISystem_CComponent.h 15, NInventory_CTCInventoryBase.h 8,
CPersistContext_TransferableComponent.h 7, CScriptGameResourceObjectScriptedThingBase.h 6 ...). work/cand_rank.tsv ranks them by retail length.
NF526 overlap: none of HP30's header_lane screen targets is in my port_onto_header set (any 8-hex in its file v my targets: 0).

## Item 2: batch P1 (4 rows, probed first: 4 / 4 leaves graded by pk's `# leaf`)
0x00405A10 / 0x004CBE00 / 0x00403F90 (CPersistContext_TransferableComponent<unsigned char / signed char / bool>::TransferOut) and 0x006C5080
(CPersistContext_TransferableVector<std::pair<long,COpinionDeed*> >::Size), each onto its engine template header in the landed 0x006421F0 /
0x00615920 form (template member definition + explicit instantiation); callees keep their HEAD spellings.
- vland HEAD = new 4/4 (3 RELOCATION_MATCH + 1 MATCH); objgate ALL_EQ 3, 0x006C5080 NOT_EQ only by a gained pick-any ?size@?$vector<..>
  (NOADDR, leafref n, reach n: R524-1); leaf RAW_EQUAL 4/4; .drectve EQUAL 4/4; strict HEADER_POLICY -> PASS 4/4; name_gate NO_WORSE 4/4;
  newname 0 conflicts; rgate differential / absolute PASS 4/4, definers PASS (no ??_7 / ??_G / ??_E in any P1 object).
- Layout (manual clang dumps, evidence/layout/manual_*): sizeof 8 -> 8 and the member the body reads at +4 on both sides (pad / local
  vfptr model -> the header class); DIFF by class form only, as NF524's I1 LAYOUT_MANUAL.
- Slot read (witness501s, fresh HEAD emitters 0x004045C0 / 0x00405A60 / 0x004CC5C0 / 0x006C9EE0): each slot 0 binds the new self, missing from
  the table -> 4 HAND adds; apply_table --dry add 4, misses 0, multi-target 21 = 21. No table line names the old selves (shared stand-ins):
  no TABLE_CHANGES, no old-spelling census owed (TOO_MANY in ref_scan; nothing to delete or rewitness).
- Definer link (stated first; extras the four emitters + the landed TransferIn twins 0x00403FC0 / 0x004059F0 / 0x004CBDE0): duplicates
  HEAD 2 (the shared stand-in TransferOut) -> new 0; no NEW_UNRESOLVED; the four PDB names (unresolved at HEAD: the emitters already name
  them) now resolve. Plant (copy of the new 0x00405A10 object): strong definitions 0 -> duplicates +0 as stated; the self's llvm-nm definer
  set +1 (evidence/DEFINER_SETS_NM.txt; that half was read after the run, not stated first).
- Catalog: 0x006C5080 vfunc_0 -> Size (CATALOG.tsv / CATALOG_FIELDS.tsv). T3: no line names a P1 row. Hash-keyed lists: none.
- Tracker: EXPECT_P1.txt stated first; result in tracker/compare/trkcmp_P1.txt.
- Yield: 4 probed, 4 gated. Batch size 4 < 15 because of my session budget, not a yield stop: the recipe is not calibrated beyond these.

## After the advisor review (final)
- 0x0043CB60: RESULTS.tsv verdict HOLD_PENDING_R525-1. It travels with its TABLE_CHANGES delete (??_7CTBaseSingletonNoDefaultAlloc@@6B@
  01231720) and the tracker moves 0x0043CB60 / 0x01231720; landing I2 without it gives agree_pdb +2 (0x0055BBF0, 0x007FFFB0), not +4.
- 0x0055BBF0: R488-1 ("an empty local model may take the vfptr under R484-1, no field to move") covers the sizeof 1 -> 4: ready.
- 0x0055BAE0 stays split for a reason outside I2: the table line ?OnHovered@CHoverable_Retail@@QAEXXZ 0055bae0 witness 0x0055AEB0 is stale
  at HEAD (fresh 0x0055AEB0 object: U ?OnHovered@CHoverable@NUISystem@@MAEXXZ, no CHoverable_Retail symbol). Not changed here: FOLLOWUPS F525-6.
- P1 new-self census (R508-2, sources): FABLE_RETAIL_SPRITE_TRANSFER_OUT_PASS31 (the header's inline TransferOut body) is defined by no row
  or test; the only sources naming TransferableComponent<bool / unsigned char / signed char>::TransferOut or TransferableVector<pair<long,
  COpinionDeed*>>::Size are the three P1 rows themselves (HEAD comments): no other definer. ref_scan read TOO_MANY (187 / 1,091 sources).
- P1 plant re-run with the expectation restated first (deflink_expect_stated.txt, appended): plant first, duplicates +0, map definer of the
  0x00405A10 self moves to planted_copy.obj (link_P1_plantfirst.txt): as stated.
- P1 CATALOG_FIELDS Module line dropped (added after runpair / strict / name_gate); CATALOG.tsv keeps the name relabel (vfunc_0 -> Size).
- Screen re-run on 612dcb5e1f (base rec dump re-run): counts unchanged; new column catalog_class_v_slot_class: 317 candidates same class,
  5 differ (read those first).
- Trees: I2 tracker / definer link re-run on 612dcb5e1f; P1 on 612dcb5e1f; I3's tracker ran before HP30 (HP30 touched no I3 input).
- Not attempted: the 8 slot-spelling-wrong ??_E rows, 0x0069B790, 0x008571A0 (brief's first-batch rows) and item 3 (namespace rows).
- Departures: none known (no git, no rm, no sleep, nothing written outside my folder, every grade under timeout 900, one heavy job at a time).
