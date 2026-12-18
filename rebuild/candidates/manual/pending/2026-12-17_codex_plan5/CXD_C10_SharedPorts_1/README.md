# CXD_C10_SharedPorts_1

Base: e34ffcc726c3788ffdb16920b4ffbdbcaa0929b8

These PLAN6 decisions cover shared class and binder ports. They passed the pending decision check. The tracker still showed a split for each address, including the constructor at 00925780 whose own name is already correct modulo the anonymous namespace hash. These changes need the porting lanes for the affected header, template or caller models. There are no local edits to apply and no gate claim.

The map decisions come from PLAN5 MAP_LEADS through pipeline5 init. P1 has one source in the map. P2 has multiple sources. The last two columns identify exact spellings in the donor PDBs. The compiler supplies each anonymous namespace hash when building the retail model.

| Retail | Decorated name | Placement | Ego_r | FableWin |
| --- | --- | --- | --- | --- |
| 0044c6b0 | `?Get@CGameDefinitionManager@@SIAAV1@XZ` | Map P2 byt,ref,cdxr. Keep the static Get self and 00798570. Reconcile 00438570 and 007f1b70. | 00451f4f | 01913a60 |
| 004858b7 | `??$GetDef@VCPlayerGuiDef@@@CDefinitionManager@@QBE_NABVCCharString@@JPAV?$CDefPointer@$$CBVCPlayerGuiDef@@@@@Z` | Map P2 ref,fwe. Use the player GUI definition specialization with the long argument and pointer output. Update 0047d5a3. | one-PDB | 01ac024f |
| 004e1b08 | `?_Tidy@?$vector@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$allocator@U?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@@2@@std@@IAEXXZ` | Map P1 ref. Reconcile 004e3ee1 and 007891f8 with the shared vector of thing pointer and long pairs. | 004febd2 | 01bcbdc9 |
| 0065fefc | `?clear@?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAEXXZ` | Map P2 ref,fwe. Reconcile 00659085, 006590a0 and 00660656 with the counted security sweep list. | one-PDB | 0216cb6e |
| 00805890 | `??0CThingFilter_IsValidTargetForPlayerCreature@?A0x58ed6966@@QAE@ABVCThingPlayerCreature@@PBVCThing@@@Z` | Map P1 cf,cdxr. Caller 00804020 already has the anonymous type and the const reference plus const pointer form. | 00800c90 | 024d3720 |
| 0082fec0 | `?PeekPLoudestDetectableSound@CThingAICreature@@QBEPBVCThingGameObject@@XZ` | Map P1 ref,cdxr. The return-zero body alone does not settle its name. Apply the map decision together with 00911630 and 00933aa0. | 00536ca0 | 01d759a0 |
| 00838a30 | `?IsVulnerableToMelee@CThingGameObject@@QBE_NXZ` | Map P1 ref,prop. Coordinate with the boolean call at 008444a0. The mapped spelling uses a const receiver. | 008136b0 | 027effe0 |
| 008aee60 | `??$GetDef@VCCombatDialogueDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCCombatDialogueDef@@@@@Z` | Map P1 cf. Use the combat dialogue specialization with pointer output. Update 008af2b0. | one-PDB | 02a48c90 |
| 00925780 | `??0CCreatureAction_KrakenHighAttackLoop@?A0xe2035276@@QAE@AAVCThingCreatureBase@@AAVCThing@@J_N@Z` | Map P1 cf,cdxr. Keep the compiler hash in self and 00924930. Update the unqualified binder in 00924a90. | 00948ba0 | 02c5e3e0 |
| 009259b0 | `??0CCreatureAction_KrakenRoarOutOf@?A0xe2035276@@QAE@AAVCThingCreatureBase@@@Z` | The caller at 00924b90 binds the anonymous constructor with a reference. The action uses OUT_OF_ROAR. | one-PDB | 02c5f4d0 |
| 00a2b6f0 | `??1CMeshData@C3DMeshInfo@@UAE@XZ` | Map P1 ref. Use the nested C3DMeshInfo type with a virtual destructor. Update 00a2b6d0. | 00b66ec0 | 0313de00 |
| 00a663d0 | `?NewChunk@CMemoryAllocatorFixedSize@@IAEPAVCMemoryAreaChunk@1@XZ` | Map P1 cf,cdxr. The allocator method is protected and returns the nested chunk type. Caller 00a66450 uses a proxy. | 00c08370 | 033c2ad0 |
| 00b9d650 | `?UpdateStaticMeshAlpha@CEnginePrimitiveManagerStaticMeshesBase@@QAEXABVCEnginePrimitiveHandle@@J@Z` | Renderer 00b31ff0 forwards a handle and alpha to StaticMeshManager at +0x280. The target follows handle Data at +4 and stores the low byte at +0x27. See CEnginePrimitiveRenderer.h and CEnginePrimitiveHandle.h. | 00a54a00 | 02e9c180 |
| 00bbf1c0 | `??1CEnginePrimitiveManagerParticleSpriteTrailGroup@@UAE@XZ` | Map P1 ref. Update the destructor and the global proxy call at 00bbf1a0 together. | 00a74620 | 02eb23f0 |
| 00bfc410 | `??1CPatchTesselationEdgeStrip@@UAE@XZ` | Map P2 byt,ref. Keep self. Update the native view at 00be6090 and the wrapper at 00bfc860. | 00a4ac50 | 02e038d0 |
| 00f359f0 | `?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z` | Map P1 ref. The setter writes byte +0x28. Reconcile 00cb7b00, 00cb88b0 and 00cb8960 with the mapped pause flag. | 00fa9d50 | 03b7b200 |

## LEFT

The two font lookups need a paired placement review. The streaming bank member at +0x178 and static bank member at +0x120 agree with the caller, but each bank has a byte-identical pair of accessors. The landed GetFontInfo bindings at 00a5f090 and 00a635e0 feed const AcquireFont calls in 009e2c10 and 009e2ba0. The other two accessors feed non-const Unload. Neither of those can safely be assigned a const PeekFontInfo result by elimination.

Both CBasePin names collided with unwind addresses in the ledger. All four exclusions are recorded in LEFT.tsv.
