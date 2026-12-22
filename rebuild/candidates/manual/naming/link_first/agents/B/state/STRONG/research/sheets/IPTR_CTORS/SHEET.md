# IPTR_CTORS: the constructors that share the names of CBaseIntelligentPointer() and of the copy constructor of CIntelligentPointer<const CThing>

## Names
- 00654d58 ??0?$CIntelligentPointer@$$CBVCThing@@@@QAE@ABV0@@Z (right at HEAD). It keeps its name: no edit. FableWin 0x01DA42F0; its callers copy from const references (list node 00655c13, 00911300, 0095e0b0, 00960120).
- 00a01b10 ??0CBaseIntelligentPointer@@QAE@XZ (right at HEAD). It keeps its name: no edit. Both PDBs. It is settled as soon as 00c35170 has moved.
- 007c2930 ??$?0VCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThing@@@@@Z. Five landed callers (0x009552C0, 0x00955C90, 0x009663A0, 0x00983770, 0x00986830) bind it so.
- 0090dea0 ??$?0VCThingAICreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingAICreature@@@@@Z. It stands after CAIStateGroup_MinionGossip::Update, beside GetPOriginator<CThingAICreature> (0x0090DF30); landed CAIStateGroup_BanditGossip::Update 0x0090E5D0 expands the same instance.
- 00910bb0 ??$?0$$CBVCThingCreatureBase@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@@Z. It stands before IS_THING_DEAD<CIntelligentPointer<const CThingCreatureBase> > (0x00910BE0); FableWin has the same two side by side (0x02899CB0 / 0x02899C60).
- 00911600 ??$?0$$CBVCThingGameObject@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@$$CBVCThingGameObject@@@@@Z. It stands beside CAIStateGroup_Guard::Update (0x00911630), as in FableWin (0x02B82F00 after 0x02B82DD0).
- 00926660 ??$?0$$CBVCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV0@@Z. It stands among the sort helpers of CIntelligentPointer<const CThing> (0x009265C0, 0x00926690), whose copies read non-const elements: for those the template wins over the copy constructor.
- 00930d20 ??$?0VCThingPlayerCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z. Landed 0x00932B50 and 0x009334F0 bind it so; every caller passes a CIntelligentPointer<CThingPlayerCreature>.
- 00935500 ??$?0$$CBVCThingPlayerCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@$$CBVCThingPlayerCreature@@@@@Z. It stands beside CAIStateGroup_MinionFaceHero (0x00935530), as in FableWin (0x02B6BFE0 after 0x02B6BE50).
- 00935a40 ??$?0VCThingObject@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingObject@@@@@Z. It stands beside CAIStateGroup_MinionPutOutFires (0x00935A80), as in FableWin (0x02B6CC00).
- 00936860 ??$?0VCThingDeadCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingDeadCreature@@@@@Z. It stands with the CThingDeadCreature helpers of CAIStateGroup_MinionWatchFires (0x00936750, 0x00936770, 0x00936910), as in FableWin (0x02B6F690).
- 00c35170 ??0CSingleItemTable@@QAE@XZ. Descriptive: the class name three landed slots of table 012b504c already carry.
- 00c1f540 ??1CSingleItemTable@@UAE@XZ. Descriptive: the same class. It leaves the shared stand-in ??1T@@QAE@XZ to 00c1edb0 (A).
- 00c1f720 ??0CKeyedItem@@QAE@J@Z. Descriptive: bound under this name by landed 00c1ee60.

## Rows to edit (18; symbols and opt-ins: rows.tsv)
- 007c2930 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/007c2930.cpp): the text of landed 0091f990 with CThing as the source type (name only, same body).
- 0090dea0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/0090dea0.cpp): the text of landed 0091f990 with CThingAICreature as the source type (name only, same body).
- 00910bb0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00910bb0.cpp): the text of landed 0091f990 with const CThingCreatureBase as the source type (name only, same body).
- 00911600 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00911600.cpp): the text of landed 0091f990 with const CThingGameObject as the source type (name only, same body).
- 00926660 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00926660.cpp): the text of landed 0091f990 with const CThing as the source type (name only, same body).
- 00930d20 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00930d20.cpp): the text of landed 0091f990 with CThingPlayerCreature as the source type (name only, same body).
- 00935500 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00935500.cpp): the text of landed 0091f990 with const CThingPlayerCreature as the source type (name only, same body).
- 00935a40 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00935a40.cpp): the text of landed 0091f990 with CThingObject as the source type (name only, same body).
- 00936860 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00936860.cpp): the text of landed 0091f990 with CThingDeadCreature as the source type (name only, same body).
- 00c35170 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c35170.cpp): move it off the name of 00a01b10: the constructor of the one-entry item table, class from the new shared header.
- 00c1f540 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c1f540.cpp): the destructor of the same class (its only caller is the deleting destructor 00c35190, slot 11 of 012b504c). The header makes 00c35170 name it. Same bytes: the base vtable store is what is left.
- 00c1f640 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c1f640.cpp): member type from the shared header instead of the local stand-in.
- 00c1f720 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c1f720.cpp): member type from the shared header; own name as landed 00c1ee60 binds it (CKeyedItem, the class of 00c1f7b0 / 00c1f7c0 / 00c1f7d0).
- 00c20230 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c20230.cpp): member type from the shared header instead of the local stand-in.
- 00c350f0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c350f0.cpp): class from the shared header (self unchanged).
- 00c35120 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c35120.cpp): class from the shared header (self unchanged).
- 00c35160 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/00c35160.cpp): class from the shared header (self unchanged).
- 0092fab0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/IPTR_CTORS/src/0092fab0.cpp): one macro word: ..._CONVERT -> ..._CONVERT_MUTABLE_OUTOFLINE (declaration with a non-const source; p_player is a non-const local). Optional: leave it at HEAD if it does not grade.

## Settled: do not decide again
- Order: header, 00c35170, the other libpk rows, then the nine converting constructors (their text is one form, landed as 0091f990), 0092fab0 last.
- The ten bodies of 37 bytes are ten different symbols (retail keeps one copy per symbol), and the PDBs give exactly ten names besides 0091f990. Seven of the ten have a second proof (binder or FableWin neighbour). 0090dea0 (CThingAICreature) is the least direct: it is the name that is left, and landed 0090e5d0 (BanditGossip::Update) expands that instance.
- Seven of them (0090dea0 00910bb0 00911600 00926660 00935500 00935a40 00936860) have no direct caller in retail: only the name matters.
- libpk/CItem.h keeps its shorter class CItemTable (slots by number). Do not include it together with the new header. The new class shows all twelve slots, so the emitted table 012b504c gets retail's names for slots 3, 4, 8, 9, 10; the others (A holds those rows) are bound by position.
- Fallbacks: 00c35170: if the base vtable store stays, write the class without a base in the new header (declare Validate and Find in it). 00c1f540: if the derived store stays too, keep the HEAD body and only rename the class. 00c1f720: the HEAD text with the names changed is the same source.
- Unwind funclet 01212700 carries the self of 00c1f720 and follows it.

## Read or inferred
- Read: all sources, every direct retail call of the ten bodies and of 00c35170 / 00c1f540, table 012b504c in the exe, both PDB name lists with their order.
- Inferred: 0090dea0 by exclusion; that VC7.1 drops the base vtable store in 00c35170 as it does in landed 00c1f640.

STATUS: READY TO TRY (compile the drafts)
