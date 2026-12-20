# LF1_PROFVID_1: CUserProfileManager::GetAntialiasing / GetScreenAspectRatio define their PDB names instead of the PeekConnectedToTrackNode stand-in

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_PROFVID_1.tsv`, `logs/edits.patch`). Built at ab03e3827b. Gated at ab03e3827b: `KIT_LF1_PROFVID_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00548670 `?GetAntialiasing@CUserProfileManager@@QBEKXZ` (was `?CEditControlCentre_PeekConnectedToTrackNode@@YIPAVCThingTrackNode@@PAVCEditControlCentre@@@Z`), 0x005486F0 `?GetScreenAspectRatio@CUserProfileManager@@QBEKXZ` (was `?CEditControlCentre_PeekConnectedToTrackNode@@YIPAVCThingTrackNode@@PAVCEditControlCentre@@@Z`).

**Headers.** engine/CUserProfileManager.h: guarded opt-in FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEOGETTERS (declarations of the two getters and a layout-only member block for UseNewProfileValues +0x0C, Antialiasing +0x38, ScreenAspectRatio +0x74 and their NewProfile twins +0xF4 / +0x128).

**Bodies.** Both MATCH: `mov al,[ecx+0Ch] ; test al,al ; je ; mov eax,[ecx+0F4h|128h] ; ret ; mov eax,[ecx+38h|74h] ; ret`. One-PDB names (owner 2026-11-30): no descriptive line. Tests use CUserProfileManagerModel (header policy).
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00548670 (`CEditControlCentre::PeekConnectedToTrackNode` -> `CUserProfileManager::GetAntialiasing`), 0x005486F0 (`CEditControlCentre::PeekConnectedToTrackNode` -> `CUserProfileManager::GetScreenAspectRatio`).

**Link items cleared (2).** 0x00548670 and 0x005486F0 (both C_strong): each stops defining the shared stand-in CEditControlCentre::PeekConnectedToTrackNode spelling and defines its own FableWin spelling.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00548670 split_fixable -> agree_pdb; 005486f0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CUserProfileManager::GetAntialiasing / GetScreenAspectRatio define their PDB names instead of the PeekConnectedToTrackNode stand-in, 2 rows, 2 tracker moves (LF1 kit LF1_PROFVID_1)`
- Body: `CUserProfileManager::GetAntialiasing / GetScreenAspectRatio 0x00548670 / 0x005486F0 take their FableWin names on the VIDEOGETTERS opt-in. Built at ab03e3827b: 2 moves expected (split_fixable -> agree_pdb).`
