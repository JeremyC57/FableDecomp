# MC2_WHAL_1: CQ_ArenaScript::CWhisperAlly::Main 0x00F22D80

Gate: (origin/FullDecomp 0c23cb7fd6, 2026-12-19): KIT_MC2_WHAL_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 26 NOADDR 31 NEQ 0 (5 PK_DEBT copies object-identical to the landed emitters); vtgate2 1 object, 1 as recorded in
VT_ACCEPT; strong-definition pre-check 0 clashes; link 0 LNK2005/LNK1169; moves 1/1. Log: logs/land_check.log.

## The row
- 0x00F22D80 ?Main@CWhisperAlly@CQ_ArenaScript@NScript@@EAEXXZ, 10936 B (incl. the five-entry jump table at 0x00F25824), RELOCATION_MATCH at
  the base flags (`/O2 /Oy /W3`), no lever, test PASS. Ego_r.pdb register_scripts.obj 0x00CF7310 + FableWin.pdb 0x0366A860; slot 1 of the
  entity vtable 0x012F9D10. Last of the 11 huge script Mains. Written fresh from the retail bytes and the FableWin Debug donor on the shared
  headers (engine/CQ_ArenaScript.h already carries CWhisperAlly and every parent member it reads); the preamble is the landed sibling
  CRoth::Main 0x00F21880's plus CScriptDef / CDefPointer / CQ_SunnyvaleMasterData / CRGBColour / ETargetingType.
- Shape, all from the donor: the creature count loop (three places) and the plead loop are the generated `if (false) {} else for`
  (donor 0x0366ABD6, 0x0366ACFD, 0x0366D41C: `xor eax,eax; je`; 0x0366E9D9: `xor ecx,ecx; je` round a for(;;) whose exit runs the trailing
  terminate check); the waits are `while (!(cond)) { NewScriptFrame(); T; } T;`; the health bar loop has no trailing check.
- Compiles to the match, 3: (a1) first draft did not compile: cl sat in the front end because engine/CScriptDef.h was included without
  FABLE_RETAIL_SUSPENDABLE_PROCESS / FABLE_RETAIL_DEF_CLASS_BASE / FABLE_RETAIL_CDEFSTRINGTABLE (found by bisecting the preamble; with the
  three defines of the landed 0x00D6F4B0 it compiles in a second); (a2) 10920 B, 64 lines off: the yield health was `/ 4.0` (retail
  multiplies by the float 0.25f) and OpenDoor took the GetThingWithScriptName temporary directly (retail keeps the thing in a local whose
  destructor runs before the plead timer); (a3) both fixed: RELOCATION_MATCH.
- The Me message queries are CScriptThing virtuals (slots 21, 27, 41, 42, 46). IsAlive / IsDead are the row-local inline bodies of the
  homes 0x004AB130 / 0x004AA890 (pk grades both copies EQ), as in the landed rows that expand them.
- PK_DEBT (EXTRA_RULES 2026-11-24): ReleaseData, the pair dtor, _M_erase and clear of map<CCharString,STB> are object-identical to landed
  0x00D4A270's; the 30-byte ??_GCScriptGameResourceObjectMovieBase (the OUTOFLINE_DTOR spelling) to landed 0x00F17C70's (the same five
  as MC2_RH_1). VT_ACCEPT: slot 0 of the movie table reads BAD only for that booked copy (standing ruling).

## Retail bug (code keeps it)
- RETAIL BUG: 0x00F24958 CQ_ArenaScript::CWhisperAlly::Main: in the final battle the TEXT_QST_005_V2_ARENA_WHISPER_FIGHTING_HERO line is the
  `else` of `FinalBattleTimer.GetTime() <= 5` and itself tests `GetTime() <= 0`, so it can never be said. Expected: the line when the timer
  has run out and she was neither hit nor hitting (an independent test, or the outer test `> 5` swapped). The FableWin donor has the same shape
  (0x0366DCE1 / 0x0366E02C).

## Names
- Class, members and enum values are the PDB spellings of the shared headers. Locals are descriptive (FableWin BPREL records not read) and
  listed in the row's `Locals:` line. No new function name.

## Landing
- Queue subject: `land: MC2_WHAL_1, Whisper's arena script gets its main loop, 1 row (missing-code kit MC2_WHAL_1)`
- Body: `Adds CQ_ArenaScript::CWhisperAlly::Main 0x00F22D80 (Ego_r + FableWin, 10936 bytes): Whisper as the hero's ally between and during the arena waves, her turn on the hero in the final battle with the quarter and half lines, the yield cut scene, the pleading, and her death cut scene with the 10000 gold and the kill morality; RELOCATION_MATCH at the base flags with a passing test. The count and plead loop heads are the generator's if (false) {} else for form the FableWin donor shows. Records one retail bug (the fighting-hero line is unreachable); the code keeps it.`
