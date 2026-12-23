# B_LAST_1: the last open names of the original lists that account B can close alone

Account B link-first kit (B4; researched by SR28 and SR24). Built with `respell_batch.py prep / build` of FullDecomp (hand row edits; `logs/B_LAST_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__. It needs no other open kit. One new shared header; no existing header changes.

## 1. What changes

**Names closed: 10, 8 of them on the original lists** (0x0090BA20, 0x00A819B0, 0x00B6B700, 0x00B6BAB0, 0x00BD9200, 0x00C3D0D0, 0x00C466B0, 0x00C5C130). The two others are 0x009BA790 and 0x00C466C0.

**Rows (18).**

| Rows | Change | Basis |
|---|---|---|
| 0x00A787D0 | calls `insert_unique` 0x00A819B0 under its real name; the class comes from engine/CNavNavigableLeafNode.h | both PDBs for the row; the STLport instance as the landed 0x00A789F0 calls it |
| 0x00C46C40 0x00C46C60 0x00C46C80 0x00C46CA0 | the key of the comparator group is SRegionLookupKey, as its operators 0x00C466B0 and 0x00C466C0 have it. The two key comparators get the key type in their own names | descriptive (libpk has no PDB and no RTTI) |
| 0x00C5C130 | `sal_levelToGain`, a thin row of 0x00C5CA60 now: a file static has no home outside its file | one source, GameCODA SDK 2.10 (SalSw2DVoice.obj); descriptive line |
| 0x00C449A0 | calls `CCoda2DSource::~CCoda2DSource()` 0x00C3D0D0. Its own name stays | the landed destructor |
| 0x00B88ED0 | calls `CDisplayManager::CopyBackBufferToTexture` 0x009BF5E0 with its real return type, CTexture& | both PDBs |
| 0x00BD91C0 0x00BD9200 | constructor and destructor of `CEngineInternalPrimitiveAnimatedMesh::CCache`, the class around one map | one PDB (FableWin). Both are compiler-generated, see below |
| 0x0090BA50 0x0090BA20 | deleting destructor and destructor of `LHNetworkLib::DatagrammPacket`; 0x0090BA20 is a thin row of 0x0090BA50 | one PDB (FableWin), placed by object and layout, see below |
| 0x0090F110 | calls `CBaseIntelligentPointer::GetPItem` 0x00A01B50 with its real return type | both PDBs. The name closes only with 0x00699090 as well |
| 0x006D41F0 | takes CCharString, CStringParser and the persist traits from the shared headers; its five calls have their real names | both PDBs |
| 0x00A3F470 | calls `CCharString::~CCharString()` 0x0099EAE0. Its own name stays (no PDB has this pair instance) | both PDBs |
| 0x00B6B700 0x00B6BAB0 | `std::__uninitialized_fill_n` and `std::__uninitialized_copy` for CVertexShader, explicit instances of the shared STLport templates | the names that the landed callers 0x00B6C120 and 0x00B6C5D0 bind |
| 0x00B5A0D0 | the class takes its missing virtual functions in slot order, so that the row stores the class tables with retail's three slots | the slot 1 name GetDebugName (0x00987CF0), landed with C_COMP_1 |

**The compiler-generated pair 0x00BD91C0 and 0x00BD9200** (owner rule of 2026-12-19, all four conditions):

| Condition | 0x00BD91C0 `CCache()` | 0x00BD9200 `~CCache()` |
|---|---|---|
| PDB flag | method attributes 0x103 (compiler-generated) in the class records of Ego_r.pdb and FableWin.pdb | the same |
| Retail bytes | the class has one member, a map; the body is that map's: a new header node | `_M_erase` of the map, then the header node goes to the free list |
| Match | relocation match, 54 bytes | relocation match |
| Name | FableWin.pdb has `??0CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ` | FableWin.pdb has `??1CCache@CEngineInternalPrimitiveAnimatedMesh@@QAE@XZ` |

The map has a pair of its own (0x00BD9080 and 0x00BD90C0), so the second pair belongs to the class around it. ~CEngineInternalPrimitiveAnimatedMesh 0x00BD9250 expands the same destructor on +0xD4.

**The two placed names, 0x0090BA50 and 0x0090BA20** (placement_guesses.tsv, two lines). FableWin.pdb lists both once in LServerSocket.obj, without a retail address. The two bodies stand directly after the landed functions of that object and free a string at +0x0C and a vector at +0x00; that is the layout of DatagrammPacket in Ego_r.pdb. ~DatagrammPacket() is written in the source, not generated (both PDBs have the method attributes 0x3), and stays a strong function. Fable.exe has the 36 bytes twice more (0x006B5B00 and 0x007F3DE0); only the order of the objects separates them, therefore a placement line. Nothing in Fable.exe refers to either body.

placement_guesses.tsv has no kit table, so the file is staged whole in FILES.tsv: two lines appended, nothing else changed.

**Three functions change from strong to pick-any.** HOME_CHANGE.tsv has no lines: it states only named rows that are neither template instances nor deleting destructors, and these are not in its list.

| Row | Why |
|---|---|
| 0x00BD91C0 0x00BD9200 | compiler-generated constructor and destructor |
| 0x00B6BAB0 | an instance of a function template. The copies in 0x00B6C120 and 0x00B6C5D0 are equal |

**The new header engine/CCharString_TextEqualsExpanded.h** serves 0x006D41F0 alone. Retail expands `CBasicString<char>::operator==(const char*)` 0x004115A0 at the first of three compares and calls it at the other two; the operator of fable_string.h is either expanded or called at all of them. The header spells the expanded form for one compare. It has no asm and changes no layout.

**Model in a row file.** `local_models.py` counts one new name: DatagrammPacket in 0x0090BA50. No shared header has it; three landed rows of the object model it in their files too.

## 2. Copies, tests, checks

**Copies.** The kit's objects hold no copy that differs from its home. New copies with a home outside the kit: `??_GCShaderBase` 0x00987D10 (31 bytes, in 0x00B5A0D0 0x00B6B700 0x00B6BAB0) and `??_GCVertexShader` 0x009C1AE0 (55 bytes, in 0x00B6B700); all are equal byte for byte to the homes.

**As at HEAD, not changed here.** 0x00B5A1D0 holds a pick-any copy of 0x00B5A0D0, whose definition is strong. The plan K3_10 changes 0x00B5A1D0.

**Models that stay in a row.** Every class model that `local_models.py` finds in the staged row sources. New against HEAD: DatagrammPacket in 0x0090BA50. All others are at HEAD.

| Models | Rows |
|---|---|
| DatagrammPacket | 0x0090BA50 |
| CAIBrain, CAIStateGroupBase, CAIStateGroup_MinionReactToAlert, CFilter_Bind2, CFilter_Bind3, CMessageEvent, CMessageEventFilter_CanBeSeenOrHeard, CMessageEventFilter_HasExtraData, CMessageEventFilter_IsOfType, CMessageEventFilter_IsOriginatedByThing, CMessageEventManager, CTCEnemy, CThingUpcast, CWorld | 0x0090F110 |
| Pair | 0x00A3F470 |
| C2DBoxI, CEngineColourFilterSettings, CEngineComponent, CEngineScreenEffectColourFilter, CPixelShader, CPixelShaderData, CRGBFloatColour, CRenderTarget, CShaderBase, CSurface, CTVertexColTex1, CVertexShader, CVertexShaderData | 0x00B5A0D0 |
| CEngineComponentRenderParams | 0x00B88ED0 |
| CLandscapeBackgroundPatch | 0x00C449A0 |
| CUnprovenItem_00c46c40, CUnprovenKeyedList_00c46c40 | 0x00C46C40 0x00C46C60 0x00C46C80 0x00C46CA0 |

**Tests.** The landed tests of all 18 rows pass; none changes. `logs/kit_tests.log`.

**Class tables.** Three rows write class tables. The check of gate step 6 (`vtgate2.py`, `vtbetter.py`) passed for each before the build.

**Call targets.** Every call and data reference of the 18 functions was compared with retail before the build: 65 references, no wrong target.

**Proof that the leaves are unchanged.** `logs/leafeq.txt`.

**Moves.** EXPECTED_MOVES.tsv.

## Landing

- Queue subject: land: B_LAST_1, the last single rows of the original lists take their real names
- Body: 18 rows. 10 names have one spelling now, 8 of them on the original lists: among them the cache class of the animated mesh, the datagram packet of the network library and the two vertex shader ranges. One new shared header; two placement guesses.
- rebuild/oracles/placement_guesses.tsv is staged whole. If the file moved since the build, do not take the staged copy: append these two lines (tab-separated) to the newer file.

```
0090ba50	??_GDatagrammPacket@LHNetworkLib@@QAEPAXI@Z	module-order	B_LAST_1: FableWin.pdb LServerSocket.obj lists the name once, unplaced; layout vector<char> + LAddress (Ego_r.pdb); stands after the landed functions 0x0090aec0, 0x0090af80, 0x0090b160 and 0x0090b7d0 of that object; no other class of the object has the layout
0090ba20	??1DatagrammPacket@LHNetworkLib@@QAE@XZ	module-order	B_LAST_1: FableWin.pdb LServerSocket.obj lists the name once, unplaced; stands beside the deleting destructor 0x0090ba50, which expands the same body; identical copies 006b5b00 (~CIDrawEnvironmentTextureSet) and 007f3de0; object order separates them
```
