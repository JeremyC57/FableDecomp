## What made it match (B12A, 8 grades)
- Symptom: the spawned-function ??_G?$CSpawnedFunc1<CQ_EndGameFocalSitesScript,CScriptThing> came out 30 B (calls the 78 B ??1) v retail
  40 B at 0x00D2D6D0 (expands ~CSpawnedFunc1 one level). Source form: drop the row's explicit instantiation
  `template class CSpawnedFunc1<...>;` (under inline_depth(1)); the class is then instantiated by Main's `new`, and the ??_G comes out 40 B EQ.
- Also removed as dead (every COMDAT byte-identical with and without): the in-Main `#pragma inline_depth(0)` region and the
  inline_depth(0) wrap round `#include "engine/CSpawnedFunc1.h"`.
- Remaining NEQ copies are HEAD debt: ??1CIsThingAlive 14 v 84 (0x00E241B0) and ??_GCIsThingAlive 39 v 45 (0x00CDF160), object-identical
  (cmpcopy.py) to landed 0x00DA7830 / 0x00DA7D30; park50 PROFILES.tsv is the measured "no fix" record (2026-11-24 debt rule). Ours lacks
  retail's CPredicateBase vptr reset (0x00CDF176); the cause is not measured (park50's canonical-base-vtable profile gives 46, not 45).
- ??0CIsThingAlive 40 B differs from HEAD's 28 B copy, but has no retail address (always inlined; not referenced by the leaf): noted.
- vt.py PASS with the park50 585-scenario fixture folded into one test (allocator restated under a test-only opt-in); vland strict PASS,
  no WARN / RELOC_; pickany_vs_retail + pk_all: only the two debt copies.

# 00d2d1a0 CBattleMinion::Main -- B12A 2026-12-08
Lessons: (1) primary exact with park50 research source + 6 overlay patches (CQ_EndGameFocalSitesScript hunks 2/3 already at HEAD).
(2) ??1CIsThingAlive 14 / ??_GCIsThingAlive 39 are object-identical to landed 00da7830 + 00da7d30 copies (cmpcopy.py: bytes, relocs,
    selection) = HEAD debt; ??_GCScriptThing now 87 EQ 004ab170 (the AUTH30 blocker is gone).
(3) NEW finding: ??_G?$CSpawnedFunc1<CQ_EndGameFocalSitesScript,CScriptThing> (reached: Main stores ??_7 0x012cc444) is 30 v retail 40
    at 00d2d6d0 (landed row): retail inlines ~CSpawnedFunc1 one level (calls ~CScriptThing +0x3c, ~CSpawnedFuncBase); ours calls ??1.
(4) 007d75a0 lesson: a compiler-generated ??_G takes the pragma state of the function where the class's ctor is first used.
## Advisor follow-up (2026-12-08)
- Vtable sweep (tools/vtslots.py; v/addrs.tsv): every ??_G the object emits is EQ at its retail slot-0 address (CScriptThing 0x004AB170,
  ScriptedThingBase 0x007E7520, ScriptGameResourceObjectBase 0x006E70A0, spawned func 0x00D2D6D0, CBaseClass 0x004371F0) except the
  CIsThingAlive debt pair. Omission control: vt.py without the row object = LINK_FAIL.
- The PROFILES.tsv record was measured on park50's source (with the explicit instantiation); E3 changed only the spawned-function ??_G.
- State: exact; debt copies with a landed witness; the T3 booking of the two CIsThingAlive copies is the coordinator's.
