# Kit P4B_R24A: CIntelligentPointer<> constructors close (B4 0x0050F380, B5 0x00655145), the P4B_R23B const-T correction (0x00655180), and two NInventory::CTCInventoryBase self rows by autoport

PLAN6 producer P3 (lane B), queue line 1 (resume of PLAN5 kit P4B_R24A), bundled with the unit `group:NInventory::CTCInventoryBase`.
Proven and assembled by `respell_batch.py prep / build --headers --hand`; kit input `logs/P4B_R24A.tsv`, `logs/HAND.tsv`, edits `logs/edits.patch`.
Built at e7d4e2a498; gated at 67c34f06e3 (the commits between touch no staged path or included header): `KIT_P4B_R24A_GATES_PASS` (341 s, `logs/gate_P4B_R24A.log`).

## Rows and evidence
- **0x00655145** `CIntelligentPointer<const CThingPhysical>::CIntelligentPointer(const CThingPhysical*)` (self already PDB-spelt). Binders:
  - 0x006463FF `CQuestInfoElementBar::Update`: the row's local template keeps its shape; its ctor takes `T*`, and PThing and the local `found` are
    `CIntelligentPointer<const CThingPhysical>` (Ego_r CQuestInfoElementBar::PThing +61 `CIntelligentPointer<CThingPhysical const>`). Its calls to
    0x00655145 and 0x00655180 take the PDB spellings; the inline dtor / GetPItem copies are renamed (HAND, map only). objeq.
  - 0x00656B1B and 0x0064A450 (the two CQuestInfoElementBar constructors): the local `CIntelligentPointer_CThingPhysical` is retired for the shared
    header (`FABLE_RETAIL_CINTELLIGENTPOINTER` + `_CTOR_OUTOFLINE`); leafeq (the new object also emits the header's inline dtor copy, unreferenced).
- **0x0050F380** `CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CThingBuilding*)` (self already PDB-spelt). Definers / binders:
  0x00931010 `CAIStateGroup_MinionReactToCriminal::IsRunnable`, 0x00966930 `CAIStateGroup_TavernServer::InitStateGroup` (FORCEINLINE shape kept:
  `_ASSIGN_FORCEINLINE`), 0x00968E00 `CAIStateGroup_TavernKeeper::IsRunnable` retire their local `CIntelligentPointerBuilding` for
  `CIntelligentPointer<CThingBuilding>` with `_ASSIGN`. CThingBuilding stays incomplete in those TUs (a class body would gain a
  SHARED_HEADER_AVAILABLE warning for engine/CThingBuilding.h / CBaseObject.h), so each row supplies the (T*) constructor as an explicit
  specialization with the header's body less the static_cast: `template<> inline CIntelligentPointer<CThingBuilding>::CIntelligentPointer(CThingBuilding* p)
  { SetPItem((CBaseObject*)p); }` (FABLE_FORCEINLINE in 0x00966930), the same form as the header's own specializations. Leaf proof (leafeq) under the
  ctor and the `??_7` rename; the vftable COMDAT shrinks from the stand-in's 2 slots to the header class's 1.
- **0x00655180, correction of P4B_R23B (0 moves; coordinator ruling):** R23B landed `??4?$CIntelligentPointer@VCThingPhysical@@@@QAEAAV0@ABV0@@Z`. The
  correct spelling is `??4?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAEAAV0@ABV0@@Z` (FableWin.pdb; Ego_r layout of the assigned member PThing). The
  explicit instantiation, the catalog Module (CATALOG_EDITS.tsv), the manifest relabel (MANIFEST_RELABEL.tsv) and SELF_SYMBOLS change; 0x006463FF's
  call follows. The non-const spelling is then bound nowhere (TABLE_CHANGES delete; definer_check found no other definer). The record stays agree_pdb.
- **Autoport (2):** 0x005BC505 `NInventory::CTCInventoryBase::SetCanItemBeQuickAssigned` (guarded add-only opt-in `FABLE_RETAIL_NINVENTORYCTCINVENTORYBASE_SELFROWS_P4B_R24A`
  in engine/NInventory_CTCInventoryBase.h) and 0x005BC4C0 `NInventory::CTCInventoryBase::OnItemHighlighted` (no header edit). Step 4b: 680 includers of
  13 headers checked, 1 differs (the opt-in row).
- **NOHOME_BOOK.tsv (2):** the header class's `??_G` copy in the three CThingBuilding rows (slot 0 of 0x01244344, reached by the leaf) grades at
  0x0050F3A0 (landed self, the N1_E1FIX precedent); the non-const `??4` copy that 0x006A5950 / 0x006A5AF0 / 0x006A5D90 define (gate step 3d orphans once the
  correction removes its binding) grades at the byte-identical 0x00655180 body.
- **VT_ACCEPT.tsv (3):** 0x00931010 / 0x00966930 / 0x00968E00 keep GATE2 BAD only for their untouched local pointer stand-ins (Player / Object /
  Creature, retail vftable not found, as at HEAD); the ported CIntelligentPointer<CThingBuilding> table now matches retail 0x01244344 (expected verdicts in logs/).
- **DECISIONS.tsv (5, PDB).**

## Riders (no move claimed)
- **0x0064A450** (Codex RESERVED, C10_unknown_unverified): binding-only rider, coordinator ruling (P4B_R23A / 0x00A5A7D0 precedent). Only its callee
  spelling of 0x00655145 changes; its own self, tracker record and Codex decisions are untouched; leafeq. For plan5/codex/RIDERS.tsv:
  `0064a450  P4B_R24A  callee 0x00655145 respelt ??0CIntelligentPointer_CThingPhysical@@QAE@PAVCThing@@@Z -> ??0?$CIntelligentPointer@$$CBVCThingPhysical@@@@QAE@PBVCThingPhysical@@@Z (local stand-in retired for engine/CIntelligentPointer.h)`.
- **0x00966930** (P1-owned, plan6 queue batch:P1:A:008; P1 is on the link-blocker chunk): carried by P3 under the coordinator ruling; leafeq; no move.
- 0x00968E00 is in no producer's queue (reserved.py: free).

## LEFT
- 0x00655D04 `IS_THING_ALIVE<CIntelligentPointer<const CThingPhysical> >`: the template declaration in 0x006463FF draws a .drectve /alternatename
  directive (FINDINGS.tsv); the stand-in declaration stays.
- CTCInventoryBase: autoport compile failures 7 (005BC4DF, 005BCA87, 005BCAE3, 005BCE49, 005BCF51, 005BE119, 005BE62C), 005BC9C8 virtual slot unproven,
  005BCF4C SHARED (lanes C, CODEX); 14 binder records need declaration ports (thunk rows 0x005C2E63 / 0x005C2E25 / 0x005C2DFD / 0x0061A0B0 and stand-in
  classes); next CTCInventoryBase kit.
- Tool note: pipeline triage / autoport looked only for engine/<Class>.h; a two-line local patch also tries engine/<NS>_<Class>.h (243 such headers).

## Tracker moves: EXPECTED_MOVES.tsv
4 split_fixable -> agree_pdb: 0x0050F380, 0x00655145, 0x005BC4C0, 0x005BC505 (build's tracker check matches).

## Landing
- Queue subject: `land: two CIntelligentPointer constructors lose their last stand-in binders, two NInventory::CTCInventoryBase rows move onto the shared header, and P4B_R23B's operator= takes its const T, 4 tracker moves (kit P4B_R24A)`
- Body: `CQuestInfoElementBar::Update and both CQuestInfoElementBar constructors hold PThing as CIntelligentPointer<const CThingPhysical> on the shared CIntelligentPointer.h, so 0x00655145 loses its last stand-in binders; CAIStateGroup_MinionReactToCriminal::IsRunnable, CAIStateGroup_TavernServer::InitStateGroup and CAIStateGroup_TavernKeeper::IsRunnable retire their local CIntelligentPointerBuilding for CIntelligentPointer<CThingBuilding>, closing 0x0050F380. 0x00655180 (landed by P4B_R23B as the non-const instance) becomes CIntelligentPointer<const CThingPhysical>::operator=, the type Ego_r gives PThing. Autoport moves CTCInventoryBase::SetCanItemBeQuickAssigned and OnItemHighlighted onto engine/NInventory_CTCInventoryBase.h (guarded add-only opt-in). Built at e7d4e2a498: 4 moves split_fixable -> agree_pdb.`
