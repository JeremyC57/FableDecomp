# PLAN3 kit G03: 0x005ED860 is CThingSearchTools::GetAllThings<CThing, vector<CThing*>, CThingFilter_HasScriptName>, on the shared header's Ego_d body, and its two landed callers emit the same COMDAT

Staged and gated; nothing landed. This kit follows G01 (landed a5fb8d7dd5) and is item 5 of the coordinator's order.

## The row
Retail 0x005ED860 (140 bytes, `ret 8`) is the PDB instance (Ego_r.pdb / FableWin.pdb):

`??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasScriptName@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z`

At HEAD the row's self was a made-up spelling on local models:
`??$GetAllThings@VCThing@@U?$CResultVector@PAVCThing@@@@VCThingFilter_HasScriptName@@@CThingSearchToolsMethods@@QAEX...`.

## The change (three landed sources, in place)
| row | change |
|---|---|
| 0x005ED860 (home) | its local models go; it uses `engine/CThingSearchTools.h` and emits the instance with an explicit instantiation; its self becomes the PDB name |
| 0x005EBFA0 CTCTavernGame::CameraUseCameraPoint | adds the three opt-ins below; also drops its row-local CThingFilter_HasScriptName for `engine/CThingFilter_HasScriptName.h` (G03-2) and the `// Flags: none` line (G03-1) |
| 0x008A8570 CGameScriptInterface::GetAllThingsWithScriptName | adds the three opt-ins below |

The opt-ins are all existing header variants; no header changes:
- `FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD`: the Ego_d record's statement shape. Flags are read first; the scan and type tests
  run on temp_thing, the filter on tthing, and the pushed copy sits in its own local, which is retail's `mov [esp+18h],esi`.
- `FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE`: retail's `mov cl,al ; not cl ; test cl,1`.
- `FABLE_RETAIL_CTHING_STATTYPEFLAGS`: CThing's type flags are 0, so the type test folds late to retail's `xor dl,dl ; jne`.

The shared default body gave 126 bytes, against retail's 140. With these three opt-ins the copy equals retail byte for byte, call targets
masked (`logs/RETAIL_BYTES_005ed860.txt`).

## Proof (`logs/`)
| gate | result |
|---|---|
| regrade | 3 / 3 RELOCATION_MATCH, test PASS (strict headers + strict leaf) (`REGRADE.txt`) |
| leaves | LEAFEQ PASS: 0x005ED860 140 bytes (map: PeekAllThings -> PeekClassList 0x0049C770, the CResultVector overflow -> STLport `vector<CThing*>::_M_insert_overflow` 0x00436AC0, the self); 0x005EBFA0 and 0x008A8570 unchanged |
| new-self pass (6b, tools02d/e) | 4 landed objects define the new self, all comdat_cmp IDENTICAL to the home: 0x005EBFA0, 0x008A8570, 0x00921990, 0x00922010 (`COMDAT_CMP_self_*`) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 object, OK |
| owner link | 0 LNK2005 at HEAD and in the kit |
| residual census | 0 |
| tracker | 0 moves = EXPECTED_MOVES |
| T3 | 2 lines (below) |

Table: 1 delete. `?_M_insert_overflow@?$CResultVector@PAVCThing@@@@...` at 0x00436AC0 lost its only binder, 0x005ED860, which now binds
the STLport spelling that is already in the table.

Gated at the commit in `logs/GATED_AT.txt` (after tools02e): `KIT_G03_GATES_PASS`.

## Left (FINDINGS G03-1..3, T3_ADD)
The tracker keeps 0x005ED860 split_fixable (G03-3), because two landed binders still bind it under made-up names. These are booked as T3
binder ports, with the G03 opt-ins:
- 0x008A7E00 GetRandomThingWithScriptName binds it as `?GetAllWithScriptName@ThingSearchMethods@@...`. The row uses a quarantined CThing
  donor layout.
- 0x008A7D60 GetThingWithScriptName binds it as `?FindThingsWithScriptName@CThingScriptNameSearch_Retail@@...`. The row has a strong
  same-TU stand-in.

With both ports, the address has one spelling and moves to agree_pdb.

## Landing
After G01 (landed). Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G03 \
      "land: 0x005ED860 is CThingSearchTools::GetAllThings<CThing, vector<CThing*>, CThingFilter_HasScriptName> on the shared header's Ego_d body, and its callers emit the same COMDAT (PLAN3 kit G03)" \
      "PLAN3 G03: LEAFEQ x3, retail bytes equal, the new self's 4 landed definers comdat_cmp IDENTICAL; 2 binder ports booked."
