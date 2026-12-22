# NE2_DTOR_1: 27 deleting destructors take the names of their classes

27 rows, 49 tracker moves (27 selves, 22 called destructors). Research: NR2, 2026-12-21, reviewed by main.

**Problem.** All 27 rows shared stand-ins (`?VecDel@T@@QAEPAXI@Z`, `CLandscapeBackgroundPatch_...`), and each called its destructor under a name of its
own (`?Dtor_<addr>@T@@`, `AutoTinyScalarDestructor_<addr>`). Neither spelling links.

**Names.** 25 are in FableWin.pdb, some also in Ego_r.pdb (one PDB set is enough). 0x004C4870 and 0x009C6EE0 are in no PDB set: they are the deleting
destructors of the class whose landed destructor they call (DESCRIPTIVE.tsv, basis one-source:callee-destructor).

**Edit.** Each row uses the class from its shared header (no header changes) and a small helper in an anonymous namespace that destroys one object, so that
VC7.1 emits the non-virtual scalar deleting destructor as a pick-any COMDAT. This is the landed form of 0x005C1390 and 0x004DA6A9. The helper is
scaffolding and never called. The bytes of every leaf stay equal to retail, and the called destructor is now bound by its landed name.

| address | name | destroys through |
|---|---|---|
| 0x004ACA70 | `??_GCOpinionReactionManager@@QAEPAXI@Z` | 0x004AC800 |
| 0x004BA740 | `??_GCActiveQuest@CQuestManager@@QAEPAXI@Z` | 0x004B9B90 |
| 0x004C4870 | `??_GCPrimitive@NGraphicAppearance@@QAEPAXI@Z` | 0x004C4160 |
| 0x004D1FC0 | `??_GCSubtitledMessage@@QAEPAXI@Z` | 0x004D1DB0 |
| 0x004DFD8A | `??_GCFlash@NCreatureHitNotification@@QAEPAXI@Z` | 0x004DB5BB |
| 0x00512030 | `??_GCLevelFiles@CObject@CLevelLoader@@QAEPAXI@Z` | 0x0050F980 |
| 0x0053E860 | `??_G?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAEPAXI@Z` | 0x0042AB1C |
| 0x00565530 | `??_GLHHttp2@LHNetworkLib@@QAEPAXI@Z` | 0x008410D0 |
| 0x005C18EF | `??_G?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEPAXI@Z` | 0x00414EA0 |
| 0x005F8D31 | `??_G?$pair@JV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@QAEPAXI@Z` | 0x005F8736 |
| 0x00656ECC | `??_GCQuestInfoElementTick@CDrawQuestInfo@NPlayerGui@@QAEPAXI@Z` | 0x006568BB |
| 0x006685F0 | `??_GCCreatureInteraction@@QAEPAXI@Z` | 0x008631A0 |
| 0x00668850 | `??_GCThingBodyReorienter@@QAEPAXI@Z` | 0x00863790 |
| 0x00675BC0 | `??_GCRandomAppearanceMorph@@QAEPAXI@Z` | 0x00675B10 |
| 0x006B6E70 | `??_GCEnvironmentThemePriorityStack@NEnvironmentInternal@@QAEPAXI@Z` | 0x006B6AF0 |
| 0x006BA760 | `??_GCFaction@@QAEPAXI@Z` | 0x006BA6D0 |
| 0x0076FDE0 | `??_G?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@QAEPAXI@Z` | 0x004DB5BB |
| 0x007F3DC0 | `??_GCLightningBranch@CTCLightningNode@@QAEPAXI@Z` | 0x007F2360 |
| 0x009C1810 | `??_GCVsyncCallbackTimer@@QAEPAXI@Z` | 0x009F7330 |
| 0x009C65C0 | `??_GCBufferChunk@CFileInstaller@@QAEPAXI@Z` | 0x009C6020 |
| 0x009C6EE0 | `??_GCActiveFile@CFileInstaller@@QAEPAXI@Z` | 0x009C6DE0 |
| 0x00A81030 | `??_G?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@QAEPAXI@Z` | 0x005127A0 |
| 0x00A82360 | `??_GCNavConnectorNode@@QAEPAXI@Z` | 0x00A780B0 |
| 0x00AB3620 | `??_GCBoneInfo@C3DAnimationBuilder@@QAEPAXI@Z` | 0x00AB34C0 |
| 0x00AD5C30 | `??_GCUniqueVertex@QuadricOptimiserInternals@@QAEPAXI@Z` | 0x00AD4A70 |
| 0x00AD79E0 | `??_GCOptimisedSubMesh@QuadricOptimiserInternals@@QAEPAXI@Z` | 0x00AD7260 |
| 0x00AECC10 | `??_GCParticleEmitterDatabase@NParticleEngine@@QAEPAXI@Z` | 0x00AECB80 |

0x004DFD8A and 0x0076FDE0 call the same destructor (~list<CWeaponTrailEntry> 0x004DB5BB). Both names are in the PDB, in two objects (tc_register.obj and
tc_weapon_trail.obj); each row lies in the run of its own object.

The catalog, manifest and oracle names of 25 rows (`_global`, or the class without its outer scope) follow the new names.

Left out: 0x00A857B0 (~CNavigationLayer). With the opt-ins its class needs, the shared header gives the destructor an inline body, and the copy VC7.1
then emits in this row differs from retail 0x00A851E0. The header needs an out-of-line declaration first.

0x00428D39 (`??_GCAction@NUISystem@@`) and 0x005938D5 (`??_G?$pair<long, CDefPointer<CContextSensitiveItemDef const>>`): the landed units 0x005CD074 and 0x00591B7F emit and call
their own copy of the function, and that copy differs from retail. Their copies have to match first.

## Landing
- Queue subject: `land: 27 deleting destructors take their class names and call the destructor by its landed name, 27 rows, 49 tracker moves (NE kit NE2_DTOR_1)`
- Body: `The rows shared the stand-ins VecDel@T and CLandscapeBackgroundPatch; 25 names are in FableWin.pdb, two follow from the destructor they call and are listed as descriptive.`
