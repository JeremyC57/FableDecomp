# PL_R1_1: 4 self rows move onto their shared class headers with their PDB spellings, 4 rows, 4 tracker moves

Built by the combined pipeline (codex_review/pipeline/pipeline.py; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/PL_R1_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at 0eb5d0a65a. Gated at 0eb5d0a65a: `KIT_PL_R1_1_GATES_PASS`, 251 s (`logs/gate_PL_R1_1.log`).

**Autoport rows (4).** 0x004DE0BD `?Transfer@CStealthDef@@UAEXAAVCPersistContext@@@Z`, 0x00799120 `?OpenShoppingInterface@CTCShopKeeper@@QAEXXZ`, 0x00A755C0 `?Initialise@CContainmentVolume@@QAE_NPBVCPlane@@KPAVCMovableResourceMemoryPool@@@Z`, 0x00BDC060 `?RenderBackground@CEngineLandscapeMap@@QAEXXZ`.

**Header opt-ins (4): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x004DE0BD `?Transfer@CStealthDef@@UAEXAAVCPersistContext@@@Z` in rebuild/include/engine/CStealthDef.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 72 / 72 (unchanged); virtual: overrides base `CDefClassBase`, retail vftable slot 18 (a slot the base already has), base declaration as VC7.1 resolves it `?Transfer@CDefClassBase@@UAEXAAVCPersistContext@@@Z` (same return type, convention, parameters, const).
- 0x00799120 `?OpenShoppingInterface@CTCShopKeeper@@QAEXXZ` in rebuild/include/engine/CTCShopKeeper.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 28 / 28 (unchanged); non-virtual declaration: no vftable slot, no layout change.
- 0x00A755C0 `?Initialise@CContainmentVolume@@QAE_NPBVCPlane@@KPAVCMovableResourceMemoryPool@@@Z` in rebuild/include/engine/CContainmentVolume.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 16 / 16 (unchanged); non-virtual declaration: no vftable slot, no layout change.
- 0x00BDC060 `?RenderBackground@CEngineLandscapeMap@@QAEXXZ` in rebuild/include/engine/CEngineLandscapeMap.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 116 / 116 (unchanged); non-virtual declaration: no vftable slot, no layout change.

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CContainmentVolume.h, rebuild/include/engine/CEngineLandscapeMap.h, rebuild/include/engine/CStealthDef.h, rebuild/include/engine/CTCShopKeeper.h.

**Addresses taken.** 004de0bd 00799120 00a755c0 00bdc060.

**Reservation check.** `reserved.py --kit`: no address of the kit is in plan5 RESERVED.tsv, assign/codex, assign/b, assign/c or a lane PAUSE_STATE.

**Moves (4).** 004de0bd rtti_identified -> agree_pdb; 00799120 split_fixable -> agree_pdb; 00a755c0 split_fixable -> agree_pdb; 00bdc060 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: 4 self rows move onto their shared class headers with their PDB spellings, 4 rows, 4 tracker moves (pipeline kit PL_R1_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x004DE0BD CStealthDef::Transfer, 0x00799120 CTCShopKeeper::OpenShoppingInterface, 0x00A755C0 CContainmentVolume::Initialise, 0x00BDC060 CEngineLandscapeMap::RenderBackground. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x004DE0BD, 0x00799120, 0x00A755C0, 0x00BDC060. Guarded add-only opt-in declarations added to rebuild/include/engine/CContainmentVolume.h, rebuild/include/engine/CEngineLandscapeMap.h, rebuild/include/engine/CStealthDef.h, rebuild/include/engine/CTCShopKeeper.h. Built at 0eb5d0a65a: 4 moves expected (rtti_identified/split_fixable -> agree_pdb).`
