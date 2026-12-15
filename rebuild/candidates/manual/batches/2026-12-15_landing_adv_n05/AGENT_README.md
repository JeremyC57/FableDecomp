# Naming kit n05: 0x009AD2E0 is CDefinitionManager::GetPDefClassInfo(const CCharString&) const (self port onto the shared header, LoadDef caller respelt)

Staged and gated; nothing landed. Audit line: `../t03/TWO_NAMES_ONE_ADDRESS.tsv`, SELF_AND_WITNESS_WRONG at 0x009AD2E0.

## Identity (two sources)
- **PDB order:** Ego_r.pdb orders `GetPDefClassInfo(const CCharString&) const` 0x00B05200, `GetGlobalIndexFromClassIndex` 0x00B05260,
  `GetNoInstantiatedDefsOfType` 0x00B052D0. Retail has 0x009AD2E0, the landed 0x009AD390 GetGlobalIndexFromClassIndex and 0x009AD3B0, in the
  same order. The table line of witness 0x009AD390 already binds `?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z`
  here, and FableWin.pdb has the same spelling.
- **Body:** it hashes the name (CCRC::Calc 0x004014A0) and looks it up in the CVectorMap at +0x78. That is `CDefinitionManager::DefClassInfo`
  (the header's offset assert), and it returns the pair's value, as the non-const twin 0x009AD580 GetPDefClassInfo does through 0x009B2230.
- **Callee:** the const map gives the **const** LowerBound. Retail 0x009B2290 follows the non-const 0x009B2230, as FableWin orders the
  instance (QAE 0x03068F60, then QBE 0x030691F0), and pk_all reads the TU's const instance **EQ at 0x009B2290** (83 bytes).

The landed self (`CFactionDatabase::FindFactionBySymbolName`, a local CRC-keyed "faction map") and the binder spellings `FindClassInfo` /
`GetClassInfo` are made up; no source names any of them.

## Change
- **0x009AD2E0 (self port, file rename).** The row now uses `engine/CDefinitionManager.h` (opt-ins as the landed 0x009AD410, plus
  `_CLASSINFO_QUERIES`, which declares the const overload): `DefClassInfo.Find(name.GetCRC())`, end() -> 0, else `&it->second`.
  - New path `00/9a/CDefinitionManager_GetPDefClassInfo_009ad2e0.cpp`; the old file and test are `delete` lines.
  - Metadata: catalog Module / Source / TestSource (`CATALOG_EDITS.tsv`), catalog name (`ORACLE_EDITS.tsv`), manifest label
    (`MANIFEST_RELABEL.tsv`), labels, `SELF_SYMBOLS.tsv`, `RENAMED.tsv`.
  - New test: it **links the row object** (CCRC::Calc, the const LowerBound and CCharString::NullChar mapped by /alternatename) and checks
    hit, miss and the empty string.
  - Step **7d** (`LEAFEQ.tsv`): the graded COMDAT (98 bytes, 3 relocations) equals HEAD's under {old self -> new, CFactionMap::LowerBound ->
    the const CVectorMap LowerBound, `g_emptyLiteral_0129aaf4` -> `CCharString::NullChar`}.
- **0x009AD6E0 CDefinitionManager::LoadDef** (caller). Its local model nests `CDefClassInfo` in CDefinitionManager and declares the protected
  const `GetPDefClassInfo`. The call drops its `const_cast` (LoadDef is itself const, which supports the const overload). Step **7c**:
  whole-object equality under {FindClassInfo -> GetPDefClassInfo}.
- **Table** (`TABLE_CHANGES.tsv`):
  - delete `?FindClassInfo@...` at 0x009AD2E0 (witness 0x009AD6E0);
  - replace `?LowerBound@CFactionMap@@QAEPAUSEntry@1@PBK@Z` -> `?LowerBound@?$CVectorMap@KVCDefClassInfo@CDefinitionManager@@...@@QBEPBU?$pair@KVCDefClassInfo@CDefinitionManager@@@std@@ABK@Z`
    at 0x009B2290 (witness 0x009AD2E0). This is the STLport pointer form the table uses for the CSubDefInfo instance; the PDB's
    `_Vector_const_iterator` is Dinkumware.
  - `RESIDUAL_OK.tsv`: the census text hits are comments, or another function's own `CFactionMap::LowerBound` (0x006B8AE0).
- **Left: 0x009B0AC0 CDefinitionManager::AddDefClass** (`T3_ADD.tsv`). It still binds the made-up `GetClassInfo`. That line was never in the
  table, so the tracker does not see it. Its local model uses a file-scope CDefClassInfo inside its stand-in pair / map / sort callee types,
  so the PDB spelling needs a header port of the row with those callees. Also open, not touched: 0x009AD350, the `K` overload, is still
  the stand-in "FindMapValueAt78".

## Gates (`land_check.sh` = r10's gate + 7c + 7d; last line `ADV_N05_GATES_PASS`; results `logs/land_check.log`)
- Regrade (strict leaf; strict headers for 0x009AD2E0; 0x009AD6E0 in `HDR_AS_HEAD.txt` if its local models read HEADER_POLICY at HEAD) and
  test PASS, byte purity.
- pk_all (no NEQ gained; the new object's CCharString inlines and the const LowerBound read EQ at 0x00403A00 / 0x00403A10 / 0x00404310 /
  0x009B2290), vtgate2, 7c, 7d, owner link.
- Residual-binder census, tracker moves == `EXPECTED_MOVES.tsv` (0x009AD2E0 split_fixable -> agree_pdb, 0x009B2290 split_unknown -> agree_std), booking.

## Landing
Changes `reloc_bindings.tsv` (one delete, one replace). Independent of n01-n04.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh n05 \
      "land: 0x009AD2E0 is CDefinitionManager::GetPDefClassInfo(const CCharString&) const on the shared header, and LoadDef calls it by that name (naming kit n05)" \
      "Identity by Ego_r order and the body; the made-up CFactionDatabase / FindClassInfo spellings go, graded bytes equal."
