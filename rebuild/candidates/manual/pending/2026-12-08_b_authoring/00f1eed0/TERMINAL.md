# 0x00F1EED0 NScript::CQ_ArenaScript::PlayWave -- TERMINAL (B12F, 2026-12-08)
Supersedes BLOCKED.md (B12B, same day). Terminal by the task's clause "only evidence-free count-moving devices remain", NOT by the
50-grade rule: B12F used 0 grades (compile-only work).

Best source + grade: v/b0.cpp (overlay hdr/), DIFFER(9262v9262). Exact residue: ONE raw byte, the SIB at 0x00F1FFBA
(retail lea eax,[edi+eax+0x30]; ours lea eax,[eax+edi+0x30]). Every other byte, branch displacements
included, equals retail (cc.py raw compare). B12F grades: 0 (all B12F work is compile-only); grades on record before: 46 + B12B's 1.

## The mechanism (B24B..B9, confirmed today)
c2 orders the two address operands by a hash of their symbol numbers: L = the leaf imported at the HUD line (s2863), T = the i*0x38
strength-reduction temp (t7465). Retail order iff T mod 2048 >= 1024 and 2*(T mod 1024) > L mod 2048. Now 594 < 815.
With L += a and T += b retail needs 2b - a > ~220 (b <= 726): about 222..726 more numbers everywhere, or 111+ after the HUD import.

## Hypotheses tested by B12F (each pre-registered in LOG.md, then measured once; full table in NOTES.md)
1. Dead release arms of the debug build's checks INSIDE the inlined helpers (new today; evidence: FableWin bodies + fable_assert.h +
   the landed ORCHARD ReleaseData specialization):
   - all six helpers: 8197 / 8053 bytes; ReleaseData checks alone: 8405 (plain or forced), light `__debugbreak` form: 8613.
     Measured cause: this draft's ~CScriptThing expansions drop from retail's 17 to 10 (arms on the CScriptThing instantiation).
     The same arms on the resource-object instantiations are byte-neutral here (s1, m1) and are LANDED for ScriptedThingBase in six
     sibling rows (ORCHARD opt-in): a conflict the coordinator must decide (NOTES.md item 1).
   - everything except ReleaseData (n5): raw-neutral, L 2963 / T 7593, 2b - a = 156: NO flip (and it rests on the refuted light checks).
   - GetPos / GetDataString / CDefPointer::operator-> arms only (d456, the DoErrorMessage kind): raw-neutral, L +32 / T +32: no flip.
2. Original STLport text of the vector destroy chain (vendor 4.5.3 + EA patch read; 4.6.2, the version the repo models, not opened):
   proxy rebind layer, allocator -> __malloc_alloc layer,
   the `__pointer;` statement, the POD tag: each raw-neutral; L / T unchanged (t23). Proxy + malloc layers together: 9205 (not retail).
3. Compiler flags /Zi /Z7 /GR /GR- /Gy /GF /G6 /Zc:wchar_t /Zc:forScope /vmg /GA /Oi /J /GT /Gs: SIB unchanged (/G7 changes code).
4. FableWin.pdb locals and block nesting of PlayWave, FableWin's HUD statement, FableWin's callee set and every helper size: the
   draft already equals them. No reference local, no accessor, no extra statement, no extra object alive at the exits.
Earlier agents (not repeated): CTimer texts (FableWin hashes equal), one-TU sibling order, include order, for-scope macro spellings,
Game pointer v reference, gift loop + dead statement after `break`, STLport destroy dispatch / vector assign opt-ins, exit spellings.

Not checked by B12F: Ego_d / Ego_r locals and line records of PlayWave (other revision per the 2026-11-21 advisor criterion; Codex
pass 25 used them). The number model ("symbol / call nodes count, inline depth does not") rests on four readings only.

## What is left
Only forms whose sole purpose is to move the two numbers (d1b / e1 of B24B2, or adding / trimming dead arms from n5 until
2b - a > 220). None has source evidence; several also contradict retail's inline decisions. Not written, not graded.

## What evidence would be needed
Retail needs ~222+ more symbol / call nodes in PlayWave's front-end IL (or 111+ in bodies imported after the HUD line) that emit no
code. Neither debug build can show such nodes if they are compiled out there as well, so the evidence has to be original text:
 a. the original script_thing.hpp / lib_definition_pointer.hpp / counted-pointer header as the RELEASE build saw them (what the
    check macros expand to when asserts are off), or the script-source macros of register_scripts.cpp (the per-block terminating check);
 b. or a second retail function of this unity TU where the same number rule decides a byte and a specific release-macro form is the only
    one that fits -- that would calibrate the form independently of this SIB (the ~CScriptThing expansion count here is one such
    calibrator and it rules the CCountedPointer checks OUT);
 c. or an owner ruling accepting a count-moving form without evidence (EXTRA_RULES "never fit text to a record count" stands today).
Byte-neutral, evidenced, but not needed by this row (coordinator may want them elsewhere): the DoErrorMessage-kind arms in
CScriptThing::GetPos / GetDataString / CDefPointer::operator-> (d456), and the vendor `__pointer;` statement in _Destroy(_Tp*).
