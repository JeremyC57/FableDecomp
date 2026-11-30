# HP21 (2026-11-30) notes

## Setup
- Tools: HP20's hand-back tools/ copied, every agentHP20 path rewritten to agentHP21 (67 files; tools/c31w keeps its agentC31W read
  paths and is not used for writes). work/inc_head and work/inc_new: `cp -r` of rebuild/include at 02:13 (diff -rq equal); work/root_head,
  root_new by tools/mkroot.sh (`ln -sfn` only). The new side compiles through root_new; FABLE_HDR_OVERLAY is unset on every compile.
- Repo scan after the roots (`find -newer BRIEF.md`): .git and docs/HANDOFF.md only (the coordinator's; nothing of mine).
- New tools: edit_i1.py, row_i1.py, job_hp21_i1.sh, eq_hp21_i1.sh, link_hp21_i1.sh, mkspec_hp21.py (callee TSVs -> trk_sandbox spec).

## Item 1: 0x00724010's GetAirResistance (F513-1, R513-2) -- READY, unit UNITS/hp21_airres_724010 + HEADERS/ (CTCPhysicsBase.h)
- PDB: ?GetAirResistance@CTCPhysicsBase@@QBEMXZ, Ego_r (egor_pdb_names 14163, 006ec640) and FableWin (67183, 0246e5a0). rebuild/include had
  0 hits for the identifier.
- **Header (add-only, new opt-in, RHP15-6):** engine/CTCPhysicsBase.h gains FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE in GETMASS's form on
  both branches, each block right after that branch's GETMASS block: retail branch `public:` + `float GetAirResistance() const; // 0x006AFDE0`
  (the access there is already public: line 294's `public:` and no label between it and GETMASS outside opt-ins), flat branch the bare
  declaration (GETMASS's flat form, inside the public run). Every assert in the file is already FABLE_STATIC_ASSERT_AT: pin_asserts pinned 0.
  HEADERS/rebuild/include/engine/CTCPhysicsBase.h + HEADERS.diff. The opt-in lands with its first definer 0x00724010 (RHP20-2).
- **Row:** rows/i1/00724010.cpp = HEAD + `#define FABLE_RETAIL_CTCPHYSICSBASE_GETAIRRESISTANCE` beside its opt-ins (above the first include,
  RHP14-4), the local `float GetAirResistance();` in `struct CTCPhysicsStandard` dropped (the body's `GetAirResistance()` now names the
  base member), and a 3-line HP21 comment. Test unchanged (flat self-contained copy, RHP11-3). Prechecks: HEAD row + test PASS before the lock
  (work/pre_head_i1.log), new row PASS (work/pre_new_i1.log). Lock 0x00724010.
- **Object (evidence/i1/objcmp_00724010.txt):** leaf raw-equal and masked-equal (556 v 556); no code function differs; no DEF gained or
  lost; the only symbol change is UND ?GetAirResistance@CTCPhysicsStandard@@QAEMXZ (HEAD) -> UND ?GetAirResistance@CTCPhysicsBase@@QBEMXZ (new).
- **Grades HEAD v new** (work/g_i1n, g_i1s, g_i1sl; tools/job_hp21_i1.sh): STRICT=0 RELOCATION_MATCH PASS both; strict HEADER_POLICY both with
  the same 9 SHARED_HEADER_AVAILABLE lines (work/strict_i1_{head,new}.txt identical: C2DBoxI, C3DMeshInfo, C3DVector, CMeshDataBank, CPhysicsDef,
  CRightHandedSet, CTCPhysicsStandard, CWorld, CWorldMap): not worse (RHP6-1; DEBT_BY_CLASS line 358 stays as it is); strict leaf PASS.
- **pk_all `--leaf=?OnCreate@CTCPhysicsStandard@@UAEXXZ`** (the row's Leaf; `# leaf` names it): HEAD and new identical, 20 NOADDR (fabs /
  std internals, leafref n), 0 NEQ (evidence/i1/pk_{head,new}_00724010.tsv).
- **Callee** (evidence/i1/callee/): 14 pairs each side; differential: exactly one pair respelled at the same target
  (?GetAirResistance@CTCPhysicsStandard@@QAEMXZ -> ?GetAirResistance@CTCPhysicsBase@@QBEMXZ, 0x006AFDE0; 00724010_pairdiff.txt). Absolute: the new
  pair is SELF (0x006AFDE0's landed self); the other 13 as HEAD. Hard 0.
- **equiv_check** over CTCPhysicsBase.h's includer closure (hclosure, HEAD tree: 783 rows): real 0 differing of 783; token tree
  (`typedef int FableHp21PlantedToken;` after the guard) flags 768 rows (1,028 src/test lines). The 15 that do not flag (004d39bc 007236c0
  00723750 00723a60 00723b30 00723b90 00724240 00725000 00725250 00726700 00726780 00726960 007599b0 00759a50 00759ab0) never open the header:
  noflag_why (cpp -H on the token tree) reads NOT_INCLUDED for source and test of each (their hclosure path, CTCPhysicsStandard.h /
  CTCPhysicsRigidBody.h / CTCPhysicsNavigator.h, includes CTCPhysicsBase.h only under an opt-in they do not define). evidence/i1/equiv_*.
  0x00724010's HEAD text does not define the new opt-in, so it does not differ; it is the unit row.
- **`??_7`** (evidence/i1/vt7.txt): neither 0x00724010 object defines a ??_7 / ??_R (objcmp: no DEF at all differs); the plant
  work/plant/vt_plant.obj lists its ??_7 and ??_R0..4 (the reader is not blind).
- **Definer link** (expected stated in tools/link_hp21_i1.sh before the run; evidence/i1/link/): set = HEAD census objects of the definer
  0x006AFDE0 and the binders 0x008E5670 / 0x008E5FB0 + 0x00724010 HEAD v new. **Result: HEAD 0 duplicates, new 0, added 0;** HEAD leaves
  ?GetAirResistance@CTCPhysicsStandard@@QAEMXZ unresolved (22 unresolved), new resolves the QBE spelling (21 unresolved, the GetAirResistance
  line gone). **Control** (+ a copy of the 0x006AFDE0 object): exactly +1, ?GetAirResistance@CTCPhysicsBase@@QBEMXZ, as stated.
- **Table:** 0x00724010 witnesses 3 lines; ?HasPhysicsMesh@C3DMeshInfo@@QBE_NXZ and ?g_OnGroundTolerance@@3MB re-derive from the new object
  (pairs same); line 35045 does not: TABLE_CHANGES `replace ?GetAirResistance@CTCPhysicsStandard@@QAEMXZ -> ?GetAirResistance@CTCPhysicsBase@@QBEMXZ`
  (target 0x006AFDE0, witness 0x00724010: F513-1's route). The pair already has line 25142 (witness 0x008E5670), so after the replace it has two
  lines, as 135 other pairs do; deleting line 35045 instead is equivalent (apply_table's `add` refuses a duplicate pair, `replace` does not).
  apply_table --dry: `{'replace': 1} misses 0`, multi-target 21 -> 21 (evidence/i1/apply_table_dry.txt).
- Hash-keyed lists: datum_witnesses / einit_anchors / einit_thunks: 0 lines for 0x00724010 (case-blind). T3_PORT_QUEUE: no line names
  0x00724010 or 0x006AFDE0 in any column. SELF_SYMBOLS: unchanged self (?OnCreate@CTCPhysicsStandard@@UAEXXZ).
- Census: old spelling QAE: its only binder was 0x00724010 (NF513's census, CENSUS_HITS_HEAD); no definer. New spelling QBE: R512-1 (NF513 G1):
  rebuild/include now has one declaration per branch and no inline body or macro calling it; the unit adds a binder only, no definition.
- **Tracker dry run** (expected before the run: work/trk/i1_expect.txt; evidence/i1/i1.{tsv,diff,stable}; REPO_STABLE): **exactly 1 move,
  0x006AFDE0 split_fixable -> agree_pdb (SPLIT_CLOSED, 2 -> 1 spelling), 0 NEW_SPLIT;** agree_pdb 31,934 -> 31,935. No other binder remains.
- **Closes** research HOLDS line 49 (006afde0, R513-2) and F513-1 (HOLDS.tsv / T3_CLOSED.tsv here).

## Item 2: the CDrawHealth pair with 0x00444050's copy (DRAWERS rank 3) -- READY, unit UNITS/hp21_health_dtor (no header change)
- Locks 0x00441800 0x00442960 0x00444050 (HEAD rows + tests prechecked PASS before the locks: work/pre_head_i2.log). New rows prechecked
  PASS (work/pre_new_i2.log). Tests unchanged: all three are flat self-contained copies (0x00444050's includes CCountedPointer.h with a local
  `class CDrawHealth { int Value; }`, not the drawer header), RHP11-3; equiv (below) shows none reads NPlayerGui_CDrawHealth.h.
- **Rows (rows/i2/, hp20_stamina_dtor's form):** 0x00441800 and 0x00442960 = FABLE_RETAIL_DEF_CLASS_BASE / CENGINEPERSISTENTPRIMITIVEBASE /
  CINTELLIGENTPOINTER / NPLAYERGUI_CDRAWBASE_HANDLES / _IMPLICIT_DTOR / NPLAYERGUI_CDRAWHEALTH_PASS28 + NPlayerGui_CDrawBase.h,
  CEnginePrimitiveHandle.h, NPlayerGui_CDrawHealth.h, CCountedPointer.h + `template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CDrawHealth>::DeleteData(void*);`
  (DeleteData alone, R499-3b). 0x00441800 loses its local STLport / CBaseClass / handle / pointer / fade / CDrawBase / CDrawHealth / CStatBase
  models and the strong scaffolding ?DestroyCandidate@@YAXPAVCDrawHealth@NPlayerGui@@@Z (no table line, no self line, no other definer of that
  overload). 0x00442960's self respelled ?VecDel@T@@QAEPAXI@Z -> **??_GCDrawHealth@NPlayerGui@@QAEPAXI@Z** (FableWin 14166, 0x01A8BFA0; one PDB,
  no descriptive line, owner 2026-11-30). 0x00444050 = its HEAD text with the same defines / includes ahead of CCountedPointer.h (its
  RELEASEDATA define kept), so CDrawHealth is complete; Reset instantiation unchanged.
- **No header change for the unit.** NPlayerGui_CDrawHealth.h already declares the members; the rows compile through root_new, whose include
  tree differs from HEAD only in CTCPhysicsBase.h (item 1), which none of them reaches: the unit is header-independent by construction.
- **The ctor declaration** 0x0043B570's `new` needs is a new opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWHEALTH_HP21_DECLS (Ego_r 12545 / FableWin 51251
  ??0CDrawHealth@NPlayerGui@@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@V?$allocator@PAVCDrawBase@NPlayerGui@@@std@@@std@@@Z,
  0x0064E1E4). No unit row defines it, so it **waits** (RHP20-2) in HEADERS_WAITING/ + HEADERS_WAITING.diff, like HP20's STC opt-in; it lives
  only in work/inc_gate (root_gate), used by the scratch 0x0043B570 alone. Its size assert moved 6 lines: pinned FABLE_STATIC_ASSERT_AT(30, ...).
  equiv over its includer closure (hclosure: 0x00647AB4 only): real 0 of 1; token flags 1 of 1 (src; its test does not include it).
- **Deciding test (advisor order, before the grades; work/obj_i2, evidence/i2/pk/):**
  - objcmp HEAD v new (evidence/i2/objcmp_*.txt): leaf raw-equal in all three (??1 99 v 99 emitted out of line; ??_G 30 v 30; Reset 103 v 103).
  - pk_all `--leaf=<row Leaf>` with HP20's work/addrs_dr.tsv (`# leaf` names each self): **0 NEQ in all three new objects**. 0x00441800:
    ??_GCDrawHealth EQ 30 at 0x00442960, DeleteData<CDrawHealth> EQ 23 at 0x00443500, ~vector<CEnginePrimitiveHandle> EQ 50 at 0x00440C40;
    0x00442960: ??1CDrawHealth EQ 99 at 0x00441800 (leafref y), DeleteData EQ 23; **0x00444050: DeleteData<CDrawHealth> NEQ 8 v 23 (HEAD) ->
    EQ 23 at 0x00443500 (leafref y)**, ??1 EQ 99, ??_G EQ 30. The rest NOADDR pick-any std internals / CCountedPointer members / ??1CDrawBase,
    none leaf-referenced.
  - **RHP20-1 gate:** scratch 0x0043B570 = HP20's rows/i2/0043b570_sta.cpp (retail CDrawBase branch, Stamina on its header) with CDrawHealth's
    one-line model dropped for NPlayerGui_CDrawHealth.h (PASS28 + HP21_DECLS) (rows/i2/0043b570_hea.cpp, root_gate). pk `--leaf=??0CPlayerGui...`
    `--addrs`: **DeleteData<CDrawHealth> NEQ 63 -> EQ 23 at 0x00443500, ??1CDrawHealth NEQ 51 -> EQ 99 at 0x00441800 (reach y), ??_GCDrawHealth
    NEQ 71 -> EQ 30 at 0x00442960**; versus HP20's _sta object re-read now (work/obj_i2/ctl_hp20_0043b570_sta.obj, its verdicts equal HP20's
    pk_0043b570_sta.tsv line for line) exactly those three lines change (evidence/i2/pk/pk_{scr_0043b570_hea,ctl_hp20_0043b570_sta}.tsv).
    So the stop rule did not fire.
- Gained names (evidence/i2/gained_names.tsv, tools/gained_hp21.py): every DEF the three objects gain is in a PDB set (??1 / ??_G CDrawHealth,
  ??1CDrawBase, the two ~vector, deallocate: FableWin; DeleteData: both) or an STLport internal; none in neither. ??1CDrawHealth stays
  storage class 2, COMDAT select-any on both sides of 0x00441800.
- **Grades HEAD v new** (work/g_i2n, g_i2s, g_i2sl; tools/job_hp21_i2.sh): STRICT=0 RELOCATION_MATCH PASS all 3 both sides; strict:
  **0x00441800 HEADER_POLICY (8 SHARED_HEADER_AVAILABLE lines: CIVCountedPointer, CEnginePrimitiveHandle, CIntelligentPointer, CRGBColour,
  CFadeInFadeOutBase, CDrawBase, CDrawHealth, CStatBase) -> RELOCATION_MATCH PASS**; 0x00442960 and 0x00444050 PASS both; strict leaf PASS all 3.
- **Census (R508-2 / RHP14-5 / RHP19-1):** rebuild/include has no inline body deleting a complete CDrawHealth (CPlayerGui.h only forward-declares
  it). HEAD census of every other landed text namer of CDrawHealth (25 rows; work/link2_set.txt) + 0x00443500 + 0x00440C40 + the control
  0x0043A570, symscan (evidence/i2/symscan_cen_l2.tsv): only 0x0043B570 emits Health family names. Its HEAD copies (pk, evidence/i2/pk/pk_head_0043b570.tsv):
  ??_GCDrawHealth EQ 30, DeleteData EQ 23, ??1CDrawHealth pick-any NEQ 5 v 99 (reach n, default CDrawBase branch): RHP19-1 narrowed (HP20): the
  unit does not newly land ??1CDrawHealth (0x00441800's self) nor newly make it pick-any (select-any at HEAD), so RHP6-4 debt, not a hold; it
  goes EQ in the scratch. The newly landed ??_GCDrawHealth has no NEQ copy anywhere.
- **Definer link** (expected stated in tools/link_hp21_i2.sh before the run; evidence/i2/link/): set = those 28 census objects + the 3 unit rows
  HEAD v new. **HEAD 4 duplicates, new the same 4 (ClearEffects@CDrawHealth 0x00647AB4 v 0x00644644, ClearGui 0x0043E420 v 0x00438230,
  DefineStatBarDestructor 0x00444D90 v 0x00444DD0, PeekGuiDef 0x00439070 v 0x0043B570; none involves a unit row), added 0; control
  (+ work/plant/health_plant.obj, one strong ??1CDrawHealth) exactly +1, that symbol (v 0x0043B570's copy).** The ClearEffects<CDrawHealth>
  duplicate (0x00647AB4 v 0x00644644) is HEAD debt outside this unit: DEBT line.
- `??_7` (evidence/i2/vt7.txt): no ??_7 / ??_R / ??_E in the six objects (HEAD and new); the plant lists its ??_7.
- **Callee** (evidence/i2/callee/): 0x00441800 and 0x00444050 pairs_same; 0x00442960 one pair respelled at the same target
  (?Dtor_00441800@T@@QAEXXZ -> ??1CDrawHealth@NPlayerGui@@QAE@XZ, 0x00441800). Absolute: ??1CDrawHealth NO_SELF only for want of a self_symbols
  line (0x00441800's Leaf is exactly it); DeleteData -> 0x00443500 DIFF_AT_LANDED (its stand-in self @OnDie@4, HEAD-same; NAME_FIXES line);
  new / delete / free library. Hard 0.
- **Table:** 0x00444050's line (DeleteData<CDrawHealth> -> 0x00443500) re-derives (pairs same); 0x00441800 witnesses none; 0x00442960's new pair
  had no line: TABLE_CHANGES `add ??1CDrawHealth@NPlayerGui@@QAE@XZ 00441800 00442960`. apply_table --dry `{'add': 1} misses 0`, 21 -> 21.
  Hash-keyed lists: 0 lines for the three addresses. T3_PORT_QUEUE: no line names 0x00441800 / 0x00442960 / 0x00444050 / 0x00443500.
- Catalog (UNITS/hp21_health_dtor/CATALOG.tsv): 0x00442960 relabelled ``NPlayerGui::CDrawHealth::`scalar deleting destructor'``, Module
  NPlayerGui::CDrawHealth (was _global::ScalarDeletingDtor_00442960 / _global), the 0x00442980 form.
- **Tracker dry run** (expected before the run: work/trk/i2_expect.txt; evidence/i2/i2.*; REPO_STABLE, against HEAD after NF514's landing):
  **0x00442960 standin -> agree_pdb; 0x00441800 gains the binder only (agree_pdb both); 0 NEW_SPLIT; agree_pdb 31,939 -> 31,940**, as stated.
- Closes research HOLDS line 69 and DEBT_BY_CLASS line 391 (0x00444050's leaf-referenced NEQ copy; R502-2 now met on the object).

## Item 3: the CDrawPerceivers pair (DRAWERS rank 5) -- READY, unit UNITS/hp21_perceivers_dtor (4 rows) + HEADERS/ (new NPlayerGui_CDrawPerceivers.h)
- **Layout (stop rule checked first):** struct_layouts_egor.tsv has CDrawPerceivers (76 bytes, 17 lines): CDrawBase as 11 padding ints (44),
  State (EPerceivedState) +44, Allegiance (EPerceivedAllegiance) +48, FrameInterp +52, ThrobScale +56, ThingCount +60, Things
  (list<CIntelligentPointer<CThing const>>) +64. Nothing missing, so the stop rule did not fire.
- **New header (add-only: a new file; HEADERS/rebuild/include/engine/NPlayerGui_CDrawPerceivers.h):** the CDrawStamina header's form
  (`class CDrawPerceivers : public CDrawBase`, ungated): ctor `CDrawPerceivers(CPlayerGui&, std::vector<CDrawBase*>&)` (0x0064ED06), Draw,
  AddPerceivingThing (0x0064A2DB), RemovePerceivingThing (0x0064639C), all four in Ego_r and FableWin (12554/51350, 12428/51351, 12494/51354,
  12495/51355); private members State, Allegiance, FrameInterp, ThrobScale, ThingCount, `std::list<CIntelligentPointer<const CThing> > Things`
  (stlport/fable_containers.h's list), `FABLE_STATIC_ASSERT(sizeof(NPlayerGui::CDrawPerceivers) == 0x40)` (retail `new (0x40)` in 0x0043B570;
  CDrawBase 0x28, the STLport list one node pointer). The two enumerations are named only by Ego_r (no mangled name, no header, no
  enumerator list on disk): forward-declared at global scope (`enum EPerceivedState;`, the shared-header form of e.g.
  CInputTypeMouseWheelMovementDownEvent.h; EPerceivedThingType, the family's one mangled enum, is global); only their 4-byte size matters.
  No landed source, test or header includes the new file (grep 0), so equiv_check has an empty closure (vacuous) and its token flags
  nothing; the unit rows reach it only as new texts.
- **r449d (advisor):** hdrpolicy_rows.py over every landed text namer of CDrawPerceivers (21 rows; HEAD text v HEAD include, and the same text
  v the new include; evidence/r449d_perceivers.txt): the new header adds `SHARED_HEADER_AVAILABLE CDrawPerceivers` to 0x0043B570, 0x00439070,
  0x0043A080, 0x0064A2DB, 0x0064ED06, 0x0064499C, 0x0064D3A5, 0x0064A1AE (all already HEADER_POLICY: RHP13-1, one more line, none flips;
  DEBT lines) and would **flip 0x004378F0 (CPlayerGui::AddPerceivingThing) and 0x00437900 (RemovePerceivingThing) PASS -> HEADER_POLICY**
  (their only local class is a one-member CDrawPerceivers). So both are ported in the unit: their local model replaced by
  `#include "engine/NPlayerGui_CDrawPerceivers.h"` (the header declares their callee with the same spelling). Their objects are byte- and
  symbol-identical to HEAD (objeq: SYMS_EQUAL, SECTIONS_EQUAL, every non-debug section incl. .drectve; objcmp leaf raw-equal 11 v 11;
  evidence/i3/objeq_*.txt): RHP13-2 / RHP18-5 identical-object ports; strict PASS both sides; callee pairs_same; table lines re-derive.
- Locks 0x00441C20 0x00442D30 0x004378F0 0x00437900 (each HEAD row + test prechecked PASS before its lock: work/pre_head_i3.log,
  pre_head_i3b.log); new rows PASS (work/pre_new_i3b.log, after the header's last edit). Tests unchanged (flat self-contained copies).
- **Rows (rows/i3/):** 0x00441C20 / 0x00442D30 in the hp20_stamina_dtor form (DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE,
  CINTELLIGENTPOINTER, CDRAWBASE_HANDLES, _IMPLICIT_DTOR, **FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE** (retail calls clear() out of line at
  0x0043F230; 0x0043B570 defines the same) + NPlayerGui_CDrawBase.h, CEnginePrimitiveHandle.h, the new header, CCountedPointer.h, and the
  DeleteData<CDrawPerceivers> instantiation alone). 0x00441C20 loses its local STLport vector / list / handle / CDrawBase / CDrawPerceivers
  models and the strong scaffolding ?DestroyDrawPerceivers@@YIXPAVCDrawPerceivers@NPlayerGui@@@Z (no table line, no other definer); its
  `// Leaf: ??1CDrawPerceivers` prefix completed to the full self (comment only; self_symbols already has it). 0x00442D30's self respelled
  ?VecDel@T@@QAEPAXI@Z -> **??_GCDrawPerceivers@NPlayerGui@@QAEPAXI@Z** (FableWin 14181, 0x01A8C360; one PDB, no descriptive line).
- **Deciding test (before grades):** objcmp HEAD v new: leaf raw-equal (??1 75 v 75, ??_G 30 v 30), unchanged after the header gained the two
  forwarder declarations (recompiled; no symbol or body difference). pk_all `--leaf` `--addrs`: 0 NEQ; 0x00441C20 new: ??_G EQ 30 at 0x00442D30,
  DeleteData<CDrawPerceivers> EQ 23 at 0x00443820, ~vector<CEnginePrimitiveHandle> EQ 50; 0x00442D30: ??1CDrawPerceivers EQ 75 at 0x00441C20
  (leafref y), DeleteData EQ 23; the rest NOADDR std internals (new: the list<CIntelligentPointer<const CThing>> ~list / ~_List_base /
  allocator members), none leaf-referenced.
  - **RHP20-1 gate:** scratch rows/i3/0043b570_hp.cpp = the item 2 scratch with CDrawPerceivers' one-line model dropped for the new header
  (root_gate). Versus the Health scratch exactly the three Perceivers lines flip: **DeleteData NEQ 63 -> EQ 23 at 0x00443820, ??1 NEQ 51 -> EQ 75
  at 0x00441C20 (reach y), ??_G NEQ 71 -> EQ 30 at 0x00442D30**, plus 5 new NOADDR std list internals; Health stays EQ; nothing else changes
  (evidence/i3/pk/pk_scr_0043b570_hp.tsv).
- Gained names (evidence/i3/gained_names.tsv): PDB (FableWin: ~list, ~vector, ??1CDrawBase, ??1 / ??_G CDrawPerceivers, deallocate; both:
  DeleteData) or STLport internals; none in neither. Lost strong DEFs: the scaffolding deleter and the stand-in ?VecDel@T@@QAEPAXI@Z self.
- **Grades HEAD v new** (work/g_i3n, g_i3s, g_i3sl; tools/job_hp21_i3.sh): STRICT=0 RELOCATION_MATCH PASS all 4 both; strict: **0x00441C20
  HEADER_POLICY (CEnginePrimitiveHandle, CDrawBase) -> RELOCATION_MATCH PASS**, the other three PASS both; strict leaf PASS all 4.
- **Callee** (evidence/i3/callee/): 0x00441C20 one pair respelled at the same target: the list clear
  ?clear@?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@QAEXXZ (one template argument, a local model) ->
  ?clear@?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAEXXZ (the real
  STLport two-argument _List_base), 0x0043F230; 0x00442D30 ?Dtor_00441c20@T@@QAEXXZ -> ??1CDrawPerceivers@NPlayerGui@@QAE@XZ (0x00441C20, SELF);
  0x004378F0 / 0x00437900 pairs_same. Absolute: 0x0043F230's landed self is the CListPolymorphicElement spelling (split_unknown, an ICF-shared
  body, HEAD-same class of finding); 0x0064639C's self is a stand-in (HEAD-same). Hard 0. No census object defines the new clear spelling.
- **Census:** only 0x0043B570 emits Perceivers family names (symscan over 23 census objects, evidence/i3/symscan_cen_l3.tsv): ??_G EQ 30,
  DeleteData EQ 23, ??1CDrawPerceivers pick-any NEQ 5 v 75 reach n (HEAD, default CDrawBase branch): RHP19-1 narrowed, RHP6-4 debt (the unit
  does not newly land ??1CDrawPerceivers, 0x00441C20's self, select-any at HEAD); the newly landed ??_GCDrawPerceivers has no NEQ copy.
- **Definer link** (stated in tools/link_hp21_i3.sh before the run; evidence/i3/link/): set = 18 other namers + 0x00443820, 0x00444670,
  0x00440C40, 0x0043F230, 0x0043A570 (control) + the 4 unit rows HEAD v new. **HEAD 4 duplicates, new the same 4 (LowerBound 0x0064A1AE v
  0x00439070, PeekGuiDef, SetThingExtendedLineOfSight / SetThingLineOfSight 0x00744A70 / 0x00744A00 v 0x00744DB0; none a unit row), added 0;
  control (+ perc_plant.obj, strong ??1CDrawPerceivers) exactly +1, that symbol.** Unresolved distinct symbols 203 -> 202: ?Dtor_00441c20@T
  resolved (to ??1CDrawPerceivers), the one-argument clear replaced by the two-argument one (unresolved both sides: no landed definer of
  either); no reference HEAD resolved is left unresolved (the raw LNK2001 line count rises by one because two unit objects reference the
  two-argument clear).
- `??_7`: no ??_7 / ??_R / ??_E in the 8 objects; the plant lists its ??_7 (evidence/i3/vt7.txt).
- **Table:** TABLE_CHANGES replace the one-argument clear line (target 0x0043F230, witness 0x00441C20; it had no other witness) with the
  two-argument spelling; add ??1CDrawPerceivers -> 0x00441C20 witness 0x00442D30 (no line held the pair); 0x004378F0 / 0x00437900 lines
  re-derive. apply_table --dry `{'replace': 1, 'add': 1} misses 0`, 21 -> 21. Hash-keyed lists 0; T3: no line names the 4 addresses or
  0x0043F230 / 0x00443820.
- Catalog: 0x00442D30 relabelled ``NPlayerGui::CDrawPerceivers::`scalar deleting destructor'`` / Module NPlayerGui::CDrawPerceivers.
- **Tracker dry run** (expected first: work/trk/i3_expect.txt; evidence/i3/i3.*; REPO_STABLE): **0x00442D30 standin -> agree_pdb; 0x00441C20
  binder only; 0x0043F230 split_unknown 4 -> 4 spellings (the one-argument clear replaced by the two-argument one); 0 NEW_SPLIT;
  agree_pdb 31,939 -> 31,940**, as stated.

## All three units together (evidence/all/; expected first: all_expect.txt; REPO_STABLE, HEAD after NF514)
- Exactly the stated moves: 0x006AFDE0 split_fixable -> agree_pdb (SPLIT_CLOSED), 0x00442960 and 0x00442D30 standin -> agree_pdb, binder-only
  changes at 0x00441800 / 0x00441C20, 0x0043F230 4 -> 4; **0 NEW_SPLIT; agree_pdb 31,939 -> 31,942.** (Item 1's own pair ran before NF514
  landed: 31,934 -> 31,935, the same single move.)

## Totals
- hp21_airres_724010 (0x00724010) + HEADERS/ CTCPhysicsBase.h (GETAIRRESISTANCE opt-in, lands with it): 0x006AFDE0 -> agree_pdb; closes
  research HOLDS line 49 / F513-1.
- hp21_health_dtor (0x00441800, 0x00442960, 0x00444050), no header: 0x00442960 -> agree_pdb; closes research HOLDS line 69 / DEBT_BY_CLASS
  line 391 (0x00444050's copy EQ). The Health ctor opt-in waits in HEADERS_WAITING/ for the 0x0043B570 unit (RHP20-2).
- hp21_perceivers_dtor (0x00441C20, 0x00442D30, 0x004378F0, 0x00437900) + HEADERS/ NPlayerGui_CDrawPerceivers.h (new, lands with it):
  0x00442D30 -> agree_pdb.
- The three units are independent: no file in common; hp21_health_dtor needs no header; the other two need only their own HEADERS file.
- 0x0043B570 stays held: 7 drawers left (2DText, GuildSeal, Melee, MiniMap, QAI, AbilityButtons, QuestInfo); Stamina, STC, Health and
  Perceivers read EQ on their headers in the scratch (rows/i3/0043b570_hp.cpp keeps STC's one-line model, so it needs only this
  hand-back's waiting Health ctor opt-in and the new Perceivers header).
- Departures: 0x004378F0 / 0x00437900 joined item 3 (not briefed) to keep r449d not worse; the item 1 table change is F513-1's replace (a
  delete is equivalent). Every write went to absolute paths under my folder; no git, no rm; FABLE_HDR_OVERLAY unset throughout.

## Follow-up checks after the advisor's review
- **Gained names v landed Leafs** (R507-4 / RHP8-6): the 31 DEFs the item 2 / item 3 objects gain (work/gained_full.txt), exact against every
  landed `// Leaf:` line and the HEAD tracker rec dump (work/trk/all_head/status/rec.json: self_leaf, pdb_spelling, spellings): hits only
  0x00441800 / 0x00441C20 (unit rows), 0x00440C40 (~vector<CEnginePrimitiveHandle>, in both link sets, pk EQ 50) and 0x00443500 (DeleteData<CDrawHealth>,
  in the item 2 link set, pk EQ 23). Prefix Leafs (`?DeleteData@`, `??$__destroy_aux@`, `??1?$list@`) name other instantiations in their own
  TUs, not these symbols. No row to add; no link rerun needed.
- **Perceivers header comment** reworded (it cited the ctor 0x0064ED06 for the offsets, which I did not read): the offsets now rest on Ego_r's
  order, sizeof 0x40 and the raw-equal ~CDrawPerceivers. Same line count (36), so the assert typedef keeps its name; cpp -P of the four item 3
  rows over the old v new header gives identical text (evidence/i3/comment_fix_ppcheck.txt), so the graded objects stand.
- **DEBT wording**: the ClearEffects<CDrawHealth> duplicate line now says only what the HEAD link shows.
- **Payload staleness**: recheck.py now (after NF514's landing) gives payloads equal, as parsed JSON, to every unit's head/payload.json entry
  (8 of 8 EQUAL; work/recheck_now, oracle files stay in work/).
