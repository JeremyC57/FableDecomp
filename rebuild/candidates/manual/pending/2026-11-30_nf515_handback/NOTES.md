# NF515 notes (2026-11-30)

Setup: NF514's tools/, tracker/ and hp18tools/ copied into this folder, agent paths and lock owner respelled to agentNF515 / NF515
(tools/pk515.sh = pk513.sh + optional PKADDRS --addrs). Base tracker run work/trk_base0 (tools/base512.sh, ns512 from today's
naming_status.py): agree_pdb 31,939, rtti_identified 2,191 (= NF514's after-C1/D1 count). FABLE_HDR_OVERLAY never set (no header change).

## Item 1: the drawer DeleteData / Reset rows (StatUpdates, Stamina, SpiritTargetingCursor) -- batch E1 (in progress)
- RHP5-9 census (no locks; work/tc_cen1, tools/tcensus504.sh): 78 rows = the text namers of CDrawStatUpdates / CDrawStamina /
  CDrawSpiritTargetingCursor, their NPlayerGui_ headers, PDraw<X>, the stand-in names (CCountedPointer_<a>, Destroy_<a>, Cleanup_<a>)
  plus every row defining FABLE_RETAIL_CPLAYERGUI_MEMBERS (the CPlayerGui.h branch that holds CCountedPointer<NPlayerGui::CDraw*>
  members; evidence/i1/NAMERS_{DSU,STA,STC,PGM}.tsv). vland: 12 MATCH + 66 RELOCATION_MATCH, all PASS (evidence/i1/CENSUS1_GRADES.txt).
- Emitters of the new names (evidence/i1/CENSUS1_HITS.tsv), pk_all `--leaf` (each `# leaf` = the row's Leaf; addrs map work/addrs_e1.tsv;
  evidence/i1/pk_cen1/, PK_CEN1_SUMMARY.tsv):
  - DeleteData<Stamina>: 0x00441870, 0x00442980, 0x0043B570 -- all pick-any EQ 23 v 23 at 0x00443520.
  - DeleteData<STC>: 0x00442190, 0x00443080, 0x0043B570 -- all pick-any EQ 23 at 0x00443B00.
  - Reset<Stamina>: 0x0043B570 (pick-any EQ 103, leaf-referenced). Reset<STC>: 0x0043B570 (EQ, leaf-ref), 0x00442190 (EQ, not).
    Reset<DSU>: 0x0043B570 (EQ, leaf-ref), 0x00441B90 (EQ, not).
  - 0 leaf-referenced NEQ in all 9 objects. 0x0043B570's 33 NEQ copies are not leaf-referenced; among them the 5 B pick-any
    ??1CDrawStamina / ??1CDrawStatUpdates / ??1CDrawSpiritTargetingCursor copies (HEAD debt, DEBT_BY_CLASS; names already landed).
  So every new self lands pick-any (RHP1-3 / RHP5-9).
- Retail references (tools/dwref514.py, callers512.py; batches/E1/evidence/REFS_E1.txt): 0x00443520 / 0x00443B00 each have one absolute
  reference, inside their Reset (0x004440C0 / 0x00444C20), no rel32 caller. The three Resets are called from 0x0043B570 and from code
  at 0x00444F50 / 0x00445000 / 0x004450F0, which sits in a functions.tsv gap after 0x00444F20 (a 30 B ??_G row): no landed row there
  (F515-1, with F514-6). Old-spelling census: the stand-ins (@OnDie@4 at these two rows, ?Destroy_<a>, ?Cleanup_00441870 / 00442190,
  ?Reset@CCountedPointer_<a>) are defined or bound only by the five unit rows in the 78-row census. No row or test includes a unit row's
  file (R508-1 grep 0). The ??1 selves of 0x00441870 / 0x00442190 are pick-any COMDATs (selection Any), so the gained copies are not
  R495-1.
- Batch E1 (5 rows; first filed as three drawer units, now one unit per row after lint499 objected to the two-self units: each
  Reset self lands alone, R489-1, since it binds a stand-in, not its DeleteData's old self). Locks NF515 on all five,
  claimed after the HEAD tests prechecked (work/pre_E1_tests.log); orig and new rows clang PASS (work/pre_E1.log). DeleteData rows: the
  landed 0x004437C0 form on HP20's drawer headers (0x00441870 / 0x00442190 preambles); Reset rows: the landed NF428 Reset form
  (DELETEDATA_DECL_ONLY, sibling 0x004441A0). Tests unchanged (bare prints; the Reset tests are self-contained flat copies).
- Gates (tools/chain511.sh E1; batches/E1/evidence):
  - vland HEAD = new: all five RELOCATION_MATCH PASS both sides (the HEAD RELOC_NAME / STANDIN_LEAF warnings go, except RELOC_NAME on
    the two Reset rows' DeleteData callee while the catalog still reads `_global::DeleteObject_*`: CATALOG.tsv relabels it).
  - Strict (r449d, computed fresh): PASS both sides on all five (a forward declaration of the drawer class is not a local model).
  - objgate NOT_EQ by the form on all five, graded by R514-1 (stated, not forced): Reset rows gain pick-any ??0CCPPointerInfo and
    ReleaseData<X> (FableWin names, NOADDR, not leaf-referenced) and drop the stand-in ??0SCountBlock; DeleteData rows gain 22 pick-any
    copies (pk_all `--leaf`, `# leaf` = the row's Leaf): ??1<X> EQ at its landed row (147 at 0x00441870; 99 at 0x00442190; the only
    leaf-referenced copy), ??_G<X> EQ 30 at 0x00442980 / 0x00443080 (landed), ~vector copies EQ (0x00440C40, 0x004406D0), ??1CDrawBase and
    std internals NOADDR. 0 NEQ in all five new objects. Gained non-std names all PDB (FableWin). The ??_7 / ??_G definer FAIL on the two
    DeleteData rows is exactly the pick-any ??_G copy (llvm-nm: no ??_7 / ??_R / ??_E in any object); the planted control flags.
  - Leaf raw-equal 5 / 5 (tools/leafraw511.py). Layout (tools/lay515.py, per-side class names): Reset rows CCountedPointer_<a> ->
    CCountedPointer<NPlayerGui::X>, sizeof 8 = 8, no vfptr, 2 v 2 fields (pointer +0, pointer +4), no common named field; DeleteData rows
    had no class at HEAD (`struct T` stand-in). name_gate NO_WORSE 5 / 5 (the two Reset rows' remaining fail is that catalog RELOC_NAME);
    newname491 0 conflicts. Callees (rgate507): differential and absolute PASS on all five; xrcheck BAD only on self entries (F512-5).
  - Definer link (stated first: batches/E1/evidence/deflink_expect_stated.txt): 13 objects (5 unit + 8 definers: 0x0043B570, 0x00441870,
    0x00442980, 0x00442190, 0x00443080, 0x00441B90, 0x00442CC0, 0x004437C0); HEAD 1 dup (@OnDie@4, 0x00443520 v 0x00443B00) -> new 0;
    the five stand-in UNDs GONE_UNRESOLVED; plant (work/plantE1/plant_e1.cpp: two strong explicit specializations, strongdefs505 = 2)
    +2 LNK4006 exactly on the two DeleteData names, as stated (evidence/link_E1_{def,plant}.txt).
  - Table (TABLE_CHANGES.tsv, re-derived: TABLE_DERIVED GONE 4 + add 3, the rest sidecars): replace ?Destroy_004437c0 / ?Destroy_00443520 /
    ?Destroy_00443b00 -> the PDB DeleteData (witnesses the Reset rows); delete ?Cleanup_00442190@T@@QAEXXZ 00442190 00443b00 (its PDB pair
    is 0x00443080's line). No other object emits an old spelling, so no pk on leftovers is owed. apply_table --dry in the sandbox:
    replace 3, delete 1, misses 0, multi-target 21 = 21. No HAND_TABLE_CHANGES.
  - Hash-keyed lists: none name the five rows; SELF_SYMBOLS.tsv has five replacement lines. T3: no line names any unit row or 0x00442190.
  - Catalog: CATALOG_FIELDS.tsv (Module `_global` -> CCountedPointer<NPlayerGui::CDrawStamina> / <...CDrawSpiritTargetingCursor>) and
    CATALOG.tsv (auto-re-candidates `_global::DeleteObject_<a>` -> `...::DeleteData`), D1's form. DESCRIPTIVE.tsv: delete 0x00442190's
    one-source:fablewin-pdb line (owner one-PDB ruling). Every new name is in a PDB set (Ego_r + FableWin: DeleteData / Reset <Stamina>,
    Reset<DSU>; FableWin only: DeleteData / Reset <STC>): one-PDB names, no descriptive line.
  - orig/ = HEAD, head/payload.json = the HEAD recheck payload.
- Tracker dry run (expectation first: tracker/EXPECT_E1.txt; ns512 regenerated; A = tree, B = overlay via tracker/mkovl515.py, catalog
  lines first, then the batch, then the descriptive delete): exactly the 7 expected moves to agree_pdb (0x00442190, 0x00443520,
  0x004437C0, 0x00443B00, 0x004440C0, 0x00444590, 0x00444C20); no other rec changed; 0 new splits; agree_pdb 31,939 -> 31,946
  (tracker/compare/trkcmp_E1.txt; pre-HP21. Rerun after HP21 below: the same 7 moves, 31,942 -> 31,949, trkcmp_E1b.txt). The research HOLDS lines for 0x004437C0 and 0x00442190 close with E1.
- **E1 is ready to land** (5 rows, 3 units, 0 held). The other seven @OnDie@4 DeleteData rows keep the shared self (HP21 has two).

## Item 2: the CCreatureActionBase rest -- batch E2 (4 rows, 4 units)
- Census 2 (no locks; work/tc_cen2, 84 rows: the text namers of GetAnimationIndex / GetTotalTimeSeconds / InitialiseActionMovement /
  UpdateActionRunningTime / TimeConverter / the stand-in name, plus item 3's GetActionStartRunningTimeSeconds / OnAnimationLoaded namers and
  the CTCInventoryExperience rows that name OpenInventory; HP21's rows left out): 4 MATCH + 80 RELOCATION_MATCH PASS
  (evidence/i2/CENSUS2_HITS.tsv). R512-1 recall: rebuild/include declares these members only (no inline body or macro calls them); every
  reloc_bindings witness of the old and new spellings (0x00692960 Convert; 0x008C3E90 GetAnimDuration) is in the list (0x008579D0 /
  0x008575C0 / 0x008C0FB0 also bind GetAnimDuration UND, with no table line).
  Readings: no census object defines any of the three new selves (binders UND: the ctor rows 0x00693B30 / 0x00693DC0 and 0x00868390);
  only 0x00692DB0 defines the QAE UpdateActionRunningTime and only 0x00692960 binds ?Convert@TimeConverter@@QAEMH@Z.
- Rows (locks NF515; HEAD tests prechecked first, work/pre_E23_tests.log; rows work/pre_E2.log, 00692960 re-prechecked after a fix,
  work/pre_E2b.log; tests unchanged: all four are self-contained flat copies, RHP11-3):
  - 0x00692870 GetAnimationIndex: the generated tiny-body stand-in (local `class CCreatureActionBase { _pad[0x74]; CTarget*; void* ...}`,
    QAEPAXXZ) -> the member on the retail branch with FULL_MEMBERS (0x00692670's define block) + engine/CAnimationEntry.h:
    `return PAnimEntry->BankIndex;` = ?GetAnimationIndex@CCreatureActionBase@@UBEJXZ (SLOTS_CAB's preferred route: CAnimationEntry +0 is
    modelled, Ego_r BankIndex).
  - 0x00692960 GetTotalTimeSeconds: the free __fastcall stand-in on the flat branch -> the member on the same retail branch with the landed
    CTHINGCREATUREBASE_ACTIONQUERY / _ANIMDURATION declaration opt-ins: `PCreature.Get()->GetAnimDuration(GetAnimationIndex())`; the callee
    respells ?Convert@TimeConverter@@QAEMH@Z -> ?GetAnimDuration@CThingCreatureBase@@QBEMJ@Z (the landed self of 0x006627F0).
  - 0x00692C80 InitialiseActionMovement: letters on the local model (it already has a vptr): `protected: virtual` (MAE).
  - 0x00692DB0 EditUpdate (F514-2): the local inline helper is dropped and its statement written out in place (R495-1 rules out an inline
    UAE copy beside 0x00692480's strong owner). RULINGS_NEEDED R515-1.
- Gates (tools/chain511.sh E2; batches/E2/evidence):
  - vland HEAD = new: 0x00692870 MATCH, the other three RELOCATION_MATCH, PASS both sides.
  - objgate: 0x00692C80 ALL_EQ. 0x00692870 / 0x00692960 NOT_EQ only by one gained pick-any inline copy each, ??C?$CCountedPointer@VCAnimationEntry@@@@QBEPAVCAnimationEntry@@XZ
    / ?Get@?$CIntelligentPointer@VCThingCreatureBase@@@@QBEPAVCThingCreatureBase@@XZ (both FableWin names, pk NOADDR, not leaf-referenced:
    RHP1-3). 0x00692DB0 NOT_EQ only by the DROPPED QAE stand-in copy (R515-1).
  - Strict (pre-HP21): 0x00692870 HEADER_POLICY -> PASS (its local CCreatureActionBase is gone), 0x00692960 PASS both, 0x00692C80 / 0x00692DB0
    HEADER_POLICY both with identical SHARED_HEADER lines (RHP6-1). pk_all `--leaf` on all four new objects: 0 NEQ.
  - Leaf raw-equal 4 / 4 (tools/leafraw515.py: a row with no Leaf line takes the rec dump self_leaf). Layout (tools/lay514.py,
    CCreatureActionBase HEAD v new): 0x00692960 sizeof 168 = 168, 23 common named fields, 0 moved (the flat branch's `__vftable` field
    becomes the real vfptr, as NF514 C1); 0x00692DB0 168 = 168, 13 common, 0 moved; 0x00692C80 SAME (96 = 96, layout505);
    0x00692870 120 -> 168, 0 common named fields (the generated stand-in is truncated after its one field at +0x74): R515-2.
  - name_gate (NO_WORSE 4 / 4), newname491 0 conflicts, callees differential + absolute PASS, ??_7 / ??_G definers
    PASS with the control flagging (no table emitted in any of the four objects).
  - Definer link (stated first, batches/E2/evidence/deflink_expect_stated.txt): 7 objects; 0 -> 0 dups; the three new selves NOW_RESOLVED
    against the ctor-row binders; GetAnimDuration replaces the HEAD-unresolved Convert; plant (0x00692870's new object, strongdefs 1) +1.
  - Table: delete ?Convert@TimeConverter@@QAEMH@Z 006627f0 00692960 (its PDB pair is 0x008C3E90's line: sidecar); no other object emits
    Convert. apply_table --dry: delete 1, misses 0, 21 = 21.

## Item 3: the F514-1 letters, OnAnimationLoaded, 0x0056FAD7 -- batch E3 (4 rows) + 1 hold
- Census 2 (above) by object, not text (evidence/i2/CENSUS2_HITS.tsv): ?GetActionStartRunningTimeSeconds@CCreatureActionBase@@UBEMXZ is bound
  UND by exactly 0x008C74F0 / 0x00906380 / 0x00908A20 / 0x00908B50; ?OnAnimationLoaded@CCombatActionBase@@UAEXXZ by 0x008C74F0 and 0x00908A20
  (the other two already carry NF384's protected letter); and the same four bind ?InitialiseActionMovement@CCombatActionBase@@UAEXXZ (PDB
  MAE in both sets; the same F514-1 shape, folded into the unit). Where 0x00908A20 emits the UAE spelling: its .rdata
  ??_7CCreatureAction_InterruptableMidAttack@@6B@, +0xF4 (slot 61), +0x100 (slot 64), +0x110 (slot 68 OnAnimationLoaded): the inherited
  CCombatActionBase / CCreatureActionBase slots of an emitted derived table, never the leaf. That is why the coordinator's leaf
  re-witness did not reproduce line 3762.
- Edits (local models only, `protected: ... public:` around each declaration): slot 64 in all four; CCombatActionBase::InitialiseActionMovement
  in all four; CCombatActionBase::OnAnimationLoaded in 0x008C74F0 / 0x00908A20. 0x0056FAD7: `virtual void OpenInventory();` + Leaf UAE
  (NF505 S1's held respell on HP20's fixed row; the row already has its vptr and emits no table). Tests unchanged (self-contained).
- **0x008C74F0 is held** (HOLDS.tsv; its edit kept in batches/E3_hold, lock released): ALL_EQ, but pk_all `--leaf` finds a leaf-referenced
  NEQ strong copy ?GetTrollBattle@CDefLookup@@QBE_NPAU?$DefPointer@VCTrollBattleDef@@@@@Z at 0x008C78F0 (157 v 182, HEAD the same; R502-2 /
  RHP18-4), and the row is the Option S owner of the thin row 0x008C7D30 (it #includes the row file; newname491 INCLUDER), so it would also
  need the Option S gates. Its wrong-letter bindings have no table line except the UAE OnAnimationLoaded one, which it keeps.
- Gates (tools/chain511.sh E3, rerun on the four rows after the hold; work/old/E3a_* keeps the five-row run):
  - vland HEAD = new: four RELOCATION_MATCH PASS. objgate ALL_EQ 4 / 4 under the renames (`.drectve` equal). Leaf raw-equal 4 / 4
    (leafraw515.py). Layout: 0x0056FAD7 SAME (600 = 600); the F514-1 rows' self classes are not touched.
  - Strict: HEADER_POLICY both sides on all four, identical SHARED_HEADER line sets (36 = 36; RHP6-1). pk_all `--leaf` on all four new
    objects: NEQ copies only pick-any and not leaf-referenced, HEAD-identical counts (??1CCountedPointer at 0x0048C5C0 in 0x00908A20 /
    0x00908B50; HasTC at 0x004118C0 in 0x0056FAD7, as HP20 measured): 0 leaf-referenced NEQ.
  - name_gate NO_WORSE 4 / 4; newname491 0 conflicts (0x0056FAD7 has no includer); callees differential + absolute PASS; ??_7 / ??_G
    definer sets equal with the control flagging (the derived tables' definers are unchanged; only their slot relocations are renamed).
  - Definer link (stated first): 6 objects (4 + the owners 0x006923A0 / 0x00859EF0); 0 -> 0 dups; the UBE / UAE wrong-letter names
    GONE_UNRESOLVED, the MBE / MAE names resolve to their landed selves; ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ stays
    unresolved (0x00856240's self is a free stand-in, rtti_identified: a rename of a HEAD-unresolved name); plant (0x0056FAD7's new object,
    strongdefs 1) +1.
  - Table: rewitness ?OnAnimationLoaded@CCombatActionBase@@UAEXXZ 00859ef0 00908a20 -> 008c74f0 (the held row still binds it; R495-2 rather
    than a delete). The PDB MAE pair is 0x00923CD0's line (sidecar). apply_table --dry: rewitness 1, misses 0, 21 = 21.
- Hash-keyed lists: none name an E2 / E3 row. SELF_SYMBOLS.tsv: E2 three lines (0x00692DB0's self is unchanged), E3 one (0x0056FAD7).
- T3 (T3_PULL.tsv): nf324 line 2485 (0x00692960, the self's form) and nf303 line 877 (0x006627F0, its stand-in binder) close into
  T3_CLOSED with E2; nf384 line 3301 (0x00908A20, the binder respell) closes with E3. nf290 / nf295 name unit rows in reason text only.

## HEAD moved (coordinator message: HP21 landed) -- recomputed before the tracker gates
- Every E1 / E2 / E3 row source and test still equals HEAD (cmp against orig/). The sandbox was rebuilt (tools/base512.sh: fresh catalog
  and oracles copy, ns512 regenerated, base tracker run: agree_pdb 31,942).
- Strict HEAD and new sides recomputed for E1, E2 and E3 after HP21's headers (tools/strictpair485.sh): every verdict and warning line
  identical to the pre-HP21 run (work/old/preHP21/). The two census-1 rows HP21 changed (0x004378F0, 0x00437900) were recompiled
  (work/tc_cen1b): both RELOCATION_MATCH, and neither defines or binds any drawer name of this unit. HP21's and HP22's rows are in no batch.
- apply_table --dry rerun on the fresh table for all three batches: misses 0, multi-target 21 = 21.
- Tracker dry runs on the new tree (A = tree, B = overlay; tracker/compare/trkcmp_{E1,E2,E3}b.txt), each exactly as written beforehand:
  - E1: the same 7 moves to agree_pdb; 31,942 -> 31,949.
  - E2: 0x00692870 / 0x00692960 / 0x00692C80 rtti_identified -> agree_pdb, 0x006627F0 split_fixable -> agree_pdb; 31,942 -> 31,946.
  - E3: 0x0056FAD7 agree_unverified -> agree_pdb; 31,942 -> 31,943 (0x00859EF0 stays split: the held 0x008C74F0 and two stand-ins).
  - No other rec changes and 0 new splits in any of the three. All three together: +12.
- E3 table, verified for the outside witness: 0x008C74F0's census object binds the UAE OnAnimationLoaded from
  ??_7CCreatureAction_RockTrollShakeAndExplode +0x110 (slot 68), and retail vftable 0x0128154C (0x008C7D30's table) holds 0x00859EF0 at slot
  68 (and 0x00856240 / 0x006923A0 at slots 61 / 64). So the rewitness is right; as its witness is outside the run it is filed in
  batches/E3/HAND_TABLE_CHANGES.tsv with its --dry result (rewitness 1, misses 0, 21 = 21); TABLE_CHANGES.tsv is empty.
- Landing staleness: fresh recheck.py payloads of all three batches equal head/payload.json (parsed JSON; E3 has its four rows, no
  008c74f0); origcheck506 0 stale in E1 / E2 / E3; lint499 OK on all three; no row or test under rebuild/src or rebuild/tests includes
  an E2 / E3 row file (grep 0; 0x008C74F0's includer 0x008C7D30 is why that row is held as an Option S owner).

## Hand-back status
- E1 (5 rows): ready. The Reset rows are graded under R514-1 (a move onto the landed NF428 Reset form), the DeleteData rows under R514-1 as D1.
- E2 (4 rows): 0x00692960 and 0x00692C80 ready; 0x00692870 waits on R515-2 (sizeof of the truncated stand-in), 0x00692DB0 on R515-1 (a
  dropped unreferenced pick-any copy instead of ALL_EQ).
- E3 (4 rows): ready, with HAND_TABLE_CHANGES (rewitness to the held 0x008C74F0) and R515-3 for the folded InitialiseActionMovement letter.
- Held: 0x008C74F0 (HOLDS.tsv, batches/E3_hold; R502-2 and an Option S owner).
- Research HOLDS closes: HOLDS_CLOSE.tsv (0x004437C0, 0x00442190, line 27 0x0056FAD7). DEBT close: DEBT.tsv (0x00692DB0, line 421).
- All 14 locks released (LOCKS.txt). work/ shrunk with clean.py (sandboxes and the base tracker run kept, 172M).
