# MC2_WA_1: CQ_GuildTrainingScript::CWillApprentice::Main 0x00D4EFE0

Gate (origin/FullDecomp c5f33c0efc, 2026-12-19): KIT_MC2_WA_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); header equivalence 24 includers, only the kit row differs; pk_all EQ 24 NOADDR 27 NEQ 0 (4 PK_DEBT copies object-identical
to the landed emitter 0x00D4A270's); vtgate2 1 object, 1 OK; strong-definition pre-check 0 clashes, 1 identical copy of a NODUPLICATES
home fixed next (HOME_FIX_NEXT.txt 0x004AB060); link 0 LNK2005/LNK1169; moves 1/1.

## The row
- 0x00D4EFE0 ?Main@CWillApprentice@CQ_GuildTrainingScript@NScript@@EAEXXZ, 5652 B (code to 0x00D505D7 + the 7-entry grade jump table
  at 0x00D505D8), RELOCATION_MATCH at the base flags (`/O2 /Oy /W3`), no lever, test PASS. Ego_r.pdb register_scripts.obj 0x00D62C40 +
  FableWin.pdb 0x03734DD0; slot 1 of the entity vtable 0x012CE348 that the landed Alloc 0x00D43280 stores. Fifth of the 11 huge script
  Mains. Written fresh from the retail bytes in the shape of the landed sibling CCombatApprentice::Main 0x00D4A270 (same TU family:
  same START / SPEAK / MOAN / SAY patterns, same departure-test grading and cut-scene switch).
- Loop heads: the FableWin donor shows the folded constant test before both `for` loops (`xor ecx,ecx; je` at 0x0373505C before the
  main `for (;; NewScriptFrame())`, `xor eax,eax; je` at 0x03737277 before the grade `for (long i = 0; i < 7; ++i)`), so both are spelled
  `if (false) {} else for` (main's 2026-12-19 ruling, donor addresses cited in the source). The main-loop one is load-bearing (variant
  e1, plain `for (;;)`: 5716 B, 143 lines off); the grade-loop one is byte-neutral (variant e2 matches too) and kept to follow the donor.
- Compiles to the match, 4: (a) first draft from the CCombatApprentice template, 5636 B, 23 lines off (a missing T check at the head of
  the not-busy / no-other-test arm); (b) that T added, 5652 B, one line off (operand order of IsDistanceBetweenThingsOver at the
  30-unit abort); (c) the hero first, `IsDistanceBetweenThingsOver(Game->GetHero(), Me, 30.0f)`: RELOCATION_MATCH; (d) unused copied
  inline bodies (MsgIsHitBy*, CRGBColour) dropped, still the match; e1 / e2 as above.
- SetFriendsWithEverythingFlag 0x004AB060 (CScriptThing slot 67): retail inlines it here; the TU's inline definition is also emitted as a
  pick-any copy (the inline copy constructor emits ??_7CScriptThing). The first gate stopped on S2_SUBDEF-4 (the home is a plain strong
  definition; the template's `if (PImp.Data) PImp.Data->...` spelling gave a 20-byte copy, comdat_cmp DIFFERENT). Respelled in the
  home's shape (`CScriptThing* imp = PImp.Data; if (imp) imp->...`): 18 bytes, bytes and relocations comdat_cmp identical to the home
  object, the row unchanged. Per EXTRA_RULES "A caller copy identical to a NODUPLICATES home", HOME_FIX_NEXT.txt lists 0x004AB060 and
  my next kit is that home's selection fix (pick-any, r16's address-taking helper form).
- PK_DEBT (EXTRA_RULES 2026-11-24): ReleaseData, the pair dtor, _M_erase and clear of map<CCharString,STB>, object-identical to landed
  0x00D4A270's (comdat_cmp in the gate).
- Header: engine/CQ_GuildTrainingScript.h gains the guarded, add-only opt-in FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_WILLAPPRENTICE (Ego_r.pdb
  CWillApprentice 28 bytes: ParentClass pointer +0x14, PMasterData +0x18; private virtual Main / Init; size assert 0x1c), modelled on
  the BIRDKILLER block. Off by default; the 24 includers are unchanged.

## Names
- PDB spellings throughout (CQ_SunnyvaleMasterData WillScore / GlobalMeleeGrade / GlobalSkillGrade / GlobalWillGrade /
  GuildWarningOccuring / HeroTakingGuildTest; CQ_GuildTrainingScript WillHelpTimer; CScriptDef GUI_WillGrades / GUI_WillTimer; the
  CGameScriptInterfaceBase slots). Locals (village, HasInformation, WillApprenticeTargetMarker, ChatTimer, seh_me, speech_movie,
  PauseMyEntitiesPlease, answer, conversation, spell, TestTimer, scoreCounter, timerDisplay, testAborted, FacingTimer, grade, i,
  seh_Hero, mymap) are descriptive, in the sibling 0x00D4A270's spelling where it has the same local (FableWin BPREL records not read:
  llvm-pdbutil rejects that PDB; Ego_r.pdb's symbol stream gives no locals for this procedure). No NAME_FIXES.

## Landing
- Queue subject: `land: MC2_WA_1, the will apprentice gets her departure will test, 1 row (missing-code kit MC2_WA_1)`
- Body: `Adds CQ_GuildTrainingScript::CWillApprentice::Main 0x00D4EFE0 (Ego_r + FableWin): information while the departure quest is open, the walk back to her marker, the grade comments, and on a yes the timed will-dummy test with the no-will hint, the guild-warning and walk-off aborts, the GUI_WillGrades grading and the departure will test cut scenes; RELOCATION_MATCH at the base flags with a passing test. Both loop heads are the generator's if (false) {} else for form the FableWin donor shows; the header gains the guarded CWillApprentice opt-in. The inline SetFriendsWithEverythingFlag copy is identical to the 0x004AB060 home, whose pick-any selection fix is the next kit.`
