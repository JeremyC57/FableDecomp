# LF3_DATABANK_1: four data-bank entry getters get their own PDB names instead of the shared GetAbilityLevel stand-in (PeekFontInfo x2, Get{Vertex,Pixel}Shader)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF3_DATABANK_1.tsv`, `logs/edits.patch`). Built at 77df03b82b. Gated at 77df03b82b: `KIT_LF3_DATABANK_1_GATES_PASS` (`logs/land_check.log`).

**Rows (4).** 0x00A5F090 `?PeekFontInfo@CStreamingFontDataBank@@QBEPBVCStreamingFontDataBankEntry@@K@Z` (was `?GetAbilityLevel@S@@QAEJH@Z`), 0x00A61FA0 `?GetVertexShader@CShaderDataBank@@QBEPAVCShaderBankEntry@@K@Z` (was `?GetAbilityLevel@S@@QAEJH@Z`), 0x00A61FB0 `?GetPixelShader@CShaderDataBank@@QBEPAVCShaderBankEntry@@K@Z` (was `?GetAbilityLevel@S@@QAEJH@Z`), 0x00A635E0 `?PeekFontInfo@CFontDataBank@@QBEPBVCFontDataBankEntry@@K@Z` (was `?GetAbilityLevel@S@@QAEJH@Z`).

**Headers.** Guarded add-only opt-ins, declarations only (no layout change, sizeof unchanged, no access specifier): `FABLE_RETAIL_CFONTDATABANK_FONTINFO` in rebuild/include/engine/CFontDataBank.h, `FABLE_RETAIL_CSTREAMINGFONTDATABANK_FONTINFO` in CStreamingFontDataBank.h, `FABLE_RETAIL_CSHADERDATABANK_SHADERS` in CShaderDataBank.h (the generated, flat variant).

**Placement.** The pairs are byte-identical (`return Fonts[index];` / `return Shaders[index];`), so which of the two names sits at the lower address is taken from the order both PDBs give (Ego_r and FableWin agree for all three pairs) and the MAP P1 names on 0x00A5F0A0 / 0x00A61FA0 / 0x00A61FB0 / 0x00A635D0. This makes 0x00A5F090 and 0x00A635E0 the const `PeekFontInfo`, not the `GetFontInfo` the tracker target had (it came from the two callers below).
**Callers respelt (letters only, bytes unchanged).** 0x009E2BA0 CFontManager::GetStaticFont and 0x009E2C10 CFontManager::GetStreamingFont call the accessor at 0x00A635E0 / 0x00A5F090 and only use the const `AcquireFont()`; their local declaration and call now spell `PeekFontInfo` (const return). Without this they would bind `GetFontInfo`, now defined at the neighbour (a wrong binding).
**Next kit (LF3_DATABANK_2, after this lands).** 0x00A5F0A0 / 0x00A635D0 take `GetFontInfo` (the same opt-ins already declare it). They cannot go in this kit: respell_batch's second-target refusal reads HEAD's census, where the two callers still bind `GetFontInfo` at 0x00A5F090 / 0x00A635E0. Until then those two rows still share the stand-in with each other.
**Left (group 4 only, alias-covered, not a collision).** 0x009E2B40 CFontManager::ReleaseFont still calls 0x00A635D0 / 0x00A5F0A0 through local stand-in classes (`?GetEntry@CFontBank_009e2b40@@...`), and 0x00A5D620 CShaderResource::GetPixelShader calls 0x00A61FB0 as `?GetShaderData@CShaderDataBank@@...`; both would need a retype onto the shared entry headers (a later kit).
**Ownership.** Private hport/reserved copy refuses only Codex and in-flight addresses (link_first ownership, main 2026-12-19).
**Moves.** The build's census prediction had 3 moves; its own tracker check (FINDINGS.tsv) found the fourth, 0x00A61FB0 split_unknown -> split_fixable (self GetPixelShader, a PDB name, beside the caller 0x00A5D620's `GetShaderData` binding), and the gate's tracker step confirmed it; the line was added to EXPECTED_MOVES.tsv by hand.

**Link items cleared (4).** the four rows 0x00A5F090, 0x00A61FA0, 0x00A61FB0, 0x00A635E0 stop defining the shared stand-in `?GetAbilityLevel@S@@QAEJH@Z` (a strong duplicate on six addresses, group 1) and each define its own PDB spelling; the callers 0x009E2BA0 / 0x009E2C10 bind the spelling of their retail target. 0x00A5F0A0 / 0x00A635D0 follow in LF3_DATABANK_2.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 00a5f090 split_fixable -> agree_pdb; 00a61fa0 split_fixable -> agree_pdb; 00a635e0 split_fixable -> agree_pdb; 00a61fb0 split_unknown -> split_fixable.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: four data-bank entry getters get their own PDB names instead of the shared GetAbilityLevel stand-in (PeekFontInfo x2, Get{Vertex,Pixel}Shader), 4 rows, 4 tracker moves (LF3 kit LF3_DATABANK_1)`
- Body: `Link-first group 1: 0x00A5F090/0x00A61FA0/0x00A61FB0/0x00A635E0 defined the shared ?GetAbilityLevel@S@@QAEJH@Z; they now define CStreamingFontDataBank::PeekFontInfo, CShaderDataBank::GetVertexShader/GetPixelShader and CFontDataBank::PeekFontInfo (Ego_r/FableWin, placed by PDB order + MAP P1) on guarded opt-ins of the shared headers; callers 0x009E2BA0/0x009E2C10 respelt to PeekFontInfo (letters only). Built at 77df03b82b: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
