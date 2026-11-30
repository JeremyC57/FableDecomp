# NF524 notes (2026-11-30)

Setup: NF523's tools/, tracker/, hp18tools/ copied (agentNF523 -> agentNF524, owner NF523 -> NF524); NF522's chain522.sh / mapeq522.py copied.
chain523.sh's overlay lines guarded (no HEADERS/ here) -> tools/chain524.sh (SKIP_RUNPAIR=1 runs the chain after an existing runpair).
New tools: probe524.sh (one cc.py compile + llvm-nm + pk_all --leaf, `# leaf` graded or not), cen524.sh (the census step alone),
headobj524.sh (fresh HEAD objects of extra rows), slots524.sh (repo witness501s.py on fresh emitter compiles + derive).
Base tracker (base512.sh) rerun after the coordinator's fe6059dcc9 message (HP28 landed): agree_pdb 32,003.

## Departures (recorded)
- One command redirected a throwaway sort into `/tmp/x_<pid>` (outside my folder). Nothing else was written outside the folder.
- One command ran `cp <evidence file> /dev/null` (a no-op copy, but the brief forbids naming /dev/null as a cp argument).
- No git, no rm, no sleep; every grade under `timeout 900`; one heavy job at a time.

## Item 1: NF520's port_onto_header rows -- batch I1 (14 rows, 14 units), yield in ITEM1_YIELD.tsv
Yield: 18 queue rows looked at (the 17 port_onto_header lines of SLOT_QUEUE.tsv plus 0x00477288): **14 ported** (I1), **1 needs a header
declaration** (0x00548790: 14 CUserProfileManager accessors), **3 held** (0x0052EEC0: two probe variants 288 v 285 bytes; 0x0069B790 /
0x008571A0: every declaring preamble needs engine/CIntelligentPointer.h, HP29's header in edit).

### I1 forms (rows/, each with its old self in selfren.tsv and every callee respell in renames.tsv)
- Probed first (tools/probe524.sh: cc.py + pk_all `# leaf`): every I1 leaf graded before the batch was built. Variants: 0x0052E7A0 needs
  `CRGBColour value; value = colour;` (the header's copy ctor goes through Initialise: 56 v 27 bytes); 0x004EBEBC needs
  FABLE_RETAIL_STLP_VECTOR_ASSIGN (without it the vector copies memberwise: 41 v 31).
- Def Copy rows (0x00463923 / 0x004EBEBC / 0x00477288) take the landed 0x0046F4EB CSkyDef::Copy form, `*this = *(const T*)other;`: the
  implicit operator= expands in the leaf and calls the base operator= and the member operator= retail calls (??4CThingBaseDef 0x00463950 /
  ??4CTCNoiseDef 0x004537E9; ??4CParentDefClassBase 0x00431ED0 / vector<C2DVector>::operator= 0x0046EABD; ??4CParentDefClassBase /
  vector<CEngineLocalDetailLayerDef>::operator= 0x004772A7). Each callee's landed self is the new spelling (rec dump; RHP27-1 holds).
- 0x00477288 (R520-2 (ii)): the vfptr now comes from engine/CParentDefClassBase.h (over engine/CDefClassBase.h; RTTI base
  CParentDefClassBase); the derived class has no engine header, so it stays row-local with Layers (Ego_r member) at +0x3c: DEBT.
- 0x0053FC90: Clear() from engine/CEnginePrimitiveHandle.h under FABLE_RETAIL_CENGINEPRIMITIVEHANDLE + FABLE_RETAIL_CIVCOUNTEDPOINTER (the
  landed 0x00BE2120 preamble).
- HP29 overlap recorded: 0x00463923 includes engine/CThingBaseDef.h (on HP29's *Def list). HP29's edits are add-only opt-ins; this row
  defines none of them, so its object cannot change unless HP29 changes an existing line (re-run its vland if HP29 lands first).

### I1 gates (work/*_I1*, batches/I1/evidence) -- ready to land
- vland HEAD = new: 9 MATCH + 5 RELOCATION_MATCH on both sides (14/14). Leaf RAW_EQUAL 14/14 (leafraw515). .drectve EQUAL 14/14.
- Strict r449d: HEAD 14 HEADER_POLICY (SHARED_HEADER_AVAILABLE for the row's own class) -> new 14 PASS. No strict-debt row left.
- objgate: ALL_EQ 7 (0x004AB000, 0x0052E750, 0x0052E860, 0x0052E990, 0x005DB3B0, 0x005DB4A0, 0x00686900); NOT_EQ 7, each only by
  (a) a gained pick-any COMDAT the leaf does not reference (implicit ??4 of CThingNoiseDef / CCardPositionsDef / CEngineLocalDetailGeneratorDef,
  ??0CRGBColour@@QAE@XZ), (b) UND __fltused (0x005DB410 / 0x005DB480), (c) 0x0053FC90's local helper COMDATs replaced by the header's:
  RULINGS_NEEDED R524-1. pk_all --leaf on all 14 new objects: 0 NEQ (copies 0 -> 1 on four rows, 6 -> 8 on 0x0053FC90; EQ where an
  address exists: ??0CRGBColour 0x004048E0, Clear 0x0041BE70; the rest NOADDR, none leaf-referenced).
- name_gate NO_WORSE 14/14; newname 0 conflicts. Layout: lay_I1 reads DIFF (pad models -> full header classes); the manual per-field table
  (evidence/layout/LAYOUT_MANUAL.tsv) shows every offset a body uses unchanged, the header classes asserting retail sizes.
- No `??_7` / `??_R` / `??_G` / `??_E` in any HEAD or new I1 object (llvm-nm), so no slot reading of the batch objects is owed.
- Callees: xrcheck OK for all 7 callee respells (the 14 self lines read `-> none`: a definition is not a reference); rgate507 callee
  differential + absolute PASS 14/14, definers PASS with the planted control flagging 14/14.
- Table: re-derived (TABLE_DERIVED.tsv) 5 GONE + 1 add -> TABLE_CHANGES.tsv 4 delete (each new pair already recorded under another witness:
  NF517 duplicates) + 1 replace (?Copy@MemberSub -> vector<CEngineLocalDetailLayerDef>::operator=, 0x004772A7). R522-6/8 census: none of the
  five dropped spellings is emitted by a landed object outside the run (ref_scan REFS NONE; the TOO_MANY old selves census-scoped by type,
  R504-5: 19 sources naming the class and the member compiled fresh (work/wd_X1): no old spelling in any object).
- Slot lines (HAND_TABLE_CHANGES.tsv, 14 adds): the repo witness501s.py slot reader (pre + one, compile-only, RV_A=rv/) on fresh HEAD
  compiles of the eight emitters (0x0044C1BB, 0x00455C8A, 0x004AB170, 0x004D2B2A, 0x004F9D15, 0x0053E4E0, 0x0053E950, 0x005DD670) and the
  three census binders of ?IsOpenDoor@CScriptThing@@UBE_NXZ (0x00DA6740, 0x00E33B00, 0x00D129C0: they emit CScriptThing's vftable): every
  target's slot symbol is the new PDB self, 14/14 (evidence/SLOT_CONFIRM.tsv). apply_table --dry: TABLE_CHANGES delete 4 + replace 1, HAND
  add 14, both together misses 0, multi-target 21 = 21.
- Definer link (stated first: evidence/deflink_expect_stated.txt; 14 + 8 extras): duplicates 1 -> 1 (?Clear@CEnginePrimitiveHandle between
  0x0053FC90 and 0x0041BE70 on both sides: HEAD debt, unchanged); the 14 old selves RESOLVED_TO_GONE; the 7 stand-in callees
  GONE_UNRESOLVED; their PDB spellings resolve to the extras. Plant (copy of the new 0x004AB000 object): 1 -> 2, +1 as stated.
- Tracker (EXPECT_I1.txt first; A = tree, B = I1 overlay incl. HAND lines): exactly as expected: 13 selves -> agree_pdb, 0x004537E9 and
  0x004772A7 split_fixable -> agree_pdb, 0x00686900 split_unknown -> split_fixable (its stand-in binder 0x00744F80 stays); 0x00463950 4 -> 3,
  0x0046EABD 3 -> 2, 0x00431ED0 6 -> 5 spellings (narrowings); 0 new splits; agree_pdb 32,003 -> 32,018 (+15).
- T3: line 3121 (nf374, 0x00431ED0) pull / restore (T3_PULL.tsv). Hash-keyed lists: none names an I1 row. lint499 OK (accept 14, table 19);
  origcheck506 0 stale. Catalog: no change (labels already the plain member names).
- HEAD moved twice under I1 (fe6059dcc9 HP28 before the base run; ad0345b2c6 NF523 after): apply_table --dry of TABLE_CHANGES + HAND on
  the ad0345b2c6 table: delete 4, replace 1, add 14, misses 0, multi-target 21 = 21 (evidence/apply_table_dry_ALL_ad0345.txt). NF523's
  rows / headers are not in any I1 object's include set (stat-bar headers); the tracker A/B was run before that move.
- Advisor follow-ups: the six TOO_MANY new selves were also checked in the 19 type-scoped census objects: no row object defines one
  (0x0053DCD0 / 0x0053DD50 define ?SetPosition@CComponent@NUISystem@@UAEXABVC2DVector@@@Z only in their TEST objects, which are not linked
  with rows); 0x005DF790 references ?Clone@CAnimComponentCombatFlourishTargetOffset@@UBE.. (a binder of the same (symbol, target) pair the
  HAND add records under 0x005DD670: NF517, no second line). The implicit ??4 copies are PDB names (Ego_r + FableWin) with no recorded
  retail address: NOADDR, not EQ (R524-1). Seven rows are objgate ALL_EQ and do not wait on R524-1 (ITEM1_YIELD.tsv objgate column).

## Item 2: batch I2 (5 rows) -- PARTIALLY gated, NOT ready
- 0x00647AB4 (T1 563): `#define FABLE_RETAIL_CTCHASTE_HP28_GETACTIONSPEEDMULTIPLIER_CONST` (HP28 opt-in). vland HEAD = new RELOCATION_MATCH;
  strict PASS both; objgate ALL_EQ; mapeq522 UNDEF_ONLY / NM_EQUAL_UNDER_MAP (R521-1 rename-only: calibration row 1 of mine). Census: QAEMXZ
  has no emitter outside the run -> TABLE_CHANGES delete (the QBE pair is under 0x006655A0). Expected tracker move: 0x007FFFB0 split_fixable
  -> agree_pdb. Owed: rgate / definer link / tracker (the chain's later steps; work/*_I2*).
- CHoverable 0x0055BAE0 / 0x0055BBF0 / 0x0055BDE0 (RHP28-2 local-model respells, DEBT.tsv): vland HEAD = new (MATCH / RELOCATION_MATCH /
  MATCH); objgate ALL_EQ 3/3 under the self renames; strict HEADER_POLICY both sides (debt, not worse). Slot line for 0x0055BBF0 confirmed
  (emitter 0x0053E4E0, I1 slot run) -> HAND add (dry: add 1, misses 0). Owed: the slot read of emitter 0x00558EC0 for OnHovered (slot 143) and
  OnDeactivate (slot 141), definer link, tracker. Census: ?OnHovered@CHoverable@NUISystem@@MAEXXZ is already referenced by 0x0055AEB0.
- 0x0043CB60 (R522-3, FABLE_RETAIL_SINGLETON_INLINE_DTOR): vland HEAD = new RELOCATION_MATCH; strict HEADER_POLICY -> PASS; objgate NOT_EQ by
  the template respell of the class's derived names (??0 / ??_7 now ?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@). It is a destructor unit
  (R507-2 / R509-3) and its object emits ??_7: owed before landing: fresh 0x0043B570 / 0x0043A570 objects checked for a defined
  ??_G?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@UAEPAXI@Z copy (pk --addrs on any), the ??_7 / ??_G definer sets with a non-vacuous plant
  (the object's strong MakeOne makes a plain plant vacuous for the self), the slot reading of the new object, and R524-2 (the old ??_7 line).

## Item 3: batch I3 -- PARTIALLY gated, NOT ready
- T1 765 + 1328 (0x00991C10) and 1866 (0x008DB030): R522-7 renames inside the row-local models. vland HEAD = new RELOCATION_MATCH 2/2,
  objgate ALL_EQ 2/2. Owed: the old-spelling census. A text census finds other row-local emitters candidates: `CCharString(const char*, int)`
  in 6 other sources (0x006E11F0, 0x007F1B70 are in other scopes; 0x00E1E530, 0x006AC910 global), non-const `CCharString& operator=` in 5
  (0x006FC130, 0x009CAD20, 0x00F27BC0, 0x0086D370, ...), ConvertToCharString in 18. If any landed object still emits ??0CCharString@@QAE@PBDH@Z,
  ??4CCharString@@QAEAAV0@ABV0@@Z or ?ConvertToCharString@CWideString@@.., the line is a rewitness (HAND_TABLE_CHANGES), not a delete, and
  0x0099EBF0 / 0x0099EFB0 / 0x0099B2C0 stay split. The I3 census (work/rs_I3) was still compiling at hand-back.
- Namespace rows 0x0056E3E0 / 0x0069DF50 / 0x007650D0: HELD (F524-5): vland HEAD = new, but the moved class's vftable keeps the base's v00 at
  slot 0 and puts ??_E..@NCameraModes / @NShape at slot 1, a PDB-shaped name on a wrong retail slot. Their rows/ sources stay in batches/I3/rows
  for reference; drop them from the run (rows.txt) before landing anything from I3.
- The 8 ??_E slot-spelling rows: not started.

## Calibration (R521-2): rename-only rows that passed the full gates here: none fully (0x00647AB4, 0x00991C10, 0x008DB030 pass the object
test, their remaining gates are owed).
