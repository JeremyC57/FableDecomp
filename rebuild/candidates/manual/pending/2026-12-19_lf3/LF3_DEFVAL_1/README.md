# LF3_DEFVAL_1: four enum CPersistContext::GetDefaultVal<T> instances define their PDB names instead of two shared stand-ins

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_DEFVAL_1.tsv`, `logs/edits.patch`). Built at 99dab91445. Gated at 99dab91445: `KIT_LF3_DEFVAL_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00CDCA40 `??$GetDefaultVal@W4EGameflowPosition@@@CPersistContext@@KI?AW4EGameflowPosition@@XZ` (was `?Get@T@@QAEHXZ`), 0x00CDCA50 `??$GetDefaultVal@W4ArcheryOpenState@CQ_SunnyvaleMasterData@NScript@@@CPersistContext@@KI?AW4ArcheryOpenState@CQ_SunnyvaleMasterData@NScript@@XZ` (was `?Get@T@@QAEHXZ`), 0x00CDCA60 `??$GetDefaultVal@W4EPlaceInHeroSouls@@@CPersistContext@@KI?AW4EPlaceInHeroSouls@@XZ` (was `?Get@T@@QAEHXZ`), 0x00E1DF50 `??$GetDefaultVal@W4EscortTraderQuestStage@CQR_EscortTraderScript@NScript@@@CPersistContext@@KI?AW4EscortTraderQuestStage@CQR_EscortTraderScript@NScript@@XZ` (was `?AddChildPrimitive@@YIHXZ`).

**Headers.** No header change. Each row defines the member template body (as the landed sibling GetDefaultVal<CDefString> 0x007E37C0) and explicitly instantiates it for its enum, with the enums from the shared script headers (engine/CQ_SunnyvaleMasterData.h: EGameflowPosition, NScript::CQ_SunnyvaleMasterData::ArcheryOpenState, EPlaceInHeroSouls; engine/NScript_CQR_EscortTraderScript.h: NScript::CQR_EscortTraderScript::EscortTraderQuestStage).

**Names.** Each spelling is in FableWin.pdb only (one PDB name set: used as proven, owner 2026-11-30) and is the spelling the landed persist caller (0x00CDC070 CQ_SunnyvaleMasterData transfer, 0x00E1DCF0 CQR_EscortTraderScript transfer) binds at the address. `xor eax,eax ; ret` stubs, but bound by those Fable callers as these template instances, so not CRT (ruling 5).
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).

**Link items cleared (4).** 0x00CDCA40, 0x00CDCA50, 0x00CDCA60 stop defining the shared stand-in `?Get@T@@QAEHXZ` (141 rows) and 0x00E1DF50 stops defining `?AddChildPrimitive@@YIHXZ` (13 rows), both strong duplicates (group 1); each now defines the spelling its landed caller binds.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00cdca40 split_fixable -> agree_pdb; 00cdca50 split_fixable -> agree_pdb; 00cdca60 split_fixable -> agree_pdb; 00e1df50 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: four enum CPersistContext::GetDefaultVal<T> instances define their PDB names instead of two shared stand-ins, 4 rows, 4 tracker moves (LF3 kit LF3_DEFVAL_1)`
- Body: `Link-first group 1: 0x00CDCA40/0x00CDCA50/0x00CDCA60 shared ?Get@T@@QAEHXZ and 0x00E1DF50 shared ?AddChildPrimitive@@YIHXZ; they now define CPersistContext::GetDefaultVal<T> for EGameflowPosition, CQ_SunnyvaleMasterData::ArcheryOpenState, EPlaceInHeroSouls and CQR_EscortTraderScript::EscortTraderQuestStage (FableWin.pdb, the spellings their landed callers bind). Built at 99dab91445: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
