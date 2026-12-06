# DEF round two: 59 def-class Alloc factories (2026-12-06, Account A)

Agent DEF b4-b6: 60 graded, 59 handed back in payloads, all RELOCATION_MATCH strict with tests passing; all 59 landed.

- Includes the pilot 0x0044F644 CInventoryItemDef::Alloc, the 10 tailjmp CThing*Def rows (R2), the CCombatAbilityAttackBase trio
  (new `_TRANSFER` opt-in, the CCombatAbilityBlockDefBase form), CCreatureDef (`_TRANSFER` branch, size 0xE8),
  NUISystem::CUILocaleGraphicsDef, and 12 rows with no header (class declared in the row on the shared base header, Ego_r member types,
  size asserted against the retail push).
- **Headers:** 46 add-only overlays, 66 new macros; hdrcheck2 `=same` for every pre-existing macro (CContainerRewardHeroDef: the
  #error-path artifact, measured identical with FABLE_RETAIL_DEF_CLASS_BASE). Opt-ins declaring a compiler-generated ctor carry
  `// R1: compiler-generated in Ego_r + FableWin`; `R1_OPTIN_LIST.tsv` lists those and round one's 24 unmarked ones.
- **Includers:** 1,433 landed rows regrade MATCH 196 / RELOCATION_MATCH 1,237, all PASS.
- **Object check (coordinator):** leaf in a PDB set, externals only `operator new` + PDB ctors, 4 sections. 29 referenced ctor rows have
  no `// Leaf:` line, so they were compiled: each defines exactly the referenced spelling (`ctor_defs.txt`). bindings_multi_check unchanged.
- Known functions 57,721 / 58,046; original catalog unchanged (49,295 / 49,568).

## Not landed
- **R5 0x0045C5C1 CThingNoiseDef::Alloc:** matches as a thin include of the landed unit row 0x0045C5F6 (which already defines the Alloc),
  but in the implicit-ctor form: waits on R1.
- Held under R1: all `inline` rows (incl. the 4 inline CThing*Def rows) and R3's 11 classes. Not reached: 5 no-header rows whose members
  have no model yet (CEngineLocalDetailGeneratorDef, CSimVoicesDef, COpinionSourceDef, CPlayerInventoryDef, CHeroMorphDef).
- Still held from round one: 0x004D4E07 (ctor respell unit), 0x0045E7B9 (layout).
