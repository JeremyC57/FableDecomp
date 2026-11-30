# NF539 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF539 (A). Lock owner NF539.
Tools: NF537's tools/, hptools/, hp18tools/, tracker/ copied (agentNF537 -> agentNF539, W501_OWNER NF539). New: tools/regscreen539.py (item 5
second-source screen: Ego_r object / index / size of every lead and the retail-order neighbours), tools/pooldiff539.py (item 4: demangled
old v PDB self per pool row), tools/excl539.sh (T3 cols 2/3, HOLDS, HEADER_QUEUE, locks), tools/edits539.py + specs/ (every edit as exact,
count-asserted replacements on orig/), tools/objren539.py + renall539.sh + nmren539.sh (rename proof: every code block with relocations,
the symbol table and every non-text, non-debug section of HEAD under the rename map v new), tools/symcmp539.py, tools/cen539.py (llvm-nm
census of compiled objects), tools/tblderive539.py (table re-derive from the grade JSONs), tools/merge539.py (folds a re-gated sub-batch
into its batch), tools/chain1..5.sh (one heavy job at a time).

## HEAD
- Screening and reading before the message; no base, orig/ or lock before it (the dry edit runs used work/dry*, never orig/).
- Coordinator "HEAD moved" (04af4dcb90, NF537 + NF538 landed, agree_pdb 32,256). Marker checked absent before the base and before each lock
  round. base1 (work/trk/base1): REPO_STABLE, agree_pdb 32,256 = the coordinator's figure, agree_descriptive 2,099. Every orig/ copy, lock,
  gate, census, link and tracker run is on that base. work/root_head / inc_head / addrs.tsv rebuilt for it.

## Batches (one run dir per item; 40 rows)
| run | item | rows | units |
|---|---|---|---|
| A1 | 1 (F537-4, HP31-1) | 0x0055EF00 | own |
| B2 | 2 (F537-3) | 0x006251C0, 0x00625440, 0x006238A0 | one unit 006238a0 |
| C3 | 3 (F537-7) | 0x009AD6E0, 0x00A25D20, 0x00A42EA0 | own (binders of 0x009FBFE0, not in the run) |
| D1 | 5, listed-kind second source | 10 selfs + binders 0x00635840 (unit 00802650), 0x00684050 (unit 006c59a0) | |
| D2 | 5, order / size / semantics | 5 selfs + binders 0x00994960 (unit 0099b240), 0x009C5310 (unit 009c5110), 0x0066FF20 (unit 00449cb0) | |
| E4 | 4 (CUserProfileManager char -> bool const) | 0x00548590, 0x005485D0, 0x005485F0 | own |
| E5 | 4 (pointer -> reference, R489-3) | 10 rows | own |

## Item 1 -> A1 (0x0055EF00): gated; HP31-1
- NF537's held respell (OnOkClicked -> ?DisplayErrorMessage@CTCHeroOnlineScoreboard@@QAEXABVCWideString@@@Z, table witness 0x00563130) on a
  fresh orig (equal to NF537's held orig) + one NF539 note line.
- pk (new): three NEQ CCountedPointer<NUISystem::CAction> copies, among them the leaf-referenced ctor 0x0042AA29 (78 B) and DeleteData
  0x00429F43 (reach y); pk HEAD v new identical except the `# leaf` line. evidence/hp31: the three copies' code + relocation blocks are
  IDENTICAL HEAD v new, and every one of the 19 symbol blocks of the object is SAME HEAD (self renamed) v new; llvm-nm under the rename and
  every non-text / non-debug section equal. Nothing the leaf references or reaches changed except the self's name: HP31-1. land_check's pk
  stage will stop on it by design; witness by hand.

## Item 2 -> B2 (unit 006238a0): gated, all three definers EQ
- NF537's held note was wrong: engine/CTestQuest.h does declare the comparator (FABLE_RETAIL_CTESTQUEST_NAMECOMPARE). All three rows move
  onto that header + fable_string.h with 0x006238A0's three CCharString defines:
  - 0x006238A0: `const T*` -> `const T&` (R489-3), local CTestQuest / comparator models dropped for the header; body row-carried `inline`
    + an anonymous-namespace inline_depth(0) use (NF535-1 form). pk: self EQ 225 B (pick-any), leaf graded.
  - 0x00625440: local CBasicString / CCharStringData / CCharString / CTestQuest / comparator models dropped; the strong 223 B body becomes
    the same body row-carried `inline` + `__declspec(noinline)` under auto_inline(off): pick-any copy EQ 225 B at 0x006238A0; leaf raw 364/364.
  - 0x006251C0: the 62 B stand-in body becomes the real body (inline + noinline, auto_inline(off)): copy EQ 225 B; leaf raw 225/225.
- Gained copies (both helpers): ??8?$CBasicString@D@@QBE_NPBD@Z EQ 88 B at 0x004115A0 (reach y), Compare EQ at 0x00411570, GetAsCharArray EQ
  at 0x00403A10; the rest NOADDR leafref n / reach n. Census (work/cenB: 22 landed sources naming CTestQuestNameCompare, compiled, llvm-nm): the
  new self is defined only by the two helpers (now EQ) and referenced by 6 sort rows; the old pointer self only by 0x006238A0.
- vland strict: HEADER_POLICY -> RELOCATION_MATCH for 0x006238A0 (SHARED_HEADER_AVAILABLE gone; the RELOC_ALIAS _stricmp WARN HEAD also has
  under STRICT=0); both helpers lose SHARED_HEADER_AVAILABLE CTestQuest (FEWER). STRICT=0 RELOCATION_MATCH 3/3 HEAD and new.
- name_gate: 0x006238A0 4 -> 1 (the _stricmp alias HEAD has), 0x00625440 5 -> PASS, 0x006251C0 6 -> 2 (full self).
- Link (EXPECT first): unit removes HEAD's duplicate (0x00625440 strong + 0x006251C0 pick-any) and adds 0; control +1 = the anonymous-namespace
  helper, as stated. Layout: SAME 2; 0x006251C0 DIFF in member type names only (CData* -> CCharStringData*: NF530-5).

## Item 3 -> C3: gated
- The three binders respell the row-local AddResource to the reference form (S4's form); 0x00A25D20 had no `// Leaf:` line: added with its
  unchanged self ?BuildMesh@CPhysicsMeshData@@QAEXXZ. Objects rename-only (the U symbol only). The pairs they gain are tabled under witness
  0x00A6A670 (NF517). Census (work/cenC, 18 sources naming CResourceList + AddResource): after C3 no landed object references the pointer
  stand-in (only these three did); the reference self is defined by 0x009FBFE0 alone. No table line changes; 0 tracker moves expected.
- T3_PORT_QUEUE line 2974 (nf374, 0x00A42EA0 col 2): pull and restore (T3_PULL.tsv).

## Item 5 -> D1 / D2 (15 respells + 5 binders; 0x007E50C0 + binder held)
- Leads at CF and above: 30 (evidence/item5_leads.tsv has a verdict per lead). 16 gated, 15 handed back (0x007E50C0 held, below), 13 not
  ported (no second source; reasons listed), 0x00645F8D landed by NF538.
- D1 (listed-kind second source, row comments carry it): 0x006C3B50 OnRemove (vtable slot 2 = CTCBase::OnRemove), 0x00723630 EnablePhysics
  (slot 36 by CTCPhysicsBase.h order), 0x0063A760 GetNavPreferredAtBlock (forwards to the table-bound CMap::GetNavPreferredAt), the four
  CQuestManager Activate/Deactivate Day/Night (DayOnly / NightOnly strings + load v delete call shape), 0x0077F7E0 UpdateParticleSaveLoad
  (reads CWorld SavingEnabled by the PDB layout; "MARKTELEPORTER" is only the effect name), 0x00802650 ClearPTargetLockedThing (clears
  PDB PTargetLockedThing), 0x006C59A0 Decriminalise (clears COpinionDeed IsCrime). Ego_r object order / size agree for all.
  The last three rest on a PDB layout field the body reads; each offset is pinned to that field by landed code: SavingEnabled +0xd7 by
  engine/CWorld.h's IsSavingEnabled (FableWin ?IsSavingEnabled@CWorld@@QBE_NXZ, expanded in the landed 0x0088F950); PTargetLockedThing
  +0xE4 by the landed agree_pdb 0x004E2328 GetPTargetLockedThing (slot 36) and 0x00802610's model; IsCrime +0x23 by the landed agree_pdb
  0x00681750 (CTCHeroOpinionDeedLog IsCrime filter). Whether 'the PDB field the body reads' is a listed-kind source is asked in NF539-1
  (part b); their +3 is contingent on it.
- D2 (Ego_r object order and size + what the body does; RULINGS_NEEDED NF539-1): GetByteLength, ClearBuffers (also the name
  engine/CFileInstaller.h declares), Draw2DCircle, CRegion::Initialise, SwapInPlayerToMainPlayer. GetBet (0x007E50C0 + binder 0x007E5680)
  gated clean but is held (F539-8): recording the unit's pairs adds 0x007E50C0's untabled data binding ?g_bettingActive@@3_NA as a fourth
  spelling of the split data address 0x013BAE1D (tracker run 1 NEW_SPLIT; no PDB spelling there, nothing defines it).
- Every new self is in Ego_r and FableWin (grep -Fx). DESCRIPTIVE.tsv: 15 REMOVE lines; CATALOG.tsv / relabel.tsv: 15 relabels.
- The compiled old-spelling census (work/cenD, 73 sources) found one binder the rec did not show: 0x0066FF20 (CTCCoopSpirit::SwapToHero)
  references ?SwapToHero@CPlayerManager@@QAEXJ@Z with no table line. It joins D2 (unit 00449cb0); its test links the row object and defines
  the callee stub, so the test is respelled too (batches/D2/tests/0066ff20_test.cpp; vland behaviour PASS). The row had no table line at
  all; recording its pairs in tracker run 1 split the agree_pdb 0x00449730 (its model declared GetSpiritDefName non-const), so its
  declaration takes the PDB `const` (a qualifier respell, R522-7; the test stub too) and it was re-gated. TABLE adds for its three untabled
  pairs (SwapInPlayerToMainPlayer, GetSpiritDefName QBE, InitialisePlayerCharacterAs: each its target's agree_pdb self, R495-2).
- Every D object is rename-only (evidence/rename_proof: code + relocation blocks SAME, llvm-nm equal under the rename, non-text sections
  equal). Leaf-referenced NEQ copies HEAD has too, byte- and symbol-identical: 0x006C59A0 (?find@CDeedMap strong, 0x006C77E0), 0x007E50C0 /
  0x007E5680 (GetSubDef strong stand-ins; held rows): HP31-1 / RHP13-2. Also A1 and E5's 0x0066EAB7 (CVector ctor 0x0066ECBE). land_check's pk stage stops on all three handed-back
  rows (0x0055EF00, 0x006C59A0, 0x0066EAB7), not only A1: witness them by hand from rename_proof / hp31 (DEBT.tsv lines).
- The virtual rows emit no vftable; their emitters 0x006C3C30 / 0x00723FD0 expose only slot 0 (witness501s), so no slot pair names either
  spelling (none added, R527-1).
- Strict WARN sets equal HEAD v new except 0x0099B240's STANDIN_LEAF from the HEAD catalog name; graded with the catalog relabel in the
  payload and oracle (CWideString::GetByteLength) it reads MATCH with 0 WARN (evidence/vland/0099b240_catalog_relabelled.txt).
- name_gate: one fewer on every self row; 0x00635840 9 -> 10 and 0x009C5310 / 0x00994960 one more: the extra line is RELOC_NAME against the
  HEAD catalog label of the callee (e.g. 0x00802650 'CTCTargetingPlayer::ClearLockedTarget'), which the batch's own catalog relabel removes.
- T3: lines 482 / 1028 (0x00449CB0 in the binder lists) pull and restore. D2 deletes the stale GetPlayer PAU line witnessed by 0x00449CB0
  (does not reproduce at HEAD or new; no landed source declares the struct-key form): 0x004498C0 narrows 4 -> 3.

## Item 4 -> E4 / E5
- Pool: NF537's 186 rows minus its 9 probes; pooldiff539 classes each by the demangled difference. Probed 19 (cap 40): the CUserProfileManager
  char -> bool const family (5) and 14 pointer -> reference parameter retypes (headers declare the PDB spelling or no header declares it).
- Census first (the 0x006238A0 / 0x00550A70 trap): compiled new-self censuses work/cenE (101 objects) and work/cenF (82 objects).
  - E4: 0x0087BD70 emits ?IsCameraXYInverted...QBE_NXZ pick-any from the header's inline body, EQ 18 B at 0x00548590: 0x00548590 takes the
    NF535-1 pick-any form (unit links add 0 with 0x0087BD70 in X). 0x005485B0 / 0x00548610 held: 0x0059697A / 0x00651B04 / 0x00652FA4
    emit NEQ (17 v 18 B) pick-any copies of their new selfs (F539-6).
  - E5: four ctor rows held: 0x00741390 / 0x00873930 / 0x008E3A20 / 0x00A7D900 define the new selfs STRONG as same-TU bodies (F539-7).
- 0x00AE1600's first spec missed its four `simulation->` uses (compile error); fixed and re-gated (sub-batch E5b, merged into E5).
- E4 members unsigned char -> bool take Ego_r's type (NF535-5); layout DIFF in types only, sizeof / offsets equal.
- F537-5 and R3's three: written up, not probed (FOLLOWUPS F539-3..5).

## Gates (all batches)
- vland strict HEAD = new: identical WARN sets except as above (B2 better, 0x0099B240 catalog-only). STRICT=0: RELOCATION_MATCH / MATCH
  HEAD = new for all 40 rows; behaviour tests PASS.
- Leaf raw-equal 40/40 (objcmp; 0x006C59A0's objcmp HEAD pick is ?find, so its proof is the rename_proof block equality).
- .drectve equal 40/40. pk_all --leaf --addrs on every new object: `# leaf` names the self; NEQ only HEAD's own (pk HEAD v new identical
  except the self, B2's improvements and the E4 helper).
- Link (EXPECT first): unit +0 in all 7; control +1 exactly as stated in all 7.
- Layout (R484-1): SAME 38, DIFF names / types only 4 (0x006251C0 CData -> CCharStringData; the three E4 rows' bool members); the layout run
  was before the D2 / E5 holds and 0x0066FF20's const (a member-function qualifier: no record change); sizeof and offsets equal everywhere.
- Table: TABLE_CHANGES D1 2 replace, D2 2 replace + 3 add + 1 delete; apply_table --dry misses 0, multi-target 21 = 21 for every batch. HAND empty.
  D2 also: 1 delete (the stale PAU GetPlayer line) + 3 adds for 0x0066FF20. All batches together: misses 0, 21 = 21 (evidence/apply_table_dry_ALL.txt).
- Hash-keyed lists: only descriptive_names.tsv names rows (the 16 D selfs: REMOVE lines). self_symbols lines through SELF_SYMBOLS.tsv.

## Process notes / departures (work/DEPARTURES.txt)
- tools/merge539.py's first run deleted stale files inside my own folder with shutil.rmtree / os.remove (the failed 0x00AE1600 compile's
  grade dirs and JSONs) before copying the re-gate in; changed at once to overwrite in place.
- One status check used a shell loop that re-tested the chain's pid without a real wait (a busy wait, about 70 s, against the brief); not
  repeated.
- Also in work/DEPARTURES.txt: two `sleep 0` commands; chains started with `&` / nohup inside foreground calls; pre-message screening
  copies in work/dry / work/dry5 (incl. an orig copy; not used for any gate: base, orig/ and locks taken after "HEAD moved", origcheck 0 diffs);
  the post-gate comment fixes (recheck_comments) and the held-row evidence split (tools/heldsplit539.py).
- The first tracker runs failed on relative source paths in the specs (sandboxes kept as work/trk/fail_u_*); rerun with absolute paths.

## Trackers (EXPECT first: tracker/EXPECT_NF539.txt, amended twice before the runs it covers; all REPO_STABLE dc7c06a4...)
- Run 2 (final): A1 +1 SPLIT_CLOSED; B2 +1; C3 no move; D1 10 agree_descriptive -> agree_pdb; D2 5 agree_descriptive -> agree_pdb, 0x004498C0
  SPLIT_NARROWED 4 -> 3, 0x00449730 / 0x00449B20 CHANGED (a witness added, same spelling); E4 +3; E5 +10. u_ALL: agree_pdb 32,256 -> 32,286
  (+30), agree_descriptive 2,099 -> 2,084, split_fixable 4,008 -> 3,993, 0 NEW_SPLIT. EXPECTED_MOVES.tsv (30 lines). Every row that should
  close does.
- Run 1 (before the D2 fixes; tracker/trkdiff_ALL_run1.tsv): 2 NEW_SPLIT (0x00449730, 0x013BAE1D), which led to 0x0066FF20's const and
  the 0x007E50C0 hold.

## Callee / definer gate (calleegate502 v u_ALL's rec): callee PASS, definers PASS, planted control FLAGS for 40 / 40.

## Other hand-back files
- DEBT.tsv (row-carried inline bodies, the header-emitted pick-any, bool member retypes, pointer -> reference retypes, HP31-1 copies);
  NAME_FIXES.tsv (30 self respells + the 0x009FBFE0 callee respell, applied; + the held GetBet; every correct_symbol checked
  by grep against egor_pdb_names / fablewin_pdb_names: all in both except E4's three, FableWin only = one PDB); T3: grep of T3_PORT_QUEUE for every row and the touched callees (0x009FBFE0,
  0x00449730, 0x00449B20, 0x004498C0, 0x013BAE1D, 0x0087BD70, 0x004E2328) finds only lines 482 / 1028 / 2974 (T3_PULL.tsv, pull and restore);
  line 2791 (0x00429F43 DeleteData copy debt, A1's reach) is not answered and stays open. HOLDS.tsv lines 154 (0x0055EF00) and 155
  (0x006238A0) close with A1 / B2. NF535-1 includer check: no file in rebuild/src or rebuild/tests includes the sources of 0x006238A0,
  0x006251C0, 0x00625440, 0x00548590 or 0x005485D0.

## How firm the count is
- 40 rows in 7 run dirs (stop rule not reached). +30 agree_pdb. Contingent: D2's five selfs (+5) on RULINGS_NEEDED NF539-1 (a); D1's
  0x0077F7E0 / 0x00802650 / 0x006C59A0 and their binders 0x00635840 / 0x00684050 (+3) on NF539-1 (b); B2 (+1) on NF539-2; E4's 0x00548590
  (+1) on NF539-3. Firm without a ruling: A1, C3, D1's other seven, E4's other two (0x005485D0 carries a form question in NF539-3), E5's ten (+20); 20 + 10 contingent = +30.
- After the gates, comment lines only (same line counts) were corrected in D1 0x0077F7E0 / 0x006C59A0, D2 0x006BC210 / 0x009C5110 (stale
  'descriptive' / 'name not known' wording); re-graded strict HEAD v new (same WARN sets), objects recompiled, objcmp and .drectve
  unchanged (evidence/recheck_comments, tools/recheck539.sh; a second fix to 0x0077F7E0 line 11 re-checked by tools/recheck539b.sh).
  objcmp_006c59a0 there reads leaf_raw_equal False: the known wrong leaf pick; rename_proof is the evidence (NOTE_006c59a0.txt).
  The tracker runs used the pre-fix comments; Leaf lines and code are unchanged, so the result stands.
