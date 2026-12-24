# C_RESIZE_1: fourteen rows, the resize and erase members of three vectors, the sort of the particle vector parameters and two members of game classes take their real names

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_RESIZE_1). Every row was graded again; the code is B's, only comments differ. Two header edits, one add-only declaration each.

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

Of the 1,488 landed rows whose source or test reaches one of the two headers, two have another text after the preprocessor than at HEAD: 0x0046FEE9 and 0x00AC41D0. Both are rows of this kit, the ones that switch the two declarations on. The text of the other 1,486 is the same, so their objects do not change.

**Proof.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 14 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.

**Copies.** No object of the kit holds a copy that differs from its home, the deleting destructors that only a class table uses included (usedcopies.py, logs/usedcopies.log).

**Copies outside the kit (step 6b).** None that differs. One landed object outside the kit defines one of the 13 new names, and its copy is identical.

**Selection change (gate step 7d).** Explicit instances of template functions, strong before and pick-any now: 0x0046FFD0, 0x00579EF5, 0x00579F8A, 0x0076AAE0, 0x0076AEC0, 0x0076C000, 0x00ABEA40 (7).
Every landed copy of these names outside the kit is identical to its home.

**Names.** DESCRIPTIVE.tsv: the ten template instances without a PDB entry (one source: callers and callees).

**Signatures.** pdb_sig_check.py on all new names: five hits, all members of std::vector: resize with a value (0x0046FFD0, 0x00579EF5) and erase (0x00470019, 0x005798A3, 0x00ABEA40). The PDBs have the members of a newer library with iterator classes and one-argument resize; Fable.exe has STLport's forms.

**Old names outside the kit.** No row outside the kit calls one of the old names. Two rows have such a name as their own and keep it here: 0x00A96AE0 `CRetailVector_pod8::erase` and 0x004706F6 `CRetailVector_elem12::resize`. They are instances for other element types with the same bytes. At HEAD each of the two names stood at two addresses; with this kit each stands at one.

**Left out.** 0x00AF59A0 `CParticleSystem::Update` calls 0x0076C000 through a sort of its own namespace. It models eight classes locally, so it needs a port to the shared headers, not a respell.

**Names closed.** 17 moves, as the tracker of the pre-check counts them.
- split_fixable to agree_pdb: 0x0046FEE9, 0x00AC41D0.
- split_unknown to agree_pdb: 0x00579F8A.
- split_unknown to agree_std: 0x0046FFD0, 0x00470019, 0x0047005B, 0x005798A3, 0x00579B3C, 0x00579EF5, 0x00769AC0, 0x00769C70, 0x0076AAE0, 0x0076AEC0, 0x0076B530, 0x0076BE30, 0x00ABEA40, 0x00AC42F0.

**LEFT.tsv.** Empty.

**Tests.** All 14 are unchanged and pass (logs/kit_tests.log).

**Local classes.** local_models.py finds no new local model in the 14 rows.

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 14 rows, vector resize members and the sort of the particle vector parameters take their real names
- Body: resize and erase of vectors over CAppearanceModifierGraphics::CEntry, ExperienceSpendInfo and C3DVertexBlend2, the seven functions of std::sort over pair<unsigned long, C3DVector>, CAppearanceModifierGraphics::TransferBinaryIn and C3DGroup2::Resize stood on made-up local classes. They are instances of the shared headers now, and their callers name them. The function of every row equals Fable.exe. Two add-only declarations, in engine/CAppearanceModifierGraphics.h and engine/C3DGroup2.h. Built from account B's hand-over.
