# Landing def67_sdata (2026-12-09): the NScript master-data OnPersist / Init pairs take their names (beh62 lines)

Agent DEF67 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF67.md`, queue `PRIORITY beh62`), coordinator account A. Agent README: AGENT_README.md.

- Six self respells from the made-up `?Hook@T@@` stand-ins, each re-ported onto its shared header (headers unchanged):
  0x00CD4680 / 0x00CD4690 CEmptyData, 0x00CD46C0 / 0x00CD46D0 Cjoss_test_scriptsData, 0x00CD4700 / 0x00CD4710 CDanyalTestScriptsData
  (`?OnPersist@<C>@NScript@@UAEXAAVCPersistContext@@@Z`, `?Init@<C>@NScript@@UAEXXZ`).
- Relabel only: 0x00CD4640 / 0x00CD4650 CalextestData (selves already right; catalog and manifest labels fixed for all eight).
- Names: FableWin only (one PDB, used as proven per the 2026-11-30 rule) plus slots 1 / 2 of retail vftables 0x012C2724 / 0x012C2730 / 0x012C273C.
- No table, header, T3 or descriptive change. Source files keep their gapscan file names.
- Gates: pre PASS; lander 8 landed, 0 held; tracker exactly the 8 expected moves (2 catalog_standin -> agree_pdb, 6 standin -> agree_pdb;
  agree_pdb 34,326); pk --leaf OK (0 NEQ); re-witness 8 of 8; post PASS.
