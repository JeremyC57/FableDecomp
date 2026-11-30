# NF532 notes (2026-11-30)

Folder: /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF532 (A below). Lock owner NF532.
Tools: NF531's tools/, hptools/, tracker/, hp18tools/ copied (agentNF531 -> agentNF532, W501_OWNER NF531 -> NF532; screen531 lock owner,
gen531m / fin531 stamps -> NF532).
New: tools/job_cen1.sh (object census), tools/screen532_i3.py (item 3 screen), tools/foldcmp532.py (fold proof compare), tools/mkspec532.py
(tracker spec), tools/job_trk532.sh (name_gate + tracker), tools/screen532.py (item 4 screen, klass < "CF"), tools/gen532c.py (ctor family
generator), tools/mac532.py (mac531 + donor includes), tools/job_scr532.sh (compile screen). tools/job_link.sh takes extra X definers (env XTRA).

## HEAD
Base tracker work/trk/base1 (REPO_STABLE, agree_pdb 32,134) taken just after NF529's landing wrote the tree (12:01:45); the coordinator's
"HEAD moved: 02f0f67a16 (NF529 19 rows, agree_pdb 32,134)" matches it. The ref file later read 4dcead7a1b (12:08); no rebuild/src, include,
tests or oracle file is newer than base1 (checked at 12:19 and at hand-back).

## Item 1 -> batch I1 (8 rows): GATED, ready
- 0x00764F70 ~CShape on engine/NShape_CClosedShapeBase.h, self QAE -> FableWin ??1CShape@NShape@@UAE@XZ. Run 1 defined it out of line
  (strong, COMDAT select 1): definer link +1 against the landed pick-any copies of the same symbol in 0x00765080 / 0x00765370 (row-local
  CShape with FABLE_FORCEINLINE virtual ~CShape). Retail has three copies of ~CShape and Ego_r no out-of-line ??1: inline in retail. Run 2 (the
  graded one) defines it `inline` + a qualified call in an anonymous-namespace helper: select 2 like HEAD, link 0. FOLLOWUPS F532-9 (header
  body), RULINGS_NEEDED NF532-1.
- 0x007650D0 NShape::CTrack ??_G: base from the header, only CTrack local with the retail vftable 0x0126A288 overrides (slots 1 / 3 / 4: GetType,
  EditorDrawPreparePrimitivesForRendering, IsPosInShape; 2 / 5 inherited, the base's bodies 0x00761C00 / 0x00764F60), ctor declared inline
  over the header's CShape(CTCShapeManager&, const vector&) and an anonymous-namespace `new` harness. Unit 00764f70 (its callee is that row's
  new self). HEADER_QUEUE line 50 ("NShape::CTrack model on NShape_CClosedShapeBase.h ... with NF532") is answered: the lander closes it.
- 0x0056E2F0: protected destructor in the row-local model (rename, R522-7); census: no landed object emits the UAE ??_G / ??_E / ??1.
- CGenericVar Init x5 on engine/CGenericVar.h (PASS27 + PROCESS_COMMAND_LINE_PASS29). Pairing proven from the bodies (offset stored, the
  header member at that offset, the Type tag): 0x009EA210 +8 ValString / 5 = CCharString; 0x009EA1F0 byte +0x14 ValBool / 4 = bool;
  0x009EA1D0 +0x10 ValULONG / 2 = unsigned long (K); 0x009EA1B0 +0xC ValSLONG / 1 = long (J); 0x009EA190 +0x18 ValFloat / 3 = float.
  The slot reader's order (NF529 I1, slots 1-5 CCharString, bool, K, J, M) agrees with every body: the header's reversed declaration order is right.
- Gates: vland HEAD v new (root_head): 00764f70 / 007650d0 RELOCATION_MATCH PASS both; 0056e2f0 HEADER_POLICY both (CIntelligentPointer shared
  header available, HEAD's; not worse); 009ea210 HEADER_POLICY -> RELOCATION_MATCH PASS; the four stand-in Inits MATCH PASS both. Leaf
  raw-equal 8/8 (objcmp's head pick is a prefix mismatch for 00764f70 / 0056e2f0; tools/foldcmp532.py on the exact HEAD v new leaf: equal
  bytes and relocations, evidence/objcmp + work). .drectve equal 8/8. pk --leaf --addrs: 0 leaf- / reach-referenced NEQ; gained pick-any:
  ??_GCShape@NShape@@UAEPAXI@Z EQ at 0x00764FC0, ~vector<C3DVector> EQ at 0x004DCFBB, ??0CTrack@NShape@@QAE@AAV...vector NEQ at 0x00761F40
  (leaf n reach n, R524-1), the rest NOADDR leaf n reach n.
- Definer link (EXPECT stated first): unit 0 new (HEAD's ?MakeOne@@YAPAXXZ 007650d0 v 0056e3e0 duplicate is gone); control exactly +1, the
  planted strong ?Init@CGenericVar@@UAEXAB_N@Z.
- Table: TABLE replace 1 (??1CBase_00764f70 -> ??1CShape@NShape@@UAE@XZ), delete 1 (??_7CTrack@@6B@), add 3 (CTrack slots 1 / 3 / 4, witness
  007650d0); HAND add 6 (the NF529-2 pairs: ??_E CCameraPointModeBase MAE witness 0056e3e0, five Init slots witness 009ea230; = the
  coordinator's post_I1 SLOT_TABLE_CHANGES_1 lines). apply_table --dry: misses 0, multi 21 = 21.
- name_gate: 00764f70 FAIL(3) -> PASS; 007650d0 FAIL(5) -> FAIL(1) (LOCAL_CLASS CTrack: no header defines it); 0056e2f0 FAIL(4) -> FAIL(4)
  like for like; Inits FAIL(2-3) -> PASS.
- Layout (R484-1, tools/layout523.py): 0056e2f0 SAME; 00764f70 DIFF on names / types only (same sizeof 32, same offsets: the header's members
  v the row-local pods, as NF530-5); CGenericVar 12 -> 28 (the row-local model was a partial view, the header class is the real 0x1C one,
  as the landed 0x009EA150 / 0x009EA230); 007650d0 / stand-in Inits NO_DUMP on HEAD (no class of that name in the HEAD source). Leaf
  raw-equal is the byte proof.
- Tracker (EXPECT stated first, evidence/tracker_EXPECT.txt): base1 v u_I1, both REPO_STABLE: 0 NEW_SPLIT, agree_pdb 32,134 -> 32,143 (+9):
  0x00764F70 split_unknown -> agree_pdb, 0x0126A288 split_fixable -> agree_pdb, 0x007650D0 / 0x0056E2F0 agree_std -> agree_pdb, the five Inits
  rtti_identified -> agree_pdb. As stated.
- Operations slip: one command named /dev/null as a cp target (`cp .../oracle.tsv /dev/null`); it failed (not a directory) and changed nothing.

## Item 2 (P3 five-pair sample): 0 of 5 equal -> P3 stopped (stop rule)
- evidence/fold/SAMPLE.tsv, fold_*.txt. The three NF529-3 pairs: the header-declared derived destructor compiles to 11 bytes (its own vftable,
  then a jump to the base destructor) v the base body (1021 / 92 / 1307 bytes): not equal. A probe (evidence/fold/probe_implicit.cpp) shows
  an implicit derived destructor gives retail's 30-byte ??_G calling the base destructor directly: the derived headers wrongly declare the
  destructor (FOLLOWUPS F532-11). The two G2 pairs with t3 empty (0x00865E20, 0x0087E840; also 0x008C3F00, 0x008C9FC0) are not folds: the
  Die name has its own retail address 0x008ED830 and every class's FinishAction has its own Ego_r address; they need a self respell
  (F532-10). FOLD_LINES.tsv is header-only.

## Item 3 (post-landing other-spelling slot pairs): the I1 six land with batch I1 (HAND); the B1 28 give no respell without a header edit
- tools/screen532_i3.py -> work/screen_i3.tsv. FOLLOWUPS F532-1 .. F532-8 (emitter-model errors: purecall x6, base-name slots x5, PBG v
  PB_W, a Release override; header-dtor issue 0x004360F0; class unit 0x004C3CD0; T3 / HEADER_QUEUE / NF531 targets; one untracked).
- I1 addendum: 0x0056E2F0 non-strict vland (STRICT=0) HEAD and new both RELOCATION_MATCH PASS (evidence/vland/0056e2f0_nonstrict.txt); exact leaf
  compares saved as evidence/objcmp/*_leafexact.txt. RULINGS_NEEDED NF532-2: 0x007650D0 can land alone if NF532-1 is refused.

## Item 4 (P6 / P4, klass < "CF"): batch P6c (3 rows), GATED, ready; stop rule hit
- Screen (tools/screen532.py -> work/screen4.tsv): 198 passes (P6 140, P4 58). P4 `_Methods` / `_Retail` / Reader moves skipped (NF531 measured
  the shape dead; coordinator 2026-11-30). Largest P6 shape: the CCreatureAction / CCombatAction constructor family (53 rows, pointer ->
  reference parameters), siblings on the headers already landed (donor macro sets).
- Probe one (0x008BD0B0): vland HEADER_POLICY -> RELOCATION_MATCH PASS, leaf 90/90. Family generated (gen532c + guard531 + mac532 + the
  0x008BEB40 CCombatActionBase stack): 48 screened, 9 compile; 9 vland PASS / leaf raw-equal. Slot derive (R520-1): 6 of 9 emit vftables
  whose overrides the header's live branch lacks (base names at override slots; the overrides are declared only under *_VIRTUAL_MODEL,
  defining it changed nothing): held, F532-12. 3 clean: 0x00739A00, 0x00976FC0, 0x00977060.
- Access respells: 0x00A37360 held (definer link +1 v landed 0x00A38080's strong ~CClassFactory, F532-15); 0x00AA8360 not batched (F532-13).
- P6c gates: vland HEADER_POLICY -> RELOCATION_MATCH PASS 3/3; leaf raw-equal 58 / 124 / 124; .drectve equal; pk: no gained copy besides
  NOADDR leaf n reach n; definer link (EXPECT first) unit 0, control +1 (the planted ctor) (run 1 with 0x00A37360: +1 as stated, held);
  table: 9 slot adds (TABLE, witnesses the rows, one line per (symbol, target)); apply_table --dry misses 0, multi 21 = 21; census: old PAV
  spellings emitted by no other object, the new ones UND in the callers 0x00734C60 / 0x00975BB0; name_gate FAIL(5-6) -> PASS x3; tracker base1
  v u_P6c: +3 agree_pdb (3 SPLIT_CLOSED), 0 NEW_SPLIT, as stated. Layout: no clang run (row-local pad models v the header class; leaf raw-equal
  is the byte proof, as NF529). T3 nf306 names the slot target 0x008571A0 as a binder only (T3_PULL.tsv: none / pull-restore at the lander's reading).
- Stop rule: the family batch ported 3 (< 15): stop. FAMILY_YIELD.tsv.

## Hand-back
- Ready: batches/I1 (8 rows, +9 agree_pdb), batches/P6c (3 rows, +3). EXPECTED_MOVES.tsv covers both (12 moves). FOLD_LINES.tsv: none.
- Final check 12:35: ref unchanged since 12:08; no rebuild/src, include, tests or oracle file newer than base1; orig/ src + test cmp-equal
  for all 11 rows. All NF532 locks released (LOCKS.txt).
- Held rows: held_rows/P6c (6 ctor rows + 0x00A37360), work/p6r/rows/00aa8360.cpp.
