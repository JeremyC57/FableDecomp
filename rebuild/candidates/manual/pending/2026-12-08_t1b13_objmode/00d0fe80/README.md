# 0x00D0FE80 NScript::CQ_BanditCampBossBattleScript::ProcessHostageCutscenes -- HELD: compile-order residue (object mode)
Withdrawn b1 (was RELOCATION_MATCH by a FITTED do-while(0) round each cut-scene movie scope). Coordinator test (R-T1B13-1):
- Plain form `00d0fe80_plain.cpp` (no do-while; T1B10 draft opt-ins incl. MOVIEBASE / WIDESCREEN FORCEINLINE_CTOR): 2870 v 2921; the only
  call residue is the three movie-base dtor sites (retail expands 0x006E7AB0 + vptr + ~CBaseObject 0x0099A430, ours calls 0x006E7B80).
- Hook oracle (`binlf.py` = account B's binl hook + a force: at c2 0x1078CFCA `test esi,esi ; je 0x107284A3` set esi=0, i.e. treat
  ??1CScriptGameResourceObjectMovieBase@@UAE@XZ as not yet compiled -> budget path): the plain form compiles **EQ 2921** (rc.py, cs 0).
  forced2_decisions.txt: all three ~MovieBase sites B r=1 (IL size 47, share 5002 / 4955 / 4864); every other callee H as before.
  Try 1 forced nothing (hook bug: decisions precede their function's pipe event, so the caller test looked at the previous function).
- So retail's split = the movie-base dtor on the budget path (not yet compiled when register_scripts.obj compiled this function) and
  everything else heuristic: EXTRA_RULES 2026-11-24 compile-order residue, waits for object mode. A one-row TU cannot spell it (implicit dtor).
- `00d0fe80_dowhile_match.cpp` + test = the byte-exact do-while draft (strict vland RELOCATION_MATCH PASS, pick-any 10 EQ / 2 NEQ booked):
  keep for reference only; it is not the retail construct.
