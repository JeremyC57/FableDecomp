# B_OWN_2: sixteen rows leave shared stand-in names: three map constructors with their tree constructors, two partial_sort front ends, and five short functions

Account B link-first kit (B7), from sheets MAPCTOR_3 and SHORT_HOMES_29. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_OWN_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 108d28cdad, on one throwaway commit that held only the `/Gr` flags of 0x004E77B6 and 0x00594DE2 (the builder reads flags from the committed catalog; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `CATALOG_EDITS.tsv` carries the flags). Gated at b106f17443.

**Problem.** Several addresses had one name each time (`?CopyBackBufferToTexture@CDisplayManager@@…`, `?Get@T@@QAEDXZ`, `?fn_00594de2@@YGHHH@Z` and others), so in a link the first object wins and calls land in the wrong function.

**Rows (16).**

| Function | Rows |
|---|---|
| `map<long,CDefString>` constructor, its `_Rb_tree`, its `_Rb_tree_base` | 0x004DF84E, 0x004DD1F2, 0x004DB8B3 |
| `map<long,float>` | 0x004DF956, 0x004DD405, 0x004DBAFC |
| `map<EDamageAttribute,float>` | 0x00453554, 0x00451A9C, 0x004512B6 |
| `std::partial_sort` over pair<CCharString, CTCBase::CRegisteredTCInfo> | 0x004E77B6 |
| `std::partial_sort` over pair<long, CDefPointer<const CContextSensitiveItemDef>> | 0x00594DE2 |
| CPlayerGui::SetMiniMapRegion | 0x004378B0 |
| NUISystem::CIconText::GetValue, GetFont | 0x00543AC0, 0x00543AD0 |
| NUISystem::CDraggable::IsDragged, SetSnapBackIfDroppedNowhere | 0x0055A330, 0x0055A360 |

**Names.**
- 0x004378B0, 0x00543AC0, 0x00543AD0, 0x0055A330, 0x0055A360: Ego_r.pdb and FableWin.pdb, with the vftable slot or the landed callers as second source.
- The maps: Ego_r.pdb gives the members that the landed constructors build with them; each tree constructor has one caller, the map constructor above it, and each base constructor one caller, the tree constructor. No PDB lists the instances.
- partial_sort: element and comparator of the landed caller and callee.
- All but the five PDB names have a `DESCRIPTIVE.tsv` line.

**`/Gr` for 0x004E77B6 and 0x00594DE2.** Both rows get `CompilerFlags = /O2 /Oy /W3 /Gr` in `CATALOG_EDITS.tsv`; the shared `std::partial_sort` template has no calling convention of its own.
- Retail shows `__fastcall`: each body is `push [esp+8] ; push 0 ; push [esp+0Ch] ; call ; ret 8`. It takes four arguments, removes two from the stack, and never touches ecx and edx, which carry `first` and `middle` through to the callee.
- The callers set them: 0x004E82B9 `mov edx,edi` and 0x00594EC6 `mov edx,edi`, one `push`, then the call.
- The callees read them: 0x004E6E9E and 0x00594C77 start with `mov ebx,edx / mov edi,ecx` and `mov esi,edx / mov ebx,ecx`. 0x004E6E9E is landed with `// Flags: /Gr`.
- The neighbour 0x0059382B is a `__fastcall` STL helper too (`test edx,edx ; mov esi,ecx`, `ret 8`).
- Neither object defines anything but its leaf, so no other copy changes through the flag.

**Header.** engine/CDrawMiniMap.h: add-only opt-in `FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_SETREGION`, off by default: declares SetRegion (0x0064DFDE, landed, both PDBs). Only 0x004378B0 defines it.

**Home changes, strong -> pick-any (rule 3).** Template instances. Homes: 0x004512B6, 0x00451A9C, 0x00453554, 0x004DB8B3, 0x004DBAFC, 0x004DD1F2, 0x004DD405, 0x004DF84E, 0x004DF956, 0x004E77B6, 0x00594DE2 (11).

**Copies.** The kit's objects gain no copy of a landed home. No PK_DEBT line. Step 6b compares 20 landed copies outside the kit: 10 are IDENTICAL to their homes; 10 differ. Those are pre-existing and unchanged, and no code calls them (`DIFFCOPY_OK.txt`).

**Left out.** 0x00A0B980 (slot 7 of the CSoundBankLH table): its source models the class as `T`, and engine/CSoundBankLH.h declares no slot methods yet. 0x00C73EA0 and 0x00C88890 (~CTestToneAudioStream, ~CNullAudioStream): they wait for a decision on class tables without type descriptors. 0x00C6AC50, 0x00C71CF0, 0x00C71710, 0x00C71CD0 (CSalOpenALReverb: five slots of its table are landed under other names) and 0x00C77650 (goes with 0x00C77440).

**EXPECTED_MOVES (15).**
- split_fixable to agree_pdb: 0x004378B0, 0x0064DFDE.
- split_unknown to agree_descriptive: 0x004512B6, 0x00451A9C, 0x004DB8B3, 0x004DBAFC, 0x004DD1F2, 0x004DD405.
- split_fixable to agree_descriptive: 0x004DF956.
- split_unknown to agree_std: 0x004E6E9E, 0x00594C77.
- standin to agree_pdb: 0x00543AC0, 0x00543AD0, 0x0055A330, 0x0055A360.
Nothing gets worse.

**Tests.** The landed tests are unchanged; none links its row.

## Landing

- Queue subject: land: B_OWN_2, sixteen rows leave shared stand-in names (map constructors, partial_sort, interface components)
- Body: 16 rows, one add-only opt-in in engine/CDrawMiniMap.h, `/Gr` for 0x004E77B6 and 0x00594DE2. No order with other kits.
