# ED1: resume point, written by main on 2026-12-24 about 02:55 UTC
The user paused the agents; ED1 then stopped at the account's usage limit before it could write this. STATE_ED1.md (last lines) is ED1's own and is the better source.
1. E1_CALLS_3 (84 rows): the build was running by itself (lanes/ED1/run_C3.log, build_E1_CALLS_3.log) and may end alone; look at the log, then finish_pre, tests, ownlink.sh, README, hand over.
2. E1_THIN_3 (27 rows): inputs in THIN_3, README draft written; not built.
3. DEL_3 (eleven constructors with RS2's table text, thin rows, six homes): implicit forms written (imp_forms.py, pairs.txt); not compiled.
4. E1_TABDTOR_2: inputs in TABDTOR_2; not built. C_TCHOMES_1 has landed.
5. Then the SIG kits (SIG_4 with 0x00857F30 early: its header goes back to C afterwards), CALLS_4, CALLS_5, PTR kits, as in STATE_ED1.md.
E1_CALLS_2 stands in the landing queue.
ED1 SIG_3: 00b9ab30/00b94d30/00bacdd0 (AddPrimitive) went to C on 2026-12-24; take them out of SIG_3 before it is built
2026-12-24 06:25: given to C, take out of every plan: 00c40450 00c43570 00c52a80 00c6adb0 (SDK names), 00871250 005d9380 005d9bf0, headers engine/CCreatureActionBase.h and engine/CTCInventoryItem.h

# 2026-12-24 09:46 UTC: ED1 ENDED BY THE OWNER ("end ED1 for now"). Written by main. Do not wake it without the owner's word.
- Landed: E1_CALLS_3 e3c039524f.
- E1_THIN_3 (24 rows; 00c45030 and 00c55660 out, sound range is C's): build had just started, stopped with it. Inputs in THIN_3; the edits as they stood in the worktree: THIN_3/inflight_0945.patch (base 76b472de46). MAY list has 004ad960 and 00550800; conditions for the README in main's message (which member of which owner 004ad960 is called on; 004c2f50 as the inline place of 00550800).
- E1_CTORDTOR_1 (DEL_3: 12 constructors, 12 deleting destructors, 6 destructor homes): trial 30 of 30 equal, class tables OK, not built. The six homes are on the MAY list. README must prove the class of each address, member offsets, copies of the deleting destructors, 007fec60 (51 against 47 bytes).
- INLINE kit: 0070c0d0 + 006a4df0 stay strong; look in Fable.exe whether 0070d940 0070e2a0 0070e520 0070fe30 / 00854dd0 call or inline; callers 00753930 008445a0.
- E1_TABDTOR_2, SIG kits (SIG_4 first, 0x00857F30), CALLS_4, CALLS_5, PTR: as in STATE_ED1.md.
- Not ED1's any more: sound range 00C00000-00C8FFFF, 00783020 00783090 00783110 00783850, 00b9ab30 00b94d30 00bacdd0, 00871250 005d9380 005d9bf0, headers CItem.h CSoundEventManager.h CString.h CCreatureActionBase.h CTCInventoryItem.h CScriptThing.h.
- E1_THIN_3's first build stopped with AssertionError ('004ad960', '-') in the catalog step (lanes/ED1/run_T3.log): look at its CATALOG_EDITS / LABELS line first.
- also C's: libpk/CSoundSystemOwner.h, libpk/CAudioFormat.h
- given to C 10:20: 00c449c0 00c448a0. The deleting destructors 00419365 0041977d 00455e90 0045c523 can follow once C_IPTR_1 is landed (their destructors have the PDB names then).
- C_IPTR_1 landed bbbf8c918a: the four deleting destructors are free to build (offered to C).
- 10:3x: 00419365 0041977d 00455e90 0045c523 given to C (take 00455e90 0045c523 out of DEL_1).
- 10:4x: 00c43b30 00c418c0 00c42dd0 given to C (SDK group).
- 00412d20 given to C (C_R3PLAIN_1).
- SIG_2: 004fe510 and 00820c90 are C's (R2_PLAIN_3, same target name ApplyScriptedMapBrush(const CCharString&, bool)): drop them from SIG_2 or build on C's text. SIG_3: 00baba70 changed with C_PRIMHOMES_1.
- 008d81f0 and engine/CCodaSource.h given to C.
- 00455e39 and engine/CSimVoice.h given to C (C_SIMVOICE_1); DEL_1 loses 00455e90 0045c523 and their constructors.
- 00757930 (out of CALLS_5) and 00757870 are C's (C_R3PLAIN_4). C may take rows of CALLS_4 and CALLS_5 as callers of a name it changes: check the claims file before building either.
