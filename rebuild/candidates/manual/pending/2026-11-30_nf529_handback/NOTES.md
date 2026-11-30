# NF529 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF529 (A below). Lock owner NF529.
Tools: NF528's tools/, hptools/, tracker/, hp18tools/ copied (agentNF528 -> agentNF529, NF528 -> NF529). Changed: tools/job_bat.sh reads
work/trk/$BASE (default base1, my own HEAD tracker) instead of NF528's base2; tools/job_link.sh writes the link .dll/.map/.rsp/.log into
work/<b>/link (only the .txt summaries go to evidence/link). New: tools/gen529.py (item 2 rows from NF525 PORT_SCREEN, macro set from
MACROS.tsv seeded from the decl_evidence guard, harness from HARNESS.tsv, default `copy` = NF526-1 / NF528-2), tools/screen529.py (compile
screen with #error-prerequisite and harness fallback rounds), tools/mkmac529.py (landed includers' macro sets per header), tools/job_scr.sh.
work/addrs.tsv: symbol -> target from my base1 rec (self, self_leaf, names).

## HEAD
Brief tree, then the coordinator's "HEAD moved to 6816a71fea" (HP31: six headers, 11 rows) arrived during item 1 probing, before any
orig/ copy or tracker run: every orig/ and the base tracker work/trk/base1 (REPO_STABLE) are taken on 6816a71fea.

## Item 1 (the carried rows): 4 ported into batch I1, 10 held (HOLDS.tsv; not carried a third time)
- 0x00B1DB00: header declarations needed (CPSCDecalRenderer.h Update override, CParticleSystem::DeleteDecal, NParticleEngine::GetTickRate): F529-1.
- 0x0052E2F0 NUISystem::CObserver: probed on engine/NUISystem_CComponent.h (COBSERVER_DESTRUCTOR, `p->CObserver::~CObserver()`). Inline tree
  dtor: leaf 97 v 39 bytes. With FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE: source_a=yes, but the callee ??1?$_Rb_tree<EEvent> is EQ at
  0x0052E1E0 and already bound to 0x0052E050 (two identical retail copies): two-target (R525-2). RULINGS_NEEDED NF529-1.
- 0x0053FC30 / 0x0055C8D0 / 0x00ABECF0: retail ??_G inlines a user destructor that the header declares without a body (Ego_r has the
  out-of-line ??1): F529-2. 0x00739EE0: header declares ~CModeBase out of line though no PDB has it: F529-3.
- 0x0079BDF0 / 0x007A50F0: CTC-derived, no harness (P7); CTCSummonSpell.h also lacks the members after Minion (F529-5).
- 0x0069B790 / 0x008571A0: see below.
- Coordinator row 0x00730C00 (?Open@CTCDoor@@IAEX_N@Z): the body calls PlaySoundW, which CTCDoor.h does not declare: F529-4. Not locked.
- HEAD moved to 5711ecd51c (NF528 16 rows landed) during the item 2 screen: I1 orig/ re-checked equal (cmp); base1 (6816a71fea) is stale for the gated compare: base2 to be taken on 5711ecd51c after the screen (no tracker beside a compile).

## Batch I1 (4 rows, each its own unit; HEAD 5711ecd51c, base2 agree_pdb 32,108): GATED, ready
- Rows: 0x0056E3E0 NCameraModes::CSnapToPoint, 0x0069DF50 NCameraModes::CFixedDolly, 0x007650D0 NShape::CTrack (R524-3, NF522 0x00BDE860
  form) and 0x009EA230 CGenericVar (port onto engine/CGenericVar.h, copy-ctor harness). Locks: these four (LOCKS.txt).
- R524-3 conditions: (1) RTTI rtti_bases: CSnapToPoint / CFixedDolly : NCameraModes::CCameraPointModeBase : CBase; CTrack : NShape::CShape. No
  engine header models CCameraPointModeBase (none) or NShape::CShape (NShape.h has only the free functions), so not port-onto-header. Base slot 0
  is a virtual dtor: FableWin ??1CCameraPointModeBase@NCameraModes@@MAE@XZ + ??_G/??_E MAEPAXI, RTTI 0x0124DDDC slot 0 = 0x0056E2F0 (its
  ??_G); FableWin ??1CShape@NShape@@UAE@XZ + ??_GCShape, RTTI 0x0126A208 slot 0 = 0x00764FC0 (??_GCShape, landed agree_pdb). (2) slot reader
  (witness501s slots_obj cn_I1; evidence/slots/xr_n): ??_7CSnapToPoint@NCameraModes@@6B@#0 = ??_ECSnapToPoint@NCameraModes@@UAEPAXI@Z (self_target),
  ??_7CFixedDolly@NCameraModes@@6B@#0 = ??_ECFixedDolly@NCameraModes@@UAEPAXI@Z (xr json; unresolved in derive only because the table still
  spells the old ??_7 until TABLE_CHANGES), ??_7CTrack@NShape@@6B@#0 = ??_ECTrack@NShape@@UAEPAXI@Z (self_target). (3) no other table line of
  the rows reads NOT_REPRODUCED except the ones this unit replaces (table_rederive.txt; all old spellings emitted by no other landed object).
- vland strict HEAD v new (root_head both): 4/4 RELOCATION_MATCH PASS, behaviour PASS (HEAD tests self-contained, unchanged; no tests/ dir);
  HEAD 0x009EA230 HEADER_POLICY (SHARED_HEADER_AVAILABLE) -> PASS; the namespace rows RELOC_NAME + STANDIN_LEAF -> STANDIN_LEAF only (catalog
  label; CATALOG.tsv / relabel.tsv clear it).
- objcmp: leaf raw-equal 36/36 x3, 39/39. .drectve equal 4/4. pk_all --leaf --addrs (my base2 addrs): every gained copy leaf=n reach=n:
  NOADDR base ctors / base ??_G MAE, ??_GCShape@NShape NEQ to 0x00764FC0 (leafref n reach n: R524-1), ??0CGenericVar copy ctor NOADDR.
- Definer link (EXPECT_link.txt stated first; X = HEAD objects of 0x0056E2D0 0x0056E2F0 0x00764F70 0x00764FC0 0x00761BD0 0x009EA150, no batch
  row): unit added 0 (HEAD's own dup ??0CGenericVar 0x009EA230 v 0x009EA150 is GONE with the copy harness; the ?MakeOne@@YAPAXXZ triple among
  the three namespace rows is HEAD's, unchanged); control exactly +1, the planted harness. As stated. (The first form, `delete new CGenericVar`,
  would have kept the 0x009EA150 duplicate: switched to the copy form before gating.)
- Table (evidence/table_rederive.txt, grade_src h_I1 v g_I1): TABLE_CHANGES replace 3 + delete 2 (the new ??_7 spellings of CSnapToPoint and
  CTrack are already bound by 0x0056E330 / 0x00761F40); apply_table --dry at 5711ecd51c: {'replace': 3, 'delete': 2}, misses 0, multi 21 = 21.
  HAND: none. Slot pairs: 7 other-spelling pairs NOT added (evidence/slots/NOT_ADDED.tsv; RULINGS_NEEDED NF529-2).
- Census (evidence/census.txt): text + object (0x0069E6E0, 0x0087B6F0 compiled): no other landed object emits any old spelling.
- Tracker (EXPECT_trk.txt first): base2 v u_I1, both REPO_STABLE: 0 NEW_SPLIT; agree_pdb 32,108 -> 32,115 (+7). Moves as EXPECTED_MOVES.tsv.
  Stated v measured: the three rows, 0x0056E2D0 and 0x00764F70 as stated; the data targets went further than stated: 0x0124DE5C and 0x0126A288
  were split_fixable (2 spellings: the namespaced line of 0x0056E330 / 0x00761F40 plus this row's old one) and close; 0x0125C48C agree_std ->
  agree_pdb. 0x009EA230 unchanged.
- name_gate: HEAD FAIL 5/4/5/3 -> new FAIL 2/3/2, PASS (the remaining: LOCAL_CLASS of the two row-local classes, no header exists; 0x0069DF50's
  ??_7 line reads against the HEAD table until the replace). Not worse.
- Layout (R484-1): the namespace models are 4 bytes (vfptr only) both sides, one slot; CGenericVar: HEAD's row-local model was 12 bytes (vptr,
  Type, CCharString), the header class is 28 (Type +4, ValString +8 .. ValFloat +0x18; 0x009EA150's landed model is the same 0x1C). The ??_G
  touches only +0 and +8: leaf raw-equal is the byte proof. No clang tool run (as NF526 / NF528).
- T3: nf285 (0x0056E2D0) is answered by the unit (T3_PULL close). No other T3 / HEADER_QUEUE / hash-keyed line names the rows.

## Item 1 continued: 0x008571A0 -> batch I2 (1 row): GATED, ready
- Port onto engine/CCombatActionBase.h (MELEE branch; SCREAMER_VTABLE_PASS27 declares `virtual long GetAnimationTransitionInTime() const;`),
  macro set of the landed 0x00859EF0 minus its body-only opt-ins, + engine/CThingSearchTools.h (the one fix after the first probe:
  PEEKTHINGSEARCHTOOLS needs it). Self ?..@@QAEHXZ -> ?GetAnimationTransitionInTime@CCombatActionBase@@UBEJXZ (Ego_r + FableWin).
- vland HEAD HEADER_POLICY -> RELOCATION_MATCH PASS (behaviour PASS, HEAD test unchanged); leaf raw-equal 21/21; .drectve equal (the
  GetComponent /alternatename is in both); callee spelling equal to HEAD's; gained only the pick-any ??C?$CCountedPointer<CAnimationEntry>
  (NOADDR, leaf n reach n); link unit +0, control +1 as stated; table: nothing to change; name_gate FAIL(5) -> PASS.
- Tracker: rtti_identified -> agree_pdb, 0 NEW_SPLIT. T3 nf306 (0x005E0280, names this binder): pull / restore (T3_PULL.tsv).
- 0x0069B790: held (header declarations, F529-6).

## Item 2: batch B1 (15 rows, each its own unit): GATED, ready. Yield in ITEM2_YIELD.tsv (93 lines: 15 ported, 70 not ported, 8 not probed)
- Pool: PORT_SCREEN candidate + ??_E/??_G slot + OPEN = 93 (none in NF528's screens, T3, HEADER_QUEUE, locks; no CTC-derived class by
  rtti_bases). Set aside 8 with reasons (W3 thunk, wrong-target pair_self 0x009EA210 / 0x00A662A0, MAE, stand-in / rtti_conflict pair_selfs).
- Screen (tools/screen529.py): round 1 on guard-only macros (10 rows, 0047200d timed out on the flat branch; guard parser bug for
  `| #else` fixed), round 2 (83 rows) on the smallest landed includer's macro set (tools/mkmac529.py; the row's own HEAD source first),
  harness copy -> new -> dtor fallback, CCT 150, 3 rounds. 31 + 2 define the ??_G leaf; 27 pk source_a=yes.
- Gates on 28: vland 26 RELOCATION_MATCH PASS, 0x004EBE96 DIFFER(28v38) (pk false pass: held), 0x00459AA2 / 0x004664FF LINK_FAIL on HEAD tests
  that call the stand-in by name -> edited tests (batches/B1/tests/, fastcall alias via /alternatename to the ??_G, stubs) -> PASS.
- Definer link (EXPECT stated): 12 new duplicates in 9 rows -> held (the harness's implicit copy ctor or default ctor is a landed STRONG self:
  0x0053CFA6 0x009F0040 0x006A08B0 0x00B8B600 0x00B37410 0x00A85E20 0x00BB1DF0 0x0041C9C0 0x00826420). Rerun not needed: the remaining 15
  objects added none (the duplicates are pairwise with those 9 objects only). control +1, the planted 0x004371F0 harness.
- Folded addresses (NF520): 3 held (0x00AA7440, 0x00B38870, 0x00BA92B0; RULINGS_NEEDED NF529-3).
- 15 rows: leaf raw-equal, .drectve equal, pk 0 leaf/reach-referenced NEQ / NOADDR (ADDR_CONFLICT pick-any copies leaf n reach n: R524-1),
  strict not worse (HEADER_POLICY -> PASS on 12; STANDIN_LEAF cleared by CATALOG.tsv), name_gate PASS 15/15.
- Table: TABLE {'replace': 1, 'add': 38} (1 callee replace 0x00900B65, 8 callee adds whose target self is that PDB spelling, 29 slot adds of
  class-specific slots whose target self is that spelling), HAND {'add': 15} (??_E<T> slot 0 of each emitter's HEAD ??_7); 59 other-spelling /
  purecall / no-self slot pairs NOT added (evidence/slots_NOT_ADDED.tsv; NF530's lane). apply_table --dry: misses 0, multi 21 = 21.
- Census: no old self spelling has a table / descriptive line or another emitter (evidence/census.txt).
- Tracker (EXPECT stated): 15 rtti_identified -> agree_pdb, 0x008FE094 narrowing; 0 NEW_SPLIT; +15.
- Stop rule: B1 probed 28 rows into one batch and ported 15 (not fewer than 15); the pool is exhausted, so no further batch exists.

## HEAD moves (again)
- After 5711ecd51c the tree moved once more (tracker stamp 7bad867a -> acb3abef; hash not announced). orig/ of all 20 rows re-checked equal;
  base3 taken; I1 / B1 / I2 re-run v base3: identical moves (+7 / +15 / +1); combined run of all 20 units: +23, 0 NEW_SPLIT
  (evidence/trkdiff_all.*). apply_table --dry re-run on the moved table: unchanged.
- Coordinator: HEAD 2195e15792 (NF530 5 rows). Its oracle stamp equals base3's (acb3abef): base3 and every re-run are on 2195e15792. orig/ of all 20 rows re-checked equal; apply_table --dry unchanged (misses 0, multi 21 = 21). NF531 LOCKS.txt: none of my rows.
