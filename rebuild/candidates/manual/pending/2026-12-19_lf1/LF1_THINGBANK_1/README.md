# LF1_THINGBANK_1: CThing::GetSampleBank and CThing::PeekGraphicBank get their PDB names

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_THINGBANK_1.tsv`, `logs/edits.patch`). Built at 13a2acfcc4. Gated at 13a2acfcc4: `KIT_LF1_THINGBANK_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x004C7A80 `?GetSampleBank@CThing@@QBEAAVCASoundBank@@XZ` (was `?CAnimateThing_GetMeshBank@@YIPAVCMeshDataBank@@PAVCAnimateThing@@@Z`), 0x004C7D90 `?PeekGraphicBank@CThing@@QBEPBVCGraphicDataBank@@XZ` (was `?CAnimateThing_GetMeshBank@@YIPAVCMeshDataBank@@PAVCAnimateThing@@@Z`).

**Headers.** No header change: both are declared on engine/CThing.h (FABLE_RETAIL_CTHING_MOREACCESS / FABLE_RETAIL_CTHING_PASS22_GRAPHICBANK); bodies through the shared CThingManager::PeekComponent and CMainGameComponent inline accessors.

**Link breaks fixed.** 8 landed callers bind ?GetSampleBank@CThing@@QBEAAVCASoundBank@@XZ at 0x004C7A80 and 0x0077C4D0 binds ?PeekGraphicBank@CThing@@QBEPBVCGraphicDataBank@@XZ at 0x004C7D90; both symbols had no definer (the rows defined a shared stand-in).

**Oracle names (1).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x004C7D90 (`CAnimateThing::GetMeshBank` -> `CThing::PeekGraphicBank`).

**Link items cleared (2).** each row stops defining the shared stand-in spelling (a group-1 collision) and defines its own PDB spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 004c7a80 split_fixable -> agree_pdb; 004c7d90 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CThing::GetSampleBank and CThing::PeekGraphicBank get their PDB names, 2 rows, 2 tracker moves (LF1 kit LF1_THINGBANK_1)`
- Body: `Link-first group 1: 0x004C7A80 and 0x004C7D90 defined a shared stand-in; they now define CThing::GetSampleBank and CThing::PeekGraphicBank (the PDB names their landed callers already bind) through the shared CThing, CThingManager and CMainGameComponent headers. Built at 13a2acfcc4: 2 moves expected (split_fixable -> agree_pdb).`
