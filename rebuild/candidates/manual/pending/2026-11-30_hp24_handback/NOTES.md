# HP24 (2026-11-30) notes

## Setup
- Tools: HP23's hand-back tools/ copied (231 files), every /w22/agentHP23 path rewritten to agentHP24 (110 files). cc_hp22_i1.sh and
  recheck_hp22_i1.sh keep older read paths and are not used.
- work/inc_head and work/inc_new1 are `cp -r` copies of rebuild/include (inc_head diff -rq equal at 04:20). Roots from tools/mkroot.sh
  (`ln -sfn` only). FABLE_HDR_OVERLAY is unset on every compile: the new side compiles through its own root.
- Repo scan after the roots (`find -newer BRIEF.md`): only .git (the coordinator's). I wrote nothing in the repo.
- Gate trees: inc_gate1 = inc_new1 + HP21's waiting NPlayerGui_CDrawHealth.h (HP23 work/inc_gate3, the HP21_DECLS ctor; the scratch
  0x0043B570 needs it); inc_gateh = HEAD + that Health header only.

## Item 1: the CDrawMeleeActionButtonEffects pair (0x004420D0 / 0x00443010) -- READY except the RHP20-1 gate (RHP24-1); unit UNITS/hp24_melee_dtor + HEADERS/ (NPlayerGui_CDrawMeleeActionButtonEffects.h)
- **Retail size:** CPlayerGui::CPlayerGui 0x0043B570 `push 48h ; call operator new` at 0x0043C232, then the ctor 0x00654258 (`call` at 0x0043C24A)
  and Reset<Melee> 0x00444B40 at 0x0043C25A: **0x48**. Ego_r 80 = 0x48 + the two 16 -> 12-byte vectors (CDrawBase::PrimitiveHandles, Effects).
- **Header** (add-only; a new opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWMELEEACTIONBUTTONEFFECTS_HP24, which no landed row defines; RHP15-6):
  - inside the class, after SetFlourishEffect: the ctor declaration `CDrawMeleeActionButtonEffects(CPlayerGui&, std::vector<CDrawBase*>&)`
    (Ego_r + FableWin `??0...@QAE@AAVCPlayerGui@@AAV?$vector@PAVCDrawBase@NPlayerGui@@...@Z`; retail 0x00654258, whose landed self is still
    the stand-in `...@PAVCPlayerGui@@PAX@Z`). The scratch 0x0043B570 needs it (`new CDrawMeleeActionButtonEffects(*this, Illustrators)`).
  - after the class: `#error` unless FABLE_RETAIL_DEF_CLASS_BASE (PMeleeAbilityDef +0x44 is a member only there), then a plain
    `FABLE_STATIC_ASSERT(sizeof(...) == 0x48)` (rebuild_abi.h: "use the plain macro for new asserts").
  - pin_asserts HEAD v new: pinned 0 (the file had no assert; evidence/i1/pin_asserts.txt).
- **Rows (rows/i1/, 0x00441EE0 / 0x00442F00's form):** the AB define set (DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE, CINTELLIGENTPOINTER,
  CIVCOUNTEDPOINTER, CENGINEPRIMITIVEHANDLE(_DTOR), CDRAWBASE_HANDLES, CDRAWBASE_IMPLICIT_DTOR) + the HP24 opt-in; includes CDrawBase,
  CEnginePrimitiveHandle, CIntelligentPointer, the Melee header, CCountedPointer; `template ... CCountedPointer<CDrawMeleeActionButtonEffects>::DeleteData(void*);`
  (0x00443AA0) alone. Neither class declares a destructor (implicit, no vptr store, as retail).
  - Selves: 0x004420D0 `??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ` (unchanged; FableWin only, one PDB; RESULTS has it in both columns);
    0x00443010 `??_GCDrawMeleeActionButtonEffects@NPlayerGui@@QAEPAXI@Z` (FableWin 0x01A8C6A0, one PDB) for the descriptive stand-in
    `?vector_deleting_destructor@CLandscapeBackgroundPatch@@QAEPAXI@Z`. Its descriptive_names line (197) goes: DESCRIPTIVE.tsv REMOVE.
  - Tests unchanged: both are flat self-contained copies (no include; RHP11-3). Locks: 0x004420D0, 0x00443010.
- **Deciding test** (evidence/i1/objcmp_*.txt, pk/; the final objects are obj_i1/new2_*, objeq SYMS_EQUAL / SECTIONS_EQUAL with the first
  compile before the ctor declaration joined the opt-in):
  - leaf raw-equal and masked-equal, 115 v 115 and 30 v 30.
  - 0x004420D0 loses the strong stand-in `?DestroyMeleeActionButtonEffects@@YAXPAV...@Z`; its self stays the pick-any implicit destructor;
    it gains DeleteData<Melee>, ??_G and the STLport vector internals as pick-any. No UND change except `??3` (new).
  - 0x00443010: the strong stand-in self -> the pick-any ??_G; the ??1 call is the same symbol (HEAD bound it through a bodiless declaration);
    it gains ??1 (pick-any), DeleteData, ??1CDrawBase, Release / ~CDefPointer<const CMeleeCombatAbilityDef> and the vector internals.
  - pk_all `--leaf` (each `# leaf` line names the row's self; `--addrs` = HP23's addrs_i3.tsv): **0 NEQ in both new objects.** EQ: ??1 115 at
    0x004420D0 (leafref y in 0x00443010's object), ??_G 30 at 0x00443010, DeleteData 23 at 0x00443AA0, ~vector<CEnginePrimitiveHandle> 50 at
    0x00440C40. 21 NOADDR (std internals, ??1CDrawBase, the two CDefPointer<const CMeleeCombatAbilityDef> members), none leaf-referenced.
  - Gained names (gained_hp21.py; evidence/i1/gained_names.tsv): 47, all PDB or std (30 std, 15 FableWin, 2 both).
  - `??_7` (evidence/i1/vt7.txt): none of the four objects defines a `??_7` / `??_R`. Control: HP21's vt_plant.obj read by the same reader lists
    its `??_7` and `??_R0..4` (evidence/i1/vt7_control.txt).
- **RHP20-1 gate (rows/i1/0043b570_melee.cpp = HP23's GS scratch with Melee's one-line model dropped for the header + the HP24 opt-in; control
  rows/i1/0043b570_ctl.cpp = HP23's scratch unchanged; both on root_gate1):**
  - **DeleteData NEQ 63 -> EQ 23 and ??_G NEQ 71 -> EQ 30 flip, but ??1 goes NEQ 51 -> NEQ 131 v 115** (evidence/i1/pk/scr_melee_v_ctl.txt).
  - Cause: the scratch (like the landed 0x0043B570) defines FABLE_RETAIL_CDEFPOINTER_RELEASE_COUNTREF (CDefPointer.h's chunk-853 form for the
    static PGuiDef in ~CPlayerGui 0x0043A570). It is TU-wide, so the PMeleeAbilityDef release inside the pick-any ??1 takes the count-by-
    reference form (CDefPointer copies 35 B v 27 B).
  - Experiment rows/i1/0043b570_melee_nocr.cpp (the same scratch, COUNTREF dropped): **all three Melee copies EQ (??1 115, ??_G 30, DeleteData
    23), and the 0x0043B570 leaf is raw-equal to the COUNTREF scratch's (3661 v 3661; evidence/i1/objcmp_scr_cr_v_nocr.txt: the only body
    differences are the ??1 and the two CDefPointer copies).** So COUNTREF does nothing for the ctor leaf in the scratch, and is the only
    thing between Melee's ??1 copy and EQ. RULINGS_NEEDED RHP24-1.
  - The control on root_gateh (HEAD + the Health header) and on root_gate1 is objeq-identical: the HP24 header changes nothing for a TU that
    does not define the opt-in.
- **Grades HEAD v new** (work/g_i1n, g_i1s, g_i1sl; tools/job_hp24_i1.sh): STRICT=0 RELOCATION_MATCH PASS both rows both sides; strict
  **HEADER_POLICY (HEAD) -> RELOCATION_MATCH PASS (new) for both** (HEAD 0x004420D0 warned CDefPointeeBase / CDefPointer / CIVCountedPointer /
  CEnginePrimitiveHandle / CDrawBase / CDrawMeleeActionButtonEffects; 0x00443010 CDrawMeleeActionButtonEffects / CLandscapeBackgroundPatch);
  strict leaf (new) PASS both.
- **equiv_check** over the header's includer closure (hclosure, HEAD tree): **1 row, 0x00437650** (CPlayerGui::SetFlourishEffect). Real:
  **0 differing of 1**. Token tree (`typedef int FableHp24PlantedToken1;` after the guard): **1 of 1 flags** (its source); its test does
  not include the header (noflag_why NOT_INCLUDED). The unit rows are not in the HEAD closure (their HEAD texts do not include it).
- **r449d** (tools/r449d_hp24.py, the grader's own shared_header_redefinitions, HEAD texts, inc_head v inc_new1; evidence/i1/r449d_melee.tsv):
  24 landed text namers of the class, 17 flagged on both sides, **0 change**. The opt-in adds no class.
- **Callee** (evidence/i1/callee/): pairs_same for both (1 and 2 pairs), hard 0. Absolute: ??1Melee at 0x004420D0 SELF; _free / ??3 NO_SELF.
- **Table:** reloc_bindings line 37577 after NF517 (37578 before) `??1CDrawMeleeActionButtonEffects@NPlayerGui@@QAE@XZ 004420d0 00443010` re-derives from the new
  0x00443010 object (same pair); no line has witness 0x004420D0, none targets 0x00443010. TABLE_CHANGES.tsv is header-only. apply_table
  --dry `{} misses 0`, multi-target 21 -> 21 (evidence/i1/apply_table_dry.txt).
- **Hash-keyed lists:** datum_witnesses / einit_anchors / einit_thunks: 0 lines for either address (case-blind).
- **Census:**
  - Old self spelling `?vector_deleting_destructor@CLandscapeBackgroundPatch@@QAEPAXI@Z`: landed texts defining it are 0x00443010 and 0x00656E6F
    (its own Leaf; split_unknown, not touched). No table line names it. After the unit only 0x00656E6F defines it (the link below).
  - New spelling ??_GCDrawMeleeActionButtonEffects (R508-2): symscan over the 24 census objects (evidence/i1/symscan_cen_l1.tsv): 0x0043B570
    and 0x00443AA0 emit it. pk_all `--leaf` on both HEAD objects: **EQ 30 in both** (evidence/i1/pk/pk_head_00443aa0.tsv, pk_head_0043b570.tsv).
    0x0043B570 also keeps a 5-byte pick-any ??1Melee (NEQ v 115, reach n, not leaf-referenced): RHP22-3 DEBT line; the unit does not newly
    land ??1 (HEAD 0x004420D0 already has that self).
- **Definer link** (tools/link_hp24_i1.sh; expected stated in the script before the run; evidence/i1/link/): set = the 22 other text namers +
  0x00440C40 + 0x00656E6F. **HEAD 3 duplicates (ClearGui, PeekGuiDef: HEAD debt; and `?vector_deleting_destructor@CLandscapeBackgroundPatch`
  head 0x00443010 v 0x00656E6F). New 2, added 0** -- the unit removes a HEAD duplicate. Control (+ melee_plant.obj, one strong
  ??1CDrawMeleeActionButtonEffects): **exactly +1, that symbol (v 0x0043B570's pick-any copy)**, as stated.
- **Tracker dry run** (expected first: evidence/i1/trk/i1_expect.txt; REPO_STABLE): **exactly the stated move, 0 NEW_SPLIT, agree_pdb 31,964 ->
  31,965**: 0x00443010 agree_descriptive -> agree_pdb. 0x004420D0 and 0x00656E6F unchanged.
- **Catalog:** no change (0x004420D0 and 0x00443010 already read NPlayerGui::CDrawMeleeActionButtonEffects::...; module the class). CATALOG.tsv
  is header-only.
- **T3:** T3_PORT_QUEUE line 2848 `nf334 0x004420D0 port ... binders call X_Destruct / ??_G row-stub stand-ins ...; class port` is **pulled and
  restored, not closed** (R505-1): the ??_G row stub is gone, but the DeleteData binder 0x00443AA0 still binds ??1 through a row-local
  bodiless class (the PDB spelling; naming lane). No T3 line names 0x00443010.
- Unit dir: UNITS/hp24_melee_dtor (rows.txt, head/payload.json, orig/, RESULTS, UNITS with `kind`, SELF_SYMBOLS, TABLE_CHANGES, CATALOG).

## Item 2: a real-members MiniMap header and the MiniMap pair (0x00443CF0 / 0x00444E90) -- READY pending RHP24-2; unit UNITS/hp24_minimap_dtor + HEADERS/ (new NPlayerGui_CDrawMiniMap.h)
- **Retail size:** CPlayerGui::CPlayerGui `push 160h ; call operator new` at 0x0043BE4E, then the ctor 0x0064E83F (0x0043BE69) and Reset
  0x00445400 (0x0043BE79): **0x160**. Ego_r 388 (22 fields) less 36: CDrawBase's vector (4), CMiniMapDisplay 220 -> 0xC0 (28: three
  vectors and the list) and RegionExits (4).
- **Header (new, add-only): engine/NPlayerGui_CDrawMiniMap.h.** `class NPlayerGui::CDrawMiniMap : public CDrawBase` with the Ego_r members
  typed: CMiniMapDisplay MiniMap +0x28, Enabled / Active / OldActive / RegionChange +0xE8..+0xEB, Alpha +0xEC, C2DBoxF ScreenBox +0xF0,
  three CFadeInFadeOutBase +0x100 / +0x11C / +0x138, vector<pair<C3DVector, CCharString> > RegionExits +0x154 (protected, as the existing
  typed class); `FABLE_STATIC_ASSERT(sizeof == 0x160)`. Declarations (Ego_r + FableWin spellings): the ctor (CPlayerGui&, vector<CDrawBase*>&),
  the virtual ClearPrimitivesIfNecessary / ClearPrimitives (retail slots 0 / 1, 0x00643DE5 / 0x00644660; the comment says the default
  CDrawBase branch declares them the other way round), Update / Draw. No destructor declared (retail is implicit). `#error` unless
  FABLE_RETAIL_CMINIMAPDISPLAY (the real CMiniMapDisplay: virtual destructor, sizeof 0xC0), and `#error` if the TU defines either of
  engine/CDrawMiniMap.h's class opt-ins.
- **The brief's premise is partly off:** engine/CDrawMiniMap.h is not only the generated flat global struct. It already carries
  NPlayerGui::CDrawMiniMap on CDrawBase under FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS (opaque members) and _TYPED_PASS26 (the same typed
  members as the new header, 0x160 assert, Update / Draw). 11 landed rows (and 0x00439070's test) define one of the two. The new header is a parallel definition
  of that class. **Alternative tested:** the two rows on HEAD's _TYPED_PASS26 class (UNITS/hp24_minimap_dtor/alt_typed/, no header change,
  root_head) give objects objeq-identical (SYMS_EQUAL / SECTIONS_EQUAL) to the new-header rows. RULINGS_NEEDED RHP24-2 (which form lands).
- **Rows (rows/i2/, 0x00441EE0's form):** the AB define set + FABLE_RETAIL_CMINIMAPDISPLAY; includes CDrawBase, CEnginePrimitiveHandle, the
  new header, CCountedPointer; `template ... CCountedPointer<NPlayerGui::CDrawMiniMap>::DeleteData(void*);` (0x00445350) alone.
  - Selves: 0x00443CF0 **??1CDrawMiniMap@NPlayerGui@@QAE@XZ** (Ego_r 0x00451860 + FableWin 0x01A8CA80; HP20 NAME_FIXES) for the made-up
    `?ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z`; 0x00444E90 **??_GCDrawMiniMap@NPlayerGui@@QAEPAXI@Z** (FableWin 0x01A8C0A0, one PDB)
    for the stand-in `?VecDel@T@@QAEPAXI@Z`. No descriptive line exists for either (none needed).
  - Tests unchanged: flat self-contained copies (RHP11-3). Locks: 0x00443CF0, 0x00444E90.
- **Stop rule did not fire: the Ego_r members reproduce ~CDrawMiniMap raw-equal** (objcmp HEAD v new: 115 v 115 raw and masked; 30 v 30).
  - 0x00443CF0: strong made-up self gone; UND @ElemA_dtor@4 / @Sub28_clear@4 -> ??1CCharString@@QAE@XZ / ??1CMiniMapDisplay@@UAE@XZ (same
    targets 0x0099EAE0 / 0x00442610). Gains the pick-any ??_G, DeleteData and the vector internals.
  - 0x00444E90: strong ?VecDel@T -> pick-any ??_G; UND ?Dtor_00443cf0@T -> ??1CDrawMiniMap (now a pick-any copy in the object).
  - Final header text (protected members, Update / Draw, the guard, the slot comment) recompiled: objeq equal to the first compile.
- **pk_all `--leaf`** (evidence/i2/pk/): **0 NEQ in both new objects.** EQ: ??1 115 at 0x00443CF0 (leafref y in 0x00444E90's object),
  ??_G 30 at 0x00444E90, DeleteData 23 at 0x00445350, ~vector<CEnginePrimitiveHandle> 50 at 0x00440C40, and (with --addrs=addrs_i2.tsv)
  ??_G?$pair<C3DVector,CCharString> 33 at 0x009D83E0 (a landed row whose Leaf it is; it has no self_symbols line). The rest NOADDR std
  internals, none leaf-referenced. Gained names (evidence/i2/gained_names.tsv): 50, all PDB or std (30 std, 16 FableWin, 4 both).
- **`??_7`:** none of the four objects defines a `??_7` / `??_R` (evidence/i2/vt7.txt; same reader and control as item 1). No ??_7CDrawMiniMap
  is emitted, so the slot-order note has no effect on these objects.
- **RHP20-1 gate** (rows/i2/0043b570_mm.cpp = item 1's control with MiniMap's one-line model dropped for the new header; root_gate2): **exactly
  the three MiniMap lines flip: ??1 NEQ 51 -> EQ 115 (reach y), ??_G NEQ 71 -> EQ 30, DeleteData NEQ 63 -> EQ 23**; 13 NOADDR
  vector<pair<C3DVector,CCharString> > internals appear; nothing else changes; the 0x0043B570 leaf is raw-equal (3661). evidence/i2/pk/scr_mm_v_ctl.txt.
- **Grades HEAD v new** (work/g_i2n, g_i2s, g_i2sl; tools/job_hp24_i2.sh): STRICT=0 PASS both sides; strict **0x00443CF0 HEADER_POLICY ->
  PASS**, 0x00444E90 PASS -> PASS (`struct T`); strict leaf (new) PASS both.
- **equiv_check:** the header is new; hclosure on the new tree: **0 landed rows** include it (and no landed text names it). The token check
  is vacuous (no includer); r449d (evidence/i2/r449d_minimap.tsv): 41 text namers of CDrawMiniMap, 25 flagged on both sides, **0 change**:
  engine/CDrawMiniMap.h exists, so the NPlayerGui mapping does not apply.
- **Binders of the made-up self:** none besides the row itself. Object census (the 46 HEAD census objects + HEAD unit objects): only HEAD
  0x00443CF0 names `?ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z`; the text namer 0x00A46D90 defines a different spelling
  (?CMiniMapDisplay_ClearPrimitiveHandles@@...). Binders by target: 0x00444E90 (`?Dtor_00443cf0@T`, in the unit) and DeleteData<MiniMap>
  0x00445350 (`?Cleanup_00443cf0@T@@QAEXXZ`, no table line; callee.py on its HEAD object: DIFF_AT_LANDED). 0x00445350 is a naming-lane row
  ("not yours"): RHP23-1 applies, the coordinator's re-witness adds its R495-2 line and ??1CDrawMiniMap shows split until it lands (DEBT).
- **Callee** (evidence/i2/callee/): pairs_differ only by the respelled pairs at the same targets; hard 0. Absolute: ??1CCharString and
  ??1CMiniMapDisplay SELF; ??1CDrawMiniMap DIFF_AT_LANDED only against the unit's own old self; _free / ??3 NO_SELF.
- **Table** (UNITS/hp24_minimap_dtor/TABLE_CHANGES.tsv): replace line 6385 after NF517 (6386 before) `@ElemA_dtor@4 -> ??1CCharString@@QAE@XZ` (0x0099EAE0; the pair already
  has 2 lines: HP21-2), replace line 6386 (6387 before) `@Sub28_clear@4 -> ??1CMiniMapDisplay@@UAE@XZ` (0x00442610), add `??1CDrawMiniMap@NPlayerGui@@QAE@XZ 00443cf0
  00444e90`. All three re-derive from the new objects (callee pairs). apply_table --dry `{'replace': 2, 'add': 1} misses 0`, multi-target 21 -> 21.
- **Hash-keyed lists:** 0 lines. **T3:** closes T3_PORT_QUEUE line 2854 `nf334 0x00442610` (T3_CLOSED.tsv). No line names 0x00443CF0 / 0x00444E90.
- **New-spelling census** (symscan over the 46 census objects; evidence/i2/symscan_cen_l2.tsv): **only 0x0043B570 emits MiniMap family names**:
  ??_G EQ 30, DeleteData EQ 23, ??1 NEQ 5 v 115 (pick-any, reach n, not leaf-referenced): DEBT (RHP22-3), EQ in the scratch. The 12 flat-header
  includers and the ctor 0x0064E83F emit no ??1 / ??_G copy.
- **Definer link** (tools/link_hp24_i2.sh, then link_hp24_i2b.sh with 0x009D83E0 added; expected stated before each run; evidence/i2/link*/):
  set = the 39 other text namers + 0x00440C40, 0x00442610, 0x0099EAE0, 0x00445350, 0x00445400, 0x0064E83F, 0x0043B570 (+ 0x009D83E0).
  **HEAD 3 duplicates (ClearGui, PeekGuiDef, PrepareForLoad: HEAD debt), new 3, added 0.** Control (+ mm_plant.obj): exactly +1,
  ??1CDrawMiniMap (v 0x0043B570's pick-any copy).
- **Tracker dry run** (expected first: evidence/i2/trk/i2_expect.txt; catalog lines first; REPO_STABLE): **exactly the stated moves, 0
  NEW_SPLIT, agree_pdb 31,964 -> 31,967**: 0x00443CF0 agree_unverified -> agree_pdb; 0x00444E90 standin -> agree_pdb; 0x00442610 split_fixable
  -> agree_pdb (SPLIT_CLOSED 2 -> 1); 0x0099EAE0 split_fixable 56 -> 55 (SPLIT_NARROWED). After the RHP23-1 re-witness 0x00443CF0 shows split.
- **Catalog:** 0x00443CF0 -> NPlayerGui::CDrawMiniMap::~CDrawMiniMap (was CMiniMapDisplay::ClearPrimitiveHandles / CMiniMapDisplay);
  0x00444E90 -> ``NPlayerGui::CDrawMiniMap::`scalar deleting destructor'`` (was _global::ScalarDeletingDtor_00444e90).
- **The flat engine/CDrawMiniMap.h: who includes it, and what retiring it would take** (not retired):
  - 12 landed rows include it (13 files with 0x00439070's test): 0x00437830, 0x00437840, 0x00437860, 0x00437870, 0x00437880, 0x004378C0,
    0x004378D0, 0x00439070, 0x00643DE5, 0x00643E52, 0x00648820, 0x0064DD9A (work/flat_mm_includers.txt; hclosure agrees: 12 rows).
  - 11 of them use its NPlayerGui::CDrawMiniMap opt-ins (_CLASS, _TYPED_PASS26, _REGIONEXITS, _UPDATEMARKERS, _HP13_DECLS); 0x00643DE5
    derives a local model from the flat global struct (f_18, MiniMap[], RegionChange).
  - Retiring it: move those opt-ins' declarations (Update / Draw, UpdateMarkers, the HP13_DECLS accessors, UpdateRegionExitNames) into the
    new header as opt-ins, port the 12 includers onto it (each its own HEAD-v-new proof; the _CLASS rows read members as byte arrays), then
    delete the file. r449d effect (tools/r449d_hp24.py, inc_new2 v a copy without the flat header; evidence/i2/r449d_retire_flat.tsv): **13 rows
    change which header their local CDrawMiniMap warning names (engine/CDrawMiniMap.h -> engine/NPlayerGui_CDrawMiniMap.h); 0 rows go
    PASS -> HEADER_POLICY** (all 13 were already flagged).

## HEAD moved: NF517 landed at 04:52 (reloc_bindings / self_symbols / catalog; sources 0x008C7D30, 0x008C74F0, 0x0064DA8A, 0x00445120, 0x00444750, 0x00443890)
- None is a unit row or in my link sets / includer closure (work/nf517_rows.txt v link1_set, link2b_set, clos_i1: empty). rebuild/include is
  still diff -rq equal to inc_head. My two per-item tracker pairs ran before it (REPO_STABLE on the old base, agree_pdb 31,964).
- **Both units, tracker pair on the post-NF517 base** (expected first: evidence/all/trk/all_expect.txt; REPO_STABLE): **exactly the 5 stated
  moves, 0 NEW_SPLIT, agree_pdb 31,973 -> 31,977** (evidence/all/trk/all.tsv).
- Item 3: 0x008C74F0 and 0x0064DA8A were compiled in census batch 00 at 04:50, before the landing; they are recompiled at the end.

## Item 3: the `??_7` slot census (count only; no generation, no locks)
- **Method** (tools/vt_census.py, tools/vtc_batch.sh, tools/vt_summary.py):
  - Prefilter: the 3,551 landed rows that witness a reloc_bindings line whose symbol is a `??_7` (their leaf relocates a vftable, so their
    object defines or references it). Both R495-2 repairs are in it (0x008C74F0, 0x0064DA8A, put first in batch 00). Compiled as HEAD census
    objects (census_cc.py: catalog flags, root_head = inc_head + the live HEAD sources) in 18 batches of <= 200, one job at a time.
  - Reader: every external `??_7` an object defines (section > 0, class 2), slots from that section's DIR32 relocations
    ((offset - value) / 4), the same reader as vtslots.py / vt7.py (pk_all.coff; no bytes). The reader's control is HP21's vt_plant.obj
    (evidence/i1/vt7_control.txt) and the two known repairs, which it finds.
  - Vftable match: the `??_7` symbol's own reloc_bindings line (the one the row witnesses first, else a single target), else the unique
    primary vftable of its RTTI class (rtti-vtables-full.tsv). Per slot, the retail function = rtti-vtables-full (vtable_va, slot).
  - Status per slot: BOUND (a line names the symbol at that address), BOUND_ELSEWHERE (lines name it, none at that address), NO_LINE (no line
    names it), NO_RETAIL_SLOT, NO_VFTABLE; and self_match y / n / - (the symbol is / is not the landed self at that address / not landed).
    NO_LINE with self_match n is the R495-2 shape (a binding the tracker never sees, to a target whose self is spelled differently).
  - Coverage check (planned): two random samples of 200 rows outside the prefilter (seed 24): s1 from the 18,047 with `virtual` in their own
    text, s2 from the 35,824 without, to estimate how many `??_7` definers the prefilter misses.
- **Result: PARTIAL, clearly labelled.** Batches 00-05 are done: **1,200 of the 3,551 prefiltered rows** (the two controls plus the 1,198
  lowest addresses of the rest, 0x004045c0 .. 0x007f7710; not a random sample, so the counts below do not scale to the 3,551) (VT_CENSUS.tsv, VT_CENSUS_SUMMARY.tsv;
  the table is the post-NF517 HEAD reloc_bindings; 0x008C74F0 / 0x0064DA8A recompiled after the landing, batch r1). Batches 06-17
  (work/vtc/batch_06..17, 2,351 rows) are not run: each 200-row batch takes 1-7 minutes, and without sleep the wait is a poll per minute,
  so I stopped at a third to keep the hand-back inside context. `bash tools/vtc_batch.sh NN` then vt_census.py over work/vtc/batch_* finishes it.
- **Counts over the 1,200 rows** (every one defines >= 1 `??_7`; 1,994 (row, vftable) definitions, 1,529 distinct `??_7`; 13,800 slots):
  - BOUND 1,372 slots (162 distinct (symbol, address) pairs);
  - **NO_LINE 11,994 slots (3,761 distinct pairs)**: self_match y 2,357 (the symbol is the target's landed self: unrecorded but consistent),
    **n 4,676 (1,789 distinct pairs, of which 679 slots are `??_E` / `??_G` destructor slots whose retail self is usually the other
    spelling)**, - 4,961 (target not landed);
  - **BOUND_ELSEWHERE 295 slots (293 pairs)**: the symbol is bound, but to another address (self n 167, - 128);
  - NO_RETAIL_SLOT 100 (the built table is longer than retail's), NO_VFTABLE 39 (17 pairs: `??_7` of local stand-in classes with no line
    and no RTTI match, e.g. ??_7CIntelligentPointer@@6B@ in 0x0056E2F0 / 0x0062EF60).
  - NO_LINE with self n (not a destructor) is the R495-2 shape: 3,997 slots. Many are inherited base-class names at a derived override's
    address or stand-in selves at the target; the census only counts them.
- **Controls:** on the pre-landing objects (batch 00, 04:50) 0x008C74F0 slots 61 / 64 read NO_LINE self n and 0x0064DA8A's `??_7CDraw2DText@@6B@`
  read NO_VFTABLE (`?v00@CDraw2DText@@UAEXXZ`); on the post-NF517 objects (r1) the same slots read BOUND self y. The census finds the shape.
- **Two individual findings for the naming lane (count only; no change made):**
  - 0x0064E83F (the CDrawMiniMap ctor, split_fixable): `??_7CDrawMiniMap@NPlayerGui@@6B@` slot 0 = `?v00@CDrawMiniMap@NPlayerGui@@UAEXXZ`, NO_LINE,
    retail 0x00643DE5 (self ?ClearPrimitivesIfNecessary@CDrawMiniMap@NPlayerGui@@UAEXXZ): an R495-2 hand-line candidate, 0x0064DA8A's shape.
  - 0x0043B570: `??_7CDrawNPCName@NPlayerGui@@6B@` slots 0 / 1 are ClearPrimitives / ClearPrimitivesIfNecessary of CDrawBase, each BOUND_ELSEWHERE at
    the other's address: the default CDrawBase branch declares the two virtuals in the wrong order for retail (VSLOTS has the retail
    order). DEBT for the 0x0043B570 port.
- **Coverage sample s1 (run):** 200 random non-prefilter rows with `virtual` in their own text (seed 24; evidence/i3/batch_s1;
  VT_CENSUS_SAMPLE_S1.tsv): **60 of 200 define >= 1 `??_7`** (98 vftables: NO_LINE 288, NO_RETAIL_SLOT 174, NO_VFTABLE 126, BOUND 51,
  BOUND_ELSEWHERE 6 slots). So the ??_7-witness prefilter is **not** complete: by the sample about 30 % of the 18,047 such rows (~5,400,
  roughly +-1,100) define a vftable their leaf does not relocate, mostly local stand-in classes (NO_VFTABLE / NO_RETAIL_SLOT dominate).
  Sample s2 (rows without `virtual` in their own text, evidence/i3/batch_s2; 35,824 rows) is not run, so that stratum is unmeasured. A complete
  census means compiling the prefilter's 3,551 **and all 18,047 `virtual`-text rows** (the ~5,400 definers among them cannot be found
  without compiling them), plus whatever s2 shows: a coordinator-scale job in 200-row batches.

## Final rechecks (after the advisor's review; post-NF517 HEAD)
- apply_table --dry rerun on the current table: melee `{} misses 0`, minimap `{'replace': 2, 'add': 1} misses 0`, multi-target 21 -> 21 (both
  evidence files replaced). Line numbers re-grepped: reloc_bindings @ElemA_dtor@4 6385, @Sub28_clear@4 6386, ??1Melee 37577 (each one lower
  than before NF517); T3_PORT_QUEUE 2848 (nf334 0x004420D0, stays open) and 2854 (nf334 0x00442610, closed by the MiniMap unit);
  descriptive_names 197 (0x00443010, REMOVE).
- orig/ of both units (8 files) still equal the landed sources and tests; rebuild/include still diff -rq equal to inc_head.
- research HOLDS.tsv: no line names 0x004420D0 / 0x00443010 / 0x00443CF0 / 0x00444E90 or either class. DEBT_BY_CLASS.tsv line 399
  (NPlayerGui::CDrawMeleeActionButtonEffects, r449d_nplayergui_local_model, 14 rows in R449D_LIVE.tsv) **narrows 14 -> 12** when the Melee
  unit lands (0x004420D0 and 0x00443010 stop defining the class locally; strict HEADER_POLICY -> PASS); it stays open. Line 347
  (CDrawMiniMap 0x00644179) is not this unit's.
- T3_CLOSED.tsv carries only the closed line (nf334 / 0x00442610); nf334 / 0x004420D0 stays open (NOTES item 1, DEBT).
- Evidence copied out of work/: evidence/i{1,2}/link*/ (unit.txt, control.txt), evidence/i{1,2}/grades/ (the five done.txt files each).
- No lock is held (LOCKS.txt: four released). I wrote nothing in the repo and ran no git command.

## Coordinator message after the hand-back (NF517 at 6fba59fc49): addressed
- 0x008C74F0 and 0x0064DA8A were recompiled from HEAD after the landing (work/vtc/obj/*.obj 04:57:13, sources 04:52:04 / 04:52:10; batch
  r1). VT_CENSUS.tsv uses those objects only. 0x008C74F0 slots 61 / 64 / 68 (MAE / MBE) read BOUND; slots 61 / 64 have self y, and 68
  (0x00859EF0) is not landed. 0x0064DA8A emits `??_7CDraw2DText@NPlayerGui@@6B@`; slots 0 and 1 read BOUND / self y.
- 0x0064DA8A slot 1: the census keys on (symbol, target) whatever the witness, so `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ 00442760`
  (witness 0x0064D2A9) already counts as recorded (BOUND), as the coordinator asked.
- I cached no strict HEAD side for any of the six NF517 rows. None of them is a unit row, in a link set or in an includer closure.
- NF518's rows: I hold no lock on them and edit none. 0x0043E420 and 0x00438230 appear only as read-only HEAD census objects in the item 1 / item 2
  definer links, where they carry the existing HEAD duplicate ?ClearGui@CPlayerGui (unchanged HEAD v new).
