# Agent T1B2 notes (tier-1b rows, brief 2026-12-06_alloc_factories/BRIEF_T1B2.md)

## Count
Graded: 6 matched + 5 held = 11. Stopped early (context), well short of 25.

## Batches
- b1: 4 matched (strict vland RELOCATION_MATCH, test PASS, 0 RELOC_IDENTITY):
  0x00EA85E0 CV_MazeResearchScript::UnLimboSword, 0x00DDB2F0 CQ_PrisonRaceScript::WatchForHeroWinOrLose,
  0x0062AE50 CWorld::EAControlledCreatureZTarget, 0x0062BB70 CWorld::EAControlledCreatureUnsheatheRangedWeapon.
  Held 4: 0x0052AD00, 0x00D720E0, 0x0062D190, 0x0062B8E0 (HELD.tsv).
- b1r: 2 matched CONDITIONAL on HEADER_REQUESTS.tsv (CHeroTitleDef.h opt-in, DEF lane owns it):
  0x009856C0 HeroTitleAtHeroIsRunnable, 0x00985890 HeroTitleToSelfIsRunnable. Graded with HEADERS + REQ_HEADERS overlay.

## Header opt-ins (add-only; hdrcheck2 =same for every existing macro)
- NEW engine/CV_MazeResearchScript.h (guard FABLE_RETAIL_NSCRIPT; sizeof 0x64 from Alloc 0x00EA8690).
- engine/CTCHero.h: FABLE_RETAIL_CTCHERO_GETTITLE (enum EHeroTitle fwd, GetTitle(), Title +0x10, HeroTitleObjectDef +0x14), nested in GREETING_PASS23.
- Requested (not mine): engine/CHeroTitleDef.h FABLE_RETAIL_CHEROTITLEDEF_COMMENTTAGS (HeroTitleCommentAtHeroTag +0x34, HeroTitleCommentToSelfTag +0x38). Text in batches/b1r/HEADERS.

## reloc_bindings
None added / deleted / respelt. Unbound relsyms were landed self symbols (PlaceHeroBackInCells 0x00DDB450, ActivateZTarget ctor 0x00842460) or a float literal (__real@40400000).

## Recipes learned
- Script WAIT_UNTIL: `while(!c){Game->NewScriptFrame(); if(IsActiveThreadTerminating())return;} if(IsActiveThreadTerminating())return;`; setne-kept bool across a string dtor -> `while(!(!x))`.
- Split `CPlayer& p=*GetPlayer(..); if(p.HasMode(..))`; keep a local for a PeekPControlledCreature result retail reuses.
- Unchecked PeekTC (miss arm reads the out pointer sharing the key slot) = PeekTC with ignored result.
- Block order: write the `==` arm first when retail's jne goes to the shared tail.
- COpinionReactionManager.h needs EOpinion.h / EOpinionAttitudeType.h / CTCOpinionSource.h after CThing.h, before CWorld.h.

## Not attempted (distinct from held)
0x00986830 BackAwayUpdate, 0x0062CBB0, 0x0062A180, 0x00EEA240, 0x00D32630, 0x00E200B0 (T1B1's 3 attempts differ only in ~CScriptThing expansion), and all rows >= 1.8 kB.

## 0x00985A60 MarriageCommentUpdate (held, not batched)
Three cl attempts with cmp.sh (no vland grade): register allocation differs from the prologue on (this ebp vs ebx,
function-wide zero register, frame 0xf0 vs 0xec in try3). Sources kept in scratch/00985a60_try{1,2,3}.cpp and src/.
Row-local `enum EMarriageState` from Ego_r LF_ENUM (MARRIAGE_NONE 0, JUST_MARRIED 1, BAD 2, GOOD 3, HAD_CHILDREN 4,
DIVORCED 5, WIFE_DIED 6, WIFE_MURDERED_BY_HUSBAND 7); check for a landed spelling before landing it.
Sibling 0x00986510 matched only with a row-local layout hack (raw _List_node walk), not a shared-header spelling.
