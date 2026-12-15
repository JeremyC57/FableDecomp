# PLAN3 kit G01: 0x008A8570 takes the shared GetAllThings body, so it and 0x005EBFA0 no longer both define the PDB instance (a live LNK2005); two self grades back to MATCH

Staged and gated; nothing landed. This is the fix for finding o09-5. The coordinator assigned it to this agent, and the N2 agent leaves
0x008A8570 alone.

## The clash
Retail 0x005ED860 is `CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_HasScriptName>` (Ego_r + FableWin
`??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_HasScriptName@@@CThingSearchTools@@QBEXABVCThingFilter_HasScriptName@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z`).
Two landed callers defined that symbol at HEAD:

| row | definition | COMDAT |
|---|---|---|
| 0x005EBFA0 CTCTavernGame::CameraUseCameraPoint | the shared header's retail body (`engine/CThingSearchTools.h`, FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY), 126 bytes | pick-any (selection 2) |
| 0x008A8570 CGameScriptInterface::GetAllThingsWithScriptName | a row-local explicit specialisation, a 26-byte stand-in on a local CThingSearchTools model | strong (selection 1) |

A real VC7.1 link of the two HEAD objects fails in either order (`logs/LINK_head_005ebfa0_008a8570.log`):
LNK2005 on the symbol, then LNK1169.

## The change (one landed source, in place)
0x008A8570 drops its local models of CThingSearchTools, CThing, CThingFilter_HasScriptName, CCharString and STLport `vector<T*>`, and the
stand-in. It now uses the shared headers with the opt-ins 0x005EBFA0 uses for the body:
- FABLE_RETAIL_CTHINGSEARCHTOOLS + _ALLTHINGSBODY, FABLE_RETAIL_CTHING (+ _STATEACCESS for GetScriptThing 0x004C7E50) and
  FABLE_RETAIL_CWORLD;
- `engine/CThingFilter_HasScriptName.h`, `fable_string.h` and `stlport/fable_containers.h`.

The `vector<CScriptThing>` declaration-only specialisation stays: reserve 0x008ACD30 and _M_insert_overflow 0x008AD5F0 are out of line in
retail. So do the CScriptThing inline members. The function text is unchanged except for the vector's iterator spelling.

## Proof (`logs/`)
| gate | result |
|---|---|
| leaf | LEAFEQ PASS: 325 bytes, 12 relocations, the HEAD leaf byte- and relocation-equal (`LEAFEQ_008a8570.txt`) |
| the GetAllThings copy | comdat_cmp IDENTICAL to 0x005EBFA0's (selection 2, 126 bytes, 3 relocations) (`COMDAT_CMP_GetAllThings_008a8570_005ebfa0.txt`) |
| link of the two objects | 0 LNK2005 in either order (`LINK_new_005ebfa0_008a8570.log`) |
| regrade | 3 / 3 with test PASS: 0x008A8570 RELOCATION_MATCH, 0x00865B30 MATCH, 0x00A76490 MATCH (`REGRADE.txt`) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 object, OK |
| 6b (with the tools02d new-self pass) | 0 clashes |
| owner link (7b, the three owners + 0x005EBFA0 as definer) | HEAD 2 LNK2005 / LNK1169 lines, kit 0; 0 gained |
| tracker | 0 moves = EXPECTED_MOVES |

**pk_all debt.** One copy the port adds, `?IsIncludedInThingScans@CThing@@QBE_NXZ` (CThing.h inline, 27 bytes against retail
0x0048BC40's 36), is booked in PK_DEBT.tsv. comdat_cmp finds it object-identical to 0x005EBFA0's landed copy (`PK_DEBT_used.txt`). The
GetAllThings copy is a NEQ copy HEAD's object already had (126 against retail 0x005ED860's 140; HEAD's was the 26-byte stand-in).

Gated at the commit in `logs/GATED_AT.txt` (after tools02d, cdadbd41c2): `KIT_G01_GATES_PASS`.

## The two grade lines (the coordinator asked for them here)
0x00865B30 (S2_03) and 0x00A76490 (r12) are OWNERS rows with no file change. Each SELF_SYMBOLS line replaces the address's line, with
grade MATCH instead of the RELOCATION_MATCH that the pre-tools02d respell_batch wrote:
- this gate's regrade shows both MATCH / PASS;
- objeq_rename against HEAD passes with an empty map.

## Next (not here)
0x005ED860's self is `??$GetAllThings@VCThing@@U?$CResultVector@PAVCThing@@@@VCThingFilter_HasScriptName@@@CThingSearchToolsMethods@@...`,
not the PDB name, and four spellings bind the address. Its respell to the PDB name is the next K kit. With G01 landed, the new self's
landed definers 0x005EBFA0 and 0x008A8570 hold identical pick-any copies.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G01 \
      "land: 0x008A8570 takes the shared GetAllThings body, so it and 0x005EBFA0 no longer both define the PDB instance, and two self grades go back to MATCH (PLAN3 kit G01)" \
      "PLAN3 G01: LEAFEQ 0x008A8570, comdat_cmp IDENTICAL against 0x005EBFA0, owner link HEAD 2 LNK2005 -> 0; 0x00865B30 / 0x00A76490 MATCH."
