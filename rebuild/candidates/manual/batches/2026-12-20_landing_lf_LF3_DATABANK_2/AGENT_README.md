# LF3_DATABANK_2: CStreamingFontDataBank / CFontDataBank::GetFontInfo define their PDB names, and CFontManager::ReleaseFont calls them through the shared headers

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_DATABANK_2.tsv`, `logs/edits.patch`). Built at baf86fe610. Gated at baf86fe610: `KIT_LF3_DATABANK_2_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00A5F0A0 `?GetFontInfo@CStreamingFontDataBank@@QBEPAVCStreamingFontDataBankEntry@@K@Z` (was `?GetAbilityLevel@S@@QAEJH@Z`), 0x00A635D0 `?GetFontInfo@CFontDataBank@@QBEPAVCFontDataBankEntry@@K@Z` (was `?GetAbilityLevel@S@@QAEJH@Z`).

**Headers.** None changed (the FONTINFO and entry VIRTUAL_MODEL opt-ins are at HEAD).

**Caller.** 0x009E2B40 CFontManager::ReleaseFont moves onto the shared CFontDataBank / CStreamingFontDataBank headers (RELOCATION_MATCH); CSymbolMap and CFontManager stay local as at HEAD. MOVES_ADD: 0x00A5F0A0 / 0x00A635D0 split_unknown -> split_fixable.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Link items cleared (2).** 0x00A5F0A0 and 0x00A635D0 (both C_strong): each stops defining a shared stand-in spelling and defines its PDB spelling; 0x009E2B40 binds 0x00A5F0A0.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00a5f0a0 split_unknown -> agree_pdb; 00a635d0 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CStreamingFontDataBank / CFontDataBank::GetFontInfo define their PDB names, and CFontManager::ReleaseFont calls them through the shared headers, 2 rows, 2 tracker moves (LF3 kit LF3_DATABANK_2)`
- Body: `The two GetFontInfo rows 0x00A5F0A0 / 0x00A635D0 take their PDB names and CFontManager::ReleaseFont 0x009E2B40 binds them through the shared headers. Built at baf86fe610: 2 tracker moves expected (EXPECTED_MOVES.tsv).`
