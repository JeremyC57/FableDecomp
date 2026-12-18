# HP_HOLD2P1_1: 2 self rows move onto their shared class headers with their PDB spellings, 2 rows, 2 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P1; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/HP_HOLD2P1_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at d3a0c2a282. Gated at f164ee5f52 (re-gated at the current FullDecomp tip; no staged file changed since the build): `KIT_HP_HOLD2P1_1_GATES_PASS`, 52 s (`logs/gate_HP_HOLD2P1_1.log`).

**Autoport rows (2).** 0x004D341E `?GetSizeofClass@CSpotLightDef@@UAEKXZ`, 0x004D458A `?GetSizeofClass@CHighlightItemDef@@UAEKXZ`.

**Header opt-ins (2): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x004D341E `?GetSizeofClass@CSpotLightDef@@UAEKXZ` in rebuild/include/engine/CSpotLightDef.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 68 / 68 (unchanged); virtual: overrides base `CDefClassBase`, retail vftable slot 20 (a slot the base already has), base declaration as VC7.1 resolves it `?GetSizeofClass@CDefClassBase@@UAEKXZ` (same return type, convention, parameters, const).
- 0x004D458A `?GetSizeofClass@CHighlightItemDef@@UAEKXZ` in rebuild/include/engine/CHighlightItemDef.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 72 / 72 (unchanged); virtual: overrides base `CDefClassBase`, retail vftable slot 20 (a slot the base already has), base declaration as VC7.1 resolves it `?GetSizeofClass@CDefClassBase@@UAEKXZ` (same return type, convention, parameters, const).

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CHighlightItemDef.h, rebuild/include/engine/CSpotLightDef.h.

**Addresses taken.** 004d341e 004d458a.

**Reservation check.** `reserved.py --kit` (producer P1): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit.

**Moves (2).** 004d341e rtti_identified -> agree_pdb; 004d458a rtti_identified -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

**Duplicate guard (known).** Both opt-ins also declare GetSizeofClass, which CSpotLightDef.h already declares under FABLE_RETAIL_CSPOTLIGHTDEF_DEF_VIRTUALS and CHighlightItemDef.h under FABLE_RETAIL_CHIGHLIGHTITEMDEF_DEF_VIRTUALS (the opt-in comments wrongly say the headers lack it). No row defines both guards; a TU that did would redeclare the member (C2535). A later cleanup should fold them into the DEF_VIRTUALS guards.

## Landing
- Queue subject: `land: 2 self rows move onto their shared class headers with their PDB spellings, 2 rows, 2 tracker moves (pipeline kit HP_HOLD2P1_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x004D341E CSpotLightDef::GetSizeofClass, 0x004D458A CHighlightItemDef::GetSizeofClass. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x004D341E, 0x004D458A. Guarded add-only opt-in declarations added to rebuild/include/engine/CHighlightItemDef.h, rebuild/include/engine/CSpotLightDef.h. Built at d3a0c2a282: 2 moves expected (rtti_identified -> agree_pdb).`
