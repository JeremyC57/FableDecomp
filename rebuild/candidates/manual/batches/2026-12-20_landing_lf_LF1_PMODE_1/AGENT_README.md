# LF1_PMODE_1: CPlayer::UninitModeClickPastText / UninitModeCutScene define their PDB names instead of the Owner::_Dest_val stand-in

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_PMODE_1.tsv`, `logs/edits.patch`). Built at ab03e3827b. Gated at ab03e3827b: `KIT_LF1_PMODE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x006334F0 `?UninitModeClickPastText@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z` (was `?_Dest_val_helper@Owner@@QAEXPAX0@Z`), 0x00633510 `?UninitModeCutScene@CPlayer@@AAEXW4EPlayerMode@@PAVCProcessedInput@@@Z` (was `?_Dest_val_helper@Owner@@QAEXPAX0@Z`).

**Headers.** None changed (engine/CPlayer.h FABLE_RETAIL_PLAYER_INPUTPROCESSES as at HEAD).

**Bodies.** Both RELOCATION_MATCH (`push esi ; mov esi,ecx ; mov ecx,[esi+140h] ; call 0x00A0D2D0 ; mov ecx,[esi+1A4h] ; call 0x00A0D2D0 ; pop esi ; ret 8`): InputProcessClickPastText / InputProcessCutScene ->RemoveFromInterface(). The landed PlayerModeInfo initializer 0x0121AF20 binds these spellings. Tests use *Model names (header policy).
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x006334F0 (`std::_Dest_val<std::allocator<std::pair<long,CMusicManager::CRegisteredMusicEntry>_>,std::pair<long,CMusicManager::CRegisteredMusicEntry>_>` -> `CPlayer::UninitModeClickPastText`), 0x00633510 (`std::_Dest_val<std::allocator<std::pair<long,CMusicManager::CRegisteredMusicEntry>_>,std::pair<long,CMusicManager::CRegisteredMusicEntry>_>` -> `CPlayer::UninitModeCutScene`).

**Link items cleared (2).** 0x006334F0 and 0x00633510 (both C_strong): each stops defining the shared propagated STL stand-in `_Dest_val` spelling and defines its own PDB spelling, which the landed caller 0x0121AF20 binds.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 006334f0 split_fixable -> agree_pdb; 00633510 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CPlayer::UninitModeClickPastText / UninitModeCutScene define their PDB names instead of the Owner::_Dest_val stand-in, 2 rows, 2 tracker moves (LF1 kit LF1_PMODE_1)`
- Body: `CPlayer::UninitModeClickPastText / UninitModeCutScene 0x006334F0 / 0x00633510 take their PDB names. Built at ab03e3827b: 2 moves expected (split_fixable -> agree_pdb).`
