# 00e0ca50 CUndeadRisingFirefly::Main -- B12A 2026-12-08
Lessons: (1) park50 HELD_EXACT_PRIMARY: c0 reproduces (1 grade). (2) held copy ??4CScriptThing 51 v 74 is leaf-called (pk_all leaf=y).
(3) park50 swept 158 compiler/source profiles; no copy-EQ form keeps the leaf. (4) 2026-11-24 owner decision: register_scripts.obj
inline-budget residues wait for object mode. => BLOCKED.md, no further grades spent.
## Advisor follow-up (2026-12-08): NOT proven blocked -- state working
- c0 is not landable as is (row-text optimize toggles), so "exact primary + held copy" does not describe it.
- T85 (v/t85.cpp = c0 minus all four row-text optimize pragmas, --flags /d2inlT85): DIFFER(1221v1223), 53 hunks. Residue: ebp/edi swap
  for the zero register from the first block; stack locals 12 bytes deeper (lea [esp+0x54] v [esp+0x48]); and the first in-loop
  terminate exit: retail expands it in place (je; mov ecx,[pDSTGame]; call [edx+0x160]; jmp 0x00E0CE7B), ours branches away (jne).
  The 74-byte assignment / destructor copies are EQ in this profile (park50 threshold84-88).
- Next experiment: on T85, find the source form for the in-place terminate exit (e.g. the `return _Fail_Val.Return()` shape / a
  do-while(0) statement macro at that site, coordinator note 2026-11-03) and the extra 12 bytes of stack (a temporary the c0 spelling
  avoids: CTimer / GetPos temporaries); then check whether the copies stay EQ. 2 grades used.
