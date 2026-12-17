# P5C_DM_2: eight CDefinitionManager GetDef rows move onto the member template GetDef<T> once their callers' copies match, 15 rows, 8 tracker moves

Second CDefinitionManager unit kit (agent C, PLAN5 round 8, brief item 1: the GetDef clash rows by the U228 ruling).

P5C_DM_1 left 18 GetDef self rows because landed caller objects define the new self name with a different body (gate step 5,
STRONGDEF.txt). This kit clears eight of them. For each row, every clashing caller now emits a copy that comdat_cmp finds
IDENTICAL to the respelt home, and every caller leaf is unchanged (LEAFEQ, the `$L` map only).

**Self rows (8).** respell_batch moves these the same way as P5C_DM_1: same body, explicit instantiation, leafeq. They are
0x004AB990, 0x00637650, 0x006697E0, 0x0078DA50, 0x00792350, 0x0079DBB0, 0x00798C10 and 0x007A5080.

**Caller rows (7).** Each uses existing header opt-ins only; no header edits.
- 0x008EDFF0 (CWillButtonHelperTimer ctor; four by-index copies for ForcePush / BulletTime / Berserk / Enflame) and 0x0078C000
  (CTCBerserk::GetNumFramesBeforeCrazyIdle) add `FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD`. 0x0078C000's local body takes the
  header body's branch order (`if (!IsNull()) { SetDynamicCast; return true; } return false;`).
- 0x0069ADC0, 0x0069AE80, 0x0082D3B0 (CGameCameraManager / CThingBuilding: by-name copies for CCameraManagerSetDef and CCameraModeDef)
  and 0x007C6E50 (CTCTurncoatSpell::FrameUpdate: CHeroAbilityDef) add `FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_ORIGINAL_PASS26`.
  They also add REREAD where it was missing. With both, the header's GETDEF_NAME_BODY gives the 104 B retail shape (Get, then
  SetDynamicCast).
- 0x00663340 (CThingCreatureBase::GetPHeroCombatDef): ported off its row-local model (noinline stand-in body over a made-up
  `FindDef_00663340`) onto the engine headers, with `GETDEF_GLOBAL_BODY` + REREAD (coordinator ruling: port first). The port reads
  `CThingCreatureDef::HeroCombatPCDef`: Ego_r 0x0053E2A0 reads PDef +0xFC and then +0x138, the PDB offset of HeroCombatPCDef.
  engine/CThingCreatureDef.h puts that member at retail +0x130, the offset retail reads. The old local model called the field
  HeroCombatDef, at a hand-placed +0x130. The leaf is byte- and relocation-equal. No mirror was needed.

**Left, T3_ADD.tsv (one line per clashing caller).** Ten rows stay split_fixable:
- 0x0042AEDA, 0x0042B144, 0x005F8A57 / AB9 / B1B and 0x005F89F2: the size-mode homes. These need per-T SIZE_BODY header opt-ins.
- 0x00513160, 0x00737F80 / FF0: their callers use strong `template <>` or row-local stand-in models, which need ports.
- 0x007923C0: 0x007BE0F9 is a size-mode TU. Its other five callers go IDENTICAL with the same two opt-ins (probe), but are held back.

- Queue subject: `land: P5C_DM_2, eight CDefinitionManager GetDef rows move onto the member template GetDef<T> with their callers' copies made identical, 15 rows, 8 tracker moves`
- Body: `PLAN5 lane C round 8, unit class:CDefinitionManager (the P5C_DM_1 clash rows, U228 ruling). Self rows 0x004AB990 0x00637650 0x006697E0 0x0078DA50 0x00792350 0x0079DBB0 0x00798C10 0x007A5080 respelt onto ??$GetDef@V<T>@@@CDefinitionManager@@QBE_N... (Ego_r / FableWin), leafeq. Their clashing callers emit comdat_cmp IDENTICAL copies through existing opt-ins: 0x008EDFF0 / 0x0078C000 (SETDYNAMICCAST_REREAD), 0x0069ADC0 / 0x0069AE80 / 0x0082D3B0 / 0x007C6E50 (GETDEF_NAME_ORIGINAL_PASS26 + REREAD), 0x00663340 ported onto the engine headers (HeroCombatPCDef per Ego_r +0x138); caller leaves LEAFEQ. 23 T3 lines for the 10 rows left. Gated at 9452c58439: 8 moves = expected.`
