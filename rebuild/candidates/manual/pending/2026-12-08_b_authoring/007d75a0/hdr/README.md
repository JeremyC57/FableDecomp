# 007d75a0 overlay
- engine/CTCTavernGameCardPairs.h: park50 patch (base sha 83b196d9..., unchanged at HEAD today), additive:
  - FABLE_RETAIL_TAVERN_PAIRS_RANDOM_PASS29: declares virtual GetRandomCard(long&, long&, long, long). Evidence: Ego_r / FableWin
    ?GetRandomCard@CTCTavernGameCardPairs@@UAEXAAJ0JJ@Z (public virtual); park50 PHYSICAL_SLOTS: 85/85 vtable slots agree.
  - FABLE_RETAIL_TAVERN_PAIRS_TEST_CONSTRUCTION (test only): ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z (Ego_r, FableWin).
- engine/CCardDef.h: NOT overlaid (stock header, implicit ctor). The park50 PASS29 size-pragma/user-ctor opt-in is not used.
pin_asserts: 0 pinned.
