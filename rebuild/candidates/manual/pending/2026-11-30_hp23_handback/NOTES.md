# HP23 (2026-11-30) notes

## Setup
- Tools: HP22's hand-back tools/ copied, every /w22/agentHP22 path rewritten to agentHP23 (89 files). Two scripts (cc_hp22_i1.sh,
  recheck_hp22_i1.sh) keep HP21 read paths and are not used. tools/c31w keeps its agentC31W read paths and is not used for writes.
- work/inc_head and work/inc_new are `cp -r` copies of rebuild/include (inc_head diff -rq equal at 03:40). work/root_head and root_new
  come from tools/mkroot.sh (`ln -sfn` only). FABLE_HDR_OVERLAY is unset on every compile: the new side compiles through root_new.
- Repo scan after the roots (`find -newer BRIEF.md`): README.md (03:37:48), rebuild/COVERAGE.*, rebuild/manifest/landed_metrics.json and
  .git. These are the coordinator's HP22 landing writes, made before my first command. I wrote nothing in the repo.
- New tools: cc_hp23_i1.sh, job_hp23_i1.sh, eq_hp23_i1.sh, link_hp23_i1.sh, and mkunitdir_hp23.py (mkunitdir_hp22 with UNITS.tsv
  `unit` = the row's own address, or OWNERS="binder:owner" for a binder; RHP22-1).

## Item 1: F514-5, the two CTCPhysicsStandard force helpers -- READY, unit UNITS/hp23_force_helpers (2 rows) + HEADERS/ (CTCPhysicsStandard.h)
- **Selves from the tracker rec dump** (R507-4; work/trk/base0, neither HEAD row has a Leaf line):
  - 0x008E5F00: `?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ`, agree_unverified;
  - 0x008E5FB0: `?AddToRenderList@CThing@@QAEXXZ`, agree_pdb (egor, fablewin).
- **Who owns the old QAE spelling: no address.** `?PerformForceUpdates@CTCPhysicsStandard@@QAEXXZ` is in no PDB set (Ego_r 0x0090D0F0 and
  FableWin 0x02AE2870 both spell it `IAE`), and no reloc_bindings line names it. It is 0x008E5670's name (`IAE`, agree_pdb, table line
  31779, witness 0x00725C40) with the wrong access, made by 0x008E5F00's public local `struct CTCPhysicsStandard`.
  - Object census (evidence/i1/census_objsyms.txt): of the 8 objects of the link set, only HEAD 0x008E5F00 defines the QAE spelling, and
    none references it. 0x008E5670 defines `IAE`, and 0x008E5D40 / 0x00725C40 / 0x00726CE0 reference `IAE`.
  - Text census: of the 5 landed sources that name PerformForceUpdates, only 0x008E5F00 declares it in a public local class. The others
    use the header's protected declaration or (0x008E5670) a protected local one.
  - `?AddToRenderList@CThing@@QAEXXZ`: 0x004C7AC0 keeps it, with table line 631 (target 0x004C7AC0, witness 0x004BF9E0). After the unit,
    0x004C7AC0's object is its only definer in the set. No table line targets 0x008E5FB0 or 0x008E5F00, and neither row witnesses any line.
- **Header** (HEADERS/rebuild/include/engine/CTCPhysicsStandard.h, HEADERS.diff): a new add-only opt-in
  FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS, in the retail branch only, after the _IMPULSE block and before the unconditional
  `protected:` member run. It is outside _MOVE / _IMPULSE, which landed rows define (RHP15-6). It has its own `protected:` label, the two
  declarations `void ApplyGravitationalForces(); // 0x008E5F00` and `void ApplyEnvironmentalForces(); // 0x008E5FB0`, then `public:`.
  - Both names are FableWin only (one PDB, no descriptive line; owner 2026-11-30). The spelling `IAEXXZ` is protected, non-virtual and
    void(void), as the header declares them.
  - pin_asserts: pinned 0 (every assert in the file is already `_AT`; evidence/i1/pin_asserts.txt). The opt-in lands with its first
    definers, these two rows (RHP20-2).
- **Rows (rows/i1/):** the HEAD local CTCPhysicsBase / CTCPhysicsStandard / CWorldMap models are dropped. Each row uses Move 0x008E5D40's
  retail define set minus the _MOVE / _MOVE_OVERRIDE / _IMPULSE / COLLISION_RESPONSE / MOVE_ACCESSORS / C3DVECTOR opt-ins, plus the new
  opt-in. 0x008E5F00 adds CTCPHYSICSBASE_WORLDMAP, _APPLYACCELERATION, CWORLDMAP and _GROUNDFACENORMAL; 0x008E5FB0 adds
  CTCPHYSICSBASE_GETAIRRESISTANCE.
  - The retail-branch virtuals are IsAffectedByGravity (slot 48), IsAffectedByAir (49) and IsOnGroundSurface (56), as the callers' slots
    show. The local models' made-up GetFeelsGravity / GetFeelsAirResistance / IsOnGround / IsMoving were never symbols (virtual calls).
  - `extern const float DELTA_NOTIONAL_ZERO;` stays in 0x008E5F00 (a global; no shared header declares it outside unrelated inline
    headers).
  - Each row has a `// Leaf:` line with its new self and an identity comment (the three sources).
  - Tests are unchanged: both are flat self-contained copies (RHP11-3) that do not include the row. HEAD row and test texts prechecked
    PASS before the locks (work/pre_head_i1.log), new rows PASS (work/pre_new_i1.log). Locks: 0x008E5F00, 0x008E5FB0.
- **Deciding test** (evidence/i1/objcmp_*.txt; first compile, default C3DVector branch):
  - Leaf raw-equal and masked-equal, 168 v 168 and 52 v 52.
  - The only symbol change in each object is the self DEF: QAE PerformForceUpdates -> ApplyGravitationalForces, and CThing AddToRenderList
    -> ApplyEnvironmentalForces. No UND changes; GetWorldMap `IAE`, ApplyAcceleration, GetGroundFaceNormalAt and GetAirResistance `QBE` are
    already the HEAD spellings.
  - pk_all `--leaf` (HEAD with the rec self, new with the row Leaf; each `# leaf` line names it; evidence/i1/pk/): **0 NEQ**, HEAD and new
    identical. 0x008E5F00 has NOADDR pick-any `??0C3DVector@@QAE@MMM@Z` (25) and GetSquaredMagnitude (31), 0x008E5FB0 has NOADDR
    `??XC3DVector@@QAEABV0@M@Z` (33). None is leaf-referenced, and all three are already in HEAD.
  - `??_7` (evidence/i1/vt7.txt): none of the 4 objects defines a `??_7` / `??_R`. The control: HP21's vt_plant.obj, read by the same
    reader, lists its `??_7` and `??_R0..4` (evidence/i1/vt7_control.txt).
- **Grades HEAD v new** (work/g_i1n, g_i1s, g_i1sl; tools/job_hp23_i1.sh):
  - STRICT=0: RELOCATION_MATCH PASS for both rows on both sides.
  - strict: **HEADER_POLICY (HEAD) -> RELOCATION_MATCH PASS (new) for both**. HEAD's lines were SHARED_HEADER_AVAILABLE CWorldMap /
    CTCPhysicsBase / CTCPhysicsStandard (0x008E5F00) and CTCPhysicsBase / CThing (0x008E5FB0).
  - strict leaf (new): PASS for both.
  - The new side warns STANDIN_LEAF (the catalog still names PerformForceUpdates / CThing::AddToRenderList). The unit's CATALOG.tsv
    relabels both, and the warning goes with it.
- **equiv_check** over CTCPhysicsStandard.h's includer closure (hclosure on the HEAD tree: 54 rows; tools/eq_hp23_i1.sh; evidence/i1/equiv_*):
  - real: **0 differing of 54**;
  - token tree (`typedef int FableHp23PlantedToken;` after the guard): **51 rows flag (52 lines: 51 src, 1 test)**.
  - The 3 that do not flag are 0x00726700, 0x00726780 and 0x00726960. noflag_why (cpp -H on the token tree) reads NOT_INCLUDED for source
    and test of each: their hclosure path is CTCPhysicsNavigator.h, which includes CTCPhysicsStandard.h only under an opt-in they do not
    define.
  - The two unit rows are not in the closure: their HEAD texts do not include the header.
- **Callee** (evidence/i1/callee/; reloc_identity.check, data references included):
  - Differential: pairs_same for both (4 pairs and 1 pair), hard 0.
  - Absolute: GetGroundFaceNormalAt (0x0063AB10) and GetAirResistance (0x006AFDE0) are SELF. GetWorldMap 0x006AF620 and
    DELTA_NOTIONAL_ZERO 0x0129BA3C are NO_SELF (no self line; both closed).
  - ApplyAcceleration 0x006B0210 is DIFF_AT_LANDED: its self is the stand-in `?ApplyAcceleration@CTCPhysicsBase_Methods@@...`
    (split_fixable). That is unchanged from HEAD and not this unit's; the pair is the PDB spelling.
- **Table:** neither row witnesses or is the target of any reloc_bindings line, so TABLE_CHANGES.tsv is header-only. apply_table --dry:
  `{} misses 0`, multi-target 21 -> 21 (evidence/i1/apply_table_dry.txt).
- **Hash-keyed lists:** datum_witnesses / einit_anchors / einit_thunks have 0 lines for either address (case-blind).
- **T3_PORT_QUEUE:** no line names 0x008E5F00 or 0x008E5FB0 in any column. OPEN.tsv has neither.
- **New-spelling census** (RHP14-5 / R512-1 form): ApplyGravitationalForces / ApplyEnvironmentalForces occur nowhere in rebuild/src,
  rebuild/tests, rebuild/include or rebuild/oracles at HEAD (grep rc 1). The new header has declarations only, with no inline body or macro
  calling them, so the unit's two rows are the only definers and there are no binders.
- **Definer link** (tools/link_hp23_i1.sh; expected stated in the script before the run; evidence/i1/link/):
  - Set: HEAD objects of 0x004C7AC0, 0x008E5670, 0x008E5D40, 0x00725C40, 0x00726CE0 and 0x004BF9E0 (the AddToRenderList table witness),
    plus the two unit rows HEAD v new.
  - **HEAD has 1 duplicate, `?AddToRenderList@CThing@@QAEXXZ` (head 0x008E5FB0 v 0x004C7AC0). New has 0, added 0.** The unit removes
    a HEAD duplicate.
  - Control (+ agf_plant.obj, a copy of the new 0x008E5F00 object): exactly +1, `?ApplyGravitationalForces@CTCPhysicsStandard@@IAEXXZ`,
    as stated.
- **Tracker dry run** (expected first: evidence/i1/trk/i1_expect.txt; REPO_STABLE): **exactly the stated moves, 0 NEW_SPLIT, agree_pdb
  31,958 -> 31,959.**
  - 0x008E5F00: agree_unverified -> agree_pdb (pdb_sets fablewin).
  - 0x008E5FB0: agree_pdb -> agree_pdb, with the self respelled and pdb_sets egor,fablewin -> fablewin.
  - 0x004C7AC0: unchanged (agree_pdb, egor,fablewin).
- **Catalog** (UNITS/hp23_force_helpers/CATALOG.tsv):
  - 0x008E5F00 -> CTCPhysicsStandard::ApplyGravitationalForces (module CTCPhysicsStandard);
  - 0x008E5FB0 -> CTCPhysicsStandard::ApplyEnvironmentalForces (module CThing -> CTCPhysicsStandard).
- **Holds:** the unit closes research HOLDS line 65 (F513-2, one name at two addresses) and line 86 (F514-5). Line 81 (F514-6, the
  functions.tsv boundary gap) stays open; it is not this unit's.
- r449d: CTCPhysicsStandard.h already existed and the opt-in adds no class, so the shared-header check flags nothing new. Both rows go
  strict HEADER_POLICY -> PASS.

## Item 2: the CDrawAbilityButtons pair -- READY, unit UNITS/hp23_ab_dtor (2 rows) + HEADERS/ (NPlayerGui_CDrawAbilityButtons.h, includer-proven)
- **Header** (a body change to an existing header, so RHP14-1 applies): engine/NPlayerGui_CDrawAbilityButtons.h wraps the user
  `~CDrawAbilityButtons();` in `#ifndef FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_IMPLICIT_DTOR` (a new opt-in that no landed row
  defines; RHP15-6). pin_asserts first: the plain `FABLE_STATIC_ASSERT(sizeof==84)` moved two lines, so it is pinned
  `FABLE_STATIC_ASSERT_AT(35, ...)`, its old line (pinned 1). Built in work/inc_new2 (inc_head + this change only; root_new2).
- **Includer proof (the stop rule did not fire):**
  - hclosure on the HEAD tree: 4 rows, 0x0064528A, 0x0064AE80, 0x0064B1AC and 0x0064DB2B. All four define _PASS23; none defines the new
    macro. Their files are 4 sources and 2 tests.
  - equiv_check real: **0 differing of 4**. Token tree (`typedef int FableHp23PlantedToken2;` after the guard): **4 of 4 rows flag, 6
    lines (4 src, 2 tests)**, so every closure row flags.
  - Byte and symbol check beside it (tools/incl_hp23_i2.sh): the four sources compiled on root_new2 with their catalog flags, objeq against
    their HEAD census objects: **SYMS_EQUAL and SECTIONS_EQUAL for all 4** (evidence/i2/includers_objeq.txt).
- **Binders** (by target, not symbol): reloc_bindings has one line targeting 0x00441EE0, line 15683
  `?CLandscapeBackgroundPatch_dtor_00441ee0@@YIXPAVCLandscapeBackgroundPatch@@@Z` (witness 0x00442F00, in the unit). No line targets
  0x00442F00, and no landed text names the stand-in `??1CPrimitiveHandleSet_00441ee0`.
  - The DeleteData<AB> row 0x004439C0 calls 0x00441EE0 as `?Cleanup_00441ee0@T@@QAEXXZ`, a row-local `struct T` with no table line. It is a
    drawer DeleteData row (naming lane, "not yours"), so it stays out, as HP22 left 0x00443890 out. RULINGS_NEEDED RHP23-1.
- **Rows (rows/i2/, 0x00441CB0's form):** the QAI rows' define set (DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE, CINTELLIGENTPOINTER,
  CIVCOUNTEDPOINTER, CENGINEPRIMITIVEHANDLE, CENGINEPRIMITIVEHANDLE_DTOR, CDRAWBASE_HANDLES, CDRAWBASE_IMPLICIT_DTOR), plus
  CDRAWABILITYBUTTONS_PASS23 and the new _IMPLICIT_DTOR.
  - Text: NPlayerGui_CDrawBase.h, CEnginePrimitiveHandle.h, `enum EEngine2DLayer;` (DrawButton's parameter type, 0x00645292's form:
    CEnginePrimitive2DSprite.h defines it at global scope), the AB header, CCountedPointer.h, and the
    `CCountedPointer<NPlayerGui::CDrawAbilityButtons>::DeleteData` instantiation alone.
  - Selves: **??1CDrawAbilityButtons@NPlayerGui@@QAE@XZ** (Ego_r 0x00450C80 + FableWin 0x01A8D930) and
    **??_GCDrawAbilityButtons@NPlayerGui@@QAEPAXI@Z** (FableWin 0x01A8C5A0, one PDB).
  - Tests are unchanged: both are flat self-contained copies (RHP11-3). Prechecks: HEAD rows + tests PASS before the locks
    (work/pre_head_i2.log), new rows PASS (work/pre_new_i2.log). Locks: 0x00441EE0, 0x00442F00.
- **Deciding test** (evidence/i2/objcmp_*, pk/):
  - objcmp HEAD v new: leaf raw-equal and masked-equal (297 v 297, 30 v 30).
    - 0x00441EE0 has no UND change. Its self is now a pick-any COMDAT, the implicit destructor, as for QAI. It gains the
      vector<CIntelligentPointer<CParticleEmitter>> internals, ??1CDrawBase, ??_G and DeleteData<AB> as pick-any.
    - 0x00442F00's only UND change is the stand-in callee -> ??1CDrawAbilityButtons. It gains the same pick-any stack as 0x00442DA0 did.
  - pk_all `--leaf` (HEAD with the rec self; new with the row Leaf; `--addrs` = HP22's addrs_i2.tsv): **0 NEQ in both new objects.**
    - The trio reads EQ at its addresses: ??1 297 at 0x00441EE0 (leafref y in 0x00442F00's object), ??_G 30 at 0x00442F00, DeleteData 23
      at 0x004439C0.
    - Also EQ: ~vector<CEnginePrimitiveHandle> 50 at 0x00440C40, and ??1 / ??_G / Clear CEnginePrimitiveHandle 93 / 114 / 57.
    - The rest are NOADDR std internals and ??1CDrawBase (FableWin 0x01A7B030), none leaf-referenced.
  - **RHP20-1 gate:** rows/i2/0043b570_ab.cpp is HP22's scratch rows/i2/0043b570_qai.cpp with AbilityButtons' one-line model dropped for
    the header (+ PASS23 / IMPLICIT_DTOR / `enum EEngine2DLayer;`), and CDrawAbilityButtonsPC's `_body` dropped (0x54 - 0x54). Both files
    were compiled on root_gate2 (inc_new2 + HP21's waiting NPlayerGui_CDrawHealth.h). Against that control, **exactly the three AB lines
    flip: ??1 NEQ 51 -> EQ 297 (reach y), ??_G NEQ 71 -> EQ 30, DeleteData NEQ 63 -> EQ 23. Nothing else changes**
    (evidence/i2/pk/scr_ab_v_ctl.txt).
  - `??_7` (evidence/i2/vt7.txt): HEAD 0x00441EE0 already defines `??_7CEnginePrimitiveHandle@@6B@`. New 0x00441EE0 and **new
    0x00442F00** define it too, the same one-slot table HEAD 0x00441CB0 / 0x00442DA0 emit, with its existing table line to 0x0122F598.
    No drawer `??_7` / `??_R`. That is RHP22-4: no override probe.
- **Grades HEAD v new** (work/g_i2n, g_i2s, g_i2sl; tools/job_hp23_i2.sh; new side on root_new2):
  - STRICT=0: PASS both sides.
  - strict: 0x00441EE0 PASS -> PASS (its HEAD local class had no header); **0x00442F00 HEADER_POLICY -> PASS**.
  - strict leaf (new): PASS both.
- **Callee** (evidence/i2/callee/): 0x00441EE0 pairs_same (3 pairs). 0x00442F00 has one pair respelled at the same target
  (`?CLandscapeBackgroundPatch_dtor_00441ee0@@...` -> ??1CDrawAbilityButtons, 0x00441EE0). Absolute: it is DIFF_AT_LANDED only against the
  unit's own old self. Hard 0.
- **Census:**
  - Old spellings: `??1CPrimitiveHandleSet_00441ee0` is named only by 0x00441EE0. `?CLandscapeBackgroundPatch_dtor_00441ee0` is named only
    by 0x00442F00 and its own test (a local definition), with one table line.
  - New spellings (R508-2): symscan over the 44 census objects (the 38 landed text namers of CDrawAbilityButtons, 0x004439C0, 0x00444980,
    0x00440C40, 0x0041C4A0, 0x0041BE70, 0x0041C500; evidence/i2/symscan_cen_l2.tsv). **Only 0x0043B570 emits AB family names.** Its HEAD pk
    (evidence/i2/pk/pk_head_0043b570.tsv): ??_G EQ 30, DeleteData EQ 23 (leafref y), ??1 NEQ 5 v 297 (pick-any, reach n). The ??1 copy goes
    EQ in the scratch, so by the cycle clause it is a DEBT line, not a hold (RHP22-3).
- **Definer link** (tools/link_hp23_i2.sh; expected stated in the script before the run; evidence/i2/link/): set = the 44 census objects.
  **HEAD has 9 duplicates (HEAD debt: two ??1 / Clear CEnginePrimitiveHandle, ClearGui, two DrawButton, GFAnchorToBottomRight, two GetPlayer,
  PeekGuiDef). New has the same 9, added 0.** The control (+ ab_plant.obj, one strong ??1CDrawAbilityButtons) adds exactly +1, that
  symbol (v 0x0043B570's pick-any copy), as stated.
- **Table** (UNITS/hp23_ab_dtor/TABLE_CHANGES.tsv): replace line 15683's stand-in -> ??1CDrawAbilityButtons (target 0x00441EE0, witness
  0x00442F00, no other witness). apply_table --dry `{'replace': 1} misses 0`, multi-target 21 -> 21. Neither row witnesses any other line.
- **Hash-keyed lists:** 0 lines. **T3_PORT_QUEUE:** no line names 0x00441EE0 or 0x00442F00.
- **Catalog:**
  - 0x00441EE0 -> NPlayerGui::CDrawAbilityButtons::~CDrawAbilityButtons (was CPSCDecalRenderer::~CPSCDecalRenderer / CPrimitiveHandleSet_00441ee0);
  - 0x00442F00 -> ``NPlayerGui::CDrawAbilityButtons::`scalar deleting destructor'`` (was _global::ScalarDeletingDtor_00442f00).
- **Tracker dry run** (expected first: evidence/i2/trk/i2_expect.txt; REPO_STABLE, same input hash as item 1): **exactly the stated
  moves, 0 NEW_SPLIT, agree_pdb 31,958 -> 31,960.** 0x00441EE0 split_unknown -> agree_pdb (SPLIT_CLOSED, 2 -> 1 spelling); 0x00442F00
  standin -> agree_pdb.
- r449d: the AB header already exists; this change adds no class, so the shared-header check flags nothing new. The 4 includers'
  objects are identical to HEAD.

## Item 3: the CDrawGuildSeal pair -- READY, unit UNITS/hp23_gs_dtor (2 rows) + HEADERS/ (NPlayerGui_CDrawGuildSeal.h, includer-proven)
- **Header:** engine/NPlayerGui_CDrawGuildSeal.h wraps the user `~CDrawGuildSeal();` in
  `#ifndef FABLE_RETAIL_NPLAYERGUI_CDRAWGUILDSEAL_IMPLICIT_DTOR`, a new opt-in (item 2's form). Its one assert is already
  `FABLE_STATIC_ASSERT_AT(29, ...)`, so pin_asserts pinned 0. Built in work/inc_new3 (inc_head + this change only; root_new3).
- **Includer proof:**
  - hclosure: 2 rows, 0x00437800 and 0x0064A639, with 3 files.
  - equiv_check real: **0 differing of 2**.
  - Token tree: **both rows flag, 3 lines** (2 src, 0x0064A639's test). 0x00437800's test does not include the header (NOT_INCLUDED); its
    source flags.
  - Both sources compiled on root_new3 v their HEAD census objects: **SYMS_EQUAL / SECTIONS_EQUAL** (evidence/i3/includers_objeq.txt).
- **Binders** (by target): reloc_bindings has no line targeting 0x00444ED0 or 0x00445390. 0x00444ED0 witnesses line 13177, the one-parameter
  stand-in `??1?$deque@U?$pair@VCCharString@@J@std@@@std@@QAE@XZ` (target 0x004432B0). 0x00445390 bound 0x00444ED0 as the stand-in
  `?Dtor_00444ed0@T@@QAEXXZ`, which has no line. DeleteData<GS> 0x004454E0 (`@OnDie@4`, naming lane) stays out (RHP23-1's form).
- **Rows (rows/i3/):** item 2's form with the GuildSeal header.
  - Defines: DEF_CLASS_BASE, CENGINEPERSISTENTPRIMITIVEBASE, CDRAWBASE_HANDLES, CDRAWBASE_IMPLICIT_DTOR (the 2DText set; GuildSeal embeds
    no handle), FABLE_RETAIL_STLP_QUEUE (the header's `std::queue`, as 0x0064A639 defines it), CDRAWGUILDSEAL_PASS23 and the new
    _IMPLICIT_DTOR.
  - Text: `class CEnginePrimitivePrepareInfo;` (Draw's parameter type), the explicit-specialization declaration below, and the
    DeleteData<CDrawGuildSeal> instantiation alone.
  - Selves: **??1CDrawGuildSeal@NPlayerGui@@QAE@XZ** (unchanged; Ego_r 0x00450E00 + FableWin 0x01A8D6C0; RESULTS has it in both columns)
    and **??_GCDrawGuildSeal@NPlayerGui@@QAEPAXI@Z** (FableWin 0x01A8C420, one PDB).
  - Tests are unchanged flat copies (RHP11-3). Prechecks: HEAD rows + tests PASS before the locks (work/pre_head_i3.log), new rows PASS
    (work/pre_new_i3.log, final text). Locks: 0x00444ED0, 0x00445390.
- **The ~deque copy (found by the first deciding test; evidence/i3/v1_deque_copy/):**
  - On the plain header form, both new objects emitted a pick-any `~deque<pair<CCharString,long>, allocator<...> >` copy from the shared
    fable_deque.h body. pk_all read it **NEQ 154 v 150 at 0x004432B0, leaf-referenced (y) in 0x00444ED0's object**: a hold under R502-2.
    The leaves were already raw-equal (74 / 30), because the destructor calls ~deque out of line either way.
  - Cause: the landed 0x004432B0 (fitted model) calls `__destroy_aux` as retail does, a __fastcall with the tag in ecx. The shared STLport
    `_Destroy` path pushes the tag pointer: 4 bytes.
  - Fix in the rows, with no header change: `template<> std::deque<std::pair<CCharString, long>, std::allocator<std::pair<CCharString,
    long> > >::~deque();`, an explicit-specialization declaration in the landed `template<> ...::~_List_base();` form (e.g. 0x00846410,
    0x00846100). It sits after the includes and before the DeleteData instantiation. The TU then emits no ~deque copy (UND only), and the
    call names the same symbol at the same target. RULINGS_NEEDED RHP23-2 asks whether this form is accepted; the header-lane alternative
    is a DEBT line.
- **Deciding test (final text; evidence/i3/objcmp_*, pk/):**
  - objcmp HEAD v new: leaf raw-equal and masked-equal (74 v 74, 30 v 30).
    - 0x00444ED0's only UND change is the deque destructor, one-parameter stand-in -> the full STLport spelling (0x004432B0's self). Its
      strong stand-in deleter `?DestroyDrawGuildSeal@@YIXPAV...` is gone. The self stays the pick-any implicit destructor.
    - 0x00445390: the stand-in callee `?Dtor_00444ed0@T` -> ??1CDrawGuildSeal. The strong stand-in self `?VecDel@T@@QAEPAXI@Z` -> the
      pick-any `??_G`.
  - pk_all `--leaf` (`--addrs` = addrs_i3.tsv: addrs_i2 + the full ~deque spelling -> 0x004432B0): **0 NEQ in both new objects.**
    - EQ: ??1 74 at 0x00444ED0 (leafref y in 0x00445390's object), ??_G 30 at 0x00445390, DeleteData 23 at 0x004454E0, ~vector 50 at
      0x00440C40.
    - The rest are NOADDR std internals (vector<C2DVector>, queue) and ??1CDrawBase, none leaf-referenced.
  - **RHP20-1 gate:** rows/i3/0043b570_gs.cpp is item 2's scratch with GuildSeal's one-line model dropped for the header (+ STLP_QUEUE,
    PASS23, IMPLICIT_DTOR and the same ~deque declaration). It and its control (rows/i2/0043b570_ab.cpp) were compiled on root_gate3
    (inc_head + both drawer opt-ins + HP21's waiting Health header).
    - **Exactly the three GS lines flip: ??1 NEQ 51 -> EQ 74 (reach y), ??_G NEQ 71 -> EQ 30, DeleteData NEQ 63 -> EQ 23.**
    - 10 NOADDR vector<C2DVector> / queue internals appear, and nothing else changes (evidence/i3/pk/scr_gs_v_ctl.txt).
    - Without the ~deque declaration the scratch also gained the NEQ ~deque copy (v1 evidence).
  - `??_7`: none of the four objects defines a `??_7` / `??_R` (evidence/i3/vt7.txt; the reader's control is item 1's).
- **Grades HEAD v new** (work/g_i3n, g_i3s, g_i3sl, final text; the first-text grades are in work/*_v1):
  - STRICT=0: PASS both sides.
  - strict: **0x00444ED0 HEADER_POLICY -> PASS**; 0x00445390 PASS -> PASS (`struct T` has no header).
  - strict leaf (new): PASS both.
- **Callee** (evidence/i3/callee/): hard 0.
  - 0x00444ED0: the deque pair is respelled at the same target 0x004432B0, and the new pair is SELF (0x004432B0's self). `_free` is the
    same.
  - 0x00445390: `?Dtor_00444ed0@T` -> ??1CDrawGuildSeal at 0x00444ED0, now SELF (was DIFF_AT_LANDED). `??3` is the same.
- **Census:**
  - Old spellings: the one-parameter deque spelling is bound only by 0x00444ED0 (line 13177). `?Dtor_00444ed0@T` / `?VecDel@T` /
    `DestroyDrawGuildSeal` occur only in the unit rows.
  - New spellings: symscan over the 46 census objects (the 41 other landed text namers of CDrawGuildSeal, 0x004454E0, 0x00445520,
    0x004432B0, 0x00440C40, 0x0043F560; evidence/i3/symscan_cen_l3.tsv). **Only 0x0043B570 emits GS family names:** ??_G EQ 30,
    DeleteData EQ 23, and ??1 NEQ 5 v 74 (pick-any, reach n), per item 2's HEAD pk of the same object.
  - The unit does not newly land ??1CDrawGuildSeal (HEAD 0x00444ED0 already defines it), and its newly landed ??_G reads EQ there.
    The ??1 copy goes EQ in the scratch: a DEBT line (RHP22-3).
- **Definer link** (tools/link_hp23_i3.sh for the census, link_hp23_i3b.sh after the declaration; expected stated before each run;
  evidence/i3/link/):
  - **HEAD 14 duplicates (HEAD debt: ClearGui, PeekGuiDef, 12 CEAXListener setters among the 0x00C6xxxx namers), new the same 14, added 0.**
  - Control (+ gs_plant.obj, one strong ??1CDrawGuildSeal): exactly +1, that symbol (v 0x0043B570's pick-any copy).
  - Unresolved: HEAD leaves the one-parameter deque spelling and `?Dtor_00444ed0@T` unresolved. New resolves both: the full deque spelling
    to 0x004432B0's object, and ??1CDrawGuildSeal to new 0x00444ED0. The only new-side unresolveds from the unit are `free` / `operator
    delete` (library), as HEAD's.
  - The first link (with the v1 ~deque copy) also added 0. 0x004432B0's own definition is a COMDAT (explicit instantiation).
- **Table** (UNITS/hp23_gs_dtor/TABLE_CHANGES.tsv):
  - replace line 13177's one-parameter deque spelling -> the full spelling (target 0x004432B0, witness 0x00444ED0, no other witness);
  - add `??1CDrawGuildSeal@NPlayerGui@@QAE@XZ 00444ed0 00445390` (HEAD's `?Dtor_00444ed0@T` binding had no line; HP22's 2DText `??_G`
    form).
  - Both re-derive from the new objects (the callee pairs). apply_table --dry `{'replace': 1, 'add': 1} misses 0`, 21 -> 21.
- **T3:** **closes the T3_PORT_QUEUE line nf374 / 0x004432B0** (line 3194 after NF516, 3195 before; "binder 0x00444ED0: STL deque stand-in lacks the allocator argument").
  The unit answers it, because 0x00444ED0 now binds the allocator spelling (R504-3; T3_CLOSED.tsv). No other T3 line names 0x00444ED0
  or 0x00445390.
- **Hash-keyed lists:** 0 lines (case-blind).
- **Catalog:** 0x00445390 -> ``NPlayerGui::CDrawGuildSeal::`scalar deleting destructor'`` (was _global::ScalarDeletingDtor_00445390).
  0x00444ED0 already reads NPlayerGui::CDrawGuildSeal::~CDrawGuildSeal.
- r449d (both drawer headers; evidence/r449d_drawers.txt): hdrpolicy_rows over the 74 landed text namers of either class, HEAD text,
  inc_head v inc_all (all three header changes). **0 rows change their warning set.** 27 rows flag one of the two headers on both
  sides; that is existing debt.
- **Tracker dry run, item 3** (expected first: work/trk/i3_expect.txt; REPO_STABLE on the pre-NF516 base): **exactly the stated moves, 0
  NEW_SPLIT, agree_pdb 31,958 -> 31,960.**
  - 0x004432B0: split_fixable -> agree_pdb (SPLIT_CLOSED, 2 -> 1 spelling).
  - 0x00445390: standin -> agree_pdb.
  - 0x00444ED0: agree_pdb -> agree_pdb; its spelling list gains the 0x00445390 binder.

## HEAD moved: NF516 landed during the run (coordinator message; 5 rows, no header change)
- What changed: reloc_bindings, self_symbols and build_candidates at 04:01, with sources 0x00443500, 0x00443820, 0x00444670, 0x00644644
  and 0x00856240 newer than my brief. None of them is a unit row, or in any of my link sets, includer closures or namer lists:
  - the intersection is empty (work/changed_since_brief.txt);
  - the CDrawAbilityButtons / CDrawGuildSeal namer lists recomputed on the new HEAD are unchanged;
  - rebuild/include is still diff -rq equal to inc_head;
  - orig/ (12 files) is still equal to the landed sources and tests.
- My first all-units tracker pair straddled the landing (REPO_CHANGED; work/trk/*_changed1*: its 0x00443820 / 0x00856240 lines are
  NF516's, not mine). It is discarded.
- **Tracker pairs rerun on the post-NF516 base** (evidence/all/trk/; all four REPO_STABLE with the same input hash b9baf25a...; base
  agree_pdb 31,961):
  - all three units: **exactly the 7 stated moves (all_expect.txt), 0 NEW_SPLIT, 31,961 -> 31,966**;
  - item 1 alone: 31,961 -> 31,962;
  - item 2 alone: 31,961 -> 31,963;
  - item 3 alone: 31,961 -> 31,963.
  - The moves are the same as on the old base.
- **Recheck after NF516** (tools/recheck_hp23.sh, one job; evidence/recheck/):
  - **Census:** fresh HEAD census objects of all three link sets (6 + 44 + 46). By objeq each is equal to the pre-NF516 one (0 differ).
    The namer lists and symscan inputs are unchanged.
  - **HEAD-side strict** (re-pulled payloads, equal to the graded ones as parsed JSON, 6 of 6): HEADER_POLICY for 0x008E5F00,
    0x008E5FB0, 0x00442F00 and 0x00444ED0; RELOCATION_MATCH for 0x00441EE0 and 0x00445390, as before. New-side strict: PASS for all 6.
    Not worse.
  - **pk_all `--leaf`** on fresh HEAD and new objects of all 6 rows and on fresh HEAD 0x0043B570: identical to the first runs (same
    verdicts, sizes and reach), with 0 NEQ in every new object.
  - **Scratch 0x0043B570 gates**, recompiled with their controls: identical to the first runs. AB flips exactly its three lines, and GS
    flips exactly its three.
  - **Definer links** on the fresh census: link1 HEAD 1 -> new 0 (the AddToRenderList duplicate goes), link2 9 -> 9, link3 14 -> 14. Added 0
    in each, and each control is exactly +1 with its planted symbol.

## Final checks after the advisor's review
- **Item 2, `??_7CEnginePrimitiveHandle@@6B@` (RHP22-4):** vtslots and vtread on HEAD 0x00441EE0, new 0x00441EE0 and new 0x00442F00
  (evidence/i2/vtslots.txt, vtread.txt). All three give one slot, slot 0 = `??_ECEnginePrimitiveHandle@@UAEPAXI@Z`, read DTOR against
  retail 0x0122F598 slot 0 = 0x0041C500. That is the identical table HEAD 0x00441EE0 already emits, and the definer set gains 0x00442F00
  (as HP22's 0x00442DA0 did). No override probe was run (RHP22-4).
- **Item 3, census of the full `~deque` spelling** (llvm-nm --defined-only over the 90 fresh HEAD census objects of link sets 2 and 3):
  **only 0x004432B0 defines it.** It is its own self, a COMDAT with selection 2 (select-any) in its object, so the inference from the link
  is confirmed. No other landed row on the GuildSeal header emits a copy (0x0064A639, 0x00651904, 0x0065196C and 0x0064E0DA do not), so
  there is no HEAD debt line for it. After the declaration, the unit's new objects reference it UND only.
- **Gained names** (gained_hp21.py on the final objcmp reports; evidence/i{1,2,3}/gained_names.tsv):
  - item 1: 2 names, the two FableWin selves;
  - item 2: 48, all in a PDB set or std (22 std, 19 FableWin, 5 both, 1 Ego_r, 1 Ego_d carved);
  - item 3: 43 (28 std, 12 FableWin, 3 both).
  - None is in no set. Two gained names are landed selves: `??_GCEnginePrimitiveHandle` (0x0041C500, EQ 114, in link set 2) and
    ??1CDrawGuildSeal (0x00444ED0, the unit's own row, EQ 74). Both read EQ, and both rows were in the link.
- **Line numbers re-grepped after NF516:**
  - research HOLDS: line 65 (008e5fb0 004c7ac0, F513-2), line 86 (008e5f00 008e5fb0, F514-5) and line 81 (F514-6) are unchanged;
  - the T3 line nf374 / 0x004432B0 is now line 3194 (T3_CLOSED.tsv cites it by address and tag);
  - reloc_bindings lines 13177 and 15683 are unchanged.

## Totals
- **Three independent units.** They share no row, test or header, and each compiles on HEAD + its own header hunk only (inc_new / inc_new2
  / inc_new3). HEADERS/ holds the three full files and HEADERS.diff their three hunks:
  - **hp23_force_helpers** (0x008E5F00, 0x008E5FB0) + the CTCPhysicsStandard.h hunk (add-only opt-in FABLE_RETAIL_CTCPHYSICSSTANDARD_FORCE_HELPERS).
    - 0x008E5F00: agree_unverified -> agree_pdb.
    - 0x008E5FB0: agree_pdb -> agree_pdb, self respelled.
    - Removes the HEAD AddToRenderList duplicate with 0x004C7AC0.
    - Closes research HOLDS 65 and 86.
  - **hp23_ab_dtor** (0x00441EE0, 0x00442F00) + the NPlayerGui_CDrawAbilityButtons.h hunk (`#ifndef ..._IMPLICIT_DTOR` around the user
    destructor, and the assert pinned `_AT(35)`).
    - 0x00441EE0: split_unknown -> agree_pdb.
    - 0x00442F00: standin -> agree_pdb.
  - **hp23_gs_dtor** (0x00444ED0, 0x00445390) + the NPlayerGui_CDrawGuildSeal.h hunk (`#ifndef ..._IMPLICIT_DTOR`).
    - 0x00445390: standin -> agree_pdb.
    - 0x004432B0: split_fixable -> agree_pdb.
    - Closes the T3 line nf374 / 0x004432B0.
    - **READY conditional on RHP23-2**, the row-local `template<> ...::~deque();` declaration. If the declaration is refused, the unit is an
      R502-2 hold (a leaf-referenced NEQ ~deque copy), and evidence/i3/v1_deque_copy is the proof. Items 1 and 2 do not depend on it.
- All three together, on the post-NF516 base: **agree_pdb 31,961 -> 31,966, 0 NEW_SPLIT.**
- Departures from the brief:
  - The DeleteData binders 0x004439C0 / 0x004454E0 are left out (naming lane; RHP23-1).
  - Item 3 uses the ~deque declaration (RHP23-2).
  - HEAD moved (NF516), and every gate was rerun or rechecked as above.
- Every write went to absolute paths under my folder. No git, no rm, FABLE_HDR_OVERLAY unset throughout. 0x0043B570 was compiled only as
  scratch / control copies.
- Locks released at hand-back (LOCKS.txt).
