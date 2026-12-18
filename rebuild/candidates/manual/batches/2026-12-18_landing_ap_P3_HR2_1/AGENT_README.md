# P3_HR2_1: CIME::Enable moves onto engine/NUISystem_CIME.h, and three binder rows call CIME::Shutdown, CEngineTextureMorphSet::AddTextureMorph and CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop by their PDB names, 8 rows, 4 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P3; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/P3_HR2_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at abca3a1927. Gated at b7bb1b39e3: `KIT_P3_HR2_1_GATES_PASS`, 180 s (`logs/gate_P3_HR2_1.log`).

PLAN6 producer P3 (lane B), hport first pass on batch:P3:R2:001 (queue/P3.tsv order 40): `hport.py plan` made 185 decisions from 244
addresses; prove kept 5 (route A 0x00404F40, route B four binder records); the rest were handed back (binder_row_reserved, target_ctor,
template, compile / leaf_differs). Rebuilt on the hport patch ad51060b2b: route B finds a class's shared definition in any rebuild/include
header, and reserved.py reports the unedited NUISystem_CIME.h includer 0x00402510 (GFMain, SHARED_ROWS lanes A,C) as RESERVED_INCLUDER_OK
(coordinator ruling 2026-12-18), so 0x00404F40 is back in.

- **0x00404F40 ?Enable@CIME@NUISystem@@QAEX_N@Z** (route A): the free CIME_Enable shim on a row-local CIME model becomes the member on
  engine/NUISystem_CIME.h, guarded opt-in FABLE_RETAIL_CIME_SELFROWS_P3_HR2_1. Includers 0x00402510, 0x00404C70, 0x00404CE0 are unedited.
- **0x004051C0 ?Shutdown@CIME@NUISystem@@QAEXXZ**: binder 0x00405650 CIME::Initialise (was NativeCIME::Reset), guarded opt-in
  FABLE_RETAIL_CIME_HPORT_004051C0 in rebuild/include/fable_ime.h.
- **0x006CA950 ?AddTextureMorph@CEngineTextureMorphSet@@QAEXJABVCCompositeBlendDesc@@@Z**: binder 0x0071DE80 CTCHeroMorph::UpdateTextureMorphs
  (was CTextureMapSet::Set) now includes engine/CEngineTextureMorph.h (the class's shared definition) and declares the member there under
  the guarded opt-in FABLE_RETAIL_CENGINETEXTUREMORPHSET_HPORT_006CA950.
- **0x008158D0 ?GetCylinderBaseAndTop@CPhysicalPrimitiveCylinder@NHitLocations@@QBEXABVCThing@@AAVC3DVector@@1@Z**: binders 0x00815BA0 and
  0x00815C40 (was GetDummyObjectOriginTransformed); NHitLocations::CPhysicalPrimitiveCylinder has no shared definition, so a bodiless declaration.

Left: 0x00888260 CEnvironmentThemeSetDay::GetBlendedTheme. With the shared header CEnvironmentThemeResourcePallette.h included, binder 0x006B4900
no longer compiles (C2084, placement operator new defined twice), so the row-local declaration of the first build is gone and the record stays open.

**Autoport rows (1).** 0x00404F40 `?Enable@CIME@NUISystem@@QAEX_N@Z`.

**Header opt-ins (1): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x00404F40 `?Enable@CIME@NUISystem@@QAEX_N@Z` in rebuild/include/engine/NUISystem_CIME.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 84 / 84 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Other owners (7).** 00402510 00404c70 00404ce0 00405650 0071de80 00815ba0 00815c40 (includers or binders respell_batch carried).

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CEngineTextureMorph.h, rebuild/include/engine/NUISystem_CIME.h, rebuild/include/fable_ime.h.

**Addresses taken.** 00402510 00404c70 00404ce0 00404f40 00405650 0071de80 00815ba0 00815c40.

**Reservation check.** `reserved.py --kit` (producer P3): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit, active.txt.

**Moves (4).** 00404f40 split_fixable -> agree_pdb; 004051c0 split_fixable -> agree_pdb; 006ca950 split_fixable -> agree_pdb; 008158d0 split_fixable -> agree_pdb.

**Left.** 1 lines (LEFT.tsv).

**Reserved includers (1).** 00402510 (plan5/SHARED_ROWS.tsv row of lanes A,C): unedited includers of the replaced header that another lane holds (RESERVED_INCLUDER_OK, ruling 2026-12-18); land_check step 4b measures each equal to HEAD.

## Landing
- Queue subject: land: P3_HR2_1, CIME::Enable moves onto engine/NUISystem_CIME.h and three binder rows call CIME::Shutdown, CEngineTextureMorphSet::AddTextureMorph and CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop by their PDB names, 8 rows, 4 tracker moves (PLAN6 hport kit P3_HR2_1)
- Body: hport first pass on batch P3 R2 001. CIME::Enable 0x00404F40 replaces its free shim and row-local model with the member on the shared header (guarded add-only opt-in; the GFMain includer 0x00402510 is unedited, RESERVED_INCLUDER_OK). The binder rows of CIME::Shutdown, CEngineTextureMorphSet::AddTextureMorph and CPhysicalPrimitiveCylinder::GetCylinderBaseAndTop call them by their PDB spellings and prove object equal under the rename; the first two through guarded opt-ins in fable_ime.h and CEngineTextureMorph.h. Built at abca3a1927: 0x00404F40, 0x004051C0, 0x006CA950 and 0x008158D0 split_fixable -> agree_pdb.
