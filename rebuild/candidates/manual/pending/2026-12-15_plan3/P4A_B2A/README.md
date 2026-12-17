# PLAN5 kit P4A_B2A: five B2 binders take their callees' self spellings (5 tracker moves)

PLAN5 agent A, round 22, work order item 2 (B2 by unit size, bundled). Each callee row already spells its PDB name in its own leaf
(split_fixable, B2 binder signature); its only binder still binds an older stand-in spelling. The binder's declaration is respelt to
the PDB signature, so the callee is bound by its own name. No self row changes; only the five binder sources and reloc_bindings.

## Rows (5 binders, 5 callees that follow)
| callee (self) | PDB spelling (now bound) | PDB sets | binder | old binder spelling |
|---|---|---|---|---|
| 0x0076D1B0 | `?AddEnemyThing@CTCEnemy@@QAEXPBVCThing@@@Z` | Ego_r + FableWin | 0x0065A852 CTCVillage::SetEnemyToHeroStatus | `...@@QAEXPAVCThing@@@Z` |
| 0x00A69E60 | `?Sizeof@CManagedTexture@@QBEKXZ` | Ego_r + FableWin | 0x009FE380 CGraphicInfoFrame::CFrameData::CFrameData | `?Sizeof@CManagedTexture@@QAEJXZ` |
| 0x00BDC510 | `?UpdateForeground@CEngineLandscapeMap@@QAE?AW4LS_LOADING_STATUS@@XZ` | Ego_r + FableWin | 0x00B68610 CEngineLandscapeRenderer::FrameStart | `...@@QAEHXZ` |
| 0x009F5D70 | `?LoadAllEventPackages@CInputManager@@IAEXABVCVersion@@AAVCAFile@@@Z` | Ego_r + FableWin | 0x009F5E10 CInputManager::StreamInputsFromFile | `...@@QAEXABVCVersion@@AAVCDiskFileWin32@@@Z` |
| 0x00464030 | `?TransferBinaryIn@?$CPersistTraits@W4EWeaponClass@@@@QAEXAAVCMemoryDataInputStream@@AAW4EWeaponClass@@@Z` | FableWin only (one PDB: used as proven, no descriptive line) | 0x00463F9C GFSerialiseVectorBinaryIn<EWeaponClass> | `...@@QBEXAAVCMemoryDataInputStream@@PAW4EWeaponClass@@@Z` |

Notes per binder (each carries a `// Naming (PLAN5 agent A, P4A_B2A): ...` line):
- 0x0065A852: `void AddEnemyThing(const CThing* enemy);`
- 0x009FE380: `unsigned long Sizeof() const;`
- 0x00B68610: `LS_LOADING_STATUS UpdateForeground();`
- 0x009F5E10: forward `class CAFile;`, the member protected, called as `LoadAllEventPackages(version, (CAFile&)file)` (CDiskFileWin32
  derives from CAFile at offset 0; no code). Gained its full `// Leaf: ?StreamInputsFromFile@CInputManager@@QAEXABVCVersion@@ABVCWideString@@@Z`.
- 0x00463F9C: `void TransferBinaryIn(CMemoryDataInputStream& stream, EWeaponClass& out);`, called `traits.TransferBinaryIn(stream, out[i])`.
- Every leaf is BYTES EQ to HEAD (probe `cmpc`), only the renamed callee relocation differs.

Left out: 0x006A75D0 (binder 0x00982450). Its PDB spelling `??RCThingFilter_AICreatureHasProperty@@QBE_NABVCThingAICreature@@@Z`
is already 0x006C4560's agree_pdb self (decisions_check ONE_ADDRESS FAIL): two retail addresses, one name. Needs a ruling (COMDAT twin?).

## Tables
- reloc_bindings: 5 replace (TABLE_CHANGES.tsv). self_symbols: no change.
- DECISIONS.tsv: 5 lines, `decisions_check.py --pending` all pass.

## Gates (`logs/land_check.log`, run 3, gated on bd153f518d; last line `KIT_P4A_B2A_GATES_PASS`)
- Run 1 stopped at step 3b on text hits only (callee self rows, their tests, comment mentions; 0 table lines left): RESIDUAL_OK.tsv, 4 lines.
  Run 2 stopped at step 1 because the kit was restaged on a tree still holding run 1's applied files (head_sha1); restaged clean.
- **1:** include_gate 5 paths, 0 includer lines. placeholder_gate 0 new. **1e:** header policy 0 gained warnings, 0 notes.
- **3:** 5 replace, multi-target 43 -> 43. **3d:** 5 symbols leave the tables, 0 still live. **3b:** residual binders 0.
- **4:** 5 / 5 RELOCATION_MATCH PASS (strict headers + strict leaf).
- **5:** pk_all EQ 2, NOADDR 24, **NEQ 0**. **6:** vtgate2 1 object with a vftable, 1 OK. **6b:** 0 clashes, 1 HEAD debt; 0 new selves.
- **7b:** owner link LNK2005 / LNK1169 0 (HEAD 0). **7d:** LEAFEQ PASS 5 / 5.
- **8:** moves 5 == expected 5; T3 lines added 0.

## Tracker moves (5)
| address | from | to |
|---|---|---|
| 0x0076D1B0, 0x00A69E60, 0x00BDC510, 0x009F5D70, 0x00464030 | split_fixable | agree_pdb |

## Landing block
Queue subject: `land: P4A_B2A, five B2 binders bind their callees by the callees' PDB spellings, 5 tracker moves (PLAN5 kit P4A_B2A)`

- Body: `Five binders respell their callee declarations to the PDB signatures their callee rows already carry: 0x0065A852 -> 0x0076D1B0 CTCEnemy::AddEnemyThing(const CThing*), 0x009FE380 -> 0x00A69E60 CManagedTexture::Sizeof() const, 0x00B68610 -> 0x00BDC510 CEngineLandscapeMap::UpdateForeground returning LS_LOADING_STATUS, 0x009F5E10 -> 0x009F5D70 CInputManager::LoadAllEventPackages(const CVersion&, CAFile&) protected, 0x00463F9C -> 0x00464030 CPersistTraits<EWeaponClass>::TransferBinaryIn (FableWin only, one PDB). Every leaf byte- and relocation-equal under the map (LEAFEQ). 5 reloc_bindings replaces; 5 tracker moves.`
