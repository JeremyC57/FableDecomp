# HP18 (2026-11-29) notes

## Setup
- Tools copied from HP17's hand-back tools/ (every agent path rewritten to agentHP18 with `find -type f -exec sed`; the c31w/ subfolder
  keeps its own agentC31W paths and is not used). work/inc_head and work/inc_new: `cp -r` of rebuild/include to absolute paths
  (diff -rq equal at copy time); work/root_head, work/root_new by tools/mkroot.sh (every link `ln -sfn`).
- Repo scan after the roots (`find -newer BRIEF.md`): only the coordinator's landing files (README.md, COVERAGE.*, landed_metrics.json,
  NAMING_QUEUE_PLAN.md, HANDOFF.md); nothing of mine.

## Item 1 (TransferIn<float> on the shared headers, RHP17-2)
### Findings before any compile
- **PersistError is 0x009BAA90** (three sources): the retail call target inside 0x0040F7E0's body (the fifth call, after operator+
  0x0099F690); Ego_r object order in lib_persist_context.obj (InitClearMode 18 B -> PersistError 174 B -> SetAsFoundItem 11 B ->
  WriteString 8 B = retail 0x009BAA70 / 0x009BAA90 / 0x009BAB40 / 0x009BAB50; FableWin's lib_persist_context.obj has the same order);
  and the landed row 0x009BAA90 whose Leaf is ?PersistError@CPersistContext@@QBEXABVCStringParser@@ABVCCharString@@@Z (0x009BAB40's
  Leaf is SetAsFoundItem). The header comments agree with that: CPersistContext.h line 91 says PersistError / CheckUnknownSymbols are
  0x009BAA90 / 0x009BBBF0, and the SETASFOUNDITEM comment's list (0x009BAA70 / 0x009BAA90 / 0x009BAB40 / 0x009BAB50) is the
  InitClearMode / PersistError / SetAsFoundItem / WriteString order, not a second PersistError address. No header comment is wrong.
- **The genuine body already exists in a header:** engine/CPersistTraits.h `FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY` defines
  `template<> inline __declspec(noinline) CPersistTraits<float>::TransferIn(CPersistContext&, CStringParser&, float&)` (the PDB spelling
  QAE..AAM, pick-any) with the owner's statements (PeekPSymbolMap -> FindSymbol, PersistError). Four landed rows use it:
  0x009E81E0, 0x009E84D0, 0x00677740, 0x00678760 (each emits a pick-any copy of the PDB name). It needs FABLE_RETAIL_CCHARSTRING /
  CSTRINGPARSER (the full fable_string.h / CStringParser.h models), which the two rows' local CCharString / CStringParser models
  exclude.
- **What the rows can use as is:** CPersistContext.h under FABLE_RETAIL_CPERSISTCONTEXT (PersistError is declared inside that branch)
  + FABLE_RETAIL_CPERSISTCONTEXT_PEEKPSYMBOLMAP: forward declarations only of CStringParser / CCharString, so the local models fit.
  **What is missing:** CSymbolMap.h declares FindSymbol only under FABLE_RETAIL_CSYMBOLMAP + _FINDSYMBOL, and FABLE_RETAIL_CSYMBOLMAP
  includes fable_string.h, whose default branch defines CCharStringData (a clash with the rows' local model) and the CSymbolInfo
  record with CCharString members. So one new opt-in: a FindSymbol declaration outside FABLE_RETAIL_CSYMBOLMAP.
- Census pointers: reloc_bindings has two lines at 0x0040F7E0: QAE..AAM (witness 0x0040F7B0) and QAE..PAM (witness 0x00816000); the
  owner's self is QBE..PAM. Text namers of the mangled float TransferIn: 0x005663C0, 0x00686240, 0x005DC8B0, 0x005DCA60.
- **Header-body census pk (RHP5-9, before any change):** census objects (catalog flags, tools/census_i1.sh, work/census/) of the four
  header-body rows, pk_all --leaf=<each row's Leaf> (`# leaf` names it; evidence/i1/pk/pk_census_*.tsv): 0x009E81E0, 0x009E84D0,
  0x00678760 each emit the PDB-named ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@AAM@Z pick-any,
  **EQ at 0x0040F7E0 (135 v 135, leafref y)**; 0x00677740 emits no copy. So the owner may go pick-any (RHP5-9).
- **Census finding (HEAD debt, not this unit's):** 0x00686240's object defines the same PDB name **strong and NEQ** at 0x0040F7E0
  (135 v 135, leafref y; its copy calls the row-local stand-in `Lookup(name, long*)` for FindSymbol). That is the nf420 T3 line
  (keyed 0x00686240, "same-TU strong definition of CPersistTraits<float>::TransferIn 0x0040F7E0 (retail TU-mate) ... drop the TU-mate
  copy when the TU is reassembled"): a strong v pick-any clash on the PDB name live at HEAD with the three header-body rows. The
  other text namers 0x005663C0, 0x005DC8B0, 0x005DCA60 and 0x0040F7B0 only reference the PDB name (UND); none references QBE..PAM or
  QAE..PAM. RULINGS_NEEDED HP18-1.

### Spelling 1 (the only one needed)
- Header (HEADERS/): engine/CSymbolMap.h gains the add-only opt-in FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS: `class CCharString;` before the
  class and, in its public part, `bool FindSymbol(const CCharString& name, long& value) const;` under
  `#if defined(FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS) && !(defined(FABLE_RETAIL_CSYMBOLMAP) && defined(FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL))`
  (both PDB sets: Ego_r 00b36b20 / FableWin 03093bc0). The size assert is the pinned `_AT(72, ...)` form (line shift harmless).
  CPersistContext.h: unchanged (FABLE_RETAIL_CPERSISTCONTEXT declares PersistError, _PEEKPSYMBOLMAP the accessor).
- Rows 0x00816000 / 0x00816150 (rows/i1/, tools/port_transferin18.py from HP17's unit texts, so the NF505 / NF506 letter respell and
  Leaf lines ride along): the local CPersistContext / CSymbolMap models dropped for the two headers (included after the STLport
  include, as 0x009E81E0 orders them); the primary template's TransferIn takes `T&`; the copy is
  `template<> inline __declspec(noinline)` under the PDB spelling (float&) with the header body's statements; the calls pass `value`;
  the local enumerator renamed PARSED_ITEM_STRING = 2 (CParsedItem.h's name for 2; no code effect).
- Owner 0x0040F7E0 (rows/i1/0040f7e0.cpp): on the shared header body itself (FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY with
  0x009E84D0's prerequisite defines: CPARSEDITEM, CCHARSTRING, CSTRINGPARSER, CPERSISTCONTEXT(+_PEEKPSYMBOLMAP), CSYMBOLMAP(+_FINDSYMBOL),
  CDATAOUTPUTSTREAM) + the nf86 / nf88 anonymous-namespace scaffolding helper that takes &CPersistTraits<float>::TransferIn; Leaf line
  = the PDB name. Every local model gone. Its linked test (rows/i1/0040f7e0_test.cpp) declares the member as the PDB one (non-const,
  float&) and passes `out`; its local enumerator renamed as above. The test changes and ships with the unit.
- Prechecks: HEAD rows + tests PASS before the locks (evidence/i1/pre_head.log); new texts PASS (pre_new.log; the owner first failed in
  CPersistTraits.h on an incomplete stream type, fixed by CDATAOUTPUTSTREAM + CDataOutputStream.h as 0x009E84D0 has: pre_new2.log).
- Grades HEAD v new (work/g_i1n STRICT=0, g_i1s strict, g_i1sl strict leaf): STRICT=0 RELOCATION_MATCH PASS all three, both sides.
  Strict: rows HEADER_POLICY both sides with the **same three lines** (CStringParser, CDefString, CPersistTraits; no CPersistContext /
  CSymbolMap line: RHP17-2 met; evidence/i1/strict/); owner HEADER_POLICY (4 lines) -> **RELOCATION_MATCH PASS** (better). Owner under
  LANDVERIFY_STRICT_LEAF=1: RELOCATION_MATCH PASS (RHP1-1).
- Objects (evidence/i1/objcmp_*.txt): leaves raw-equal (324 / 406 / 135). Rows: Init QAE -> UAE (the letter); the copy strong QAE..PAM
  -> pick-any QAE..AAM (the PDB name); + pick-any PeekPSymbolMap (FableWin one-set PDB name, R504-4) and the pooled literal (retail's);
  UND ParseFloatItem_X out, the six PDB callees in. Owner: self strong QBE..PAM -> pick-any QAE..AAM; pick-any GetSymbolMap (non-PDB)
  out, PeekPSymbolMap in; + the TU-local helper ?ReferenceTransferInFloat@?A0x...
- pk_all --leaf (evidence/i1/pk/pk_{head,new}_*.tsv, `# leaf` = the self): rows: the copy NEQ (27 v 135, strong) -> **EQ (135 v 135,
  pick-any) at 0x0040F7E0**, leafref y; the only NEQ left is ~list<CStringParserCommentBoundaries> at 0x004046B0 (pick-any, leafref n,
  identical at HEAD: RHP6-4). Owner: NOADDR copies only, both sides.
- **Definer link, expected counts stated before the run (R504-8; tools/link_i1.sh):** set = the unit's three objects (HEAD v new) +
  HEAD census objects of every landed row naming the new self (0x0040F7B0 0x005663C0 0x005DC8B0 0x005DCA60 0x006159A0 0x00678760
  0x00686240 0x009E81E0 0x009E84D0), the six callee selves the rows gain as UND (0x0099F690 0x009E5170 0x009BA900 0x009BAA90 0x009BA650
  0x009BA6F0) and the three `??_7` definers of the two classes (0x0067F9B0 0x0067FDB0 0x0067FDD0). Expected: HEAD 2 named duplicates
  (QAE..PAM strong in both rows; QAE..AAM strong in 0x00686240 v the header rows' pick-any copies) plus whatever the census rows
  already share; new = HEAD minus the QAE..PAM line (the AAM line stays: 0x00686240's strong copy, HEAD debt); added 0. Control (+
  work/plant/plant_aam.obj, whose one strong external definition is QAE..AAM): exactly +1 line, that symbol.
- Definer link result (evidence/i1/link/unit.txt): **HEAD 2, new 1, added 0**, as stated (the PAM line gone; the AAM line
  00686240 v 00678760 stays). **The control run failed as a control** (control.txt): the plant TU did not compile (CPersistTraits.h
  needs CDataOutputStream complete), so link saw no plant object; and link_dups.py's "added" counts only symbols not already
  duplicated, so a strong-AAM plant can never count as added while 0x00686240's strong copy is in the set. Rerun (tools/link_i1c.sh),
  **expected before the run:** plant A (the fixed plant_aam.cpp, strong QAE..AAM only): "added" 0 by symbol but exactly one new DUP
  tuple, (QAE..AAM, plant_aam.obj, <a definer>); plant B (a copy of the new 0x00816000 object: strong externals ?Init@...UAE only;
  its copy and accessor are pick-any): exactly +1 added, ?Init@CPhysicalPrimitiveSphere@NHitLocations@@UAE_N...
- `??_7` (evidence/i1/vt7.txt): no ??_7 / ??_R / ??_G defined by any of the six unit objects, HEAD or new; the reader lists
  0x0067FDB0's two tables (not blind). The landed definers 0x0067F9B0 / 0x0067FDB0 / 0x0067FDD0 (in the link set) carry two-slot
  local tables (slot 0 ??_E, slot 1 Alloc) that name no Init, so the letter changes no table; the RHP10-7 probe form cannot apply
  (the rows' local class models carry two virtuals, not retail's slot list); this is the RHP16-4 form (no table in either object,
  object diff explained symbol by symbol, leaf raw-equal, a plant shows the reader works).
- Control rerun (evidence/i1/link/controlA.txt, controlB.txt): plant A adds exactly one DUP tuple (QAE..AAM plant_aam.obj v
  00678760.obj), "added" 0 by symbol; plant B adds exactly +1, ?Init@CPhysicalPrimitiveSphere@NHitLocations@@UAE_N... (copy v
  00816000.obj). Both as stated.
- Callee (evidence/i1/callee/*.tsv, reloc_identity.check, data references included): differential: rows 9 v 9 pairs, exactly one
  changes (QAE..PAM -> QAE..AAM, both at 0x0040F7E0); owner 7 v 7 pairs_same. Absolute: the AAM pair reads DIFF_AT_LANDED only against
  self_symbols.tsv's lagging QBE..PAM for 0x0040F7E0 (the unit makes the self AAM: R507-4); every other pair is SELF or NO_SELF
  (callee landed without a self_symbols line, e.g. 0x009BAA90 whose Leaf is PersistError) at HEAD's pairs; hard 0.
- Table: lines witnessed by the unit rows: PeekNextItemType (0x0040F7E0) and SkipPastNextItemIfIs (0x00816150) re-derive from the
  new objects; QAE..PAM -> 0x0040F7E0 (witness 0x00816000) no longer reproduces: one delete. The pair QAE..AAM -> 0x0040F7E0 is
  already a line (witness 0x0040F7B0).
- Hash-keyed lists (datum_witnesses / einit_anchors / einit_thunks, grep -i): 0 lines name 0x0040F7E0 / 0x00816000 / 0x00816150.
- T3: no line names the three addresses in its address or unit column; nf420 (keyed 0x00686240) names 0x0040F7E0 in its reason text
  only (not reserved). Its reason (0x00686240's own strong TU-mate copy) is not what this unit answers: untouched.
- pin_asserts (evidence/i1/pin_asserts.txt, on a scratch copy): CSymbolMap.h pinned 0 (its one assert is the `_AT(72, ...)` form).
- Old-spelling census (scoped by type, R504-5) and new-spelling census (scoped, RULINGS_NEEDED HP18-2): a clang screen
  (tools/census_clang.py, MSVC mangling, catalog defines; work/cen_clang_i1.tsv) over 1,013 rows = every row whose text names
  CPersistTraits (719) or that reaches engine/CPersistTraits.h (hclosure 561; union 983) + the 30 other text namers of
  CPhysicalPrimitiveSphere / Cylinder + the 4 rows declaring a `T*` / `float*` TransferIn model; VC7.1 confirmations of every hit
  and of the one CLANG_FAIL (0x00433227) in work/census/. Result: the old spellings QBE..PAM / QAE..PAM / the two QAE Init names occur
  only in the unit's own rows (positive controls); the new name QAE..AAM is UND in 0x0040F7B0 0x005663C0 0x005DC8B0 0x005DCA60
  0x006159A0, pick-any EQ in 0x009E81E0 0x009E84D0 0x00678760, strong NEQ in 0x00686240 (HEAD debt, above); no generic-body copy
  of it anywhere. The clang screen agrees with VC7.1 (symbol presence and DEF / UND) on every row compiled both ways (17: the 15 clang hits, and 0x009BAA90 / 0x00677740 with none).
- equiv_check over CSymbolMap.h's includer closure (hclosure on the HEAD tree: 1,935 rows; both trees scratch copies):
  **real 0 rows differ** (evidence/i1/equiv_real.tsv empty); **token** (inc_tok: an unconditional typedef planted after the guard)
  flags 37 rows (42 src/test lines, evidence/i1/equiv_tok.tsv). The 1,898 closure rows that do not flag: tools/noflag_why.py (cpp -H on
  the token tree) lists whether CSymbolMap.h is opened at all (evidence/i1/equiv_noflag_why.tsv; result below).
- Tracker dry run (work/trk/i1*, evidence/i1/trk.tsv; REPO_STABLE across the pair; catalog lines: none, the module label
  `CPersistTraits<float>` is already right). Stated before: 0x0040F7E0 split_fixable 3 -> agree_pdb (SPLIT_CLOSED), 0x00816000 and
  0x00816150 agree_unverified -> agree_pdb, 0 NEW_SPLIT. Result: exactly that ({'SPLIT_CLOSED': 1, 'CHANGED': 2}), +3 agree_pdb.
- Unit UNITS/hp18_transferin (rows.txt 0040f7e0 00816000 00816150; head/payload.json; orig/ = the landed files, checked equal to the
  HEAD payloads by mkunit17.py and again after the coordinator's NF511 landing; tests/0040f7e0_test.cpp = the respelled linked test;
  TABLE_CHANGES.tsv one delete; apply_table --dry `{'delete': 1} misses 0`, multi-target 21 -> 21). **It supersedes HP17's
  hp17_r502_00816000 / hp17_r502_00816150** (same letter respell, same +2, plus the owner's +1): land one or the other, not both.
- Non-flagging closure rows: **all 1,898 read NOT_INCLUDED** for source and test (3,796 lines, evidence/i1/equiv_noflag_why.tsv): cpp
  never opens CSymbolMap.h for them under their own defines (hclosure ignores the conditions around the includes). So the closure is
  explained in full: 37 rows really include the header and flag on the token; none differs on the real change.
- Letter census, VC7.1 (advisor: the clang screen alone is not proof): the 27 remaining class namers compiled with census_cc
  (tools/link_i1d.sh), symbols read for the QAE / UAE Init names, and the definer link rerun with all 30 namers in the set.
  **Expected before the run:** no namer object references or defines either Init spelling (the clang screen's reading; the landed
  tables name only ??_E / Alloc); unit2: HEAD 2, new 1, added 0 (the same two lines as before: none of the 27 defines a float
  TransferIn or an Init); control2 (+ the copy of the new 0x00816000 object): exactly +1, ?Init@CPhysicalPrimitiveSphere@...UAE_N...
- Letter census result (VC7.1, work/census/, the 27 + the 3 table definers): no namer object references or defines either Init
  spelling, or any float TransferIn spelling. Definer link with all 30 namers (evidence/i1/link/unit2.txt, control2.txt): HEAD 2,
  new 1, added 0; control +1 exactly (?Init@CPhysicalPrimitiveSphere@...UAE_N...). As stated.
- Gained-DEF census (RHP11-5): the one pick-any DEF the objects gain besides the self, ?PeekPSymbolMap@CPersistContext@@QBEPBVCSymbolMap@@XZ,
  is no `// Leaf:` line and no self_symbols.tsv line (0 hits).
- 0x00686240's copy v the new owner's (evidence/i1/copy_00686240_v_owner.txt): 48 v 48 instructions, 135 v 135 B; relocation symbols
  differ in two stand-in callee spellings (PeekNextItemType returning long; Lookup(name, long*) for FindSymbol); instructions differ in
  register choice (two lea / push pairs swap ecx / eax; the fstp target register and its load order). RULINGS_NEEDED HP18-1.
- **Item 1 result: one spelling, landed-ready unit hp18_transferin (3 rows), +3 agree_pdb, header add-only (CSymbolMap.h
  HP18_DECLS), pending ruling HP18-1 for the owner half (fallback: the two rows alone).**
- NF512 is the naming agent beside me now (0x0049E740, 0x00CA3EF0, table-only 0x00693EF0); none of mine. NF511 landed at 448f7d9da4 (rows only, no headers).

## Item 2 (the GetSubDef family rest): no row compiled; routes and the census finding written (budget stop, not the stop rule)
- **Census before any edit (RHP5-9), T = CCreatureDef, owner 0x00485815:** the 47 landed rows whose text names GetSubDef<CCreatureDef>
  or the size specialization (work/cen_i2a.txt) compiled with catalog flags (work/census2/), pk_all --leaf on each
  (evidence/i2/pk_census/, summary evidence/i2/pk_census_creature.txt, creature_copies.tsv). 40 objects emit a copy, **all 40 under
  the exact PDB spelling** ??$GetSubDef@VCCreatureDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCCreatureDef@@@@@Z, every one
  pk'd at 0x00485815: **6 EQ** (pick-any, 162 v 162: 0x005B3AEF 0x00666310 0x007280C0 0x008329B0 0x00839420 0x00839940) and **34 NEQ**
  (28 strong, 6 pick-any). By size: 25-29 B stand-ins 14 (strong 13, pick-any 1), 156 B 6 (strong: 0x00757B30 0x00757C90 0x008648A0
  0x00864B30 0x008B7350 0x00963640), 139 B 3, 182 B 8 (5 pick-any, 3 strong), 120 / 161 / 193 B 1 each. The 182 B copies are longer
  than retail's 162 B and may be the generic body in a speed TU (an RHP3-1 candidate): **untested**. For 15 of the 47 the pk leaf came
  from self_symbols.tsv (the row has no full Leaf line): their EQ / NEQ verdicts stand, their leafref column is void (R508-5).
- **Consequence:** under RHP5-9 the owner 0x00485815 cannot go pick-any (34 NEQ copies), and with 28 strong definers of the PDB name
  the family is a link-duplicate set at HEAD already. HP17's route ("the owner joins as the pick-any instance") does not apply to
  CCreatureDef; a row may only make its own copy EQ and keep it strong (RHP17-1), owner untouched. RULINGS_NEEDED HP18-3.
- **0x00757C90** (CTCWound::OnSerialise, copy 156 v 162 B), diffed against the EQ copy of 0x005B3AEF (evidence/i2/d_*.txt mnemonics,
  rs_*.txt relocation symbols; no bytes): 63 v 70 instructions. Differences: (1) no frame pointer (the EQ copy is the size /
  frame-pointer body: `push ebp ; mov ebp,esp`, ebp-relative locals, `leave`); (2) the manager call is the stand-in
  ?GetPDefFromGlobalIndex@CDefinitionManager@@QAE?AV?$CDefPointer@$$CBVCCreatureDef@@@@J@Z (public, returning the typed pointer) where
  retail calls the protected IAE overload returning CDefPointer<CDefClassBase>; (3) so the conversion to CDefPointer<const
  CDefClassBase> (addref of the temporary's object, release of the temporary) and the SetDynamicCast assignment into *out (release old,
  store, addref) are missing, and the local's final release differs. The gap cannot close inside the row's local models: it needs the
  genuine body and its size mode, i.e. CDefClassBase_GetSubDef.h FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26 on the shared
  CDefPointer / CDefClassBase / CDefinitionManager / CCreatureDef headers: the header port. The same holds for the other five 156 B
  rows (same model family: 0x00757B30 is its AddWound twin); route written, not run.
- **0x00582944** (CTCInventory::OnCreate, copy 27 B stand-in): needs the full body: the header port. Its nearest EQ landed row
  0x005B3AEF (CTCInventoryClothing::OnInitialActivate) is fully on CThing.h / CTCInventoryClothing.h with
  FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE and the size pragma; engine/CTCInventory.h exists (CTCInventoryBase + NHeroInformationScreens::CBase,
  SetQuickAccessAssign). **Also:** the row's Leaf is ?OnCreate@CTCInventory@@QAEXXZ while both PDB sets give
  ?OnCreate@CTCInventory@@UAEXXZ (Ego_r 005ef6af, FableWin 0211d69f) and CTCInventory.h declares it virtual: the port is also a
  letter respell (its own census). Not attempted (budget).
- Remaining Ts, census sizes by text grep: CCarryingDef 2 namers (no engine/CCarryingDef.h), CRumbleDef 1 (no engine/CRumbleDef.h;
  its stand-in is scoped to CThingBaseDef), CSpecialEffectsDef 78 (header exists; plus 0x008E7A00's GetEffectFromString copy),
  CThingNoiseDef 1 (0x007498E0's GetDef copy; header exists). **Not attempted** (budget): 0x006A2540, 0x007F1930, 0x008E7A00, 0x007498E0.
- No lock was taken for item 2 (census compiles and pk reads only).

## Item 3 (the CDrawStatUpdates rest)
- Taken, cheapest first (rows/i3/): **0x0043B570** (CPlayerGui ctor) and **0x00439070** (DrawPreparePrimitivesForEngine): the one-line
  local `class CDrawStatUpdates : public CDrawBase {...}` inside the row's NPlayerGui block dropped for
  FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES + engine/NPlayerGui_CDrawStatUpdates.h (included after the row's last engine include);
  **0x00437920**: the flat stand-in `T::Set(int)` replaced by ?AddRenownChange@CPlayerGui@@QAEXJ@Z (Ego_r 0x0044A5C0 / FableWin
  0x01A800E0; Ego_r object order AddRenownChange 16 B, AddMoralityChange 16 B = retail 0x00437920 / 0x00437930) on HP16's template
  (the landed twin 0x00437930's text: CPlayerGui.h + the DSU header, `PDrawStatUpdates->SetRenownChange(change)`); the member is
  declared in a **new opt-in FABLE_RETAIL_CPLAYERGUI_HP18_DECLS** (CPlayerGui.h; HP16_DECLS is defined by landed 0x00437930, RHP15-6);
  **0x0064DD4D**: the local CDrawBase model's slot 1 `EmptyVirtual_00442760` renamed `ClearPrimitives` (RHP16-1: 0x00442760's
  landed self ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ).
- Prechecks: HEAD rows + tests PASS before the locks (evidence/i3/pre_head*.log; 0x0043B570's test TOOLCHAIN_ONLY in clang, then
  cl /Zs ZS_PASS, zs_head.log, before the locks); new texts PASS (pre_new.log).
- Grades HEAD v new STRICT=0 (work/g_i3n): 0x0043B570 / 0x00439070 / 0x0064DD4D RELOCATION_MATCH PASS both; 0x00437920 MATCH both.
- **r449d count (RHP17-3; no change to any tool):** tools/r449d_nplayergui_count.py, a scratch copy of the check with one added mapping
  (a locally defined class X also maps to engine/NPlayerGui_X.h when no engine/X.h exists and the row does not include it), over all
  57,422 landed row sources on the HEAD tree (evidence/i3/r449d_nplayergui_count.{txt,tsv}): **221 rows would gain at least one
  SHARED_HEADER_AVAILABLE line; 68 of them have no warning today (they would go strict PASS -> HEADER_POLICY).** By header: CDrawQuestInfo
  71, CDrawBase 64, CStatBar 27, CDrawQuickAccessIcons 20, CDrawAbilityButtons 19, CStatBase 16, CDrawGuildSeal 14,
  CDrawMeleeActionButtonEffects 14, CDrawHealth 11, CDrawStatUpdates 10, CMultiStatBar 10, ... (the full list in the .txt).
- Item 3 definer link, expected before the run (R504-8; tools/link_i3.sh): set = HEAD census objects of 0x00442760 (slot 1's self, the
  UND 0x0064DD4D gains), 0x00644627 (slot 0's target), 0x00437930 (AddRenownChange's twin; same pick-any DSU accessors) and 0x0064E0A1
  (the DSU ctor) + the objects of 0x0064DD4D, 0x00437920, 0x00439070 HEAD v new. Expected HEAD 0, new 0, added 0 (the new symbols are
  pick-any or a unique strong self). Control (+ copies of the new 0x0064DD4D and 0x00437920 objects, strong externals: the ctor self and
  ?AddRenownChange@CPlayerGui@@QAEXJ@Z): exactly +2. ??_7 control: the new 0x0064DD4D text without its ClearPrimitivesIfNecessary override
  (work/plant/0064dd4d_vtctl.cpp, new side only): slot 0 must turn to ?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ.
- Strict HEAD v new (work/g_i3s, evidence/i3/strict_lists.txt): 0x0043B570 HEADER_POLICY both (same 2 lines: CFontManager, CDrawMiniMap);
  0x00439070 RELOCATION_MATCH PASS both; 0x0064DD4D HEADER_POLICY both (same CIntelligentPointer line); 0x00437920 HEADER_POLICY (two
  GENERIC_STRUCT lines) -> MATCH PASS, with a STANDIN_LEAF warning that only the catalog name causes (CATALOG.tsv relabel).
- Objects (evidence/i3/objcmp_*.txt) and pk --leaf (evidence/i3/pk/): every leaf raw-equal (3661 / 2613 / 77 / 16).
  - **0x0043B570: HELD (R502-2 / reach flip).** Three pick-any copies change body: ??1CDrawStatUpdates (5 -> 27 B; still NEQ v 0x00441B90's
    67 B, not leaf-referenced), ??_GCDrawStatUpdates (30 -> 48) and ?DeleteData@?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@SIXPAX@Z,
    which goes **EQ (23 v 23) -> NEQ (41 v 23) at 0x004437C0, reach y**: the header's class has a real vector member, so the implicit
    destructor now inlines into DeleteData, where retail's 23-byte DeleteData keeps it out of line (0x00441B90). That is HP17's
    implicit-destructor sub-shape (0x00441B90 / 0x00442CC0): the row ports with it, not alone. Not packaged.
  - 0x00439070: sections equal HEAD v new (objeq: SECTIONS_EQUAL; the symbol-table difference is only four compiler `$L` label
    numbers, +30 each, from the longer preprocessed text; no external or COMDAT symbol differs). RHP13-2 form.
  - 0x0064DD4D: one UND flips, ?EmptyVirtual_00442760@CDrawBase... -> ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ (0x00442760's Leaf);
    pk 4 NOADDR both sides. `??_7` (evidence/i3/vt_slots_0064dd4d.txt): ??_7CDrawSpiritTargetingCursor@NPlayerGui@@6B@ defined by this
    object on both sides only; 2 slots both sides = retail's 2 (rtti-vtables-full: 0x0125A5E8 slots 0 0x00644627, 1 0x00442760);
    slot 0 unchanged, slot 1 flips to the slot's landed self. Control (work/plant/0064dd4d_vtctl.cpp, new side, override dropped):
    slot 0 turns to ?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ (evidence/i3/vt_control_0064dd4d.txt): the reader sees it.
  - 0x00437920: self ?Set@T@@QAEXH@Z -> ?AddRenownChange@CPlayerGui@@QAEXJ@Z (strong); + two pick-any NOADDR copies, both FableWin PDB
    names (one set, R504-4): ?SetRenownChange@CDrawStatUpdates@NPlayerGui@@QAEXJ@Z and ??C?$CCountedPointer@VCDrawStatUpdates@NPlayerGui@@@@QBE...
    (the twin 0x00437930 emits the same kind). pk: 2 NOADDR.
- Definer link (evidence/i3/link): HEAD 0, new 0, added 0; control +2 exactly (the 0x0064DD4D ctor, AddRenownChange). As stated.
- equiv_check, final tree (both header edits) over the union of the CSymbolMap.h and CPlayerGui.h closures (2,088 rows):
  **real 0 differ** (evidence/i3/equiv_real_final.tsv); token in CPlayerGui.h (inc_tok2) flags **all 211** closure rows of CPlayerGui.h
  (equiv_tok_cpg.tsv): no row to explain. pin_asserts on CPlayerGui.h: pinned 0.
- Table: 0x00437920 witnesses no line; 0x0064DD4D's 2 and 0x00439070's 38 witnessed lines re-derive (relocation pairs identical HEAD v
  new, mkspec18 `same`); apply_table --dry on both units `{} misses 0`. Hash-keyed lists: 0 lines for the four addresses. T3: none for
  0x00437920 / 0x0064DD4D / 0x00439070 (0x0043B570 has one; it is held anyway).
- Tracker dry run 1 (work/trk/i3*, catalog line applied first): 0x00437920 split_unknown -> **split_fixable** (2 spellings: the new self
  and ?SetRenownChange_00437920@CPlayerGui@@QAEXJ@Z bound by 0x0057D8BE, a stand-in caller my text census missed because its name
  embeds the address, not the old self); 0x0064DD4D / 0x00439070 no move; 0 NEW_SPLIT. So the binder joins the unit:
  **0x0057D8BE** (CTCHeroStats::AddRenown): its local CPlayerGui model's `SetRenownChange_00437920(long)` respelled `AddRenownChange(long)`
  (declaration + the one call; T1 standin_alias); its test is a flat self-contained copy (RHP11-3), unchanged. Precheck HEAD row + test
  before the lock, new text PASS.
- 0x0057D8BE grades HEAD v new: STRICT=0 RELOCATION_MATCH both; strict HEADER_POLICY both, same lines. objcmp: leaf raw-equal 210; the only
  difference is the UND SetRenownChange_00437920 -> AddRenownChange. pk --leaf identical HEAD v new: 3 NEQ incl. the leaf-referenced
  ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@... (64 v 60 at 0x0040F020). **R502-2 holds it** (strict-debt row, leaf-referenced NEQ
  copy, object not identical); packaged as UNITS/hp18_renown_binder (TABLE_CHANGES replace, apply_table --dry `{'replace': 1} misses 0`)
  for ruling HP18-4.
- Tracker dry run 2 (00437920 + 0057d8be, catalog line first; evidence/i3/trk_renown_with_binder.tsv): 0x00437920 split_unknown ->
  **agree_pdb** (SPLIT_CLOSED), 0 NEW_SPLIT. Alone (trk_renown_alone.tsv): split_unknown -> split_fixable (a narrowing to the PDB self
  plus the binder's stand-in), 0 NEW_SPLIT.
- Item 1 tracker rerun at the post-NF511 repo state (evidence/i1/trk_final.tsv, REPO_STABLE): unchanged, +3 agree_pdb, 0 NEW_SPLIT.
  Every UNITS/*/orig file equals the landed file now; rebuild/include equals work/inc_head.
- Stop rule (item 3): 4 attempted (0x0043B570, 0x00439070, 0x00437920 + its binder 0x0057D8BE, plus the 0x0064DD4D slot), 3 landed-ready,
  2 held; the other 8 namers not attempted (budget), as HP17's DEBT sub-shapes.

## Totals (expected tracker moves)
- **hp18_transferin** (0x0040F7E0 0x00816000 0x00816150; needs HEADERS/ CSymbolMap.h): +3 agree_pdb (0x0040F7E0 SPLIT_CLOSED; the two
  letters). Supersedes HP17's hp17_r502_00816000 / hp17_r502_00816150. Pending HP18-1 for the owner half; fallback: the two rows alone.
- **hp18_dsu** (0x00439070 0x0064DD4D): no tracker move (header port; slot UND to the slot's self).
- **hp18_renown** (0x00437920; needs HEADERS/ CPlayerGui.h; CATALOG.tsv relabel): split_unknown -> split_fixable alone; -> agree_pdb (+1)
  with **hp18_renown_binder** (0x0057D8BE, held R502-2, HP18-4).
- Header edits (HEADERS/, HEADERS.diff): CSymbolMap.h FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS, CPlayerGui.h FABLE_RETAIL_CPLAYERGUI_HP18_DECLS;
  both add-only new opt-ins no landed row defines; equiv 0 rows differ over 2,088 closure rows, tokens explained in full; pins 0.
- 0 NEW_SPLIT in every run. Item 2: nothing landed; the CCreatureDef census (6 EQ / 34 NEQ copies of the owner's name) is HP18-3.
- Tools added: census_clang.py, census_i1.sh, census_i2a.sh, eq_i1.sh, eq_i3.sh, job_i1.sh, job_i3.sh, job_i3b.sh, link_i1.sh,
  link_i1c.sh, link_i1d.sh, link_i3.sh, mkspec18.py, pk_census.sh, port_transferin18.py, r449d_nplayergui_count.py, relsyms.py.
- Departures (RHP4-7): none recorded beyond the ones above (the first item 1 control run that failed to compile its plant, rerun with
  the expected counts restated; the census scope, HP18-2). Every write went to absolute paths under my folder; no git, no rm.
- Final repo scan (find -newer BRIEF.md): only the coordinator's NF511 landing files (functions.tsv, build_candidates.ps1, oracles, COVERAGE, README, HANDOFF, NAMING_QUEUE_PLAN, candidates/manual); nothing of mine.
