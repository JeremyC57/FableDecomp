# Plan 3 kit S2_FC9: CTCCarryable::GetCarrySlotActive / GetCarrySlotPassive replace referenced fake stand-in GetSubDef copies with the home's real body

Staged and gated; nothing landed. Gated on origin/FullDecomp a0d83d3ca0 (with N1_TCP0 6d6f5c374b); the run ends with `KIT_S2_FC9_GATES_PASS`. N2 round 10, family (c), rank 3 (home-first).
**No S kit: blocked by 0x00705D40.** Advisor ruling (relayed by the coordinator): this kit may land alone. 6b reads only HEAD debt, LNK2005 stays 1 / 1,
25 TUs are already in this state, and holding the kit brings the selection fix no closer (the S2_SUBDEF-4 amendment).
- Why the home 0x005CC10E's selection fix cannot follow: a third CTCCarryable caller, 0x00705D40 SetAsCarriedBy, emits a DIFFERENT 182 B copy (964c770d33b5),
  a speed-mode instance of its own same-TU real body. That row includes the shared CDefinitionManager.h / CCarryableDef.h under renamed `*Fields` names,
  so the size-body opt-in cannot reach it without a row port.
- T3_ADD books that port; the 0x005CC10E selection fix lands directly behind it.
- At HEAD, 25 other landed TUs already emit the identical 162 B pick-any copy against the NODUPLICATES home (`logs/CENSUS.tsv`).

Changes:
- 2 landed rows change (sources only; tests unchanged): 0x00705CC0 GetCarrySlotActive and 0x00705D00 GetCarrySlotPassive.
- The def side now comes from the shared headers: CDefClassBase / CDefPointer / CDefinitionManager with GETSUBDEF_BODY, and engine/CCarryableDef.h (FABLE_RETAIL_CCARRYABLEDEF: ActiveCarrySlot +0x28, PassiveCarrySlot +0x30, the in-class inline StatGetTypeName).
- This replaces the local CDefPointer / CCarryableDef / CDefClassBase model and the same-TU stand-in GetSubDef. The hand-written release becomes the shared CDefPointer's destructor, the same bytes once the body is visible.
- 1 shared header gains an add-only nested opt-in: CDefinitionManager.h FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CCARRYABLEDEF_SIZE_BODY, the CTATTOODEF size-body pattern with T = CCarryableDef. The callers are /O2 TUs; the owner 0x005CC10E is size-mode. Step 4b: 1,784 includers, only the kit rows differ.
- Both selves are byte-identical to HEAD in the lane, checked by symbol: 52 B, the same COMDAT hashes 994b7e13daae / 531afa482f0a.
- No table, catalog or tracker change (0 moves); no excl10 address, no N1 / K02 / K02b / n13 row.

| caller | HEAD copy of GetSubDef<CCarryableDef> | kit copy |
|---|---|---|
| 0x00705CC0 | pick-any 11 B stand-in 84383a78f8ab | 162 B c6579eb23e78, IDENTICAL to the home |
| 0x00705D00 | pick-any 11 B stand-in | 162 B c6579eb23e78, IDENTICAL |

## T3
No queue line names 0x005CC10E. T3_ADD adds the 0x00705D40 row-port line (step 8b).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (HDR_AS_HEAD: the landed local models) |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers, strict leaf) |
| 4b | 1,784 includers via 19 headers, 2 differ (kit rows only) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes; 2 HEAD debts (the rows' pick-any copies v the NODUPLICATES home 0x005CC10E) |
| LEAFEQ | 2 / 2 (52 B, 1 relocation each) |
| owner link (7b, with 0x005CC10E and 0x00705D40) | 1 LNK2005 line on both sides (0x005CC10E), 0 LNK1169 lines in the saved logs, 0 gained |
| tracker | 0 moves |
| 8b | 1 T3_PORT_QUEUE line added (the 0x00705D40 port) |

## Landing
Alone (no S kit: blocked by 0x00705D40); queued after N1_TCP and before S2_FC2. Any later S kit that stages CDefinitionManager.h must be gated on a tip that contains this kit.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC9 \
      "land: CTCCarryable::GetCarrySlotActive / GetCarrySlotPassive replace referenced fake stand-in GetSubDef copies with the home's real body (PLAN3 kit S2_FC9)" \
      "PLAN3 N2 S2_FC9: 2 caller copies DIFFERENT -> IDENTICAL, 1 add-only size-body opt-in, 0 tracker moves."
