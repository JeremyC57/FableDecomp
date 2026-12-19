# LF3_GEVENT_1: five game-event getters (CGameEventPackage, CGameEventPackageSet, CProcessedInput) define their PDB names instead of three shared stand-ins

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_GEVENT_1.tsv`, `logs/edits.patch`). Built at 41f2f02db0. Gated at 41f2f02db0: `KIT_LF3_GEVENT_1_GATES_PASS` (`logs/land_check.log`).

**Rows (5).** 0x009F16D0 `?GetEvent@CGameEventPackage@@QBEPBVCGameEvent@@K@Z` (was `?GetBlankTexture@CGraphicDataBank@@QAEPAVCTexture@@W4ETextureType@@@Z`), 0x009F16E0 `?GetNoEvents@CGameEventPackage@@QBEKXZ` (was `?DrawGetEnvironment@@YIHPBE@Z`), 0x009F1750 `?GetNoPackages@CGameEventPackageSet@@QBEKXZ` (was `?Get@T@@QAEHXZ`), 0x00A0D3B0 `?GetPriority@CProcessedInput@@QAE?AW4EGameEventPriority@@XZ` (was `?DrawGetEnvironment@@YIHPBE@Z`), 0x00A0D3C0 `?GetGameEvent@CProcessedInput@@QBEABVCGameEvent@@K@Z` (was `?GetBlankTexture@CGraphicDataBank@@QAEPAVCTexture@@W4ETextureType@@@Z`).

**Headers.** No header change: all five are already declared in rebuild/include/engine/CGameEventPackage.h (FABLE_RETAIL_CGAMEEVENTPACKAGE_GETEVENTS), CGameEventPackageSet.h (FABLE_RETAIL_CGAMEEVENTPACKAGESET_ACCESSORS) and CProcessedInput.h (the FABLE_RETAIL_EXPRESSION_FRAME model).

**Rows.** Each old row was a local stand-in (`DrawGetEnvironment(const unsigned char*)`, `struct T::Get`, a local `CGraphicDataBank::GetBlankTexture`) and is now the member body on the shared header; the landed callers (all below 0x00900000) already bind these spellings, so no caller edit.
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).
**Catalog.** 0x009F1750's catalog name was the stand-in `_global::GetMember_dword0x0_009F1750`, so the first gate's tracker step read the row as catalog_standin; MANIFEST_RELABEL.tsv relabels it CGameEventPackageSet::GetNoPackages (hand line, added before the regate).

**Link items cleared (5).** 0x009F16D0 and 0x00A0D3C0 stop defining `?GetBlankTexture@CGraphicDataBank@@QAEPAVCTexture@@W4ETextureType@@@Z` (each other's strong duplicate; no landed caller binds that spelling, the real CGraphicDataBank::GetBlankTexture at 0x009FD150 is bound as `...QBEPBV...`); 0x009F16E0 and 0x00A0D3B0 stop defining `?DrawGetEnvironment@@YIHPBE@Z` (11 rows); 0x009F1750 stops defining `?Get@T@@QAEHXZ` (141 rows). Each now defines the spelling its landed caller binds (group 1 collision cleared for all five; the callers' group-4 unresolved spellings resolve).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (5).** 009f16d0 split_fixable -> agree_pdb; 009f16e0 split_fixable -> agree_pdb; 009f1750 split_fixable -> agree_pdb; 00a0d3b0 split_fixable -> agree_pdb; 00a0d3c0 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: five game-event getters (CGameEventPackage, CGameEventPackageSet, CProcessedInput) define their PDB names instead of three shared stand-ins, 5 rows, 5 tracker moves (LF3 kit LF3_GEVENT_1)`
- Body: `Link-first group 1: 0x009F16D0/0x009F16E0/0x009F1750/0x00A0D3B0/0x00A0D3C0 defined shared stand-ins (GetBlankTexture x2, DrawGetEnvironment, Get@T); they now define CGameEventPackage::GetEvent/GetNoEvents, CGameEventPackageSet::GetNoPackages and CProcessedInput::GetPriority/GetGameEvent (Ego_r/FableWin, MAP P1, the spellings their landed callers bind) on the existing shared headers. Built at 41f2f02db0: 5 tracker moves expected (EXPECTED_MOVES.tsv).`
