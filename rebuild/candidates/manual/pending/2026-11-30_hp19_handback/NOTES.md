# HP19 (2026-11-30) notes

## Setup
- Tools copied from HP18's hand-back tools/ (every agentHP18 path rewritten to agentHP19; c31w/ untouched and unused).
  work/inc_head and work/inc_new: `cp -r` of rebuild/include (diff -rq equal at copy time); work/root_head, work/root_new by
  tools/mkroot.sh (every link `ln -sfn`). The new side compiles through root_new (its include is work/inc_new); no FABLE_HDR_OVERLAY
  is set on the HEAD side. Items 1 and 2 needed no header change (inc_new == inc_head for them).
- Repo scan after the roots (`find -newer BRIEF.md`): only the coordinator's landing files (README.md, COVERAGE.*, landed_metrics.json,
  NAMING_QUEUE_PLAN.md, HANDOFF.md); nothing of mine.

## Item 1 (0x00686240's TransferIn<float> copy, RHP18-1)
- Lock 0x00686240 (HEAD row + test prechecked PASS before the lock: work/pre_head_i1.log).
- Spelling 1 (rows/i1/00686240.cpp, the hp18_transferin form of 0x00816000): the local CSymbolMap / CPersistContext models dropped
  for engine/CPersistContext.h (FABLE_RETAIL_CPERSISTCONTEXT + _PEEKPSYMBOLMAP) and engine/CSymbolMap.h (the landed
  FABLE_RETAIL_CSYMBOLMAP_HP18_DECLS, FindSymbol declaration only); the local CStringParser's PeekNextItemType returns the global
  enum EParsedItemType (local `enum EParsedItemType { PARSED_ITEM_STRING = 2 }`, as 0x00816000); the strong
  `__declspec(noinline)` copy becomes `inline __declspec(noinline)` with the statements of CPersistTraits.h
  FABLE_RETAIL_CPERSISTTRAITS_FLOAT_TRANSFERIN_BODY (PeekPSymbolMap()->FindSymbol(name, symbolValue)); auto_inline(off/on) kept.
  The linked test (rows/i1/00686240_test.cpp) gets the same callee respell (EParsedItemType PeekNextItemType, FindSymbol(name, long&)).
  Prechecks of the new texts PASS (work/pre_new_i1.log).
- pk_all `--leaf=<the CEntry self>` (the row's Leaf line is the prefix `?TransferIn@`; the full self
  ?TransferIn@?$CPersistTraits@UCEntry@CAppearanceModifierGraphics@@@@QAEXPAVCPersistContext@@PAVCStringParser@@PAUCEntry@CAppearanceModifierGraphics@@@Z
  is what the `# leaf` line names; evidence/i1/pk_{head,new}_00686240.txt): the float copy **NEQ strong (135 v 135) -> EQ pick-any
  (135 v 135) at 0x0040F7E0**, leafref y both. The other copies NOADDR pick-any (operator==, the SLONG inline, + PeekPSymbolMap new).
- objcmp (evidence/i1/objcmp_00686240.txt): leaf raw-equal (639 v 639); DEF PeekPSymbolMap pick-any added; the AAM copy strong ->
  pick-any (body differs: now EQ); UND Lookup(name, long*) -> FindSymbol (PDB), PeekNextItemType QAEJXZ -> QAE?AW4EParsedItemType@@XZ (PDB).
- Grades HEAD v new (work/g_i1n STRICT=0, g_i1s strict): STRICT=0 RELOCATION_MATCH PASS both (test PASS); strict HEADER_POLICY both,
  4 lines (CStringParser, CSymbolMap, CPersistContext, CAppearanceModifierGraphics) -> 2 lines (CStringParser,
  CAppearanceModifierGraphics): not worse (evidence/i1/strict/).
- Definer link, expected before the run (R504-8; tools/link_i1.sh): set = HEAD census objects (catalog flags, work/census/) of every
  landed namer of the float self (0x0040F7B0 0x005663C0 0x005DC8B0 0x005DCA60 0x006159A0 0x00678760 0x009E81E0 0x009E84D0 0x0040F7E0
  0x00816000 0x00816150) and the callee selves (0x009E5170 0x009BA900 0x009BAA90 0x0099F690 0x009BA650 0x009BA6F0 0x009BA790
  0x004115A0 0x0099EAE0 0x009E2590) + 0x00686240 HEAD v new. Expected: HEAD has the QAE..AAM line (0x00686240 strong v the pick-any
  copies) plus whatever the census rows already share; new = HEAD minus that line; added 0. Control (+ a copy of the new 0x00686240
  object, whose one strong external definition is the CEntry self): exactly +1 added, that symbol.
- Tracker dry run, expected before the run: 0 moves (the leaf's 5 relocation pairs are identical HEAD v new; 0x00686240 witnesses no reloc_bindings line), 0 NEW_SPLIT.
- Definer link result (evidence/i1/link/unit.txt, control.txt): **HEAD 2, new 1, added 0** (the QAE..AAM line head_00686240 v
  00678760 gone; the one left, ??1CCharString 0x0099EAE0 v 0x0099F690, is between two census callee objects, the same both sides);
  control: exactly +1 added, the CEntry self (copy v new object). As stated.
- `??_7` (evidence/i1/vt7.txt; RHP16-4 form): neither object defines or references any ??_7 / ??_R / ??_G (symbol-table read; the
  TU has no virtuals); a new-side plant (work/plant/vt_plant.cpp, a destructor-only probe class) shows the reader lists its ??_7.
  The object diff is explained symbol by symbol above; leaf raw-equal.
- Callee (evidence/i1/callee/, reloc_identity.check, data references included): differential: leaf 5 v 5 pairs, pairs_same; the copy
  (at 0x0040F7E0) 7 v 7 pairs, exactly two change, at the same targets: ?Lookup@CSymbolMap@@QBE_NABVCCharString@@PAJ@Z ->
  ?FindSymbol@CSymbolMap@@QBE_NABVCCharString@@AAJ@Z (0x009E5170) and ?PeekNextItemType@CStringParser@@QAEJXZ ->
  ?PeekNextItemType@CStringParser@@QAE?AW4EParsedItemType@@XZ (0x009BA900). Absolute: HEAD's PeekNextItemType pair read
  DIFF_AT_LANDED; new: every pair is the target's self (SELF), or NO_SELF only where self_symbols.tsv has no line while the target
  row's Leaf is exactly the pair's symbol (0x009E5170 FindSymbol, 0x009BAA90 PersistError, 0x009BA650 ReadAsFloat). Hard 0.
- Table: 0x00686240 witnesses no reloc_bindings line (column 3); the stand-in Lookup line at 0x009E5170 is witnessed by 0x009AD410
  (not this unit) and QAEJXZ has no line. TABLE_CHANGES empty; apply_table --dry: `{} misses 0`, multi-target 21 -> 21.
- Hash-keyed lists (datum_witnesses / einit_anchors / einit_thunks, grep -i): 0 lines for 0x00686240.
- Census: no new name. The row gains one pick-any DEF, ?PeekPSymbolMap@CPersistContext@@QBEPBVCSymbolMap@@XZ (as HP18's rows; no
  Leaf / self_symbols line, R504-4 PDB name); its other DEF change is the AAM copy strong -> pick-any under an unchanged name
  (HP18's census of that name, RHP18-2, now reads: no NEQ emitter left). The two UND respells are PDB names (both sets) and the
  targets' Leaf lines.
- Tracker dry run (work/trk/i1*, evidence/i1/trk.tsv; REPO_STABLE): **0 moves, 0 NEW_SPLIT**, as stated (0x00686240 stays
  split_unknown: 0x00686200 binds another spelling at it, untouched; agree_pdb 31,906 both).
- T3: nf420 (keyed 0x00686240, the only line naming it in any column) is what the unit answers (the strong TU-mate copy is gone;
  the copy is pick-any and EQ): it closes (T3_CLOSED.tsv, R504-3). Run land_scripted with REL=nf420.
- Unit **UNITS/hp19_transferin_686240** (rows.txt 00686240; head/payload.json; orig/ = HEAD row + test, checked equal to the HEAD
  payload by mkunit17.py; tests/00686240_test.cpp; TABLE_CHANGES header only).
- Self (R507-4): the tracker's HEAD rec dump (work/trk/i1_head/status/rec.json) gives 0x00686240's self_leaf as the full CEntry symbol
  above, which agrees with the self pk was run with; the unit's SELF_SYMBOLS.tsv line is HEAD's self_symbols line verbatim (column 4
  the Leaf line's prefix `?TransferIn@`; the unit does not change the self).
- R508-1: no other landed source or test includes 0x00686240's file (grep of rebuild/src and rebuild/tests: 0 hits).
- **Item 1 result: spelling 1 works; landed-ready, no header change. Expected tracker move 0; the definer link loses its last
  TransferIn duplicate; RHP18-1's HOLDS line for 0x00686240 closes.**

## Item 2 (0x0057D8BE's LowerBound copy, then the binder unit, RHP18-4)
- The shared header exists: engine/CVectorMap.h, and it already carries the fix as a landed opt-in,
  FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26 (an explicit `template<> inline __declspec(noinline)`
  CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> >::LowerBound with the generic body, "the caller includes this
  definition before its size-optimised row body"; defined by 8 landed rows, e.g. 0x005CD4C4 / 0x005CDA50 / 0x00832260). The cause of
  the NEQ copy: the row's `#pragma optimize("y", off)` / `("s", on)` stand above its CVectorMap.h include, and a template instance
  takes the TU's mode at its end (GOTCHAS 2026-11-24), so the copy was a frame-pointer size-mode body (64 B) where retail's is speed
  (60 B). No header change.
- Lock 0x0057D8BE (HEAD row + test prechecked PASS before the lock: work/pre_head_i2.log).
- Spelling 1 (rows/i2/0057d8be.cpp = HP18's hp18_renown_binder text, i.e. the AddRenownChange respell, plus): the
  `#define FABLE_RETAIL_STLP_BITSET_TEST_DECL` / `#include "engine/CVectorMap.h"` pair moved above the size pragmas, with
  `#define FABLE_RETAIL_CVECTORMAP_COMPONENT_LOWERBOUND_OWNER_PASS26` (R490-1: a landed opt-in on a header the row already includes).
  Precheck PASS (work/pre_new_i2.log). The test is HP18's unchanged flat copy (RHP11-3).
- pk_all `--leaf=?AddRenown@CTCHeroStats@@QAEXJ@Z` (the row's Leaf line; `# leaf` names it; evidence/i2/pk_{head,new}_0057d8be.txt):
  the LowerBound copy **NEQ (64 v 60) -> EQ (60 v 60) at 0x0040F020**, pick-any, leafref y; the self_symbols address 0x006804C0
  (the same name's second landed address, a pre-existing one-name-two-addresses line) reads ADDR_CONFLICT(EQ). The only NEQ left is
  ?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z at 0x004118C0 (12 B, pick-any, leafref n, reach n, identical at HEAD: RHP6-4).
- objcmp (evidence/i2/objcmp_0057d8be.txt): leaf raw-equal (210 v 210); the only symbol change is the UND
  ?SetRenownChange_00437920@CPlayerGui@@QAEXJ@Z -> ?AddRenownChange@CPlayerGui@@QAEXJ@Z (HP18's respell); the only body change is the
  LowerBound copy (64 -> 60 B). No symbol gained or lost otherwise.
- Grades HEAD v new (work/g_i2n STRICT=0, g_i2s strict): RELOCATION_MATCH PASS both (test PASS); strict HEADER_POLICY both with the
  **same six lines** (CHeroStatsDef, CGameDefinitionManager, CTBaseSingletonNoDefaultAlloc, CPlayerGui, CTCBase, CTCHeroStats;
  evidence/i2/strict/): not worse (RHP6-1, debt as HP18 booked).
- Definer link, expected before the run (R504-8; tools/link_i2.sh): set = HEAD census objects (work/census2/, catalog flags) of the
  AddRenownChange self 0x00437920 and its twin 0x00437930, the two LowerBound Leaf rows 0x0040F020 / 0x006804C0, the 8 landed rows
  that define the PASS26 explicit LowerBound (0x00832260 0x0093EF30 0x005ACEDA 0x00625AF0 0x005CD4C4 0x005CDA50 0x0079F970
  0x00659625) and the callee selves (0x0057AAD9 0x0057CAE9 0x007B7CD0 0x006869D0 0x00410DE0) + 0x0057D8BE HEAD v new. Expected:
  new = HEAD's duplicate lines exactly (the unit gains no defined symbol: the LowerBound copy is the same pick-any name), added 0;
  control (+ a copy of the new object, whose one strong external definition is ?AddRenown@CTCHeroStats@@QAEXJ@Z): exactly +1, that.
- Tracker, expected before the run (catalog: 0x00437920's Module already reads CPlayerGui at HEAD, HP18's relabel landed): 0x00437920
  split_fixable -> agree_pdb (+1), 0x0057D8BE no move, 0 NEW_SPLIT.
- Definer link result (evidence/i2/link/unit.txt, control.txt): **HEAD 0, new 0, added 0**; control: exactly +1, ?AddRenown@CTCHeroStats@@QAEXJ@Z
  (copy v new object). As stated.
- `??_7` (evidence/i2/vt7.txt; RHP16-4 form): neither object defines or references a ??_7 / ??_R / ??_G (the row's classes have no
  defined ctor / dtor); the plant (work/plant/vt_plant.obj) shows the reader lists its ??_7. Leaf raw-equal; the object diff is the
  one UND and the LowerBound body.
- Callee (evidence/i2/callee/): differential: leaf 8 v 8 pairs, exactly one changes (?SetRenownChange_00437920@CPlayerGui@@QAEXJ@Z ->
  ?AddRenownChange@CPlayerGui@@QAEXJ@Z, both at 0x00437920); the LowerBound copy has no relocations. Absolute: the new pair is SELF
  (0x00437920's landed self); the other seven are unchanged from HEAD: SELF (UpgradeRenownLevel, bitset::test), NO_SELF where the
  target row's Leaf is exactly the pair (0x007B7CD0, 0x006869D0, 0x0040F020; 0x013B8790 is a datum, not landed), and one HEAD-same
  DIFF_AT_LANDED at 0x0057AAD9 (self_symbols lists the stand-in ?GetPercentageThroughRenownLevel@CTCHeroStats_Retail@@QBEMXZ; this
  row binds the PDB name; HEAD debt at that address, untouched). Hard 0.
- Table: four lines witnessed by 0x0057D8BE; three re-derive from the new object (GetPercentageThroughRenownLevel 0x0057AAD9,
  UpgradeRenownLevel 0x0057CAE9, CTCOverheadDisplay::AddRenownChange 0x007B7CD0); one no longer reproduces:
  replace SetRenownChange_00437920 -> AddRenownChange at 0x00437920 (TABLE_CHANGES.tsv). apply_table --dry: `{'replace': 1} misses 0`,
  multi-target 21 -> 21 (evidence/i2/apply_table_dry.txt).
- Hash-keyed lists: 0 lines for 0x0057D8BE. T3: no line names 0x0057D8BE or 0x00437920 in any column.
- Tracker dry run (work/trk/i2*, evidence/i2/trk.tsv; REPO_STABLE): **exactly one move, 0x00437920 split_fixable -> agree_pdb
  (SPLIT_CLOSED), 0 NEW_SPLIT**, as stated.
- Unit **UNITS/hp19_renown_binder** (rows.txt 0057d8be; head/payload.json and orig/ checked equal to HEAD by mkunit17.py; TABLE_CHANGES
  one replace; SELF_SYMBOLS from the Leaf line, as HP18's; HEAD self_symbols has no line for it). **It supersedes HP18's
  hp18_renown_binder: land this one, not both.**
- R502-2 is met on the new object: its only leaf-referenced copy is EQ; the remaining NEQ copy (HasTC) is not leaf-referenced and HEAD
  identical (RHP6-4). So RHP18-4's hold no longer applies and the unit is not a narrowing.
- **Item 2 result: spelling 1 works, landed-ready, no header change; +1 agree_pdb (0x00437920).**
- Tracker totals: agree_pdb 31,907 at HEAD (after NF512's landing) -> 31,908.

## Item 3 (0x0043B570 with the implicit-destructor rows 0x00441B90 / 0x00442CC0)
- **Mechanism, measured first (no lock):** HEAD census object of 0x00441B90 (work/census3/, its retail-shaped local model: CDrawBase
  with no destructor and a real vector<CEnginePrimitiveHandle>), pk_all `--leaf=??1CDrawStatUpdates@NPlayerGui@@QAE@XZ` with
  --addrs for the three no-table names (work/addrs_i3.tsv: ??_G -> 0x00442CC0, ??1 -> 0x00441B90, DeleteData -> 0x004437C0;
  evidence/i3/pk/pk_headA_00441b90.txt): the leaf is 67 B and **DeleteData<CDrawStatUpdates> is EQ (23 v 23) at 0x004437C0**, ??_G
  EQ (30) at 0x00442CC0. So retail's out-of-line call is the inliner's size decision: the implicit ~CDrawStatUpdates is large
  because the implicit ~CDrawBase (handle loop + free) expands into it. On the DSU header with CDrawBase's default branch
  (`~CDrawBase();` declared out of line, vector<CEnginePrimitiveHandle*>), ~CDrawStatUpdates is 27 B and inlines (HP18's 41 B).
  **The fix is not in NPlayerGui_CDrawStatUpdates.h but in the CDrawBase branch the TU uses: the landed opt-ins
  FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_IMPLICIT_DTOR + _HANDLES** (16 landed rows use them, e.g. the DeleteData rows 0x00443640 and the
  ??_G row 0x00442D50). No header change.
- Locks 0x00441B90, 0x00442CC0 (HEAD rows + tests prechecked PASS before the locks: work/pre_i3.log); the two tests are flat
  self-contained copies (RHP11-3), unchanged.
- **0x00441B90** (rows/i3/00441b90.cpp): the row-local STLport / CDrawBase / CDrawStatUpdates models replaced by
  NPlayerGui_CDrawBase.h (+HANDLES, +IMPLICIT_DTOR, with DEF_CLASS_BASE / CENGINEPERSISTENTPRIMITIVEBASE as 0x00442D50),
  CEnginePrimitiveHandle.h, NPlayerGui_CDrawStatUpdates.h, CCountedPointer.h; the HEAD explicit instantiations kept.
- **0x00442CC0** (rows/i3/00442cc0.cpp): self respelled from the stand-in
  ?CLandscapeBackgroundPatch_vector_deleting_destructor@CLandscapeBackgroundPatch@@QAEPAXI@Z to FableWin.pdb
  ??_GCDrawStatUpdates@NPlayerGui@@QAEPAXI@Z (0x01A8C2E0; first of the FableWin ??_G run whose order retail keeps: 0x00442CC0 <
  landed 0x00442D50 CDrawDamage (FableWin 0x01A8C3A0) < 0x00442E60 < 0x00443010 < 0x004430F0; the destructor it calls is 0x00441B90's
  landed self); written in the landed 0x00442D50 form. Ego_r has no ??_G names; Ego_d carries the class's ??_7 / ??_R only.
- First compile of both (work/obj_i3/; 0x00441B90 then without HEAD's `template class` line, restored since): pk --leaf with the
  addrs file: 0x00441B90 leaf raw-equal (67 v 67; evidence/i3/objcmp_00441b90.txt), ??_G EQ 30 at 0x00442CC0, DeleteData EQ 23 at
  0x004437C0; 0x00442CC0 leaf ??_G: its ??1 copy EQ 67 at 0x00441B90 (leafref y), DeleteData EQ 23; every other copy EQ or NOADDR.
- **0x0043B570 prediction, written before its compile (advisor):** spelling = the DSU header (local one-line class dropped) + the
  TU switched to CDrawBase IMPLICIT_DTOR + HANDLES. Expected from HEAD's pk table (HP18 evidence/i3/pk/pk_head_0043b570.tsv):
  DeleteData<CDrawStatUpdates> EQ 23 (as 0x00441B90's object); the ~19 sibling DeleteData copies NEQ 23 v 63 whose local models have
  no members needing destruction should go EQ 63 (the handle loop inlined, as retail); but the eleven copies EQ at 23 B whose retail
  destructor is out of line (CDrawHealth, Stamina, MiniMap, Perceivers, QuestInfo, GuildSeal, QuickAccessIcons, AbilityButtons,
  MeleeActionButtonEffects, SpiritTargetingCursor, 2DText) sit on `_body` pad models, so their implicit destructors become the
  handle loop alone, small enough to inline: predicted EQ -> NEQ (63 v 23), reach y. If so the row holds (R502-2), and the per-class
  list is the written difference. The leaf itself should not move (the CDrawBase ctor is declared, not expanded).
- Lock 0x0043B570 (HEAD row clang PASS, its test `cl /Zs` ZS_PASS before the lock: work/pre_i3c.log, pre_i3c_zs.log). **Try 1**
  (rows/i3/0043b570.cpp): + FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES / _IMPLICIT_DTOR / FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES, the
  DSU header included after CMainGameComponent.h, the one-line local CDrawStatUpdates dropped. Precheck PASS.
- **Try 1 result** (pk --leaf with the addrs file, --tsv: evidence/i3/pk/pk_{head,new}_0043b570.tsv; objcmp evidence/i3/objcmp_0043b570.txt):
  - leaf raw-equal (3661 v 3661); symbol changes: + pick-any ??1CDrawBase (now implicit, inline; was UND), the per-TU `?A0x` hash of
    the anonymous GUI_FONT_NAME (path-dependent; normalised by land_scripted), and 100 copy bodies.
  - **CDrawStatUpdates: every copy EQ**: DeleteData EQ 23 v 23 at 0x004437C0 (reach y), ??1 NEQ 5 v 67 -> **EQ 67 v 67** at 0x00441B90
    (reach n -> y), ??_G EQ 30 at 0x00442CC0, Reset EQ 103. So the spelling that keeps retail's out-of-line call is found, and it
    is the CDrawBase branch, not a DSU-header change.
  - Siblings, exactly as predicted: **20 DeleteData copies NEQ -> EQ** (AutoPickups, BettingHUD, CombatMultiplier, Crime, Experience,
    FishingGame, LetterBoxBlackBars, Money, Morality, MouseCursor, NPCName (33 -> 76 EQ), ProjectileTargetingCentre, ReceivedItems,
    Renown, ScreenFade, ScriptScreenText, SpiritScores, SpiritsHealth, TargetInfo, WorldTime) and **11 EQ -> NEQ (63 v 23, reach y)**:
    2DText 0x00444D70, AbilityButtons 0x004439C0, GuildSeal 0x004454E0, Health 0x00443500, MeleeActionButtonEffects 0x00443AA0, MiniMap
    0x00445350, Perceivers 0x00443820, QuestInfo 0x00445370, QuickAccessIcons 0x00443890, SpiritTargetingCursor 0x00443B00, Stamina
    0x00443520. Damage / HighlightingTargetingCursor stay NEQ (63 v 76). The ??1 / ??_G copies of the siblings stay NOADDR / NEQ.
  - The difference (no bytes): those eleven classes have members needing destruction in retail, so their destructors are large and
    called out of line (23-byte DeleteData); the row's one-line local models carry only `_body` pads, so on the retail CDrawBase their
    implicit destructors are just the handle loop and VC7.1 inlines it (63 B). First differing instruction class: the out-of-line
    `call ??1CDrawX` becomes the inlined loop (load start / finish, virtual destructor call through slot 0 with `push 0`, free).
  - **0x0043B570 holds (R502-2 reach flips; RHP6-4 does not cover EQ -> NEQ).** No second try in the row: a second spelling inside
    one TU cannot give CDrawBase two destructor forms, and the only DSU-header alternative is a user-declared ~CDrawStatUpdates
    (ruled out). Its route: the eleven siblings on their real members (NPlayerGui_<Class>.h exists for 8 of them; MiniMap, Perceivers,
    2DText have no header), i.e. the r449d NPlayerGui mapping / header port, not this brief. HOLDS line.
- 0x00441B90 / 0x00442CC0 do not need 0x0043B570: the tie is RHP5-9 on ??_GCDrawStatUpdates, and 0x0043B570's HEAD object already emits
  that copy EQ (30 at 0x00442CC0; and DeleteData EQ). So the two rows go as their own unit (hp19_dsu_dtor) and 0x0043B570 stays.
- Unit hp19_dsu_dtor (0x00441B90, 0x00442CC0). Grades HEAD v new (work/g_i3n STRICT=0, g_i3s strict; evidence/i3/strict/): STRICT=0
  RELOCATION_MATCH PASS both rows both sides (tests PASS); strict **HEADER_POLICY -> RELOCATION_MATCH PASS** for both (better).
- New-name census (??_GCDrawStatUpdates; R508-2 / RHP14-5): HEAD census objects of all 16 source text namers of CDrawStatUpdates
  (work/census3/; evidence/i3/census_dsu_syms.txt): the ??_G is defined only by 0x0043B570 and 0x00441B90 (both pick-any, both EQ 30
  at 0x00442CC0 under pk with the addrs file), ??1 by the same two (0x0043B570's 5 B NEQ copy, not leaf-referenced, reach n: HEAD
  debt of 0x00441B90's unchanged self, RHP6-4) and UND in 0x00442CC0; DeleteData by the same two, EQ. No inline body in
  rebuild/include deletes a CDrawStatUpdates by name: a ??_G needs the complete class, which only the DSU header or a local model gives,
  and every such row is a text namer. So RHP5-9 reads every copy EQ: the self lands pick-any (it is a COMDAT).
- Definer link, expected before the run (R504-8; tools/link_i3.sh): set = HEAD census objects of the 14 other text namers + 0x00442D50
  (sibling ??_G form) + the two unit rows HEAD v new. Expected: new = HEAD's duplicate lines (every DSU symbol the rows define is
  pick-any; 0x00442CC0's HEAD strong stand-in self has no other definer in the set), added 0. Control (+ work/plant/dtor_plant.obj,
  whose one strong external definition is ??1CDrawStatUpdates@NPlayerGui@@QAE@XZ): exactly +1, that symbol against a pick-any copy.
- Definer link result (evidence/i3/link/): **HEAD 1, new 1, added 0** (the one line, ?PeekGuiDef@CPlayerGui 0x00439070 v 0x0043B570,
  is between two census objects, the same both sides); control: exactly +1, ??1CDrawStatUpdates (plant v 0x0043B570's pick-any copy).
  As stated.
- `??_7` (evidence/i3/vt7.txt; RHP16-4 form): no ??_7 / ??_R / ??_E in the four objects (HEAD and new of both rows; an implicit
  destructor stores no vptr, so no table is emitted); the plant shows the reader lists its ??_7. Leaf raw-equal (0x00441B90); 0x00442CC0
  grades its new self RELOCATION_MATCH.
- Callee (evidence/i3/callee/): differential: 0x00441B90 1 v 1 pair (free 0x00BFEA14), 0x00442CC0 2 v 2 pairs (??1CDrawStatUpdates
  0x00441B90, operator delete 0x00BFE9BC), identical. Absolute: ??1 is 0x00441B90's Leaf (NO_SELF only for want of a self_symbols line);
  free / operator delete are library targets. Hard 0.
- Table: the one line either row witnesses (??1CDrawStatUpdates -> 0x00441B90, witness 0x00442CC0) re-derives from the new object.
  TABLE_CHANGES empty; apply_table --dry `{} misses 0`, 21 -> 21. No line binds the old stand-in self (it is a shared made-up name
  that many rows use as their own self; R501-4: not a binding). Hash-keyed lists: 0 lines for both addresses.
- T3: no line names 0x00441B90 or 0x00442CC0 in its address or unit column. (nf432's family line mentions 0x0043B570 in its reason
  text only; 0x0043B570 is held anyway.)
- Catalog (CATALOG.tsv, applied first in the dry run): 0x00442CC0 `_global::ScalarDeletingDtor_00442cc0` ->
  NPlayerGui::CDrawStatUpdates::`scalar deleting destructor', Module _global -> NPlayerGui::CDrawStatUpdates (the 0x00442D50 form).
- Name: ??_GCDrawStatUpdates@NPlayerGui@@QAEPAXI@Z is in FableWin.pdb only (Ego_r has no ??_G names); with RHP15-1 suspended no
  descriptive line is added (RULINGS_NEEDED HP19-2 for the record).
- Tracker dry run, expected before the run: 0x00442CC0 -> agree_pdb (+1; from its HEAD stand-in status), 0x00441B90 no move,
  0 NEW_SPLIT.
- Tracker dry run (work/trk/i3*, evidence/i3/trk.tsv; REPO_STABLE; catalog line applied first): **0x00442CC0 standin -> agree_pdb**
  as stated, 0x00441B90 no move, 0 NEW_SPLIT, and **one move not stated: 0x00443080 standin -> agree_unverified**. Cause: 0x00443080
  and 0x00442CC0 were the only two self_symbols lines with the shared made-up self
  ?CLandscapeBackgroundPatch_vector_deleting_destructor@CLandscapeBackgroundPatch@@QAEPAXI@Z; with 0x00442CC0 off it, the name has one
  address, so the tracker no longer reads it as a shared stand-in. 0x00443080's row and object are untouched (coordinator: confirm
  the move is acceptable or hold the unit until 0x00443080's own ??_G is named; it sits in the same ??_G run). Totals: agree_pdb
  31,907 -> 31,908, standin 8,451 -> 8,449, agree_unverified 3,727 -> 3,728.
- Unit **UNITS/hp19_dsu_dtor** (rows.txt 00441b90 00442cc0; head/payload.json and orig/ checked equal to HEAD by mkunit17.py;
  CATALOG.tsv; TABLE_CHANGES header only; tests unchanged).
- Header gates: no header was edited in any item (HEADERS/ empty, HEADERS.diff empty), so equiv_check, the token plant and pin_asserts
  have nothing to cover; every opt-in used is a landed one on a header the row includes (R490-1).
- Lock 0x0043B570 released (held row, no unit).
- **Item 3 result: the out-of-line spelling found (the retail CDrawBase branch, no header change); 0x00441B90 + 0x00442CC0
  landed-ready (+1 agree_pdb, 0x00443080 side move); 0x0043B570 held on 11 sibling flips after one try (a second in-row spelling is
  impossible: one TU has one CDrawBase), with the difference written.**

## Totals
- hp19_transferin_686240 (0x00686240): 0 tracker moves; T3 nf420 closes (REL=nf420); the last TransferIn definer-link duplicate goes.
- hp19_renown_binder (0x0057D8BE; supersedes hp18_renown_binder): 0x00437920 split_fixable -> agree_pdb (+1); one table replace.
- hp19_dsu_dtor (0x00441B90, 0x00442CC0): 0x00442CC0 standin -> agree_pdb (+1); 0x00443080 standin -> agree_unverified; catalog relabel.
- Expected agree_pdb: 31,907 (HEAD after NF512) -> 31,909 with both units; 0 NEW_SPLIT in every run.
- Departures: none beyond those written (the first 0x00441B90 compile without HEAD's `template class` line, restored and recompiled
  before the grades; an apply_table.py invocation without arguments that exited at argv before reading the table; nothing written).
  Every write went to absolute paths under my folder; no git, no rm.

## Follow-up gates after the advisor's review (item 3 unit, item 1 rerun)
- Item 1 tracker rerun after NF512's landing (work/trk/i1b*, evidence/i1/trk_post_nf512.tsv; REPO_STABLE): 0 moves, 0 NEW_SPLIT,
  agree_pdb 31,907 both.
- hp19_dsu_dtor link rerun, expected before the run (R504-8; tools/link_i3b.sh): the set gains the HEAD census objects of the landed
  rows at the addresses of the pick-any copies the new objects carry: 0x004437C0 (DeleteData<CDrawStatUpdates>; its landed row's Leaf
  reads `OnDie`, a label to check), 0x00440C40 (~vector<CEnginePrimitiveHandle>, no Leaf line), 0x00CD2D0B (~vector<long>; Leaf a
  stand-in ReleaseFirstMember_00cd2d0b) and the census control 0x0043A570 (~CPlayerGui). ??1CDrawBase has no landed row (no Leaf
  line anywhere). Expected: new = HEAD's DUP tuples exactly (none involving a DSU symbol: the rows' copies are pick-any and their
  names are not those rows' strong selves), added 0; control (+ dtor_plant.obj): exactly +1 tuple, ??1CDrawStatUpdates.
- Link rerun result (evidence/i3/link/unit2.txt, control2.txt; 20 objects): **HEAD 1, new 1 (the same PeekGuiDef tuple), added 0**;
  control +1 tuple, ??1CDrawStatUpdates (plant v 0x0043B570). No tuple involves a DSU symbol or the four added rows. As stated.
- Census control (R508-2; evidence/i3/census_control_syms.txt): 0x0043A570 (~CPlayerGui, a CPlayerGui.h includer and not a text
  namer, which destroys PDrawStatUpdates) defines ??1CCountedPointer<CDrawStatUpdates> and the two ~vector copies, but none of the three
  DSU names (??_G, ??1CDrawStatUpdates, DeleteData<CDrawStatUpdates>): the reading agrees with the argument.
- 0x00441B90 evidence redone on the final object (with HEAD's `template class` line): pk (evidence/i3/pk/pk_new_00441b90.txt): every
  copy EQ (??_G 30 at 0x00442CC0, DeleteData 23 at 0x004437C0, Reset 103, both ~vector) or NOADDR (33, std internals and ??1CDrawBase,
  none leaf-referenced); objcmp (evidence/i3/objcmp_00441b90.txt): leaf raw-equal 67; only std internals re-spelled by the shared
  STLport (pick-any, NOADDR).
- 0x00442CC0 objcmp2 HEAD v new (evidence/i3/objcmp_00442cc0.txt): leaf 30 v 30 raw-equal; the strong stand-in self goes; gained DEFs
  are all pick-any: the self ??_G (FableWin), ??1CDrawStatUpdates (EQ at 0x00441B90, leafref), DeleteData (Ego_r + FableWin; EQ at
  0x004437C0), ??1CDrawBase (FableWin; NOADDR, not leaf-referenced), both ~vector (EQ at 0x00440C40 / 0x00CD2D0B) and std internals
  (NOADDR, not leaf-referenced); UND _free added (the inlined dealloc's target, a library function).
- Strict leaf (LANDVERIFY_STRICT_LEAF=1, work/g_i3sl): 0x00442CC0 and 0x00441B90 RELOCATION_MATCH PASS.
- apply_table --dry rerun on all three units after NF512's landing: `{} misses 0`, `{'replace': 1} misses 0`, `{} misses 0`; 21 -> 21.
- The ??_G second source: `egod_tu.txt` (cited by 0x00442D50) is not on this machine (find over /); ghidra_out/egod_carved_names.tsv
  has only the class's ??_7 / ??_R records. So the name stays FableWin-only plus the retail ??_G-run order (HP19-2).
- Finding: the landed row at 0x004437C0 (00/44/CTCMapwho_OnDie_004437c0.cpp) is a stand-in, self `@OnDie@4` calling a local
  `Cleanup_00441b90`; retail 0x004437C0 is DeleteData<CDrawStatUpdates> (Reset 0x00444590 stores it; the HP19 rows' DeleteData copy is
  pk EQ there, 23 v 23; Ego_r + FableWin name). NAME_FIXES.tsv line; not edited (not in this brief).
- work/ cleaned with clean.py (tracker sandboxes; 781 MB -> 50 MB total).
