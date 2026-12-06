# BEH3 b1: 18 CAIStateGroup_OpinionReactionRoot handlers (2026-12-06, Account A)

Agent BEH3 (tier 1b in the behaviour header set) b1: 18 rows, RELOCATION_MATCH strict headers + strict leaf, tests passing:
OfferGiftFriendly / OfferGiftWorship updates, nine distance checks (BackAway, Boo, CheerLarge, FollowClose, FollowFar, Point,
RespectfulGreet, ShoutAwe, ThumbsDown), CommentAboutHero / CommentAtHero / CommentToSelf updates, WifeNotWhileJustMarried /
WifeJustMarriedIsRunnable, WifeJustMarried / WifeGiftWanted updates. Names in Ego_r + FableWin.
- Header: engine/CAIStateGroup_OpinionReactionRoot.h, new add-only nested opt-in `_REACTIONHANDLERS` (47 private bool declarations);
  unchanged since the agent's base; 41 includers PASS (MATCH 1, RELOCATION_MATCH 40).
- Object check: leaves in Ego_r + FableWin; every external a PDB spelling already bound (plus `_puts` / `_abort` / `__fltused` from the
  STLport bitset pick-any copies of the shared GetTC expansion); no new bound address, no address gains a second spelling.
- FollowFar's float 0x41066667 only comes out as `7.0f * 1.2f`, so both Follow rows spell `<distance> * 1.2f` (FollowClose alone does
  not prove that spelling).

## Coordinator rulings on BEH3's questions
1. **b2 (17 animation updates, graded RELOCATION_MATCH, held):** they reference 0x0097DCB0 by its PDB spelling (`IAE...V?$CIntelligentPointer
   @$$CBVCThing@@@@_N@Z`); the landed self defines a stand-in (`QAE...UCIntelligentPointerConstThing`). They land after the respell run
   (queued as land1011bb), with the 8 larger updates that call it.
2. **b3 (4 nested entity-script Allocs, graded, held):** FableWin marks every nested entity-script Alloc inline (581 of 581,
   `NESTED_ALLOC_FORM.md`), so they take the in-class form, as WaitForBoasts and the level-script Allocs did; redo.
3. Using engine/CV_BodyGuardScript.h unchanged is fine: the header sets govern edits, not includes.
- Header request: engine/CTCWife.h declarations for WantsNiceGift 0x006CEEF0 / GetAppearanceChangedNoticed 0x006CED50 (blocks
  0x00986140, 0x00985E90): BEH's set, next behaviour agent. Name fix 0x00D72160 CHTG_Audience ctor queued (`PRIORITY beh3`).
