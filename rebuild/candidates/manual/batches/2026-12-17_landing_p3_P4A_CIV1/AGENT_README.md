# PLAN5 kit P4A_CIV1: four CIVCountedPointeeBase deleting-destructor copies take the RTTI-named class's ??_G through their constructor TUs, and CWorldMap::GetHeightZBelowAt takes the nested filter class (5 tracker moves)

PLAN5 agent A, round 23, work order items 2 + 3. The coordinator ruled that CIVCountedPointeeBase (A1 rtti_conflict) rides with the next class unit (CWorldMap).
These rows spelled `??_GCIVCountedPointeeBase@@UAEPAXI@Z`, but retail's RTTI vftable placement names a derived class. The body is the same for every
empty-dtor class over CIVCountedPointeeBase, because VC7.1 drops the derived vftable stores and only the base store remains. Each now comes out of its own
class's constructor TU as an Option S thin row.

## Rows (7 sources: 5 respelt selves, 2 constructor ports that keep their selves; every function BYTES EQ to HEAD)
| row | self | note |
|---|---|---|
| 0x004C3000 | `??0CEngineMeshEffectOutlineSmooth@@QAE@MMABVCRGBColour@@EJJ@Z` (unchanged) | row-local models -> engine/CEngineMeshEffect.h + INLINE_CTORS, engine/CRGBColour.h original declarations |
| 0x0077C210 | `??0CEngineMeshEffectDistanceFade@@QAE@MMMM@Z` (unchanged) | row-local models -> engine/CEngineMeshEffect.h + INLINE_CTORS; gains its full `// Leaf:` line |
| 0x004C2F50 | `??_GCEngineMeshEffect@@UAEPAXI@Z` | ??_7 0x0123982C slot 0; thin row of 0x004C3000 |
| 0x004C2FE0 | `??_GCEngineMeshEffectOutlineBase@@UAEPAXI@Z` | ??_7 0x01239848 slot 0; thin row of 0x004C3000 |
| 0x004C3070 | `??_GCEngineMeshEffectOutlineSmooth@@UAEPAXI@Z` | ??_7 0x01239854 slot 0; thin row of 0x004C3000 |
| 0x0077C280 | `??_GCEngineMeshEffectDistanceFade@@UAEPAXI@Z` | ??_7 0x0126ADE0 slot 0; thin row of 0x0077C210 |
| 0x0063E950 | `?GetHeightZBelowAt@CWorldMap@@QBEMABVC3DVector@@M_NABVCThingFilterBase@1@@Z` | the filter is CWorldMap's nested CThingFilterBase (row-local model moved into the local CWorldMap); was `...ABUCThingFilterBase@@@Z`; the landed caller 0x0077C960 binds the PDB spelling |

Name sources: each ??_G name is in one PDB name set, used as proven (owner 2026-11-30). ??_GCEngineMeshEffect is in Ego_d; the other three are in FableWin.
The second source is the retail RTTI vftable slot 0 (rtti-vtables.tsv, labels_rtti_port_dtors.tsv). The RTTI port says ??_E for CEngineMeshEffect;
the scalar body, which has no vector-delete path, makes it ??_G (the tracker's ??_G / ??_E rule). 0x0063E950: Ego_r + FableWin.

## Header (engine/CEngineMeshEffect.h, add-only, off by default)
`FABLE_RETAIL_CENGINEMESHEFFECT_INLINE_CTORS` adds three things to the flattened branch:
- the protected inline `CEngineMeshEffect(EEngineMeshEffect)`;
- the inline `CEngineMeshEffectOutlineBase(float,float,const CRGBColour&,unsigned char,EEngineMeshEffect,long,long)`, the TPI parameter list;
- the declaration `CEngineMeshEffectDistanceFade(float,float,float,float)` in the PASS22_STATIC_MESH_RENDER class.

Rows using it also define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR, so the count starts at 1. The ctor TUs then emit ??_7 / ??_G of each class.
Measured: the 0x004C3000 TU's three ??_G and the 0x0077C210 TU's ??_GCEngineMeshEffectDistanceFade are all BYTES EQ to the retail 31-byte body.

## Tables
- self_symbols: 5 respelt in place. reloc_bindings: no change. OPTION_S.tsv has 4 lines (thin -> parent).
- DECISIONS.tsv has 5 lines, basis empty. `decisions_check.py DECISIONS.tsv --pending` passes all of them.

## Gates (`logs/land_check.log`, run 1, gated on 8b2929b104; last line `KIT_P4A_CIV1_GATES_PASS`)
- **1:** include_gate 7 paths, 4 includer lines (the thin rows; 0 not carried, 0 flags_differ). placeholder_gate 0 new.
- **1e:** header policy 0 gained warnings, 1 note.
- **3d:** 1 symbol leaves the tables, 0 still live.
- **4:** 7 / 7 MATCH or RELOCATION_MATCH PASS (strict headers + strict leaf). **4b:** header equivalence: 35 includers, 2 differ, kit rows only.
- **5:** pk_all EQ 100, NOADDR 50, **NEQ 0**. **6:** vtgate2 6 objects with a vftable, 6 OK.
- **6b:** 0 clashes, 0 HEAD debt; new-self check: 2 outside definers, both identical pick-any copies.
- **7b:** owner link LNK2005 / LNK1169: 0 gained. **7d:** LEAFEQ PASS 7 / 7. **8:** moves 5 == expected 5.

## Tracker moves (5)
| address | from | to |
|---|---|---|
| 0x004C2F50, 0x004C2FE0, 0x004C3070, 0x0077C280 | rtti_conflict | agree_pdb |
| 0x0063E950 | split_fixable | agree_pdb |

## Left out
- CIVCountedPointeeBase: the other 14 classes have no constructor row; their ctors are inlined into other functions:
  - C3DAnimationStateBase, CAnimComponentBase, CEngineInternalPrimitiveLight, ShadowedSpotLight, Sprite, 2DSprite, 2DClockSprite, WeatherMask,
    Decal, ParticleMesh, Line, FlareSprite.
  - 0x00B8FFE0 / 0x00B90000 also need the 0x00B8FF00 CEngineInternalPrimitiveBase constructor ported onto the attached header, with an inline
    CEnginePersistentPrimitiveBase constructor opt-in.
- CWorldMap, 14 rows not attempted this round:
  - B2: 0x00500EB0, 0x00501D30
  - B3: 0x004FC180
  - B5: 0x00506940
  - B6b: 0x004FB310, 0x004FB330, 0x004FB4D0, 0x004FCBB0, 0x004FE630, 0x004FF390
  - B6d: 0x0051D1E0
  - B7: 0x01244AB4
  - C10: 0x0063A6E0
  - E2: 0x004FB4B0

## Landing block
Queue subject: `land: P4A_CIV1, four CIVCountedPointeeBase-shaped deleting destructors take their RTTI classes' ??_G through the constructor TUs and CWorldMap::GetHeightZBelowAt takes the nested filter, 5 tracker moves (PLAN5 kit P4A_CIV1)`

- Body: `The constructor rows 0x004C3000 (CEngineMeshEffectOutlineSmooth) and 0x0077C210 (CEngineMeshEffectDistanceFade) move onto engine/CEngineMeshEffect.h with a new add-only INLINE_CTORS opt-in, so their TUs emit the classes' vftables and deleting destructors; the four 31-byte copies 0x004C2F50 / 0x004C2FE0 / 0x004C3070 / 0x0077C280 become Option S thin rows spelling ??_G of CEngineMeshEffect / OutlineBase / OutlineSmooth / DistanceFade (retail RTTI vftable slot 0 + one PDB name set), no longer ??_GCIVCountedPointeeBase. 0x0063E950 respells to the Ego_r + FableWin ?GetHeightZBelowAt@CWorldMap@@...ABVCThingFilterBase@1@@Z (nested filter class). Every function byte-equal to HEAD; 5 tracker moves.`

Header-policy note (1e): 0x0063E950 adds one declaration, the nested CThingFilterBase, to its row-local CWorldMap model even though engine/CWorldMap.h
exists. That header's HEIGHT_BELOW opt-in declares the filter as `operator()(const CThing&)`, while the row calls it with `const CThing*`. Porting
the row fully onto engine/CWorldMap.h is left for the CWorldMap unit.
