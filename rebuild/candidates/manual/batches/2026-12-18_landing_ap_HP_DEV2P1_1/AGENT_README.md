# HP_DEV2P1_1: 4 self rows move onto their shared class headers with their PDB spellings and 1 binder row calls the PDB member declaration instead of a stand-in (3 more rows are header includers), 8 rows, 5 tracker moves

Built by the combined pipeline (tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/pipeline.py, lane P1; proven and assembled by `respell_batch.py prep / build --headers --hand`).
Kit input `logs/HP_DEV2P1_1.tsv`, `logs/HAND.tsv`, thin-row plan `logs/PLAN.json`, source edits `logs/edits.patch`. Built at afd5d52ba4. Gated at f164ee5f52 (re-gated at the current FullDecomp tip; no staged file changed since the build): `KIT_HP_DEV2P1_1_GATES_PASS`, 89 s (`logs/gate_HP_DEV2P1_1.log`).

**Autoport rows (4).** 0x0045859D `?GetSizeofClass@CArmourDef@@UAEKXZ`, 0x00459A9E `?GetSizeofClass@CBrainDef@@UAEKXZ`, 0x004D5DE7 `?GetSizeofClass@CKrakenTentacleDef@@UAEKXZ`, 0x008E6E20 `?IsBlockable@CCreatureAction_CastStrengthMultiStrikeProper@@UBE_NXZ`.

**Binder declaration ports (1 records).** 0x008C4FD0 `?CreateBabies@CCreatureAction_ScorpionSummon@@AAEXXZ` (binder rows 0x008C52B0). Edit (hport/brebind.py): each binder row calls the class member through its PDB declaration (shared header, a guarded add-only opt-in where the header lacked it, or the row's own class where no shared header exists) instead of a stand-in; whole object equal under the rename (objeq_rename), log `logs/brebind.jsonl`.

**Header opt-ins (1): the proof of each added declaration** (full records: `logs/autoport/<address>.json`).
- 0x0045859D `?GetSizeofClass@CArmourDef@@UAEKXZ` in rebuild/include/engine/CArmourDef.h: guarded `#ifdef`, add-only, off by default; sizeof with / without the opt-in 108 / 108 (unchanged); virtual: overrides base `CDefClassBase`, retail vftable slot 20 (a slot the base already has), base declaration as VC7.1 resolves it `?GetSizeofClass@CDefClassBase@@UAEKXZ` (same return type, convention, parameters, const).

**Other owners (4).** 008c52b0 008e4750 008e4cc0 008e4fd0 (includers or binders respell_batch carried).

**Headers.** Guarded add-only opt-in declarations added to rebuild/include/engine/CArmourDef.h, rebuild/include/engine/CCreatureAction_ScorpionSummon.h.

**Addresses taken.** 0045859d 00459a9e 004d5de7 008c52b0 008e4750 008e4cc0 008e4fd0 008e6e20.

**Reservation check.** `reserved.py --kit` (producer P1): no address of the kit belongs to another producer (plan6/queue, else plan5/assign) or plan5/assign/parked, is a plan5 RESERVED.tsv line of another lane, a SHARED_ROWS.tsv row without this lane, or a row of an unlanded pending or gated kit.

**Moves (5).** 0045859d rtti_identified -> agree_pdb; 00459a9e rtti_identified -> agree_pdb; 004d5de7 rtti_identified -> agree_pdb; 008c4fd0 split_fixable -> agree_pdb; 008e6e20 rtti_identified -> agree_pdb.

**Left.** 1 lines (LEFT.tsv).

**Duplicate guard (known).** The CArmourDef.h opt-in FABLE_RETAIL_CARMOURDEF_SELFROWS_HP_DEV2P1_1 also declares GetSizeofClass, which the existing guard FABLE_RETAIL_CARMOURDEF_DEF_OVERRIDES already declares (its comment wrongly says the header lacks it). No row defines both guards; a TU that did would redeclare the member (C2535). A later cleanup should fold it into DEF_OVERRIDES.

## Landing
- Queue subject: `land: 4 self rows move onto their shared class headers with their PDB spellings and 1 binder row calls the PDB member declaration instead of a stand-in (3 more rows are header includers), 8 rows, 5 tracker moves (pipeline kit HP_DEV2P1_1)`
- Body: `Combined naming pipeline (symbol map decisions, triage, autoport / ??_G recipe, respell_batch proof). Autoport self rows: 0x0045859D CArmourDef::GetSizeofClass, 0x00459A9E CBrainDef::GetSizeofClass, 0x004D5DE7 CKrakenTentacleDef::GetSizeofClass, 0x008E6E20 CCreatureAction_CastStrengthMultiStrikeProper::IsBlockable. Opt-in declarations (each add-only, guarded, sizeof unchanged; a virtual one proven an override of a base slot): 0x0045859D. Guarded add-only opt-in declarations added to rebuild/include/engine/CArmourDef.h, rebuild/include/engine/CCreatureAction_ScorpionSummon.h. Built at afd5d52ba4: 5 moves expected (rtti_identified/split_fixable -> agree_pdb).`
