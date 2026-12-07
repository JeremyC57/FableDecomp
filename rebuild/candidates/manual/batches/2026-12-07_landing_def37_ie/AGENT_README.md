# runs/ie (DEF37 scope 1b): 0x0057832D CTCInventoryExperience::CTCInventoryExperience, UpgradableAbilities typed -- READY pending R37-2, after runs/ab

| row | self (unchanged) | grade |
|---|---|---|
| 0x0057832D (322 B, /Os, frame pointer) | `??0CTCInventoryExperience@@QAE@AAVCThing@@@Z` | RELOCATION_MATCH PASS non-strict and strict leaf; strict headers HEADER_POLICY (row-local class, as at HEAD) |

- Port: UpgradableAbilities +0x230 becomes the STLport `map<EHeroAbility, NUISystem::CComponent*>` (stlport/fable_map.h,
  `FABLE_RETAIL_STLP_MAP` + `_MAP_DTOR_DECL_ONLY`; the ctor declared as an explicit specialization, so no COMDAT); was the made-up
  `CAbilityComponentMap`. The other four maps and the list keep their stand-ins: their ctors' selves are stand-ins too (HELD.tsv).
- TABLE_CHANGES: deletes `??0CAbilityComponentMap@@QAE@XZ -> 0x00579842` (witness this row). The real spelling's binder line is runs/ab's add
  (witness 0x005F3BCF), so **land after ab** (an add here as well would be a dup under another witness).
- Gates: leaf 88 = 88 instructions; pk_all 23 NOADDR, 0 NEQ; relsym: 1 UNDEF `?v00@CTCInventoryExperience@@UAEXXZ`, the HEAD row-local
  stand-in virtual (unchanged by the port); ppcheck same. No header change. Test: the landed standalone test, unchanged.
