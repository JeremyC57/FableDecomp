# HP17 (2026-11-29) notes

## Setup
- Tools copied from HP16's folder (agentHP16 -> agentHP17 in every file). work/inc_head, work/inc_new: copies of rebuild/include
  (diff -rq equal at copy time); work/root_head, work/root_new by tools/mkroot.sh (every link `ln -sfn`).
- **Departure (recorded, RHP4-7):** my first setup call sourced env.sh (which does `cd $R`) and then ran `cp -r` with relative
  destinations, so it created /home/user/FableDecomp/work/inc_head and work/inc_new (two fresh copies of rebuild/include; neither
  existed before, checked: no nested include/). I moved both into my folder with `mv` in the next call (no rm); the repo's work/
  now holds only its earlier meshy_npc_mesh entry. work/ is untracked. Every later command uses absolute paths.
- env.sh copy: its `cd $R` line removed (the cause of the departure above).

## Item 1 (GetSubDef route-2 pilot retry, RHP16-3): LEAF RAW-EQUAL -> unit hp17_getsubdef_trd (2 rows: 0x007275C0 + owner 0x007086F0); no header change
- Row text (rows/i1/007275c0.cpp): HP16's pilot (evidence/pilot_007275c0.cpp) with exactly three changes: `#define
  FABLE_RETAIL_HERO_MODIFIER_DRAW_PASS29` added after GRAPHICS_PASS29, and the loop reads `replacements->GetNoEntries()` /
  `replacements->GetEntry(i)` (the header's signed long accessors) in place of `Entries.size()` / `Entries[i]`. Nothing else.
  FableWin.pdb names both accessors (?GetNoEntries@CTextureReplacementDef@@QBEJXZ, ?GetEntry@CTextureReplacementDef@@QBEABVCEntry@1@J@Z;
  Ego_r 0 / Ego_d 0): one set, header inline bodies (pick-any NOADDR copies), RHP14-3 (declared/inline only, not a self or a bound symbol).
- Prechecks: clang PASS HEAD row + test (evidence/i1/pre_head*.log, before the lock), new row (pre_new.log).
- Grades HEAD v new (work/g_i1n STRICT=0, work/g_i1s strict): STRICT=0 RELOCATION_MATCH PASS both (HP16's pilot was DIFFER); strict
  HEADER_POLICY both (7 -> 4 lines: CDefClassBase, CDefPointer, CTextureReplacementDef cleared, none added; evidence/i1/strict_*.txt).
- Leaf (evidence/i1/objcmp.txt): raw-equal and masked-equal 240 v 240; the stack adjust HP16 saw is gone with the bound (no difference
  left at all). Object: the strong stand-in ?GetSubDef_007086f0@CDefClassBase@@QAE_NAAV?$CDefPointer@VCTextureReplacementDef@@@@@Z
  and its stand-in callee UND go; the genuine pick-any ??$GetSubDef@VCTextureReplacementDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTextureReplacementDef@@@@@Z
  and the header's CDefPointer / SetDynamicCast / StatGetTypeName / accessor copies come in (all pick-any); ~CDefPointer<CDefClassBase>
  17 -> 27 B (the header's Release path; NOADDR, not leaf-referenced).
- pk_all --leaf=?OnCreate@CTCSimpleAppearanceMorph@@QAEXXZ (evidence/i1/pk/, `# leaf` names the self): HEAD: the stand-in NEQ strong
  at 0x007086F0 (25 v 182 B, leafref y). New: ??$GetSubDef<CTextureReplacementDef> **EQ at 0x007086F0 (182 v 182, leafref y)**; the
  only NEQ is ?DeleteData@?$CCountedPointer@UCMeshMorphSet@@@@SIXPAX@Z at 0x007222B0 (pick-any, leafref n, reached via Reset), present and
  identical at HEAD (RHP6-4: not worse, not leaf-referenced). Every other copy NOADDR or EQ. No R502-2 hold left on this row.
- Owner 0x007086F0 (R495-1; rows/i1/007086f0.cpp): its strong `template <>` on a row-local CTextureReplacementDef / CDefinitionManager
  replaced by the landed 0x006D3EF0 / 0x008C7A70 form: the retail headers (CSubDefClassBase, CDefPointer, CDefClassBase,
  CDefinitionManager, CDefClassBase_GetSubDef, CTextureReplacementDef under GRAPHICS_PASS29) and an anonymous-namespace "Fidelity:
  scaffolding" helper taking &CDefClassBase::GetSubDef<CTextureReplacementDef> so the object emits the one pick-any COMDAT. Leaf
  line and header comment unchanged. Prechecks PASS (HEAD row + test before the lock; new row). Test: self-contained flat model
  (cstdio only; no include of the row, no T:: symbol): unchanged, RHP11-3 debt.
  - Grades HEAD v new (work/g_i1on, g_i1os): STRICT=0 RELOCATION_MATCH PASS both; strict HEADER_POLICY -> RELOCATION_MATCH PASS (better).
  - objcmp (evidence/i1/objcmp_007086f0.txt): leaf raw-equal 182 v 182; the self goes strong -> pick-any; one added DEF, the
    anonymous-namespace helper (TU-local name); no other symbol difference.
  - pk_all --leaf=<self> on both: only NOADDR copies, 0 NEQ.
- ??_7 / ??_R / ??_G: none defined in any of the four objects (HEAD/new of both rows, symbol-table read).
- Callee (evidence/i1/spec_007275c0.json, callee_abs.tsv): differential: 4 leaf pairs each side, exactly one changes
  (?GetSubDef_007086f0@CDefClassBase... -> ??$GetSubDef@VCTextureReplacementDef@@..., both at 007086f0); absolute: the new pair names
  0x007086F0's landed self (its Leaf line; self_symbols.tsv has no line, so callee_abs prints `-`, R507-4); Reset / AddTextureMorph /
  operator new are unchanged HEAD pairs (their target splits are HEAD debt). 0x007086F0's leaf has no relocation change (same object
  pairs; objcmp shows no UND difference).
- Definer link, stated before the run (R504-8; tools/link_hp17.sh): set = 0x007070D0 (the PDB pair's table witness, binds the self) and
  0x007B7B60 (the other text namer of CTextureReplacementDef + GetSubDef), HEAD compiles, + the unit's two objects HEAD v new.
  Expected: HEAD 0 duplicates (the stand-in is a unique strong name), new 0 (two pick-any copies of the self), added 0. Control (+ a
  copy of the HEAD owner object, whose one strong external is the old strong self): exactly +1, ??$GetSubDef@VCTextureReplacementDef...
  (strong v pick-any). Owner and pilot also graded with LANDVERIFY_STRICT_LEAF=1 (RHP1-1, the scaffolding helper).
- Definer link result (evidence/i1/link): HEAD set **1** duplicate, not 0 as I stated: 0x007070D0 already emits a pick-any copy of
  ??$GetSubDef@VCTextureReplacementDef... (it includes CDefClassBase_GetSubDef.h) against the HEAD owner's strong `template <>` (the
  R495-1 clash, live at HEAD). New set: 0 duplicates (the unit removes it); added 0. Control (+ the HEAD owner object copy): exactly +1,
  that symbol (007086f0_head_copy.obj v 007070d0.obj), as stated. So my HEAD count was wrong by the one pre-existing clash; the plant
  matched.
- Strict leaf (LANDVERIFY_STRICT_LEAF=1, work/g_i1o_sl): owner 0x007086F0 RELOCATION_MATCH PASS (its Leaf line is the graded symbol:
  RHP1-1 met). 0x007275C0 under strict leaf reads LEAF_MISMATCH only because its payload leaf is the bare name `OnCreate` (the row has
  no `// Leaf:` line, at HEAD either); the graded symbol is ?OnCreate@CTCSimpleAppearanceMorph@@QAEXXZ, the tracker's self. Not a
  scaffolding row, so RHP1-1 does not apply to it; noted, not changed.

## Item 2 (CPersistTraits<float>::TransferIn copies, R502-2): route "make the copy's body EQ" -> 2 units (one row each), no header change
- Base texts: NF505 V2 rows/00816000.cpp and NF506 V4 rows/00816150.cpp (the held letter respells: `virtual` Init + Leaf line); each
  batch's orig/ equals the landed source (diff, checked). Each unit = the letter respell + the copy fix.
- Route 1 first (rows/i2r1/: the stand-in body dropped, `TransferIn(..., T&)` declared, the PDB spelling): STRICT=0 HEAD PASS -> new
  DIFFER (324v324 / 406v406). Instruction diff (0x00816000, mnemonics only): 102 v 102 instructions; the first difference is the frame
  size (`sub esp` 0x28 -> 0x2c) and every esp-relative operand after it, plus two destructor calls reordered: with no visible body VC7.1
  gives the float value its own frame word instead of sharing the traits temporary's (as the 0x00816150 shape comment says). Route 1 fails.
- Route taken: make the copy's body EQ, row-local (no shared header): tools/fix_transferin.py replaces the 27-byte stand-in body
  (ParseFloatItem_X) with the landed owner 0x0040F7E0's statements, keeping the copy's spelling (QAE..PAM) and storage (strong,
  noinline) as HEAD's (the HP15 IS_THING_ALIVE precedent: body EQ, name unchanged). Row-local models added for that body: three
  CStringParser member declarations (ReadAsString / PeekNextItemType / ReadAsFloat), EParsedItemType, operator+(const char*, const
  CCharString&), CSymbolMap::FindSymbol, CPersistContext (PSymbolMap +4, PersistError, and the inline accessor PeekPSymbolMap).
  - First body try used the owner row's own accessor GetSymbolMap(): copy EQ, but that symbol is in no PDB set (R499-3b). Second try,
    the field read in place: copy NEQ (135 v 135, a register/order difference). Third (final): FableWin's inline
    ?PeekPSymbolMap@CPersistContext@@QBEPBVCSymbolMap@@XZ (engine/CPersistContext.h spells it the same): copy EQ.
- Prechecks: clang PASS HEAD rows + tests (evidence/i2/pre_head.log, before the locks), each new text (pre_new*.log).
- Grades HEAD v new: STRICT=0 RELOCATION_MATCH PASS both sides, both rows (work/g_i2n head, g_i2dn new); strict HEADER_POLICY both
  sides (not worse, RHP6-1); the strict list gains two SHARED_HEADER_AVAILABLE lines per row, CPersistContext and CSymbolMap (the
  models the genuine body needs; DEBT.tsv).
- Objects (evidence/i2/objcmp_*.txt): leaves raw-equal 324 v 324 / 406 v 406; the self QAE -> UAE (the letter respell); the copy's body
  27 -> 135 B; UND ParseFloatItem_X out, UND of the owner's six callees in (all PDB names in both sets: ??H@YI?AVCCharString@@PBDABV0@@Z,
  FindSymbol, PeekNextItemType, PersistError, ReadAsFloat, ReadAsString); DEF added: ?PeekPSymbolMap@CPersistContext@@QBEPBVCSymbolMap@@XZ
  (pick-any NOADDR, FableWin one-set PDB name: R504-4) and the pooled "Unable to find symbol " literal (pick-any data, retail's literal).
- pk_all --leaf=<the row's UAE self> (evidence/i2/pk/, `# leaf` names it): ?TransferIn@?$CPersistTraits@M@@QAEXAAVCPersistContext@@AAVCStringParser@@PAM@Z
  **NEQ (27 v 135) -> EQ (135 v 135) at 0x0040F7E0**, leafref y, both rows. The only NEQ left is the comment-list destructor
  ??1?$list@VCStringParserCommentBoundaries@... at 0x004046B0 (pick-any, leafref n, reach n), identical at HEAD (RHP6-4). So R502-2 is
  answered; the HP15 research HOLDS lines 34 / 35 (and the TransferIn part of line 49) close with these units.
- ??_7 / ??_R / ??_G: none in HEAD or new objects (vt7.py, symbol-table read). The `virtual` Init adds no table (no ctor / dtor body).
- Item 2 definer link, expected counts (R504-8), written while the job ran and before I read its output: set = the landed rows whose Leaf
  is a symbol the units gain as UND (0x009BA900 0x009BA6F0 0x0099F690 0x009BA650 0x009E5170 0x009BAA90) + the owner 0x0040F7E0 (HEAD
  compiles) + the two unit objects HEAD v new. HEAD: 1 duplicate (the stand-in TransferIn QAE..PAM, strong in both rows), new: the same
  1, added 0. Control (+ a copy of the new 0x00816000 object, strong externals Init UAE + that TransferIn): +1 new duplicate symbol
  (?Init@CPhysicalPrimitiveSphere@NHitLocations@@UAE...), the TransferIn duplicate gaining a third definer.
- Item 2 callee (evidence/i2/spec_i2.json, callee_abs.tsv): differential: 9 leaf pairs each side, pairs_same for both rows; absolute:
  the TransferIn pair names 0x0040F7E0, whose landed self is the QBE..PAM stand-in (split_fixable, 3 spellings: HEAD debt, not
  touched); the other pairs are HEAD's. Table: no change (every pair re-derives; TABLE_CHANGES.tsv header only). Hash-keyed lists: 0
  lines name 0x00816000 / 0x00816150 (grep -ic, three files).

## Tracker dry runs, expected moves (stated before the runs; catalog lines: none)
- hp17_getsubdef_trd: 0x007086F0 split_fixable (2 spellings: the PDB self + 0x007275C0's GetSubDef_007086f0 stand-in) -> agree_pdb
  (SPLIT_CLOSED, +1); 0x007275C0's rec unchanged (self ?OnCreate@CTCSimpleAppearanceMorph@@QAEXXZ either side); 0 NEW_SPLIT.
- hp17_r502_00816000 / hp17_r502_00816150: each agree_unverified -> agree_pdb (self QAE -> UAE, the PDB spelling; +1 each);
  0x0040F7E0 unchanged (split_fixable, 3 spellings: the rows still bind the QAE..PAM copy name); 0 NEW_SPLIT.

## Tracker results (work/trk, evidence/i1/trk.tsv, evidence/i2/trk_*.tsv; REPO_STABLE across each pair, the same repo state for all three)
- i1: SPLIT_CLOSED 0x007086F0 split_fixable 2 -> agree_pdb (1 spelling; binders 0x007070D0 + self), touched by both unit rows. +1.
- i2a: 0x00816000 agree_unverified -> agree_pdb (self UAE). +1. i2b: 0x00816150 agree_unverified -> agree_pdb. +1.
- 0 NEW_SPLIT in every run; nothing else moved. As stated.
- Units: UNITS/hp17_getsubdef_trd (007275c0 007086f0; TABLE_CHANGES 1 delete, apply_table --dry `{'delete': 1} misses 0`,
  multi-target 21 -> 21), UNITS/hp17_r502_00816000, UNITS/hp17_r502_00816150 (TABLE_CHANGES header only; --dry `{} misses 0`).
  orig/ = the landed files, checked equal to the HEAD payloads by mkunit17.py. Tests unchanged (self-contained flat copies; RHP11-3).
- T3: nf291's 0x007086F0 line (reason: the same-TU noinline stand-in body GetSubDef_007086f0 + port) is what hp17_getsubdef_trd answers:
  T3_CLOSED.tsv (R504-3). No T3 line names 0x007275C0, 0x00816000, 0x00816150 in its address / unit columns (nf420's line names
  0x0040F7E0 in its reason text only, keyed 0x00686240: not reserved, untouched).
- Holds answered (research HOLDS.tsv): line 30 (0x007275C0 R506-4), line 52 (HP16's 007275c0 007086f0), the 0x007275C0 part of line 48;
  lines 34 / 35 (0x00816000 / 0x00816150 R506-4) and the TransferIn part of line 49. Remaining in those family lines: 0x00582944,
  0x00757C90, 0x006A2540, 0x007F1930, 0x008E7A00 (GetSubDef) and the rest of line 49 (not mine).
- Locks 007275c0 / 007086f0 / 00816000 / 00816150 held for the units.

## Item 1 follow-on routes (not taken, brief)
- 0x00582944 / 0x00757C90 (T = CCreatureDef; owner 0x00485815): the same route as the pilot, but the genuine body is the size-mode
  specialization FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26 (as landed 0x008329B0 / 0x00839940) on engine/CCreatureDef.h;
  each row's local def models go to CDefPointer.h / CDefClassBase.h / CCreatureDef.h, any loop or entry read through the header's own
  accessors (this pilot's lesson: a local signed size() v the header's unsigned one moved the leaf); both rows already define the PDB
  name strongly at HEAD (a duplicate of the owner's strong `template <>`), so the owner joins as the pick-any instance in its own
  optimize mode (the 0x006D3EF0 form under the size pragmas), and pk must show EQ at 0x00485815 from each row.
- 0x008E7A00 (CSpecialEffectsDef, owner 0x00669580): header exists; same route; the row has a second leaf-referenced NEQ copy
  (?GetEffectFromString@CSpecialEffectsDef@@QBE_NABVCCharString@@AAJ@Z, BY_COPY.tsv) that needs its own route in the same unit.
- 0x006A2540 (CCarryingDef, owner 0x006A2FA0) / 0x007F1930 (CRumbleDef, owner 0x007F1EE0; its stand-in is even scoped to
  CThingBaseDef): need new T headers (StatGetTypeName + the members the leaves read): header-lane items first, then the same route.
- 0x007498E0 (CTCNoise::OnCreate) fits the same route: its NEQ copy is the non-template stand-in
  ?GetDef@CDefinitionManager@@QBE_NJPAV?$CDefPointer@VCThingNoiseDef@@@@@Z at 0x00749AC0 (25 v 108 B); the genuine body is the header's
  FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY template (108 B, noinline) on engine/CThingNoiseDef.h, whose instance is
  FableWin's ??$GetDef@VCThingNoiseDef@@@CDefinitionManager@@QBE_NJPAV?$CDefPointer@$$CBVCThingNoiseDef@@@@@Z (one set). The owner
  0x00749AC0 is address-named (split_unknown, ?GetDef_00749ac0@CDefinitionManager@@QAE_NJAAV?$CDefPointer@$$CBVCDefClassBase@@@@@Z),
  so it needs its respell to that name and the R495-1 join; the header notes the instance takes its TU's optimize mode at TU end.

## Item 3 (CDrawStatUpdates header, RHP16-2)
- New header work/inc_new/engine/NPlayerGui_CDrawStatUpdates.h (HEADERS/): opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES; public
  CDrawBase (engine/NPlayerGui_CDrawBase.h, retail 0x28) + Ego_r's members in order and type (long LastRenownChange, long
  LastMoralityChange, bool Initialised, std::vector<long> PreviousStats); no hand-written offsets; sizeof 0x40 asserted. Pins (comments,
  sibling form): ctor 0x0064E0A1 stores +0x28 / +0x2C / byte +0x30 / the vector at +0x34 then resize(6) 0x004433F0; reader
  0x00437930 stores +0x2C through PDrawStatUpdates (+0x1A8). Members: the four two-set names (ctor, ClearPrimitivesIfNecessary virtual,
  Update, Draw) declared; FableWin's five inline accessors (SetAsInitialised / SetRenownChange / SetMoralityChange / GetRenownChange /
  GetMoralityChange) with their one-line bodies; no destructor (0x00441B90 is the implicit one).
- Strict-flip census (static hdrpolicy.py, the grader's own check, 14 namer rows, inc_head v inc_new): 0 rows change warnings. The
  r449d check maps a class to engine/<Class>.h only, so the namespaced NPlayerGui_<Class>.h is invisible to it (as NPlayerGui_CDrawBase.h
  is today): the header flips no row. So "not worse" holds for every non-ported namer by construction.
- Denominator: 14 sources name the class (0x00644334 0x006443AC(comment only) 0x0064A060 0x00644393 0x0064E0A1 0x00441B90 0x00442CC0
  0x00439F20 0x0043B570 0x0043A080 0x00437930 0x0043A380 0x00439E00 0x00439070).
- Ported first (cheapest shapes, tools/port_dsu.py, rows/i3/): 0x00437930 (store through SetMoralityChange), 0x0043A080 (the local
  `class CDrawStatUpdates { void Update(); }` stub dropped for the header), 0x0064E0A1 (local std::vector / CDrawBase / class dropped:
  CDrawBase CTOR + VSLOTS + IMPLICIT_DTOR opt-ins, STLP_VECTOR_RESIZE_ONE_DECL for the out-of-line resize(6)).
- Prechecks: HEAD rows + tests PASS (0x0043A080's test TOOLCHAIN_ONLY in clang, then cl /Zs ZS_PASS, evidence/i3/zs_test.log); new rows
  PASS. **Departure (RHP4-7):** the three locks were claimed before 0x0043A080's test had its /Zs pass (the /Zs ran next, before any
  grade).
- Item 3 definer link / tracker, stated before the run (tools/link_hp17_i3.sh): set = 0x00442760 (its self
  ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ is the UND the new 0x0064E0A1 object gains through its table's slot 1) and 0x00644393
  (slot 0's self, the override) HEAD compiles + the three unit objects HEAD v new. Expected: HEAD 0, new 0, added 0 (the new
  symbols are pick-any: SetMoralityChange, ~CDrawBase, the STLport helpers; the table is a COMDAT). Control (+ a copy of the new
  0x0064E0A1 object; one strong external, the ctor self): exactly +1. Tracker: no self changes; expected 0 moves, 0 NEW_SPLIT
  (0x00442760's slot binding is table data, not a reloc_bindings line).
- Item 3 grades HEAD v new (work/g_i3n STRICT=0, g_i3s strict): 0x00437930 MATCH / MATCH both; 0x0043A080 RELOCATION_MATCH both,
  strict HEADER_POLICY both with the same 9 lines; 0x0064E0A1 RELOCATION_MATCH both, strict RELOCATION_MATCH both. Not worse anywhere.
- Objects (evidence/i3/objcmp_*.txt): leaves raw-equal (16 / 542 / 57 B). 0x00437930 adds one pick-any NOADDR
  ?SetMoralityChange@CDrawStatUpdates@NPlayerGui@@QAEXJ@Z (FableWin one-set PDB name, R504-4). 0x0043A080: no symbol difference at all.
  0x0064E0A1: table slot 1's UND ?EmptyVirtual_00442760@CDrawBase... (a made-up stand-in) -> ?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ
  (0x00442760's landed self), plus pick-any copies of the implicit ~CDrawBase (??1CDrawBase@NPlayerGui@@QAE@XZ, the PDB name), the
  STLport vector<long> / vector<CEnginePrimitiveHandle*> teardown helpers and UND _free; pk_all --leaf: 23 copies, 0 NEQ (one EQ at
  0x00CD2D0B, the rest NOADDR std:: / PDB names; RHP9-3).
- ??_7 (evidence/i3/vt_slots_0064e0a1.txt): ??_7CDrawStatUpdates@NPlayerGui@@6B@ defined by 0x0064E0A1 on both sides only (the other two
  objects define no ??_7 / ??_R / ??_G either side): definer set unchanged. Table 2 slots both sides (retail 0x0125A5F4: 2); slot 0
  ?ClearPrimitivesIfNecessary@CDrawStatUpdates@NPlayerGui@@UAEXXZ unchanged; slot 1 flips stand-in -> PDB self. No dropped-override
  control run (RULINGS_NEEDED HP17-4).
- Callee (evidence/i3/spec_i3.json): pairs_same for all three (0 / 26 / 3 leaf pairs). Table: no change (the ??_7 and resize lines
  witnessed by 0x0064E0A1, the 14 Update lines witnessed by 0x0043A080 re-derive); apply_table --dry `{} misses 0`. Hash-keyed lists: 0.
  T3: no line names the three addresses. HOLDS: research line 53 (0x00437920, HP16's twin) untouched.
- Definer link (evidence/i3/link): HEAD 0, new 0, added 0; control +1 exactly (the ctor self), as stated.
- Tracker (evidence/i3/trk.tsv, REPO_STABLE in the pair): no moves, 0 NEW_SPLIT, as stated. (This pair ran on a later repo state than
  items 1-2: the coordinator landed in between; orig/ of every unit re-checked equal to the landed files after it: 14 / 14.)
- equiv_check: the header is new and no landed row or header includes it, so the includer closure at HEAD is empty (0 rows); only the
  three unit rows include it, graded above. pin_asserts: not applicable (no old copy; its one assert is the plain sibling form).
- Stop rule: 3 of the 14 namers ported and all 3 grade; the other 11 were not attempted (context budget). Their sub-shapes are in
  DEBT.tsv: descriptive padded views (0x00439F20 0x0043A380 0x00439E00), a one-line local class over the shared CDrawBase (0x0043B570
  0x00439070: likely the cheap shape), the drawer's own methods on local CDrawBase / CPlayerGui models (0x00644393 0x00644334
  0x0064A060; 0x006443AC is a comment-only namer), the implicit-destructor pair (0x00441B90 0x00442CC0). Unit hp17_dsu_3 needs HEADERS/.
- Census (new spellings): the unit gains no new self; its only new external symbols are pick-any copies (the FableWin accessor, the PDB
  ~CDrawBase, STLport helpers) and slot 1's UND of 0x00442760's existing self. No inline body elsewhere in rebuild/include names the
  class (it is new), so RHP14-5's text-namer scope applies: the 14 namers above; the definer link covers the slot targets.

## Totals (expected tracker moves)
- hp17_getsubdef_trd (2 rows: 0x007275C0 + owner 0x007086F0): 0x007086F0 SPLIT_CLOSED -> agree_pdb (+1); nf291 T3 line closes.
- hp17_r502_00816000 (1 row): agree_unverified -> agree_pdb (+1). hp17_r502_00816150 (1 row): agree_unverified -> agree_pdb (+1).
- hp17_dsu_3 (3 rows, needs HEADERS/: the one new header): no tracker move (header + port, not worse; strict unchanged).
- 0 NEW_SPLIT in every run. Total +3 agree_pdb. No header edits for items 1-2 (they use existing headers and opt-ins only).
- Final checks: rebuild/include still equals work/inc_head; every UNITS/*/orig file equals the landed source / test now (14 / 14);
  apply_table --dry rerun on the current table for all four units (evidence/apply_table_dry_final.txt). The final repo scan lists the
  coordinator's landing files (functions.tsv, build_candidates.ps1, oracles, rebuild/candidates/manual) plus /home/user/FableDecomp/work
  (its mtime: my setup departure, see Setup; I moved both copies out, nothing of mine is left there).
- Tools added: dismn.sh (mnemonics-only disassembly of one symbol), fix_transferin.py, port_dsu.py, mkunit17.py, link_hp17.sh,
  link_hp17_i2.sh, link_hp17_i3.sh.

## Final checks (advisor)
- 0x007070D0's pick-any ??$GetSubDef<CTextureReplacementDef> copy (census object, pk_all --leaf=?UpdateGraphics@CTCHeroAttachableAppearanceModifiers@@AAEXXZ,
  evidence/i1/pk/pk_census_007070d0.tsv): EQ at 0x007086F0 (182 v 182); 0 NEQ in that object. So every copy of the owner's self in the
  link set is EQ (RHP5-9): the owner may go pick-any.
- Gained-DEF census (RHP11-5): the 46 `-> pickany` DEF symbols the five new objects gain, grepped -F against every `// Leaf:` line in
  rebuild/src/compiled and self_symbols.tsv: one hit, ??$GetSubDef@VCTextureReplacementDef... = 0x007086F0's own self (in the unit). No
  other gained copy is a landed self (??1CDrawBase@NPlayerGui@@QAE@XZ, the vector<long> members, the CDefPointer Release / Assign copies:
  0 hits).
- Unresolved by name (link logs, evidence/unresolved_summary.txt): item 1 HEAD 17 -> new 16 (gone: the stand-in callee), item 2 23 -> 22
  (gone: ParseFloatItem_X; the six new UNDs resolve against the census rows), item 3 32 -> 31 (gone: EmptyVirtual_00442760); 0 added in
  every set.
- +0x28 pin: 0x00437920 disassembled: `mov eax,[ecx+1A8h] ; mov ecx,[esp+4] ; mov [eax+28h],ecx ; ret 4`, as the header comment says.
- Accessors: only SetMoralityChange is exercised by a ported row (0x00437930); the other four FableWin inline accessors are declared
  with one-line bodies and unexercised (recorded in RULINGS_NEEDED HP17-3).
- ??_7 control (tools/vt_ctl3.sh, evidence/i3/vt_control_slots.txt): the new 0x0064E0A1 row compiled against root_new with
  FABLE_HDR_OVERLAY = a copy of the header without the ClearPrimitivesIfNecessary override (new side only, as the coordinator's gotcha
  says): slot 0 turns into ?ClearPrimitivesIfNecessary@CDrawBase@NPlayerGui@@UAEXXZ, slot 1 stays the PDB ClearPrimitives. So the
  reader sees the override and the table has retail's 2 slots: the RHP10-7 form is met; HP17-4 withdrawn; the unit stays hp17_dsu_3.
- 0x0043A080 objeq (evidence/i3/objeq_0043a080.txt): SYMS_EQUAL, SECTIONS_EQUAL: byte- and symbol-identical to HEAD (RHP13-2).
- SELF_SYMBOLS.tsv of hp17_getsubdef_trd: 0x007275C0's leaf_given column corrected to `OnCreate` (the payload leaf, HEAD's
  self_symbols form; the row has no `// Leaf:` line).
- Departures (RHP4-7), all: (1) the setup cp into /home/user/FableDecomp/work (moved out); (2) one command tried to write /tmp/x_h
  (outside my folder); the permission layer blocked it, nothing was written; (3) item 3 locks claimed before 0x0043A080's test /Zs.
- Items 1-2 grades ran on root_new while inc_new still equalled inc_head (the new header was written after them), and their tracker
  pairs ran before the coordinator's landing; item 3's pair after it. After NF510's landing (9ae61d0010): rebuild/include still equals
  inc_head and every UNITS/*/orig file equals the landed file (14 / 14); NF510's rows are not in any unit or link set of mine.
- Item 3 stated plainly: 3 attempted, 3 graded, 11 not attempted: a budget stop, not the stop rule.
