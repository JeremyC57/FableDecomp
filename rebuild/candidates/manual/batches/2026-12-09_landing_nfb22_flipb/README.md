# Landing nfb22_flipb (2026-12-09): CSalSwBaseVoice InitPlay / ConvertFormat and the CSalBaseVoice base InitPlay (SalSw step 03 sub-run 2b)

Agent NFB22 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB22.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md. Landed in one template run with srcv / flipb / cur (claim NFB22b).

- Self respells (names from the GameCODA SDK 2.10 CODAApi.lib SalSwBaseVoice.obj; one-source, each has a descriptive_names line):
  - 0x00C5A2A0 -> `?InitPlay@CSalSwBaseVoice@@MAEXXZ`
  - 0x00C5A5B0 -> `?ConvertFormat@CSalSwBaseVoice@@MAEXAAVCSalSwBuffer@@PBXII@Z` (replaces the style name ReadChannel@CSoftwareVoice)
  - 0x00C59860 -> `?InitPlay@CSalBaseVoice@@MAEXXZ` (replaces the style name Reset@CCodaVoice; the base call of 0x00C5A2A0)
- 0x00C5C290: binder port, self unchanged; gains its `// Leaf:` line (strict was LEAF_MISMATCH at HEAD).
- Table: 2 deletes, 2 adds. Hand rewitness (applied at landing): `?g_mixRing` 0143bf68 and `?g_monoRing` 0143bf88 move witness to 00c5b1a0,
  the held ctor that still emits both stand-ins (evidence/REWITNESS_00c5b1a0.txt).
- Held by the agent: ctor 0x00C5B1A0 (its vftable emitter leaves 13 CSalSwBaseVoice slot symbols with no landed self; waits on steps 04-06).
- Gates: pre PASS; lander 4 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected move (00c5a2a0: split_unknown -> agree_descriptive);
  hand table lines 2 of 2; pk --leaf OK (0 NEQ); re-witness 4 of 4, control 6 of 6; post PASS.
