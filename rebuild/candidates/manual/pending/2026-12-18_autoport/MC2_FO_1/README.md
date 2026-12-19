# MC2_FO_1: CV_FishingCompetitionScript::CFishCompOrganiser::Main 0x00E801A0

Gated KIT_MC2_FO_1_GATES_PASS on origin/FullDecomp 58d385d080 (logs/land_check.log). Results:
- regrade 1/1 RELOCATION_MATCH with PASS, strict headers + strict leaf;
- pk_all EQ 13, NOADDR 7, NEQ 0 (4 PK_DEBT copies object-identical to landed emitters); no-home copies: 1 booked EQ, 6 listed, 0 stopping;
- vtgate2 1 object, as recorded in VT_ACCEPT.tsv; 0 LNK2005; moves 1, expected 1; header policy 0 gained warnings, 1 note.

## The row
- 0x00E801A0 ?Main@CFishCompOrganiser@CV_FishingCompetitionScript@NScript@@EAEXXZ, 2653 B, RELOCATION_MATCH at the base flags
  (`/O2 /Oy /W3`), test PASS. Ego_r.pdb 0x00EE1D10 + FableWin.pdb 0x039EA3A0. A manifest gap: never_attempted/ANALYSIS.tsv listed it only
  as the split tail of GetHeroTitleTextTag 0x00E80060. Written fresh from the retail bytes with the FableWin donor's call list; no
  candidate existed. Every callee is a landed row.
- Inline-budget levers (line 2), landed idioms: `#pragma auto_inline(off)` on CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer,
  which retail calls (0x006E7AB0) inside the otherwise expanded movie dtor (0x00D524A0, 0x00D76030); `inline CScriptThing::~CScriptThing() { }`,
  so the exit point's dtor expands on two exits and is called (0x004AA840) on the third, as retail. The CIsThingAlive ctor is the header's
  plain inline (FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31) with no NOVTABLE / IMPLICIT_COPY opt-ins, which keeps the no-home
  ~CPredicateBase copy identical to its booked emitter 0x00E799F0.
- PK_DEBT (EXTRA_RULES 2026-11-24): the movie dtor / deleting dtor copies are object-identical to landed 0x00D524A0's, the
  ??_GCIsThingAlive and ~CSpawnedFuncBase copies to landed 0x00E33EA0's (checked with comdat_cmp before gating).
- VT_ACCEPT (logs/vt_00e801a0.expected): slot 0 of ??_7CScriptGameResourceObjectMovieBase reads BAD only because its ??_G is
  the 46-byte debt copy above, the verdict r05 (0x00EB5D50), a11_d9c680 and a11_ddd430 recorded. Before taking it, the copy was
  chased: SCOPED_MOVIE_PASS33 (2751 B), PASS33 + /Og- /d2vol6..14 (best 2662), the SpeechMovie scope (2720, reached local copies),
  per-site / per-arm inline_depth (2751 / 2605 / 2494), /d2inlT50..90 (no hit), PASS33 + scope + vol9 + depth-0 exits (2635).
- TABLE_CHANGES: the reached CSpawnedFunc<CV_FishingCompetitionScript> slots 0 / 4 bound to their landed rows 0x00E7E1F0 / 0x00E7E1E0.
- Header: engine/NScript_CV_FishingCompetitionScript.h gains the guarded, add-only opt-in FABLE_RETAIL_FISH_ORGANISER_MAIN (declarations
  of the private helpers Initialize / AbortActiveConversation / SpeakConversationLine / AskForFish and of
  CV_FishingCompetitionScript::SuspendCompetition). The ability in the hit test is HERO_ABILITY_HEAL_LIFE_SPELL (14, engine/EHeroAbility.h).

## Names
- AbortActiveConversation 0x00E80CD0 is a one-PDB name (FableWin.pdb 0x039EBC60, register_scripts.obj); Ego_r folds it away.
- NAME_FIXES.tsv (4 lines, left to the link-first track since they need respelling self rows, not folded): 0x00E80CD0 is landed as
  `?CGuiWindow_OnResize@@YIXPAVCGuiWindow@@@Z` (wrong name and kind); 0x00E80D60 as the placeholder `?Run@Script@Row00e80d60@@...`;
  0x00E81D10 Initialize and 0x00E80CF0 SpeakConversationLine as top-level public `CFishCompOrganiser` members. This row calls the
  correct nested private spellings, as the landed AskForFish 0x00E80F10 already does for PlayCutscene.

## Landing
- Queue subject: `land: MC2_FO_1, the fishing competition organiser's main loop gets its body, 1 row (missing-code kit MC2_FO_1)`
- Body: `Adds CFishCompOrganiser::Main 0x00E801A0 (Ego_r + FableWin): the run-away exit, the intro cut-scene and quest card, AskForFish, the hit cut-scenes that suspend the competition on the third hit and the comment lines, RELOCATION_MATCH with a passing test. Four wrong landed callee spellings are listed in NAME_FIXES.tsv.`
