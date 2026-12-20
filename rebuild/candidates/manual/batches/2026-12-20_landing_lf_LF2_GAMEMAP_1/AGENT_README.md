# LF2_GAMEMAP_1 — CGameMapInterface slot 1 respelt to the LHA::CGameMap override name

Clears HOLDS `00a3f900` (the MC4_SND_2 NAME_FIXES line). It also clears a group-4 unresolved item, tag `U_vslot_alias_fixes`.
Two objects emit the CGameMapInterface RTTI vftable (`vftable_rtti:2`, link probe `unresolved.tsv`). They reference
`?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z` for slot 1, and no row defined that symbol.

| Address | Old self | New self | Grade |
|---|---|---|---|
| 0x00A3F900 | `?GetFlagsAt@CGameMapInterface@@UAEJMM@Z` (descriptive) | `?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z` | RELOCATION_MATCH |

Name basis:
- CGameMapInterface (RTTI `.?AVCGameMapInterface@@`, vtable 0x0129D288) implements LHA::CGameMap.
- FableWin's TPI gives that class two pure slots, `GetHeightAt(float, float)` and `GetAtmosphereIndexAt(float, float)` returning `unsigned int` (engine/LHA_CGameMap.h).
- engine/CSoundManagerLH.h already declares this override at 0x00A3F900.
- The override carries the base's name and signature. No function-name set lists the override itself.
- The descriptive line is therefore replaced (basis `one-source:fablewin-tpi-base-override`), not deleted.

The body is unchanged: return type long → unsigned int, the same bytes. RESIDUAL_OK covers the old spelling's one hit, the row's host-model test.
No retail bug.

Gated at c9bfc93d27: `KIT_LF2_GAMEMAP_1_GATES_PASS` (`logs/land_check.log`). Step 5 pk_all NEQ 0; step 6b 0 clashes; step 7b owner link 0 LNK2005; step 8 moves 0 expected 0.

## Landing
- Queue subject: `land: respell CGameMapInterface slot 1 to GetAtmosphereIndexAt so its vftable references resolve`
- Body: `0x00A3F900 takes ?GetAtmosphereIndexAt@CGameMapInterface@@UAEIMM@Z, the LHA::CGameMap slot it overrides (FableWin TPI; engine/LHA_CGameMap.h), instead of the descriptive GetFlagsAt. The two objects that emit the CGameMapInterface vftable now resolve slot 1. Clears HOLDS 00a3f900.`
