# P5C_C3_3: seven C3 data identifiers take their PDB or best-evidence names (agent C, PLAN5 round 7), 10 tracker moves

C3 records from `plan5/assign/c/C3_unknown_data.tsv` (all on a fresh OPEN.tsv). Every row is a letters-and-declaration respell proven
objeq_rename by `respell_batch.py` (7 rows, 9 renames, 0 left).

| datum | new spelling | basis | binder respelt |
|---|---|---|---|
| 0x013D2890 | `?Identity@CMatrix4x4@@2V1@B` | Ego_d (one PDB); Ego_r / FableWin name its initializer 0x01224340 | 0x01224340 (static becomes const), 0x00ADF300 (`g_ParticleDragReference` -> class static `CMatrix4x4::Identity`) |
| 0x013984D0 | `?GUseSegmentationPhysics@@3_NA` | Ego_d (one PDB, coordinator ruling: empty basis); pinned by Ego_r ConsoleSetUsePhysicsSegmentation 0x004192D0 / CPhysicsMesh::GetPointIntersectionFromTo 0x00B76630 sharing byte 0x0122743C at the guard retail 0x00A18760 tests | 0x00A18760, 0x00A187C0 |
| 0x01399D44 | `?ZBUFFER_PARTITION_MAIN_SCENE_START@@3MB` | two-source: Ego_r / FableWin per-TU dynamic initializer names (no data public, so a descriptive line; it replaces the old `g_DefaultZBufferStart` line); 0x00B31160 already spelt it | 0x00B314E0 |
| 0x0137CDF0 / FC / 0x0137CE08 | `?g_InventoryAnim{Y,X,Z}Axis@@3VC3DVector@@A` | best-evidence:behaviour: initialised non-const .data, negative axes, no writer; the const `g_?Axis` spelling of 0x005BD699 loses | 0x005BD699 |
| 0x013D2E08 | `?GParticleGraphicBank@@3PBVCGraphicDataBank@@B` | best-evidence:behaviour (retail G-global style); written only by SetGraphicBank 0x00AEAA80, read by GetGraphicBank 0x00AEAAA0 | 0x00AEAA80 (`void* g_value` -> typed store) |

- **Axis table lines:** the old `g_XAxis` / `g_YAxis` / `g_ZAxis` lines at 0x0137CDFC / F0 / 0x0137CE08 are deleted and re-booked at
  0x013893B8 / C4 / D0, where landed 0x008FC430 binds them (its census pair; truth X5 `never_in_table`). Those three addresses enter
  the tracker as agree_unverified.
- **Left:** 0x01382998 g_TradeSkillAttitudeScale (binders 007735d0 / 00773790 are in the pending kit S2_SIZE2); 0x013CA868,
  0x013CA8A0, 0x013CA9F8, 0x013B8B04, 0x0129BA48 (type or scope changes; later round); T3 0x013BAE1B / 0x013BAE1C / 0x013833D8 as before.

- Queue subject: `land: P5C_C3_3, seven C3 data identifiers take their PDB or best-evidence names, 7 rows, 10 tracker moves`
- Body: `PLAN5 C3 identifier records (agent C round 7): CMatrix4x4::Identity (Ego_d, const) and GUseSegmentationPhysics (Ego_d, pinned through Ego_r's console setter and reader) to agree_pdb; ZBUFFER_PARTITION_MAIN_SCENE_START (Ego_r / FableWin initializer names), the three inventory-anim axes and GParticleGraphicBank to agree_descriptive with DESCRIPTIVE lines. 7 binder rows respelt objeq_rename; g_XAxis / g_YAxis / g_ZAxis re-booked at 0x013893B8.. where 0x008FC430 binds them. Gated at 091ee18f60: 10 moves = expected.`
