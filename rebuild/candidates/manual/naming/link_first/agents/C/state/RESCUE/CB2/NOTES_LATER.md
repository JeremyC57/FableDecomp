- main 25.12.: engine/CTCShapeManager.h gets one opt-in more with C_CTCTAB_6 (FABLE_RETAIL_CTCSHAPEMANAGER_ISACTIVATED); build C_SHAPES_1 again on top of the landed header.
- main 25.12.: A: do not write in C_ACTION_2's README that the two constructors of BanditKingUnstuck stand apart; 0x008C95B0 stays strong unless an expansion of it is found (then ask).
- main 25.12.: lcheck of landed C_ACTION_1: 819 used copies equal, 4 used and different, all as before the kit: 006df7c0 (??_GCBaseIntelligentPointer home 00a01c50; ??0CCreatureAction_ShowTrophy copy ctor home 006dfb90) and 009236c0 (??_G of the pointer, home 0065d7ba, twice). C_IPTR_1 cures both rows; check these four with it.

C_SHAPES_1: leave out 0x007560C0, 0x007563E0 and 0x00756D00 when you build it again; they land with C_LISTBASE_1 (CB1). Main, 2026-12-25.

- main 25.12. 17:05: lcheck of landed C_ACTION_6: 1,116 used copies equal, 4 used and different, all as before the kit (stagecheck NEW 0): deleting destructors ??_G of CIntelligentPointer, 30 bytes, first difference at +0x0e (the destructor call): 00718650 <CThingObject> home 0065d7ba; 0090e5d0 <CThingAICreature> home 004d6931; 0093f3c0 <const CThingTrackNode> home 0065e117 and <CVillageTaskPatrol> home 008fea79. In no kit yet: take them into C_IPTR_2 (or C_IPTR_1/_3 if a row there has the same cure).
table 0x0128FFD4 (0091eb60 0095e260 00979d80; CB4's group OTHER): slots IsSatisfied 0x00982890 + dtor 0x0091E920; 0095e260 is in my C_IPTR_1: cure after it lands, one shared header (tell main)
