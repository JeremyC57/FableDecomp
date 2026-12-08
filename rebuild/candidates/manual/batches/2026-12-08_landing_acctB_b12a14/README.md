# B12A run-14 landing, 2026-12-08 (Account B): 0x005FE840 and 0x00EEAEF0

Both RELOCATION_MATCH + test PASS under strict headers, no WARN. Recheck: 17 rows regrade PASS (6 MATCH, 11 RELOCATION_MATCH):
- the includers of CTCActionUseScriptedHook.h and CTCDRegionExit.h;
- 0x00CBFB7D, the only row that turns on an opt-in using `__LINE__` (FABLE_RETAIL_ASSERT_ARM) below the fable_string.h insertion.
fable_string.h has no other assert or `__LINE__` text after the insertion (its size asserts are pinned _AT), so its other includers are
unaffected.

**0x005FE840 CTCInventoryMap::ConstructRegionExitMarkers**, stock flags.
- FableWin's SUCCESS asserts in their release form.
- FableWin's if / else GetLength text (new FABLE_RETAIL_CCHARSTRING_GETLENGTH_IFELSE in fable_string.h, FableWin 0x0186D390).
- ISREVERSEDONMINIMAP opt-ins in CTCDRegionExit.h / CTCActionUseScriptedHook.h.
- R3 debt: the same-TU bodies IsThingAsPosBeingDrawn 0x005FABA0 and GetRelativePosOnMiniMap 0x005FBAA0 are strong copies of their landed owners
  (EQ), as in the landed 0x00603000; declaration-only gives DIFFER(2427v2379).
- Scaffolding opt-ins (`// Fidelity: scaffolding, not retail`, 2026-11-20 / 2026-11-21) make every leaf-reached copy EQ (39 + 19 EQ). Two NEQ
  copies remain, unreferenced and bound at HEAD (debt): 0x00429C53 and 0x006182F0.
- Name note: reloc_bindings binds 0x00616580 to ?find@CAnimSet@@, while this leaf calls the set<long> const find<long> COMDAT there. The
  address has two spellings and is queued as acctB_b12a14 for A to check (ICF fold or a table slip).

**0x00EEAEF0 NScript::CExpression_PickpocketScript::Main**, `/d2inlT58`, 12 grades.
- c2 traces show T57..T60 give retail's inline decisions for Main. T58 is the smallest that also makes the ShareData copy 0x007044D0 EQ.
- The IsAlive / GetPThing copies became EQ with the landed `!PImp.IsNull() && PImp->IsAlive()` spelling.
- Three unreferenced NEQ copies are bound at HEAD (debt): 0x00EF7AB0, 0x00704580 and 0x008AB980. The lander appended a `// Pick-any:` line at the
  end of the source; it moves no earlier line.
- **New shared header** engine/CExpression_PickpocketScript.h (touches A-area script header), in the CExpression_StealScript.h form:
  - Game at +0x40, size 0x44;
  - vtable 0x012F56A0: dtor 0x00EEB760, RegisterMain 0x00EEB670, Main 0x00EEAEF0, Init 0x00EEAEE0, then CScriptBase 0x00CBD4E0.
  The landed Alloc / ctor / RegisterMain rows keep their local models for now and can move onto it.
- Unverified lead: the landed Steal Main 0x00EEBDF0 has the `PImp.Data && PImp.Data->IsAlive()` spelling that made this row's IsAlive copy NEQ.
