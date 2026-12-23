# B_RESIZE_1: the vector resize and erase members of three element types, the sort chain of the particle vector parameters and two members of game classes take their real names

Account B link-first kit (B7), from sheets EXPERIENCESPEND_RESIZE, APPEARANCEENTRY_RESIZE, VERTEXBLEND2_ERASE and SORT_PARTICLEVEC. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_RESIZE_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** These functions stand on names of made-up local classes, or on the name of another function. Their callers bind the real names, or other made-up ones, so a link does not find them.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x0046FEE9 | `CPODVector_0046fee9::TransferBinaryIn` | `CAppearanceModifierGraphics::TransferBinaryIn(CMemoryDataInputStream&)` | Ego_r.pdb and FableWin.pdb; caller 0x0046FE40 binds it |
| 0x0046FFD0 | `CRetailVector_elem24::resize` | `vector<CAppearanceModifierGraphics::CEntry>::resize(n, x)` | its two callees are landed under this type |
| 0x00579EF5 | `CRetailVector_elem12::resize` | `vector<CTCInventoryExperience::ExperienceSpendInfo>::resize(n, x)` | its two callees are landed under this type |
| 0x00579F8A | `_Umove<EWeaponClass*>` | the one-argument `resize(n)` of the same vector | Ego_r.pdb and FableWin.pdb |
| 0x00ABEA40 | `CRetailVector_pod8::erase` | `vector<C3DVertexBlend2>::erase(first, last)` | caller 0x00AC41D0 |
| 0x00AC41D0 | `CSimulationTable_00ac41d0::Resize` | `C3DGroup2::Resize(unsigned long)` | Ego_r.pdb and FableWin.pdb; caller 0x00AE3A60 binds it |
| 0x0076C000 | `Sort_SElement16_0076c000` | `std::sort` over `pair<unsigned long, C3DVector>` | six landed callers bind it |
| 0x0076BE30, 0x0076AEC0, 0x0076AAE0, 0x00769420, 0x00769C70, 0x00769AC0 | local element or compare types | `__introsort_loop`, `__insertion_sort`, `__linear_insert`, `__unguarded_linear_insert`, `__unguarded_insertion_sort_aux`, `__unguarded_partition` of that sort | the call chain from 0x0076C000; STLport 4.6 |

Caller edited: 0x0057713F `CTCInventoryExperience::OnCreate` keeps its name. Its three vectors are now the shared `std::vector<ExperienceSpendInfo>`, so it calls 0x00579F8A by its real name.

The compare type of the sort is the class `CParticleUpdateParameters<unsigned long, unsigned long>::CParticleUpdateCCompareVector<unsigned long>` of engine/NParticleEngine_CParticleUpdateParameters.h. The landed heap rows of the same sort (0x00769470, 0x00769D50, 0x0076A480, 0x0076AF10, 0x0076B530) already use it; the rows here had `CKeyPairCompareLess`, a struct or a local type.

**Form.** Every template row is an explicit instantiation of the shared header's body, with existing opt-ins that keep the callees out of line. No local model is left in these rows.

**Headers.** Add-only, off by default, one declaration each, no layout change:
- engine/CAppearanceModifierGraphics.h `FABLE_RETAIL_APPEARANCE_MODIFIER_TRANSFERBINARYIN`.
- engine/C3DGroup2.h `FABLE_RETAIL_C3DGROUP2_RESIZE`.

**Copies.** `logs/ALLCOPIES.txt`. No row object of the kit holds a copy that differs from the retail body of its home.

__OUTSIDE__

**Home changes, strong -> pick-any (rule 3).** Homes: 0x0046FFD0, 0x00579EF5, 0x00579F8A, 0x0076AAE0, 0x0076AEC0, 0x0076C000, 0x00ABEA40 (7).
Every landed copy of these names outside the kit is identical to its home.

**Names.** DESCRIPTIVE.tsv: the ten template instances without a PDB entry (one source: callers and callees).

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**Left out.** 0x00AF59A0 `CParticleSystem::Update` calls 0x0076C000 through a sort of its own namespace. It models eight classes locally, so it needs a port to the shared headers, not a respell. The rows of sheet HDR_VECRESIZE go into B_RESIZE_2.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_RESIZE_1, three vector resize members and the sort of the particle vector parameters take their real names, 14 rows
- Body: 14 rows, two add-only declaration opt-ins, no order with other kits.
