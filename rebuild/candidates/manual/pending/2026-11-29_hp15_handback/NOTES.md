# HP15 (2026-11-29) notes

## Setup
- work/inc_head, work/inc_new: copies of rebuild/include at start (diff -rq equal to the repo). work/root_head, work/root_new built by
  tools/mkroot.sh (every link `ln -sfn`; rebuild/include, rebuild/build, work/ point into this folder). Tools: HP14's copied,
  agentHP14 -> agentHP15.
- First repo scan after the roots: lists docs/pipeline/NAMING_QUEUE_PLAN.md and docs/HANDOFF.md only (mtimes after BRIEF.md: the
  coordinator's edits; I wrote neither). No path of mine.
- HEAD moved during setup to b4318fc150 (coordinator docs / dashboard commit at 21:22: README.md, rebuild/COVERAGE.*,
  landed_metrics.json); rebuild/include still diff -rq equal to work/inc_head; the four item-1 sources unchanged.
- Item 1 tracker, stated before the run: 0x00461DA1 split_fixable (2 spellings: its self + 0x00461D50's stand-in) -> closed (1 spelling);
  0x00461D50 / 0x0046C6F0 / 0x006EC4F0 / 0x0044C72B recs unchanged (three objects identical to HEAD; 0x00461D50 keeps its self);
  0 NEW_SPLIT.
- Item 1 definer link (0x00461D50; the unit gains UND ??4?$vector<EActionRegisteredType>::operator=, 0x00461DA1's Leaf), stated before the run (R504-8): set = 0x00461DA1 HEAD object + 0x00461D50 HEAD v new: 0 duplicates either side; control (+ a copy of the new 0x00461D50 object): exactly +1, ??4CCombatSequenceDef@@QAEAAV0@ABV0@@Z (its one strong external definition). HEAD leaves ??4CActionRegisteredTypeVector@@QAEAAU0@ABU0@@Z unresolved; new resolves the vector spelling against 0x00461DA1.

## Item 1 (RHP13-1): the four CCombatSequenceDef rows: DONE (4 of 4 ported; two units; no header change)
- Rows (rows/, UNITS/hp15_csd_assign = 0x00461D50, UNITS/hp15_csd_models = 0x0046C6F0 0x006EC4F0 0x0044C72B; orig = HEAD, checked):
  - 0x00461D50 operator=: the local CParentDefClassBase / CActionRegisteredTypeVector / CCombatSequenceDef models replaced by
    FABLE_RETAIL_DEF_CLASS_BASE + FABLE_RETAIL_STLP_VECTOR_ASSIGN + FABLE_RETAIL_CCOMBATSEQUENCEDEF and `#include "engine/CCombatSequenceDef.h"`.
  - 0x0046C6F0 Transfer: local enums / std::vector / CCombatSequenceDef replaced by the header (retail branch); the local CPersistContext
    (member template Transfer<T>(T&)) stays.
  - 0x006EC4F0 FillCombatSequenceList: local CCombatSequenceDef dropped for the header's retail class; the local CDefPointer reads
    IVRefCount (+0x04) and calls slot 1 Delete() (CIVCountedPointeeBase), the names the retail base gives the two words the stand-in
    called RefCount / Destroy; the local placement new dropped (VC7.1 <new>, which the header chain includes, has the same body); the
    local global __false_type kept, moved above the include (with it below, one pick-any COMDAT section changed place in the object).
  - 0x0044C72B InitAndCompile: the local `class CCombatSequenceDef { DEF_CLASS_REGISTRATION_INTERFACE }` dropped; the row (already
    FABLE_RETAIL_DEF_CLASS_BASE) defines FABLE_RETAIL_CCOMBATSEQUENCEDEF and includes the header (its Alloc spelling is the same).
- Prechecks: clang PASS for the 4 new rows, 4 HEAD rows, 3 tests; the 0x0044C72B test TOOLCHAIN_ONLY (VC7.1 <ostream>, ruling D1 /
  E1; the test is unchanged and self-contained) (evidence/i1/pre*.log).
- Static r449d (evidence/i1/static_warns.tsv): 0x00461D50 2 -> 0 (CCombatSequenceDef + CParentDefClassBase cleared); 0x0046C6F0 2 -> 1,
  0x006EC4F0 11 -> 10, 0x0044C72B 22 -> 21 (each loses the CCombatSequenceDef line; nothing added).
- Grades HEAD v new: strict: 0x00461D50 HEADER_POLICY -> RELOCATION_MATCH PASS (better); the other three HEADER_POLICY both (not worse;
  DEBT.tsv). STRICT=0: RELOCATION_MATCH PASS all four, both sides. Leaves raw-equal (81 / 112 / 697 / 8995 B).
- Objects (objeq: symbol names + every non-debug section incl. .drectve; evidence/i1/objcmp.txt, objeq_006ec4f0_b.txt): 0x0046C6F0,
  0x006EC4F0 (final text), 0x0044C72B SYMS_EQUAL + SECTIONS_EQUAL (byte- and symbol-identical to HEAD). 0x00461D50: only the
  UND callee ??4CActionRegisteredTypeVector@@QAEAAU0@ABU0@@Z -> ??4?$vector@W4EActionRegisteredType@@V?$allocator@W4EActionRegisteredType@@@std@@@std@@QAEAAV01@ABV01@@Z.
  No `??_7` / `??_G` in 0x00461D50's object either side; the other three emit the same symbols as HEAD (incl. 0x006EC4F0's local
  ??_7CCombatSequenceGeneric@@6B@), so the `??_7` definer set is unchanged by construction (identical objects).
- pk_all --leaf (evidence/i1/pk/, `# leaf` = each row's self): 0x00461D50 and 0x0046C6F0 define no copy; 0x006EC4F0 has two
  leaf-referenced NEQ copies (0x006F0EF0 GetDef stand-in, 0x006F42E0 _M_insert_overflow stand-in) and 0x0044C72B two (0x00412130
  ~vector<CWideString>, 0x004128A0 push_back), all four at HEAD too in identical objects: RHP13-2 (the objects are byte- and
  symbol-identical and the recs do not move), so these two rows land; the copies get hold lines with routes (HOLDS.tsv).
- Callee (evidence/i1/callee_*.tsv, reloc_identity incl. data refs): differential: 0x0046C6F0 / 0x006EC4F0 / 0x0044C72B pairs_same
  (9 / 15 / 159 pairs); 0x00461D50 one pair changes (stand-in -> PDB). Absolute for 0x00461D50: both pairs name the target's Leaf
  (0x00461DA1 ??4?$vector..., 0x00431ED0 ??4CParentDefClassBase@@QAEAAV0@ABV0@@Z; self_symbols.tsv has neither, R507-4).
- Table: one replace (UNITS/hp15_csd_assign/TABLE_CHANGES.tsv); the other three rows' table lines all re-derive unchanged (pairs_same).
  No line of the four in datum_witnesses / einit_anchors / einit_thunks.
- Census: no self changes, no new self; the only new symbol is an UND of 0x00461DA1's existing self. RHP14-5 does not apply.
- Definer link (evidence/i1/link): 0x00461DA1 HEAD object + 0x00461D50 HEAD v new: 0 duplicates either side; control +1 exactly as
  stated (??4CCombatSequenceDef@@QAEAAV0@ABV0@@Z); HEAD leaves ??4CActionRegisteredTypeVector@@QAEAAU0@ABU0@@Z unresolved, new resolves
  the vector spelling against 0x00461DA1.
- Tracker (evidence/i1/trk.tsv, sandbox): SPLIT_CLOSED 1 (0x00461DA1 split_fixable 2 -> agree_pdb), nothing else moves, 0 NEW_SPLIT
  (as stated). agree_pdb +1.
- T3: nf303's 0x00461DA1 line (STANDIN 1: the stand-in binder) is what hp15_csd_assign answers: T3_CLOSED.tsv (R504-3). No T3 line
  names the four rows.
- Tests: unchanged (self-contained flat copies; RHP11-3 debt). Locks: the four taken (LOCKS.txt).
- 0x00461D50 comment fix (FableWin.pdb, not Ego_r): regraded the final text: strict RELOCATION_MATCH PASS, STRICT=0 RELOCATION_MATCH PASS; object identical to the first new object (evidence/i1/objeq_00461d50_commentfix.txt). The nf303 T3 close is on 0x00461DA1, a callee of the unit (column 2), not a unit row: coordinator please confirm R504-3 covers it. The `??_7` gate for item 1 is argued from identical symbol sets (no `??_7` in 0x00461D50 either side; the other three objects symbol-identical), with no planted control run.

## Item 2 (R502-2 copies by shared stub)
### Family 1: GetSubDef (6 rows: 0x00582944 0x00757C90 0x006A2540 0x007275C0 0x007F1930 0x008E7A00): ROUTE WRITTEN, no unit
- No-compile checks: (1) all five owners (0x00485815 CCreatureDef, 0x006A2FA0 CCarryingDef, 0x007086F0 CTextureReplacementDef,
  0x007F1EE0 CRumbleDef, 0x00669580 CSpecialEffectsDef) define their PDB self as a non-inline `template <>` explicit specialization:
  strong. (2) T headers: engine/CCreatureDef.h, CTextureReplacementDef.h, CSpecialEffectsDef.h carry StatGetTypeName; CCarryingDef and
  CRumbleDef have no header. (3) engine/CDefClassBase_GetSubDef.h already holds the genuine template body (plain, a
  FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE variant, and a CCreatureDef size-mode specialization under
  FABLE_RETAIL_CDEFCLASSBASE_CREATURE_OWNER_SIZE_PASS26, used by landed 0x008329B0 / 0x00839940).
- Pilot route 1 (make the local stub a declaration; lock 0x00582944): NF505 V2's new text with the strong same-TU stand-in body of
  GetSubDef<CCreatureDef> (and its stand-in callee) removed, the member template kept declaration-only. STRICT=0: HEAD RELOCATION_MATCH
  PASS -> new DIFFER (137v137); objcmp: leaf not raw-equal; the object loses the strong NEQ copy and binds the owner's PDB spelling.
  So the visible body is what holds the leaf (as the rows' own comments say: VC7.1 sees that the out pointer is only written through).
  Route 1 fails for this family; route 3 (a shared declaration) gives the same text as route 1.
- Route (HOLDS.tsv): route 2 only: each row includes the GENUINE visible body (CDefClassBase_GetSubDef.h, the NOINLINE variant, or the
  size-mode specialization for CCreatureDef) over the retail CDefClassBase / CDefPointer / T headers, so its copy is the real
  instantiation (pk EQ at the owner's address); that needs (a) the row's local def models (CRefCounted / CDefPointeeBase /
  CDefPointer / CDefClassBase / T) ported to the shared headers with the leaf raw-equal (the rows force-inline their local CDefPointer
  copy / dtor in size TUs: a shared-CDefPointer port must reproduce that), (b) new engine/CCarryingDef.h and engine/CRumbleDef.h
  (StatGetTypeName + the members the leaves read), (c) each strong owner joining its row's unit (strong `template <>` -> the header's
  pick-any instance), else every new pick-any copy meets a strong owner (R495-1). 0x00582944 / 0x00757C90 define a STRONG
  GetSubDef<CCreatureDef> at HEAD already (a strong duplicate of 0x00485815's at HEAD). Not a shared-header body change, but a
  six-row + five-owner port: not attempted past the pilot (budget; advisor cap). Lock 0x00582944 released.
### Family 2: IS_THING_ALIVE (2 rows: 0x007E00D0, 0x008D29C0): route "make the copy's body EQ": DONE (pk EQ)
- Both rows' same-TU stand-in IS_THING_ALIVE bodies were `return thing && !dead;` (24 B, setcc); retail 0x0043DBD0 / 0x0040DCE0 (21 B)
  is engine/ThingAlive.h's two-return shape (`if (thing != 0) { if (!dead) return true; } return false;`). Only the stub body text
  changes (row-local; no header change): rows/i2/007e00d0.cpp (from NF506 V4's new text), rows/i2/008d29c0.cpp (from HP11 hp11_cgst's).
  Locks 0x007E00D0, 0x008D29C0 taken.
- STRICT=0: HEAD, pending (the held new texts) and new all RELOCATION_MATCH PASS; strict HEADER_POLICY HEAD and new (not worse).
  Leaves raw-equal pending v new and HEAD v new (858 / 484 B). objcmp pending v new: the only difference is the copy's body (24 -> 21 B).
- pk_all --leaf on the new objects (evidence/i2/pk/, `# leaf` = the row's self): 0x007E00D0: IS_THING_ALIVE<CThingPlayerCreature*>
  0x0043DBD0 NEQ -> EQ; 0x008D29C0: ?IS_THING_ALIVE@@YI_NABQAUCThingNative@@@Z 0x0040DCE0 NEQ -> EQ. No NEQ copy left in either object
  (the remaining copies: 0x0040F020 / 0x006804C0 LowerBound EQ, 0x00411570 EQ, the rest NOADDR, as pending).
- Family 2 tracker, stated before the run: 0x007E00D0 (self QAE -> UAE) and 0x008D29C0 (rtti_identified, self CGameScriptThingMethods QBE -> CGameScriptThing UBE) each -> agree_pdb; 0 NEW_SPLIT.
- Departure: the family-2 base tracker run ran in the foreground (`( ... ) & wait`), not as a launched background job; no compile ran beside it.
- Family 2 definer link, stated before the run (R504-8): set = the text namers of the two new selves' members (0x007E0520 for CTCTeleporter::FrameUpdate; 0x008D1890 / 0x008D1B80 / 0x008D1DD0 / 0x008D21B0 for CGameScriptThing::MsgIsHitBySpecialAbilityFrom, compile-only, no lock) + the two HEAD v new objects: 0 duplicates added; control (+ a copy of the new 0x008D29C0 object): +3, its strong externals: the self ?MsgIsHitBySpecialAbilityFrom@CGameScriptThing@@UBE..., and the two strong same-TU stand-ins ?IS_THING_ALIVE@@YI_NABQAUCThingNative@@@Z and ?Compare_00411570@@YIJPBD0@Z (pk_all kind strong); pick-any copies are not reported.
- Family 2 gates (each row its own unit: UNITS/hp15_r502_007e00d0, UNITS/hp15_r502_008d29c0; orig = HEAD, checked; tests unchanged):
  - Callee (evidence/i2/callee_*.tsv): differential pending v new pairs_same (29 / 9 pairs); HEAD v new pairs equal too (mkspec15:
    29 / 9 same). Absolute: the DIFF_AT_LANDED / NO_SELF lines are the original units' HEAD debt, unchanged by the body edit.
  - Objects pending v new: SYMS_EQUAL; the only section difference is the copy's body (objcmp BODY_DIFF 24 -> 21). HEAD v new: the self
    respell (QAE -> UAE; CGameScriptThingMethods QBE -> CGameScriptThing UBE) plus that body. No `??_7` in either new object.
  - Table: every pair re-derives as at HEAD; no add / delete (TABLE_CHANGES.tsv headers only); the tracker sandbox removed 0 lines.
    No line in datum_witnesses / einit_anchors / einit_thunks.
  - Tracker (evidence/i2/trk_fam2.tsv): 0x007E00D0 agree_unverified -> agree_pdb, 0x008D29C0 rtti_identified -> agree_pdb, as stated;
    0 NEW_SPLIT. (+2 agree_pdb.)
  - Definer link (evidence/i2/link): HEAD v new 0 duplicates either side, 0 added; control +3 exactly as stated.
  - New-spelling census: text namers only (CTCTeleporter rows naming FrameUpdate: 0x007E0520 + the tests; CGameScriptThing rows naming
    MsgIsHitBySpecialAbilityFrom: 0x008D1890 / 0x008D1B80 / 0x008D1DD0 / 0x008D21B0). rebuild/include hits for
    MsgIsHitBySpecialAbilityFrom: the CGameScriptThing.h / CScriptThing.h declarations and inline CQ_* script bodies calling
    `Me.MsgIsHitBySpecialAbilityFrom(...)` on CScriptThing (a virtual call on the base: no CGameScriptThing symbol). By RHP14-5 an
    inline-body hit asks for R507-3's grouping; I did not run it (the 384 text namers are CScriptThing callers; HP11's census of the
    same family stands). Coordinator: confirm or ask for the grouped census.
  - T3: nf306 (0x0040DCE0) names 0x008D29C0 in its reason text only (not reserved); its reason (the stand-in is defined same-TU under a
    non-PDB name) is not answered by this unit (the body is EQ now, the name is still the stand-in's). No T3 line names 0x007E00D0.
  - HOLDS: the research HOLDS.tsv lines for 0x007E00D0 and 0x008D29C0 (R502-2) are answered by these units.
- Families stop rule: two families done (GetSubDef: route written; IS_THING_ALIVE: 2 units). Locks 0x007E00D0 / 0x008D29C0 held for the
  units.
- Departure: item 3's second equiv_check pass (real + token, gcc cpp over the 207-row closure) ran in the foreground (bash eq3.sh); no compile beside it.
- Item 3 tracker, stated before the run (catalog lines applied first): 0x00437660 / 0x00437D00 / 0x004379B0 / 0x00437A10 / 0x00437A00 split_fixable (2 spellings: the stand-in ?Run@T@@QAEXXZ self + the callers' PDB spelling) -> agree_pdb each (+5); the five callees gain a binder (0x0064E978 / 0x00649952 / 0x00644587 / 0x0064D92A / 0x00657240) and stay or become agree_pdb; 0 NEW_SPLIT.
- Departure: the item-3 tracker sandbox run ran in the foreground (timeout 900, no compile beside it).
- Item 3 definer link, stated before the run (R504-8): set = the text namers of the five new selves (0x0069E980 0x00629C40 0x00644587 0x00629B10 0x0055D180 0x00657230; no rebuild/include inline body names them: the new lines are declarations, RHP14-5) + the five callee rows whose Leaf the unit gains as UND (0x0064E978 0x00649952 0x00644587 0x0064D92A 0x00657240), HEAD compiles, with the unit's HEAD v new objects: HEAD carries ?Run@T@@QAEXXZ in the 5 unit objects (4 duplicate lines), new 0, added 0; control (+ a copy of the new 0x00437660 object): exactly +1, ?DrawReceivedItems@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (its one strong external; the ??C CCountedPointer copy is pick-any).

## Item 3 (MiniMap rest): 5 of 7 landed-ready (stop rule not hit); 0x00437800 / 0x00437930 not attempted (sub-shapes as HP14's)
- Headers (HEADERS/, HEADERS.diff; add-only, 0 removed lines):
  - engine/CPlayerGui.h: FABLE_RETAIL_CPLAYERGUI_HP13_DECLS extended (RHP7-6) with DrawReceivedItems(const CEnginePrimitivePrepareInfo&),
    DrawBettingHUD(const CEnginePrimitivePrepareInfo&), OnEventAttack(), ToggleQuickAccessCharge(long, bool); plus a
    `#ifdef FABLE_RETAIL_CPLAYERGUI_HP13_DECLS / class CEnginePrimitivePrepareInfo; / #endif` forward declaration after the
    DRAWPREPAREPRIMITIVES one (the retail class branch had the type only under that opt-in).
  - engine/NPlayerGui_CDrawTargetInfo.h: new FABLE_RETAIL_NPLAYERGUI_CDRAWTARGETINFO_HP15_DECLS: `void OnEventAttack();` (0x00644587).
  - engine/NPlayerGui_CDrawQuickAccessIcons.h: new FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_HP15_DECLS: `void ToggleCharge(long, bool);` (0x0064D92A).
  - engine/NPlayerGui_CDrawNPCName.h: new FABLE_RETAIL_NPLAYERGUI_CDRAWNPCNAME_HP15_DECLS: `bool IsShowingScreenshotMessage();` (0x00657240).
  - Every declared spelling is in Ego_r.pdb and FableWin.pdb (grep -cF 1 / 1). Non-virtual only.
- pin_asserts: 0 pins (no unpinned assert moves). equiv_check (S = this folder; closure hclosure 207 rows): inc_head v inc_new: 2 rows
  differ, 0x00437860 and 0x00437880 (the landed HP13_DECLS users: the block they define grew); re-proved HEAD v new: strict
  RELOCATION_MATCH PASS both sides, objeq SYMS_EQUAL + SECTIONS_EQUAL (evidence/i3/reprove_objeq.txt). Planted tokens (one per edited
  header, unconditional inside each include guard): 207 of 207 closure rows flag (0 unexplained).
- Rows (rows/i3/, tools/gen_mm15.py, HP14's 0x00437830 template): 0x00437660 DrawReceivedItems, 0x00437D00 DrawBettingHUD,
  0x004379B0 OnEventAttack, 0x00437A10 ToggleQuickAccessCharge (forward-declares `enum EXboxControllerButton;`, the drawer header's
  member type that engine/CGamePlayerInterface.h declares only under FABLE_RETAIL_EXPRESSION_FRAME), 0x00437A00 IsShowingScreenshotMessage.
  Retail shape of each: `mov ecx,[ecx+d] ; jmp` (11 B). Prechecks: clang PASS (rows, HEAD rows, tests; evidence/i3/pre*.log).
- Grades HEAD v new: STRICT=0 RELOCATION_MATCH PASS all five both sides; strict: 0x00437660 / 0x00437D00 / 0x00437A00 PASS both,
  0x004379B0 / 0x00437A10 HEADER_POLICY -> RELOCATION_MATCH PASS (better). Leaves raw-equal (11 B). Objects: self DEF ?Run@T@@QAEXXZ ->
  the PDB self; UND stand-in Run_<addr>@Sub -> the callee's PDB self; one pick-any ??C CCountedPointer<drawer> operator-> copy each
  (pk_all --leaf: NOADDR, not leaf-referenced; FableWin.pdb names; RHP1-3 / RHP3-4 / R504-4).
- Callee (evidence/i3/callee_*.tsv): differential: each row's one pair changes stand-in -> PDB; absolute: SELF x3 (self_symbols), and
  0x00644587 / 0x0064D92A NO_SELF in self_symbols but their Leaf lines are the bound spellings (R507-4).
- Table: 4 adds (0x00649952 / 0x00644587 / 0x0064D92A / 0x00657240 had no line; 0x0064E978's pair already has its line, witness
  0x00439070, so none for 0x00437660); the stand-in pairs were never tabled. No line in the hash-keyed lists. No T3 line names the
  five or their callees.
- Callers already bind the five PDB selves (0x0069E980 x2, 0x00629C40, 0x00629B10, 0x0055D180): the tracker closes each split.
- Tracker (evidence/i3/trk.tsv; CATALOG lines applied): 5 SPLIT_CLOSED -> agree_pdb, the four callees gain a binder (stay agree_pdb),
  0 NEW_SPLIT (as stated). CATALOG.tsv: 6 lines (three auto-re names + Module relabels).
- Item 4 definer link, stated before the run: 0x006B0780 HEAD object + 0x007232E0 HEAD v new: 0 duplicates either side; control (+ a copy of the new 0x007232E0 object): exactly +1, ?OnCreate@CTCPhysicsLight@@UAEXXZ; HEAD leaves ?OnCreate@CTCPhysicsBase_Calls@@QAEXXZ unresolved, new resolves ?OnCreate@CTCPhysicsBase@@UAEXXZ against 0x006B0780 (if that object defines it). Item 4 tracker, stated: 0x006B0780 split_fixable 3 -> 2 spellings (narrowed; 0x00724010's ?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ remains), 0x007232E0 unchanged, 0 NEW_SPLIT.
- Item 3 definer link (evidence/i3/link): HEAD 4 ?Run@T@@QAEXXZ duplicate lines among the 5 unit objects, new 0, added 0; control +1
  exactly as stated (?DrawReceivedItems@CPlayerGui@@...). Census objects: 10 HEAD compiles (census_cc, catalog flags), all rc 0.
- Unit: UNITS/hp15_minimap_4 (5 rows; needs HEADERS/ first). 0x00437800 (CDrawGuildSeal decl in its _PASS23 branch with deque /
  CFadeInFadeOutBase prerequisites) and 0x00437930 (no CDrawStatUpdates header; RHP12-2 generator first) not attempted: HP14's
  sub-shapes and routes stand (evidence/ITEM3_SUBSHAPES.tsv of HP14).

## Item 4 (0x007232E0's direct call): DONE (unit hp15_ctcpl_oncreate_direct)
- Row (rows/i4/007232e0.cpp, from the landed HP14 text): the CTCPhysicsBase_Calls stand-in struct and Base() dropped; `Base()->OnCreate()`
  -> `CTCPhysicsBase::OnCreate()` (the opt-in FABLE_RETAIL_CTCPHYSICSBASE_VIRTUALS declares it; a qualified call is direct). Lock taken.
- Grades HEAD v new: strict RELOCATION_MATCH PASS both; STRICT=0 RELOCATION_MATCH PASS both. Leaf raw-equal 62 B. Object: the pick-any
  scaffolding COMDAT ?Base@CTCPhysicsLight@@QAEPAUCTCPhysicsBase_Calls@@XZ (non-PDB) and its section are gone; UND
  ?OnCreate@CTCPhysicsBase_Calls@@QAEXXZ -> ?OnCreate@CTCPhysicsBase@@UAEXXZ (both PDB sets). No `??_7`, no copy (pk_all --leaf:
  no function besides the leaf; evidence/i4/pk.tsv).
- Callee (evidence/i4/callee.tsv): differential: one pair changes (stand-in -> PDB); absolute: SELF at 0x006B0780 and 0x006AFE00;
  DELTA_NOTIONAL_ZERO datum NO_SELF (unchanged).
- Table (UNITS/hp15_ctcpl_oncreate_direct/TABLE_CHANGES.tsv): delete the stand-in line; the PDB pair already has its line (witness
  0x0075B2D0). No line in the hash-keyed lists.
- Definer link (evidence/i4/link): 0x006B0780 HEAD object + HEAD v new: 0 duplicates, 0 added; control +1 exactly as stated; HEAD leaves
  ?OnCreate@CTCPhysicsBase_Calls@@QAEXXZ unresolved, new resolves ?OnCreate@CTCPhysicsBase@@UAEXXZ against 0x006B0780.
- Tracker (evidence/i4/trk.tsv): 0x006B0780 SPLIT_NARROWED 3 -> 2 (the remaining rival is 0x00724010's ?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ,
  the same route: a qualified CTCPhysicsBase::OnCreate() in 0x00724010 under the opt-in, next item), 0 NEW_SPLIT, as stated.
- T3: nf303's 0x006B0780 line (STANDIN 1, WRONGCLASS 1): this unit answers the STANDIN binder only. Pull for the run and restore
  (R497-3) with the reason naming what is left: WRONGCLASS 1 (0x00724010's ?BaseOnCreate@CTCPhysicsStandard@@QAEXXZ). Not closed.
- Census of the new callee spelling: the unit only gains an UND of 0x006B0780's existing self; no new self, no new member declaration.

## Totals (expected tracker moves)
- Item 1: +1 agree_pdb (0x00461DA1 split closed). Item 2: +2 agree_pdb (0x007E00D0, 0x008D29C0). Item 3: +5 agree_pdb (splits closed).
  Item 4: 0x006B0780 narrowed 3 -> 2 (no count change). 0 NEW_SPLIT in every run. Total +8 agree_pdb.
- Units (each a land_scripted run dir under UNITS/): hp15_csd_assign (1), hp15_csd_models (3), hp15_r502_007e00d0 (1),
  hp15_r502_008d29c0 (1), hp15_minimap_4 (5, needs HEADERS/), hp15_ctcpl_oncreate_direct (1).
- Repo scan at hand-back: README.md, rebuild/COVERAGE.*, landed_metrics.json, rebuild/oracles/{reloc_bindings,self_symbols}.tsv, rebuild/candidates/manual (new batch dirs), docs/HANDOFF.md, NAMING_QUEUE_PLAN.md: the coordinator's landings / docs (HEAD moved b4318fc150 -> 4a6e4f3bf7 during the pass); none written by me. rebuild/include still equals work/inc_head. The tracker base for items 2-4 was rerun after the oracle change (work/trk2/base); item 1's base and new ran on the same repo state.

## Final checks (advisor)
- Hash-keyed lists: no line names 0x00437660 / 0x00437D00 / 0x004379B0 / 0x00437A10 / 0x00437A00 / 0x007232E0 (grep -ic, three files).
- Family 2 bases: NF506 V4's orig/007e00d0.cpp and HP11 hp11_cgst's orig/008d29c0.cpp are equal to the landed sources now, so the held
  texts start from HEAD.
- HEADERS/ does not change the input of items 1, 2 and 4: no row text of theirs defines FABLE_RETAIL_CPLAYERGUI_HP13_DECLS or any
  *_HP15_DECLS macro (grep: 0 hits), so the grades taken while inc_new still equalled inc_head stand.
- Old self spellings of family 2: reloc_bindings.tsv binds neither ?FrameUpdate@CTCTeleporter@@QAEXXZ nor the
  CGameScriptThingMethods QBE spelling (0 lines).
- Item 3: no new object emits `??_7` (objcmp: the only DEFs are the self and the pick-any ??C copy).
- 0x00437800 / 0x00437930: skipped for context, not measured this pass; HP14's routes stand (an add-only CDrawGuildSeal declaration
  in NPlayerGui_CDrawGuildSeal.h's _PASS23 branch with its deque / CFadeInFadeOutBase prerequisites; a CDrawStatUpdates header first).
- Departures (RHP4-7): the landed tests of 0x00582944, 0x007E00D0 and 0x008D29C0 were not prechecked before their grades (the tests are
  unchanged); item 3's locks were claimed before its test prechecks (the tests then passed clang). Three foreground runs are recorded
  above. evidence/*/link keep the linked .dll / .map images (as HP14's hand-back does).
