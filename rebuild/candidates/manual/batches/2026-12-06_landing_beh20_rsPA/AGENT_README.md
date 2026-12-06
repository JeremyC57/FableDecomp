# runs/rsPA (agent BEH20): CThingPhysical cascade A, three vftable-slot self respells onto engine/CThingPhysical.h (PRIORITY beh20)
**Status: READY** (strict headers + strict leaf, 2 MATCH + 1 RELOCATION_MATCH, tests PASS; pk 0 NEQ; no ??_7 emitted; land_check pre: claim-only
FAIL, no-claim copy PASS). Closes no T3 line. Independent of rsPB / rsPC (no binders); lands first.

| address | old self | new self | sources |
|---|---|---|---|
| 0x005297A0 | `?Get@T@@QAE_NXZ` (local struct T, catalog Stub_ReturnZero) | `?IsFragile@CThingPhysical@@UBE_NXZ` | FableWin.pdb 0x01D3E490 only (one PDB set); slot 54 of ??_7CThingPhysical 0x01244E84; relabel.tsv (class CThingPhysical, name IsFragile) |
| 0x005297F0 | `?PeekPMaterial@CThingPhysical@@QAEXPAJ@Z` (out-pointer model) | `?PeekPMaterial@CThingPhysical@@UBE?AV?$CDefPointer@$$CBVCMaterialDef@@@@XZ` | Ego_r 0x005326C0 + FableWin 0x01D3ED20; slot 58 |
| 0x006A68F0 | `?ModifyHealth@CThingPhysical@@AAEXM_N@Z` (private non-virtual local) | `?ModifyHealth@CThingPhysical@@UAEXM_N@Z` | Ego_r 0x00685E50 + FableWin 0x01F20BD0; slot 59 |

- Rows: CThingPhysical.h's existing FABLE_RETAIL_CTHING_ORIGINAL_VTABLE block (slots 46..59, retail order) declares all three; ModifyHealth's callee
  through the new add-only `FABLE_RETAIL_CTHINGPHYSICAL_INTERNALMODIFYHEALTH` (Ego_r ?InternalModifyHealth@CThingPhysical@@AAEXM_N@Z, private, the
  landed self of 0x006A62E0). ModifyHealth keeps its GFFloatToLongCeil / Floor shared asm-twin headers (no asm in the row), included after the engine
  headers (clang pre-check misparses the engine headers after them).
- CThingPhysical.h also carries this cascade's other new opt-ins (all add-only, used by rsPC): `_OVERRIDES` (the eleven CThing-slot overrides +
  ~CThingPhysical), `_HEALTHOVERTIMEEFFECTS` (an #ifdef / #else around the opaque `unsigned char HealthOverTimeEffects[4]`: the typed
  std::list<CHealthOverTimeHelper> with a nested forward declaration), `_INTERNALMODIFYHEALTH`. hdrcheck2: default=same, every pre-existing macro =same
  (logs/hdrcheck2.txt). Includer proof: 2053 SAME / 0 DIFF (logs/incproof.txt). The class-size assert is FABLE_STATIC_ASSERT_AT (pinned).
- STANDIN_LEAF WARN on 0x005297A0 is the catalog name (Stub_ReturnZero) vs the new leaf; relabel.tsv fixes the catalog.
- Tracker (trksim): 005297a0 standin -> agree_pdb; 005297f0 / 006a68f0 agree_unverified -> agree_pdb (EXPECTED_MOVES.tsv).
