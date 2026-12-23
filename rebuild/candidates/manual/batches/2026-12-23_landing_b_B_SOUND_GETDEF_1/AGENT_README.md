# B_SOUND_GETDEF_1: sound and engine deleting destructors, the GetDef instances and the handle pool's private members take their real names, and twenty-five callers bind the lock, the shader resource, the vectors and the landscape tree by theirs

Account B link-first kit (B7), plans K3_2 (sheets SALRENDER_DTOR, CODA2DSOURCE_DTOR, CODA3DSOURCE_DTOR, LIBPK_AUDIOFORMAT, CMULTI_ENGINE), K1_2a (the six GETDEF sheets) and O2_3B (sheets GETDEF_CTHINGSHOTDEF, GETDEF_CTHINGSWITCHDEF, GETDEF_CBRAINDEF and the pool part of PRIVATE_MEMBERS) and K3_4 (sheet CALLERS), built as one kit. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_SOUND_GETDEF_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 4e8b8375c9, on one throwaway commit that held only the CompilerFlags entries of `CATALOG_EDITS.tsv` (never pushed, dropped after the build). Gated at 374f25a109.

**Problem, part 1 (10 rows).** Six renderer rows shared the name `CLandscapeBackgroundPatch_vector_deleting_destructor` and called their destructors by names of that class; the others used invented classes. A link finds none of the called names.

| Row | Name now | Calls |
|---|---|---|
| 0x00C554C0 | `CSalRenderPanDelaySSE2`, scalar deleting destructor | `~CSalRenderPanDelaySSE2` 0x00C554E0 |
| 0x00C554F0 | `CSalRenderPanSSE2`, the same | 0x00C55510 |
| 0x00C55520 | `CSalRenderDisableSSE2`, the same | 0x00C55540 |
| 0x00C55550 | `CSalRenderPanDelayMMX`, the same | 0x00C55570 |
| 0x00C55580 | `CSalRenderPanMMX`, the same | 0x00C555A0 |
| 0x00C555B0 | `CSalRenderDisableMMX`, the same | 0x00C555D0 |
| 0x00C3D8B0 | `CCoda2DSource`, vector deleting destructor | `~CCoda2DSource` 0x00C3D0D0 |
| 0x00C3D910 | `CCoda3DSource`, vector deleting destructor | `~CCoda3DSource` 0x00C3D0E0 |
| 0x00C2D9A0 | `CAudioFormat::GetApproxDurationInSecs` | `CAudioFormat::BytesToSeconds` 0x00C2D890 |
| 0x00C1E500 | unchanged | 0x00C2D9A0 by its name |

**Problem, part 2 (16 rows).** Seven homes of `CDefinitionManager::GetDef<T>(long, CDefPointer<const T>*) const` had by-address or stand-in names, their callers held a stand-in body of their own under other spellings, and `GetDef<CExpressionDef>` was a strong thin row beside equal pick-any copies.

| Home | T | Caller in this kit |
|---|---|---|
| 0x0043FFA0 | `CCreatureAbilityDef` | 0x00665510 (it called `GetDef<CHeroAbilityDef>`) |
| 0x0044BA90 | `CPlayerDef` | 0x00449D90, 0x0048A210 |
| 0x004ABA00 | `CEnvironmentThemeDaySetDef` | 0x0049F2D0 |
| 0x00685E00 | `COpinionDeedMaskDef` | 0x006821E0 |
| 0x005F8A57 | `CSpecialAbilitiesFireballSpellDef` | 0x005EE49A |
| 0x005F8AB9 | `CSpecialAbilitiesUnholyPowerDef` | 0x005EE49A |
| 0x005F8B1B | `CSpecialAbilitiesDivineWrathDef` | 0x005EE49A |
| 0x00593666 | `CExpressionDef`, by name | 0x009041A0 |

The homes are explicit instances of the shared body in `engine/CDefinitionManager.h` (landed opt-ins). The callers use the same header, and their copies of `GetDef<T>` equal the homes. 0x0049F2D0 had a 34-byte body under the name and 0x005EE49A a 105-byte one; both are gone. 0x0066A4E0 is `CThingCreatureBase::SetActionForMelee(const CCreatureAbilityDef&)`, protected and virtual, on the shared class.

**Problem, part 3 (14 rows).** Two more homes of `CDefinitionManager::GetDef<T>` had by-address names; callers called stand-ins of their own. Three members of `CHandleBasedMemoryPool` had the wrong access, a free-function name or an invented class, so the calls in 0x00A62E40 reached no definition.

| Row | Name now | Users in this kit |
|---|---|---|
| 0x0078B230 | `CDefinitionManager::GetDef<CThingShotDef>` | 0x007BD2D1, 0x007C0E80: their copies equal the home now (101 and 110 bytes at HEAD, 108 now) |
| 0x0083CFA0 | `CDefinitionManager::GetDef<CThingSwitchDef>` | 0x0083CC10 |
| 0x0083C1E0 | `CThingSwitch::PeekDefinition`, unchanged; pick-any | 0x0083CC10 |
| 0x00833A10 | `CThingAICreature::SuspendAI`, unchanged; pick-any; calls `insert_unique` 0x00835560 and `erase` 0x00835960 by their names | 0x00833A70 |
| 0x00833A70 | `CThingAICreature::OnCreate`, unchanged | calls `GetDef<CBrainDef>` 0x0079BD80 and `insert_unique` by their names |
| 0x00A02140 | `CHandleBasedMemoryPool::BeginCritical`, private | 0x00A62E40, 0x00A02220, 0x00A03180 |
| 0x00A02170 | `CHandleBasedMemoryPool::EndCritical`, private | the same three |
| 0x00A028B0 | `CHandleBasedMemoryPool::InternalSetResource`, protected | 0x00A62E40 |

0x00A02140 and 0x00A02170 are Option S thin rows of the landed 0x00A02DF0, whose object defines both members. 0x00A028B0 is on the shared engine/CHandleBasedMemoryPool.h.

**Problem, part 4 (25 rows).** Each row called its callee, or named itself, by a stand-in that nothing defines. A link finds none of these names.

| Home | Name | Rows |
|---|---|---|
| 0x00A5D4D0 | `CShaderResource::Initialise`, private; was `C_00a5d4d0::M` | 0x0098ACF0, 0x0098B860 |
| 0x00A62920, 0x00A629A0 | constructor and destructor of `CCriticalSectionLock`; were called as `CCriticalSectionLock_Retail` | 0x009C3250, 0x009C32C0, 0x009C5650, 0x009D5440, 0x009D54A0, 0x009D5530, 0x009D5580, 0x009D55D0, 0x009D5670, 0x009D5B60 |
| 0x00A62960 | `CCriticalSectionLock::Release`; was called `Unlock` | 0x009D5B60 |
| 0x00A206F0 | `std::__push_heap` over `CNavigatorAStar::CAStarState**`; was `_Push_heap` | 0x00A21C30 |
| 0x00A49F20, 0x00A4A3D0 | `erase` and `_M_fill_insert` of `std::vector<CComplexNumber>` | 0x00A49240 |
| 0x00A61FB0 | `CShaderDataBank::GetPixelShader(unsigned long) const` | 0x00A5D620 |
| 0x00B833F0 | `std::__destroy_aux` over `CCountedPointer<CParticleSimulation>*`, tag `std::__false_type`; the tag was global | 0x00B81E60, 0x00B84030, 0x00B83D30 |
| 0x00BEF810, 0x00BEF5C0 | `CVectorMap<long, CCompositeSurfaceInfo>::Sort` and the `std::sort` it calls; were `CGuiVarTransferBool_TransferToGui` and `CGuiTarget_Set` | 0x00BEF810 |
| 0x00BF5EA0, 0x00BF5DB0 | `push_back` and `_M_insert_overflow` of `std::vector<CWaterPatchMesh*>` | 0x00BF44A0, 0x00BF5EA0 |
| 0x00BF6130, 0x00BF6160, 0x00BF6D50 | `GetPatch`, `GetSplitBranch` and `IsBackgroundAtFullDetailInArea` of `CLandscapeBackgroundTreeNode`; were members of `Native::Tree` | 0x00BF6D50 |

**Names.** The two sound source names and the six renderer names have one source: `CODAApi.lib` of the GameCODA 2.10 SDK defines all eight symbols, and no PDB name set has a GameCODA class. The vftable slots agree: 0x012B8A64, 0x012B8A78, 0x012B8A8C, 0x012B8AA0, 0x012B8AB4, 0x012B8AC8, 0x012B7B88, 0x012B5AB0, slot 0 each. 0x00C2D9A0: the shared header's name; libpk has no PDB. Nine DESCRIPTIVE lines. The three thunks: the class tables, and Ego_d has the thunk names (C3DAnimation2's at its own offset).
The GetDef instances and 0x0066A4E0: one PDB, FableWin.pdb. 0x00A02140, 0x00A02170 and 0x00A028B0: Ego_r.pdb and FableWin.pdb.
Part 4: Ego_r.pdb and FableWin.pdb: 0x00A5D4D0, 0x00A62920, 0x00A629A0, 0x00A62960, 0x00A61FB0, 0x00BF6130, 0x00BF6160, 0x00BF6D50. One PDB, FableWin.pdb: 0x00BEF810. DESCRIPTIVE lines, from the callers' binding: 0x00A206F0 (eight landed rows bind it by this name), 0x00B833F0 (three), 0x00BF5EA0 (its caller's lists hold `CWaterPatchMesh*`); the PDB builds use another STL, so no PDB lists STLport's instances.

**Flags.** The six renderer rows get `/EHsc`. Retail's deleting destructor calls the 5-byte destructor of the class (0x00C554C4 calls 0x00C554E0, which jumps to `~CSalRenderPanDelay`). Without `/EHsc` VC7.1 calls the base destructor at once, with the same bytes but another target. The landed 0x00C55270, which creates the six objects, is built with `/EHsc` and its copies of the six deleting destructors call the right destructors.

**0x007BD2D1, row-end `#pragma optimize("", on)`** (scaffolding under R-NF409-2, tier 1; no CompilerFlags; confirmed by A on 2026-12-23). Measured on this kit's objects, with and without it:
- The leaf and everything spelled out in the row are equal.
- `GetDef<CThingShotDef>`, the only changed instance that code calls, is 108 bytes and equal to its home 0x0078B230 (98 without the pragma, 101 at HEAD).
- Seven helpers of `CDefPointer<const CThingShotDef>` and `CDefPointer<const CDefClassBase>` change. No relocation in the object refers to them, and no landed row is a bound home of one.
- 0x007C0AD0, 0x008F3310 and 0x008F3630 have no size pragma and take their copies from the shared header; all eight instances are identical there.
- The row's comment names these rows and the two emitters with other copies (0x005C6B26, 0x0078B070).

**Names that stay open or split.**
- Through rows outside the kit: 0x0098B860 (0x00B3B5D0), 0x00A62920 (0x009D6490, 0x009C4120), 0x00B83D30 (0x00B81D60), 0x00BF6D50 (0x00BDC150).
- 0x0078B230: 0x008C0900 and 0x008F3100 still call `?GetDef@CDefinitionManager@@QAE_NJPAPAVCThingShotDef@@@Z`. Their ports match, but turn `GetSubDef<CWeaponDef>` (home 0x0042B1A6) pick-any beside seven landed copies that differ and are used.
- 0x0099B3C0 `CWideString::AllocStringData`: 0x0099B940, 0x0099B9A0, 0x0099BE70, 0x0099BF30 and 0x0099BFF0 still use the public form. Their ports match, but bring pick-any copies of 0x0099AF00, 0x0099AF10 and 0x0099CC40, whose homes are strong and spelled otherwise. Those three homes come first.
- 0x00825440, 0x008F60C0 and 0x0079ACC0 of the plan are left out: the landed text is newer and right.

**Stand-in `?FindDef_s7r_0@@YAPAXXZ`.** 0x00665510 no longer defines it. The landed rows 0x007CBDC0, 0x005BF654, 0x005B4795, 0x005B5BE6, 0x007713C0, 0x005FB7E0, 0x005EE3B3 and 0x0073AF60 name it still; it is no home's name.

**Headers.**
- engine/CShaderResource.h: one line replaced by one line, without a macro: `Initialise` is private with `friend class CShaderRenderManager`, as both PDBs have it. 50 landed rows outside the kit include the header. All were compiled with the header before and after: code, data, relocations and symbols are the same in all 50.
- engine/CShaderResource.h, `FABLE_RETAIL_CSHADERRESOURCE_MANAGER_MEMBER`: the member `ShaderRenderManager` (Ego_r.pdb) at its retail offset +0x14, for 0x00A5D4D0. Add-only, off by default.
- engine/CLandscapeBackgroundTreeNode.h, `FABLE_RETAIL_LANDSCAPE_BACKGROUND_TREE_NODE_ISATFULLDETAIL`: one declaration, for 0x00BF6D50. Add-only, off by default.

**0x00BF44A0.** The local vector and its forced helper are gone. The row uses the shared `push_back` with the landed opt-in `FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31`; retail expands it for types 4 and 5 and calls it for the third list, so `#pragma inline_depth(0)` stands round the third call. The row keeps its stand-in `CBoxedWaterPatchVector::push_back` for 0x00BF5FE0, as at HEAD.

**Home changes, strong -> pick-any (rule 3).** Homes: 0x00C554C0, 0x00C554F0, 0x00C55520, 0x00C55550, 0x00C55580, 0x00C555B0, 0x0043FFA0, 0x0044BA90, 0x004ABA00, 0x00593666, 0x005F8A57, 0x005F8AB9, 0x005F8B1B, 0x00685E00, 0x0078B230, 0x00833A10, 0x0083C1E0, 0x0083CFA0, 0x00A02140, 0x00A02170, 0x00A206F0, 0x00BEF810, 0x00BF5EA0 (23).

**Copies.** Step 6b compares 145 landed copies outside the kit: 145 are IDENTICAL to their homes.
- Differing copies that stay as they stand at HEAD, none of them a name whose home this kit changes: 0x00487520 (23 bytes) in 0x0048A210, 0x004118C0 (8, not referred to) and 0x004365B0 (61) in 0x005EE49A, 0x0066073C (56) in 0x009041A0.
- 0x007C0E80 keeps the 38-byte copy of `CThing::HasTC` (0x004118C0) it has at HEAD; nothing refers to it.
- 0x00A206F0: 0x00A1A0A0, 0x00A1A7E0, 0x00A1CC30, 0x00A1CEB0, 0x00A1D290, 0x00A1E370, 0x00A20750 and 0x00A21640 hold copies under the new name; all eight are IDENTICAL to the home. 0x00B833F0: the same for 0x00B83970, 0x00B84120 and 0x00B84190.
- Part 4, the same: 0x0098BA10 (8 bytes) in 0x0098B860, 0x0098C3D0 (63) in 0x00A5D620, 0x00BF5FE0 (56) in 0x00BF44A0.
- 0x00593666: the size-mode opt-in FABLE_RETAIL_CDEFPOINTER_CEXPRESSIONDEF_SIZE_BODY makes its copy of 0x004D69EC equal the home.

**Not in the kit.** 0x00A55400, 0x00B38CC0 and 0x00B86510 (destructor thunks) come in B_CALLERNAMES_5, which first corrects the class tables of their landed parents. 0x0084B010 and 0x008954A0 (`CEventExpressionPerformedTo` and its caller): the local pointer class at HEAD has a class table under a name with twelve addresses, for which the table check takes no successor; 0x00593666 stays split.

**Staged files.** 0x0098ACF0 keeps its text; its call takes the new name through engine/CShaderResource.h. The builder completes the `// Leaf:` line of six Option S parents whose objects the header edit reaches, and changes nothing else in them: 0x00B52250, 0x00B5A1D0, 0x00B86C00, 0x00B8D780, 0x00B99D90, 0x00BC34D0.

**Class tables.** Part 1: each of the eight sound rows emits the table of its class with retail's slots; at HEAD they had none or a one-slot table of a local class.

**EXPECTED_MOVES (46).**
- split_unknown to agree_pdb: 0x0043FFA0, 0x0044BA90, 0x004ABA00, 0x00685E00, 0x00A02170, 0x00A028B0, 0x00A5D4D0.
- split_fixable to agree_pdb: 0x005F8A57, 0x005F8AB9, 0x005F8B1B, 0x0079BD80, 0x0083CFA0, 0x00A61FB0, 0x00A62960, 0x00A629A0, 0x00BF6130, 0x00BF6160.
- agree_unverified to agree_pdb: 0x0066A4E0, 0x00A02140.
- split_unknown to agree_std: 0x00835960, 0x00A4A3D0, 0x00BEF5C0, 0x00BF5DB0.
- split_unknown to agree_descriptive: 0x00A206F0, 0x00A49F20, 0x00B833F0, 0x00BF5EA0, 0x00C2D9A0, 0x00C3D0E0, 0x00C554E0, 0x00C55510, 0x00C55540, 0x00C55570, 0x00C555A0, 0x00C555D0.
- standin to agree_pdb: 0x00BEF810.
- split_unknown to split_fixable: 0x00BF6D50.
- split_unknown to agree_unverified: 0x00C2D890.
- standin to agree_std: 0x00C3D8B0, 0x00C3D910.
- standin to agree_descriptive: 0x00C554C0, 0x00C554F0, 0x00C55520, 0x00C55550, 0x00C55580, 0x00C555B0.

**Tests.** 0x00BEF810: the old test called the stand-in; the new one calls `Sort` and checks the arguments of `std::sort`, that it runs once, and the Dirty flag. It prints the row's present pass line. The other tests are the landed ones, unchanged. None includes its row.

**Local classes.** 0x00665510 gains `class CCreatureAbilityDef : public CParentDefClassBase { }` (the base as in RTTI and in the landed 0x006AA720): no shared header has this class, and the call needs a complete type. 0x0048A210 and 0x006821E0 lose their local models of the def classes to the shared headers; 0x006821E0 keeps the local STLport models it has at HEAD. 0x0083C1E0 gains `SPeekDefinitionAccess`, a file-local helper that takes the address of the protected inline member. Part 4: the ten lock rows and 0x00A5D4D0, 0x00B81E60, 0x00B84030 lose their stand-in classes to the shared headers. 0x00A49240 loses its local vector to engine/CArray.h with landed opt-ins. `CShaderBankEntry` in 0x00A5D620 is the PDBs' name of the local `CPixelShaderData`; no shared header has the class. `std::__false_type` in 0x00B81E60 and 0x00B84030 is the tag type of the call, declared as in 0x00B833F0.

## Landing

- Queue subject: land: B_SOUND_GETDEF_1, the sound destructors, the GetDef instances, the handle pool and the callers of the lock, the shader resource and the A* heap take their real names, 65 rows
- Body: 65 rows, two headers (engine/CShaderResource.h with one line changed for all users and one opt-in, engine/CLandscapeBackgroundTreeNode.h add-only), six catalog flags. No order with other kits.
