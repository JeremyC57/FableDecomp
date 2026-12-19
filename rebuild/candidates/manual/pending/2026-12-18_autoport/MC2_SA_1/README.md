# MC2_SA_1: CQ_GuildTrainingScript::CSkillApprentice::Main 0x00D4C720

Gate (origin/FullDecomp 0a34ced117, 2026-12-19): KIT_MC2_SA_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); header equivalence 25 includers, only the kit row differs; pk_all EQ 24 NOADDR 27 NEQ 0 (4 PK_DEBT copies object-identical
to the landed emitter 0x00D4A270's); vtgate2 1 object, 1 OK; strong-definition pre-check 0 clashes; link 0 LNK2005/LNK1169; moves 1/1.

## The row
- 0x00D4C720 ?Main@CSkillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ, 6004 B (code to 0x00D4DE77 + the 7-entry grade jump table
  at 0x00D4DE78), RELOCATION_MATCH at the base flags (`/O2 /Oy /W3`), no lever, test PASS. Ego_r.pdb register_scripts.obj 0x00D5FB40 +
  FableWin.pdb 0x0372A4C0; slot 1 of the entity vtable 0x012CE0B0 that the landed Alloc 0x00D41B10 stores (0 ??_G 0x00D41BD0, 2 Init
  0x00D41BC0, 3 GetParentScript 0x00D41BB0). Sixth of the 11 huge script Mains. Written fresh from the retail bytes in the shape of the
  landed sibling CWillApprentice::Main 0x00D4EFE0 (same START / SPEAK / MOAN / SAY patterns, same grading and cut-scene switch).
- Loop heads: the FableWin donor shows the folded constant test before both `for` loops (`xor ecx,ecx; je` at 0x0372A758 before the
  main `for (;; NewScriptFrame())`, `xor eax,eax; je` at 0x0372CBD9 before the grade `for (long i = 0; i < 7; ++i)`), so both are spelled
  `if (false) {} else for` (main's 2026-12-19 ruling, donor addresses cited in the source). The main-loop one is load-bearing (variant
  e1, plain `for (;;)`: 6004 B, 53 lines off); the grade-loop one is byte-neutral (variant e2 matches too) and kept to follow the donor.
- Compiles to the match, 3: (a) first draft from the CWillApprentice row, 6004 B, stack slots and one register choice off (the best-score
  counter kept in edi through the countdown); (b) `newHighScore = true` ahead of the counter update, still off; (c) the FableWin donor
  (0x0372C647..0x0372C6A7) shows the countdown's best-score branch sets the flag first and updates the *score* counter (HUD_ICON_ARROW,
  donor [ebp-0x9c], retail [esp+0x48]) with HighestSkillScore, not the best-score counter: spelled that way, RELOCATION_MATCH. The retail
  quirk is noted in the source and the test.
- PK_DEBT (EXTRA_RULES 2026-11-24): ReleaseData, the pair dtor, _M_erase and clear of map<CCharString,STB>, object-identical to landed
  0x00D4A270's (comdat_cmp in the gate), the same four the CWillApprentice row booked.
- SetFriendsWithEverythingFlag 0x004AB060: the TU's inline copy is spelled in the home's shape (MC2_SFWE_1, landed 0a34ced117), so its
  pick-any copy equals the home's.
- Header: engine/CQ_GuildTrainingScript.h gains the guarded, add-only opt-in FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_SKILLAPPRENTICE (Ego_r.pdb
  CSkillApprentice 32 bytes: ParentClass pointer +0x14, PMasterData +0x18, PlayerNotWarned +0x1c; private virtual Main / Init; size
  assert 0x20), right after the WILLAPPRENTICE block. Off by default; the includers are unchanged.

## Names
- PDB spellings throughout (CSkillApprentice PlayerNotWarned; CQ_SunnyvaleMasterData SkillScore / HighestSkillScore / GlobalMeleeGrade /
  GlobalSkillGrade / GlobalWillGrade / GuildWarningOccuring / HeroTakingGuildTest; CScriptDef GUI_SkillGrades / GUI_SkillTimer; the
  CGameScriptInterfaceBase slots, incl. 51 MsgOnHeroFiredRangedWeapon and 858 SetPlayerUsingRangedDummies). Locals (village,
  HasInformation, SkillApprenticeTargetMarker, ChatTimer, seh_me, speech_movie, PauseMyEntitiesPlease, answer, conversation, TestTimer,
  highScoreCounter, scoreCounter, timerDisplay, testAborted, newHighScore, grade, i, seh_Hero, mymap) are descriptive, in the siblings'
  spelling where they have the same local (Ego_r.pdb's symbol stream gives no locals for this procedure). The donor reads master data
  through an inline CSkillApprentice::GetMasterData(); the row uses the PMasterData member like its landed siblings. No NAME_FIXES.

## Landing
- Queue subject: `land: MC2_SA_1, the skill apprentice gets the departure archery test, 1 row (missing-code kit MC2_SA_1)`
- Body: `Adds CQ_GuildTrainingScript::CSkillApprentice::Main 0x00D4C720 (Ego_r + FableWin): information while the departure quest is open, the walk back to the marker, the grade comments, and on a yes the timed ranged-dummy test with the score and best-score counters, the guild-warning and ring-out aborts (warned once), the GUI_SkillGrades grading and the departure skill test cut scenes, the new-best one included; RELOCATION_MATCH at the base flags with a passing test. Both loop heads are the generator's if (false) {} else for form the FableWin donor shows; the header gains the guarded CSkillApprentice opt-in.`
