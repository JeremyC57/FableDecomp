TITLE='the creatures write their whole class tables, NROWS rows'
SUBJECT='land: the creatures write their whole class tables, NROWS rows'
BODY='The constructors and destructors of CThingCreatureBase, CThingAICreature, CThingPlayerCreature and CThingDeadCreature had local copies of the thing classes, so their objects wrote class tables of one slot where Fable.exe has 71 to 93. They stand on the shared headers now, and every slot has the name of the PDBs.'
PROBLEM='The class tables of `CThingCreatureBase` (0x0125AC0C, 90 slots), `CThingAICreature` (0x0127293C, 93), `CThingPlayerCreature` (0x012457FC, 93) and `CThingDeadCreature` (0x01272B04, 71) had one slot in the objects of these rows. Four deleting destructors and six functions in the tables had made-up names or the wrong access.'
ITEMS=['**Fifteen rows change from local classes to the shared headers (not a plain rename).** The constructors 0x00666090, 0x00831F80, 0x0052AB20 and 0x00835C20, the destructors 0x006661B0, 0x008320C0, 0x006AA230 and 0x00835B10, the six functions named below and 0x00830360 `CThingAICreature::ConstructFromParams` had their own copies of the thing, pointer, list, map and definition classes. They use engine/CThing.h, engine/CThingCreatureBase.h and the header of the class now.',
'**The members have their types.** Both PDBs give the types of the members that were opaque bytes in the headers: the two lists of debug graphics and the body reorienter of `CThingCreatureBase`, and `RelationshipsInit` to `MaxFlyingSpeed` of `CThingAICreature`. The offsets are the ones that the constructors and destructors read in Fable.exe.',
'**The constructors and destructors are written functions in both PDBs**, public, and are declared. `CThingCreatureBase` takes an `unsigned long`; its row and the calls in 0x00831F80 and 0x0052AB20 had `long`.',
'**Six functions of the tables take the names of the PDBs.** All six stand at the slot of the name in Fable.exe, and FableWin.exe has the same steps.\n\n| Row | Slot | Name at HEAD | Name now |\n|---|---|---|---|\n| 0x00661FC0 | 67 | `IsIndestructible`, not virtual | `CThingCreatureBase::IsIndestructible() const`, virtual |\n| 0x00663E90 | 68 | `CThingPlayerCreature::vfunc_68` | `CThingCreatureBase::ForceAnim(long, bool)` |\n| 0x006635D0 | 69 | `CThingPlayerCreature::vfunc_69` | `CThingCreatureBase::ForceAnim(const CCharString&, bool)` |\n| 0x008337B0 | 14 | `CThingAICreature::vfunc_14` | `CThingAICreature::OnSetInLimbo(bool)`, protected |\n| 0x0082FE00 | 42 | `CThingCreature::EndCutFade` | `CThingAICreature::OnNonKillingLevelUnload()` |\n| 0x006A9D10 | 34 | `CThingPlayerCreature::vfunc_34` | `CThingPlayerCreature::DrawGetThingDisplayInformation(CThingDrawInformation*) const` |\n\nNo landed row outside the kit defines or calls one of the old names.',
'**The deleting destructors** 0x0066A6F0, 0x008359C0, 0x0052ABF0 and 0x00836680 (slot 0) are thin rows of the destructors now.',
'**0x00830360** writes the table of `CIntelligentPointer<CThingBuilding>` (0x01244344), which has one slot. The local pointer class had two.',
'**Shared headers.** engine/CThingCreatureBase.h is also changed by C_AISTATE_6 and C_ACTION_12; this kit is built on their texts.']
OPEN='0x0094D020 `CAIStateGroup_GameMaster::Update` still holds the table 0x01244344 with two slots, as at HEAD. It needs the headers of the AI state groups.'
WHAT={'FABLE_RETAIL_CCOMBATMANAGER_DEREGISTERDESTROYEDCOMBATANT':'the declaration of `DeregisterDestroyedCombatant` 0x006ED9E0',
'FABLE_RETAIL_CTHINGAICREATURE_CONSTRUCT':'the declaration of `ConstructFromParams` 0x00830360',
'FABLE_RETAIL_CTHINGAICREATURE_OVERRIDES':'the virtual functions of `CThingAICreature` with their slots, the destructor among them',
'FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS':'the members at +0x160 to +0x1C7 with the types of the PDBs, same offsets and size',
'FABLE_RETAIL_CTHINGCREATUREBASE_CTOR':'the declaration of the constructor 0x00666090',
'FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES':'the virtual functions of `CThingCreatureBase` with their slots, the destructor among them',
'FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS':'the two lists of debug graphics and `BodyReorienter` with the types of the PDBs, same offsets and size',
'FABLE_RETAIL_CTHINGDEADCREATURE_BODYREORIENTER':'`BodyReorienter` with the type of the PDBs, same offset and size',
'FABLE_RETAIL_CTHINGDEADCREATURE_CTOR_DECL':'the declaration of the constructor 0x00835C20',
'FABLE_RETAIL_CTHINGDEADCREATURE_OVERRIDES':'the virtual functions of `CThingDeadCreature` with their slots, the destructor among them',
'FABLE_RETAIL_CTHINGPLAYERCREATURE_OVERRIDES':'the virtual functions of `CThingPlayerCreature` with their slots, the destructor among them'}
TESTS='No test changes. The test of every row was run with the new text and passes.'
COMMENTS='The rows that change have new head comments; notes on the local class copies are gone.'
