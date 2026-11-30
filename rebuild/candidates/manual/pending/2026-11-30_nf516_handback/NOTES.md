# NF516 notes (2026-11-30)

Setup: NF515's tools/ and tracker/ copied into this folder, agent paths and lock owner respelled to agentNF516 / NF516 (sed over every
file naming agentNF515, 'NF515', "NF515" or `LOCK NF515`). Base tracker run work/trk_base0 (tools/base512.sh: fresh rsroot / trk
sandboxes, ns512 regenerated from today's naming_status.py): agree_pdb 31,953 (= NF515 landing README after the R495-2 repair).

## Item 1: the Health and Perceivers DeleteData / Reset rows -- batch F1 (3 rows, 3 units): READY
- Retail references (tools/dwref514.py, callers512.py; batches/F1/evidence/REFS_I1.txt): 0x00443500 / 0x00443820 each have one absolute
  reference, inside their Reset (0x00444050 / 0x00444670), no rel32 caller. 0x00444670 is called from 0x0043B570 and 0x00444F20's gap
  (F515-1).
- RHP5-9 census of the new names (no locks; work/tc_cen1, tools/tcensus504.sh): 93 rows = the text namers (tools/namers514.py) of CDrawHealth,
  CDrawPerceivers, NPlayerGui_CDrawHealth / _CDrawPerceivers, PDrawHealth / PDrawPerceivers and the stand-in names (Destroy_00443820,
  CCountedPointer_00443820, Cleanup_00441c20), every row defining FABLE_RETAIL_CPLAYERGUI_MEMBERS (the CPlayerGui.h branch with
  CCountedPointer<NPlayerGui::CDraw*> members), 0x00443500 itself (its `struct T` names none of them), and two controls from the CPlayerGui.h
  flat branch (0x00437570, 0x00419091: that branch names only a global `struct CDrawHealth;` / raw pointers, so it cannot emit these names).
  vland 13 MATCH + 80 RELOCATION_MATCH, all PASS (batches/F1/evidence/census/CENSUS1_vland.log).
  - Emitters (CENSUS1_HITS.tsv): DeleteData<Health>: 0x00441800, 0x00442960, 0x00444050, 0x0043B570; DeleteData<Perceivers>: 0x00441C20,
    0x00442D30, 0x0043B570; Reset<Perceivers>: 0x0043B570 only. The controls emit none.
  - pk_all `--leaf` (each `# leaf` = the row's Leaf; pk_cen1/ and, with tools/pk515.sh PKADDRS=work/addrs_f1.tsv, pk_cen1a/): every copy
    pick-any EQ (DeleteData 23 v 23 at 0x00443500 / 0x00443820, Reset<Perceivers> 103 at 0x00444670); 0 leaf-referenced NEQ in all six
    objects. 0x0043B570's two 5 B ??1CDrawHealth / ??1CDrawPerceivers NEQ copies are not leaf-referenced (HEAD debt, DEBT_BY_CLASS lines 422 / 425).
  So every new self lands pick-any (RHP1-3 / RHP5-9).
- Old spellings (R495-2 grep of rebuild/src/compiled, code lines only): Destroy_00443820, CCountedPointer_00443820 and Cleanup_00441c20 appear
  only in the two unit rows. `struct T { void Cleanup(); }` also appears in 0x00C33330 (another TU; a TU-local made-up name, R501-4; it
  keeps its own spelling). @OnDie@4 stays the self of the other drawer deleters; no row binds it at 0x00443500 / 0x00443820 (tracker
  spellings: self only). No row or test includes a unit row's file.
- Rows (locks NF516, claimed after the HEAD tests prechecked: work/pre_F1_tests.log; orig and new rows clang PASS: work/pre_F1.log):
  - 0x00443500 / 0x00443820: the landed 0x00443520 DeleteData form on HP21's headers, with 0x00441800's / 0x00441C20's preamble
    (Perceivers keeps FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE, so the gained ??1CDrawPerceivers copy is 0x00441C20's EQ body).
  - 0x00444670: the landed NF428 Reset form (DELETEDATA_DECL_ONLY; siblings 0x004441A0 / 0x004440C0).
  - Tests unchanged (bare prints; 0x00444670's is a self-contained flat copy, RHP11-3).
- Gates (tools/chain511.sh F1; batches/F1/evidence):
  - vland HEAD = new: all three RELOCATION_MATCH PASS both sides. The HEAD RELOC_NAME / STANDIN_LEAF warnings go, except 0x00444670's
    RELOC_NAME on its DeleteData callee while the catalog still reads `_global::DeleteObject_00443820` (CATALOG.tsv relabels it).
  - Strict (r449d, computed fresh after 1cabb4ab73): PASS both sides on all three.
  - objgate NOT_EQ by the form on all three, graded by R514-1: 0x00444670 gains pick-any ??0CCPPointerInfo and ReleaseData<Perceivers>
    (FableWin names, NOADDR, not leaf-referenced) and drops the stand-in ??0SCountBlock; 0x00443500 gains 22 and 0x00443820 18 pick-any
    copies (pk_all `--leaf`, evidence/pk_leaf/): ??1<X> EQ at its landed row (99 at 0x00441800, 75 at 0x00441C20; the only leaf-referenced
    copy), ??_G<X> EQ 30 at 0x00442960 / 0x00442D30 (landed), ~vector<CEnginePrimitiveHandle> EQ 50 at 0x00440C40, ??1CDrawBase (FableWin)
    and std internals NOADDR. 0 NEQ in all three new objects. Gained non-std names all FableWin. The ??_7 / ??_G definer FAIL on the two
    DeleteData rows is exactly the pick-any ??_G copy (llvm-nm: no ??_7 / ??_R / ??_E in any HEAD or new object); the planted control flags.
  - Leaf raw-equal 3 / 3 (tools/leafraw515.py). Layout (tools/lay515.py): 0x00444670 CCountedPointer_00443820 -> CCountedPointer<NPlayerGui::
    CDrawPerceivers>, sizeof 8 = 8, no vfptr, 2 v 2 fields, no common named field, 0 moved; the DeleteData rows had no class at HEAD
    (`struct T`). name_gate NO_WORSE 3 / 3 (0x00444670 5 -> 1 fail: the catalog RELOC_NAME above); newname491 0 conflicts, 0 includers.
    Callees (rgate507): differential and absolute PASS on all three; xrcheck BAD only on the self entries (F512-5).
  - Definer link (stated first: evidence/deflink_expect_stated.txt): 9 objects (3 unit + 6 definers: 0x0043B570, 0x00441800, 0x00442960,
    0x00441C20, 0x00442D30, 0x00444050); HEAD 1 dup (@OnDie@4, 0x00443500 v 0x00443820) -> new 0; the three stand-in UNDs GONE_UNRESOLVED;
    no new unresolved name; plant (work/plantF1/plant_f1.cpp: three strong explicit specializations, strongdefs505 = 3) +3 LNK4006 exactly
    on the three new names, as stated (evidence/link_F1_{def,plant}.txt).
  - Table (TABLE_CHANGES.tsv, re-derived: TABLE_DERIVED GONE 1 + add 1, the rest sidecars): replace ?Destroy_00443820@@YIXPAX@Z ->
    DeleteData<CDrawPerceivers> (witness 0x00444670). The two ??1 callee pairs are sidecars (0x00442960's / 0x00442D30's lines). No other
    object emits the old spelling, so no pk on leftovers is owed. apply_table --dry in the sandbox: replace 1, misses 0, multi-target 21 = 21.
  - Hash-keyed lists: none name the three rows; SELF_SYMBOLS.tsv has three replacement lines. T3: no line names any unit row.
  - Catalog: CATALOG_FIELDS.tsv (0x00443820 Module `_global` -> CCountedPointer<NPlayerGui::CDrawPerceivers>) and CATALOG.tsv
    (`_global::DeleteObject_00443820` -> `...::DeleteData`). 0x00443500 / 0x00444670 already carry their labels. Every new name is in Ego_r
    + FableWin; no descriptive line.
  - orig/ = HEAD (rows and tests), head/payload.json = the HEAD recheck payload (checked equal to orig/).
- Tracker dry run (expectation first: tracker/EXPECT_F1.txt; A = tree, B = overlay via tracker/mkovl515.py, catalog lines first): exactly
  the 3 expected moves to agree_pdb (0x00443500 split_fixable, 0x00443820 split_unknown, 0x00444670 split_fixable); no other rec changed;
  0 new splits; agree_pdb 31,953 -> 31,956 (tracker/compare/trkcmp_F1.txt).
- **F1 is ready to land** (3 rows, 3 units, 0 held).

- Gained-symbol check redone against the base rec dump (`self_leaf`, not a 4000-character Leaf scan): the landed selves among the names the
  three new objects gain are exactly 0x00441800, 0x00441C20, 0x00442960 and 0x00442D30, all four in the definer link. 0x00440C40 (where pk
  places the gained ~vector<CEnginePrimitiveHandle> copy) has the stand-in self ?Destroy@Vec@@QAEXXZ, so it is not a definer of a gained name.

## HEAD moved (coordinator: HP22 landed) -- F1 recomputed
- F1's orig/ rows and tests still equal HEAD (cmp). Sandbox and base tracker rebuilt (tools/base512.sh): agree_pdb 31,958.
- vland and strict (r449d) HEAD and new recomputed for F1 (work/job_F1r.sh): every verdict and warning line identical to the pre-HP22 run
  (work/old/preHP22/). None of HP22's changed rows (0x00443140, 0x00443BB0, 0x00444D70, 0x00646567, 0x00441CB0, 0x00442DA0) is in F1's census.
- apply_table --dry on the fresh table: replace 1, misses 0, 21 = 21. Tracker dry run on the new tree (tracker/compare/trkcmp_F1b.txt):
  the same 3 moves to agree_pdb, no other rec, 0 new splits; agree_pdb 31,958 -> 31,961.

## Item 2: 0x008C74F0's GetTrollBattle copy -- NOT EQ after two spellings (stop rule); 0x008C74F0 / 0x008C7D30 stay held
- HEAD census (no locks; work/tc_cen2): 0x008C74F0's object defines ?GetTrollBattle@CDefLookup@@QBE_NPAU?$DefPointer@VCTrollBattleDef@@@@@Z
  strongly and binds the stand-in manager call ?GetPDefFromGlobalIndex@DefinitionManagerAPI@@QAE?AU?$DefPointer@VCTrollBattleDef@@@@J@Z
  (0x009ADA10); 0x008C7D30's object (it #includes the owner) defines the same. 0x008C78F0's landed row (shared engine/CDefPointer.h) is the
  182 B shape. Locks NF516 on 0x008C74F0 / 0x008C7D30 were taken (after the HEAD tests prechecked: work/pre_G1_tests.log) for the two
  spelling compiles, and released.
- The difference (retail 0x008C78F0, 182 B, v the owner's copy, HEAD 157 B), by instruction class, no bytes:
  - The prologue, the CCharString / slot-14 GetPSubDefInfo lookup, the null-info early return and the *out Assign block are the same shape.
  - First difference, right after the manager call: retail copies the returned temporary into a register local (a load through the
    returned pointer, a null test, an `inc [reg+4]` addref), then destroys the temporary from its stack slot (reload, null test, a
    register-decrement release, the virtual Delete, and a zero store to the slot inside the non-null branch), and only then assigns *out
    from the register local; the local's release at the end is the in-place `dec [reg+4] ; jne` form. The owner's copy has no separate
    local: VC7.1 constructs `def` in the return slot (copy elided), assigns *out from the stack slot and releases that slot once, with the
    register-decrement form and no zero store. So HEAD lacks the addref copy block, the temporary's release block and the zero store,
    and its last release has the other form.
- Spelling 1 (batches/G1_hold/spellings/s1_008c74f0.cpp): an explicit inner-block temporary, a manual addref copy into a default-constructed
  local and a copy-only FABLE_FORCEINLINE `ReleaseToNull()` (release + zero) helper. Result 210 B: the Assign block and the final in-place
  release now match retail, but the copy reads the temporary's slot instead of the returned pointer, VC7.1 merges the copy's null test with
  the release's (a null temporary skips both), and the temporary's own destructor still runs at the block end (a second release block,
  not folded although the slot is zero on both paths); the early-return `je` grows to the near form.
- Spelling 2 (s2_008c74f0.cpp): the local model's ~DefPointer nulls Object (engine/CDefPointer.h's Release form) and the local is
  direct-initialised from the call result cast to `const DefPointer&` to force a copy. Result 157 B, the HEAD shape: VC7.1 still elides
  the copy through the cast, and drops the zero store as dead. The nulling destructor is leaf-safe: FinishAction's disassembly with
  relocations (filename lines stripped) is identical in HEAD, spelling 1 and spelling 2; only the two NOADDR pick-any ??1?$DefPointer copies
  grow (8 -> 12 instructions, the zero store). (An earlier md5 that said FinishAction changed included the object filename: wrong.)
- Stop rule reached: no third spelling. The route that reproduces retail is 0x008C78F0's own source shape, a converting copy from a
  manager result of a DIFFERENT pointer type (CDefPointer<CDefClassBase> -> CDefPointer<const ...>); in this TU that means the manager's
  stand-in return type changes (a new stand-in spelling at 0x009ADA10, R499-3b / R503-1) or the copy moves onto engine/CDefPointer.h,
  which this renamed TU cannot take as is (RHP17-2). Both are header-lane / port work: RULINGS_NEEDED R516-1, HOLDS line (HOLDS.tsv).
- Consequences: 0x008C74F0 is not landed; the three table lines witnessed by 0x008C74F0 (OnAnimationLoaded UAE -> 0x00859EF0,
  GetActionStartRunningTimeSeconds UBE -> 0x006923A0, InitialiseActionMovement UAE -> 0x00856240) stay; 0x006923A0 stays split_fixable.
  NF515's E3_hold letter edit is unchanged and still the edit to land with the copy fix.

## Item 3a: the ClearEffects duplicate -- batch H1 (0x00644644, 1 row, 1 unit): READY (tracker run below)
- Reading both HEAD objects (work/tc_cen1, tools/strongdefs505.py, llvm-nm): 0x00644644 defines ?ClearEffects@CDrawHealth@NPlayerGui@@QAEXXZ
  STRONGLY (its only strong definition, over a truncated local CDrawHealth model: sizeof 0x34, Effects only); 0x00647AB4 (Draw) emits it as a
  PICK-ANY COMDAT from engine/NPlayerGui_CDrawHealth.h's in-class body (FABLE_RETAIL_CDRAWHEALTH_ORIGINAL_EFFECTS_PASS28); its only strong
  definition is Draw. pk_all `--leaf` on 0x00647AB4 (its `# leaf` = Draw; --addrs ClearEffects -> 0x00644644; evidence/i3/pk_ce/): the copy
  is EQ 8 v 8 at 0x00644644 and not leaf-referenced (its one relocation is .debug$F). The census objects that name the symbol: definers
  0x00644644 / 0x00647AB4 only; binders 0x00438230 (table line 27151), 0x0043E420, 0x00439070.
- Which address is retail's ClearEffects: 0x00644644 (`add ecx,28h ; jmp 0x006445BA`; Ego_r + FableWin; three rel32 callers 0x00437A30,
  0x00438230, 0x00439070; none from Draw 0x00647AB4: evidence/i3/REFS_CE.txt). label_trust: the (module, name) pair is unique. So neither
  spelling is wrong; the defect is the strong copy beside the header's inline body. (label_trust.Manifest.trust_reason: '' = trusted for
  0x00644644 (NPlayerGui::CDrawHealth, ClearEffects) and 0x00647AB4; evidence/i3/LABEL_TRUST.txt.) Route (in lane, no header edit): 0x00644644 becomes a
  pick-any self on the header's body (R495-1, RHP1-1 scaffolding, strict leaf). 0x00647AB4 is not touched.
- Row (lock NF516; HEAD test prechecked first: work/pre_H1_tests.log; orig / new clang PASS: work/pre_H1.log): 0x00441800's preamble +
  CDRAWBASE_CLEAREFFECTS + ORIGINAL_EFFECTS_PASS28, the shared header, and an anonymous-namespace free function `UseClearEffects` (Fidelity:
  scaffolding) compiled under `#pragma inline_depth(0)` that calls the member, so the object emits it pick-any. (A first form with a
  scaffolding class drew a name_gate LOCAL_CLASS line, work/old/H1a/; the free function draws none.) Test unchanged (self-contained stub).
- Gates (tools/chain511.sh H1 + work/job_H1.sh / job_H1sl.sh; batches/H1/evidence):
  - vland HEAD = new: RELOCATION_MATCH PASS both sides; the HEAD SHARED_HEADER_AVAILABLE CDrawHealth warning goes.
  - Strict (r449d, fresh, post-HP22): HEADER_POLICY -> PASS (0x00644644 was one of the two NPlayerGui rows R449D_LIVE flipped).
  - Strict leaf (LANDVERIFY_STRICT_LEAF=1, RHP1-1): RELOCATION_MATCH PASS on both sides (evidence/strictleaf_H1{h,n}.log).
  - objgate NOT_EQ only by the gained TU-local scaffolding COMDAT ?UseClearEffects@?A0x<hash>@@YAXAAVCDrawHealth@NPlayerGui@@@Z (and the
    leaf's selection, strong -> pick-any), the accepted nf86 / nf88 / RHP1-1 form. pk_all `--leaf` on the new object: 0 NEQ (the helper is
    a strong NOADDR TU-local, not leaf-referenced).
  - Leaf raw-equal 1 / 1. Layout (lay515): CDrawHealth 52 -> 108 (the HEAD model was the truncated stand-in, the new one the 0x6C PDB-sized
    header class), common named field Effects +0x28 = +0x28, 0 moved (R515-2's shape). name_gate 1 -> 0 fails (NO_WORSE: the
    SHARED_HEADER_AVAILABLE line goes). newname491: the one "conflict" is 0x00647AB4's pick-any EQ copy (RHP1-3), 0 includers.
    Callees (rgate507) differential + absolute PASS, ??_7 / ??_G definers PASS with the control flagging; the only pair (CDrawBase::ClearEffects
    -> 0x006445BA) is a sidecar of the existing line (witness 0x00646580): no table change.
  - Definer link (stated first: evidence/deflink_expect_stated.txt). The first run (5 objects, evidence/link_H1_*_5obj.txt) also took
    0x0043E420 and showed an extra ?ClearGui@CPlayerGui@@QAEXXZ duplicate on both sides: 0x0043E420's source carries 0x00438230's ClearGui
    TU text (its own TU line), so it is the same TU twice, a one-object-per-TU artifact. Rerun without it (stated first, 4 objects:
    0x00644644 + 0x00647AB4 + binders 0x00438230 / 0x00439070): ClearEffects duplicate HEAD 1 -> new 0, plant (a copy of the HEAD
    0x00644644 object, strongdefs 1) +1 on the name, as stated; no new unresolved name (evidence/link_H1_{def,plant}.txt). F516-2 records
    the 0x0043E420 form.
- Self unchanged: RESULTS.tsv old = new; no SELF_SYMBOLS line; no catalog change (already NPlayerGui::CDrawHealth::ClearEffects).
- Closes: research HOLDS line 83 (HOLDS_CLOSE.tsv), DEBT_BY_CLASS line 424 closed and lines 423 / 400 narrowed (DEBT.tsv).

## Item 3b: 0x00856240's self -- batch I1 (1 row, 1 unit)
- Identity (evidence/i3/SLOT61_00856240.txt): 0x00856240 is slot 61 of all 303 vftables that hold it (CCombatActionBase's own 0x01259E44 and
  302 derived), every class CCombatActionBase or derived from it (rtti_bases); CCreatureActionBase's own slot 61 is 0x00692C80 (its landed
  MAE). label_trust: (CCombatActionBase, InitialiseActionMovement) occurs at this one address. PDB ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ
  in Ego_r and FableWin. Retail body: one `ret`.
- Census (no locks; work/tc_cen3): the 20 text namers of InitialiseActionMovement / the stand-in (tools/namers514.py), 1 MATCH + 19
  RELOCATION_MATCH. Old stand-in ?CCombatActionBase_InitialiseActionMovement@@YIXXZ: defined by 0x00856240 only, bound by no object (the
  test defines its own copy: a self-contained flat test). New name MAE: defined by no object; bound UND by 0x00906380 / 0x00908A20 /
  0x00908B50 (NF515 E3). Among the 20 text namers the UAE spelling is bound only by the held 0x008C74F0 (rows that reach the member
  only through a CCombatActionBase.h branch and emit a vftable were not compiled: the R495-2 blind spot; they can only bind, not define). R512-1 recall: rebuild/include declares the member only (no
  inline body, no macro calling it); the one reloc_bindings witness of either spelling (0x008C74F0, line 38779) is in the list.
- Row (lock NF516; HEAD test and orig / new rows prechecked first: work/pre_I1_tests.log, work/pre_I1.log): engine/CCombatActionBase.h's base
  branch with 0x00692870's CCreatureActionBase prerequisites (FULL_MEMBERS: the 0xa8 static assert needs them) and the landed declaration
  opt-in FABLE_RETAIL_JACKDRAGON_NATIVE_ACTION_SLOTS_PASS27 (it declares InitialiseActionMovement protected virtual); body `{}`. No ctor or
  dtor is defined, so no ??_7 (llvm-nm: the object defines the one symbol). Test unchanged (a self-contained copy of the old free function).
- Gates (tools/chain511.sh I1; batches/I1/evidence): vland MATCH PASS both sides; strict PASS both sides; objgate ALL_EQ under the rename;
  leaf raw-equal; pk_all `--leaf` 0 copies; name_gate 1 -> 0 (NO_WORSE); newname491 0 conflicts, 0 includers; callees: no pairs (a `ret`);
  ??_7 / ??_G definers PASS with the control flagging. Layout: HEAD has no class (a free function); the new class is the shared header's, so no
  local model and no field moves.
- Definer link (stated first: evidence/deflink_expect_stated.txt): 0x00856240 + binders 0x00906380 / 0x00908A20 / 0x00908B50 / 0x008C74F0:
  0 -> 0 duplicates; the MAE name NOW_RESOLVED (the three E3 vftable binders); the stand-in RESOLVED_TO_GONE; the UAE name stays
  unresolved on both sides (0x008C74F0, held); plant (a copy of the new object, strongdefs 1) +1, as stated.
- Table: no TABLE_CHANGES. HAND_TABLE_CHANGES.tsv (R495-2, R515's vftable form): add ?InitialiseActionMovement@CCombatActionBase@@MAEXXZ
  -> 0x00856240, witness 0x00908A20 (its ??_7CCreatureAction_InterruptableMidAttack@@6B@ binds it at +0xF4 = slot 61; retail vftable
  0x01262EDC slot 61 = 0x00856240); apply_table --dry: add 1, misses 0, 21 = 21. Line 38779 (UAE, witness 0x008C74F0) stays: the held row
  still binds it, so I1 is a narrowing (F516-1).
- T3: nf324 line 2524 names 0x00856240 in column 2; its reason is the self row's form (the earlier attempt's precheck failed on
  CDefPointer.h's #error), which I1 answers: release tag nf324 for the run, close into batches/I1/T3_CLOSED.tsv (T3_PULL.tsv).
- SELF_SYMBOLS.tsv: one replacement line. Catalog already reads CCombatActionBase::InitialiseActionMovement (no change).
- Staleness (all three batches): lint499 OK (F1 accept 3 / table 1, H1 accept 1 / table 0, I1 accept 1 / table 1); origcheck506 0 stale;
  a fresh recheck.py payload equals head/payload.json in F1, H1 and I1 (parsed JSON), after HP22's landing.
- Tracker dry runs (expectation first: tracker/EXPECT_H1I1.txt; post-HP22 tree, A = tree, B = overlay; full rec dumps compared):
  - H1: 0 recs changed (as stated). I1: exactly 0x00856240 rtti_identified -> split_fixable, its two spellings now the PDB MAE (self + the
    0x00908A20 hand line) || the held 0x008C74F0's UAE (it was stand-in self || UAE: still 2 spellings, so no new split by spelling count; a
    narrowing, as stated). F1 + H1 + I1 together (tracker/compare/trkcmp_ALL.txt): exactly 0x00443500 / 0x00443820 / 0x00444670 -> agree_pdb
    and 0x00856240 -> split_fixable; no other rec; agree_pdb 31,958 -> 31,961.

## Hand-back status
- F1 (3 rows: 0x00443500, 0x00443820, 0x00444670): ready (R514-1 form; +3 agree_pdb).
- H1 (1 row: 0x00644644): ready (pick-any self on the shared header, RHP1-1; closes HOLDS line 83 and DEBT line 424, narrows 423 / 400).
- I1 (1 row: 0x00856240): ready as a narrowing (rtti_identified -> split_fixable), with one HAND_TABLE_CHANGES add and the nf324 T3 close.
- Held: 0x008C74F0 / 0x008C7D30 (item 2: the GetTrollBattle copy is still NEQ after two spellings; HOLDS.tsv, RULINGS_NEEDED R516-1,
  batches/G1_hold). Its three table lines and NF515's E3_hold letters wait with it.
- HP22 staleness of the census objects: work/tc_cen1 (93 rows) and work/tc_cen3 (20 rows) payload sources and tests equal HEAD after
  HP22; the only rebuild/include file newer than tc_cen1 is HP22's new engine/NPlayerGui_CDraw2DText.h, which no existing header and no
  census row includes. So the F1 / H1 pk verdicts and definer links stand without a recompile.
- Locks: all released at hand-back (LOCKS.txt).
- work/ shrunk with clean.py (tracker A/B runs and overlays removed; trk_F1b_B, trk_base0, sandboxes and census / batch objects kept).
