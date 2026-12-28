# C_EMPTYSCRIPT_1 (working notes, 2026-12-28; trials only, no kit yet)
Goal: the seven copies that C_PREDICATE_1 names as open work, 0x00EF87D0 without flags and pragmas. Header engine/CPersonalScript_EmptyScript.h and the 17 rows are free (main, after C_PREDICATE_1 landed as 8a2bbcb87f). Rows and header text go to main before any build.
Scripts in r/C_UNDEADFELLOW_1; trial objects in $S/tmp1/mv/o/und/u7_*. All with plain /O2 /Oy /W3, unit = the file of 0x00EF5FF0 (which includes 0x00E1ED50's file).

| form | own size of 0x00EF87D0 (goal 1003) | Allocs (goal 145) |
|---|---|---|
| m7 plain: Main in the class, TRetVoid | 951 | 145 |
| m8: + copy constructor of CScriptThing in sight (implicit, or inline after the header, or at the end) | 983 | 155 |
| m9 o_plain: class behind CCinemaMan, copy only declared | 983 | 145 |
| m9 o_impl / o_ic / o_impl_ret: class behind CCinemaMan + copy in sight | 1003 EQUAL | 155 |
| m10 p_strong: + the real Main 0x00EF0090 in place of the helpers | 1003 EQUAL, 0x00EF0090 4002 EQUAL | 155 |
| m10 p_strongT: 0x00EF0090 with TRetVoid returns | 1003, but 0x00EF0090 3846 for 4002 | 155 |
| m11 q_none: all 30 classes in the line order of FableWin.pdb | as p_strong | 155 |
| m11 q_mean: + CMeanBandit::Main in the class | as p_strong; 0x00EF4320 476 for 420 (the two Reset* arguments expanded) | 155 |
| m12: ASSERT of the debug build in the copy constructor of CCountedPointer (dead arm, arm, void) | 1003 | 155; dead arm forms: 0x00E20600 14414 for 14510 |
| r16: /Og- (with and without /d2vol8) + #pragma optimize("g", on) | 929, 959, 1059 | 98, 155, 145; Mains 0x00EF5840 and 0x00EF5FF0 wrong |
| r20: Main strong out of the class, Allocs only declared, own unit | 1335 (1159 without the copy in sight) | - |
In p_strong right as well: 0x00EF5840 727, 0x00EF5FF0 3265, 0x00CDF160 45, 0x00EF5B80 53, 0x004AB170 87, 0x004ABE90 33, 0x00EF8D00 40.
Wrong in p_strong: only the five Allocs 0x00E1E7A0 0x00E1ED50 0x00EF1B70 0x00EF1F90 0x00EF47C0 (155 for 145: the copy constructor is expanded).

Cause: with -Og given to c1 the inline functions are compiled in source order, so ??0CEntityScriptBase is compiled before the Allocs and carries the copy constructor expanded (its cost is 29 to 30, limit 74: r14.py). Fable.exe has another order: RegisterScripts 0x00CD52D0 first, then the functions as they are referenced (0x00CDEB40 Alloc, then 0x00CDEBB0 CEntityScriptBase::Init), like the debug build. All 619 landed entity Allocs either call 0x004ABE90 (most) or call their own constructor (allocs.py). Only /Og- on the command line gives that order here (r15.py), and it changes the inliner too. No change of order from: 9,000 small functions, 2,000 large ones, a precompiled header, 30 other options. /clr and /GL gave no result. The 16 pragmas of r21.py: not run (stopped).
Not tried: 0x00EF4B40 and 0x00EF5CB0 in the unit (q_all stopped at compile: engine/fable_script_animation_defaults.h missing for NGlobalConsole); loop forms of 0x00EF4320 for the frequency of its Reset* calls.
Main's rule: if an Alloc stays wrong after a fair number of forms, stop and send the numbers; no device.
Next command after the resume: cd $S/wt_cb2_h; (. $L/e.sh, S and L again, W and FABLE_ROOT = wt_cb2_h) python3 $L/r/C_UNDEADFELLOW_1/r21.py   (FS is emptied, so it runs the 16 pragmas only)
