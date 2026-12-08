# 0x00EEAEF0 NScript::CExpression_PickpocketScript::Main (B12A run 14)

State: MATCHED. RELOCATION_MATCH (1906v1906) with /d2inlT58. 12 grades (count_grades.py). Source /opt/fable_lane/w22/b1208/00eeaef0/00eeaef0.cpp, object
/opt/fable_lane/w22/b1208/00eeaef0/00eeaef0.obj, test /opt/fable_lane/w22/b1208/00eeaef0/00eeaef0_test.cpp (vt.py PASS; a mutated copy FAILs), payload.json + oracle.tsv (addmatch, --flags
/d2inlT58), vland strict: `00eeaef0 RELOCATION_MATCH PASS`, no WARN / RELOC_* / NOT_GENUINE lines.

## What made it match (symptom -> source form)
1. 100 hunks, wrong locals and order -> the Ego_d-form rewrite: Ego_d locals and scopes, in the landed Steal Main 0x00EEBDF0 generated
   quest-script text (`TRetVoid _Fail_Val; ... return _Fail_Val.Return();`, a terminate check on each statement's line).
2. 65 -> 16 hunks: the operator= at 0x00EEB28A is expanded -> restore FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT (the record draft
   had it; b1/b2 dropped it).
3. The CIsThingConscious / CScriptThing destructor split (retail expands ~CIsThingConscious at SetPredicate but calls its nested
   ~CScriptThing, expands ~CScriptThing for the loop temporary, calls it at the exits) -> an inline-budget residue: c2 traces (binl/)
   show T57..T60 give exactly retail's decisions for Main; the default T74 rejects ~CIsThingConscious, T79+ expands the nested dtor,
   T56 and below call the loop temporary's dtor. Per EXTRA_RULES (owner 2026-11-08) a per-row /d2inlT<N>, marked on line 2.
4. `test ah,1; je` at the bar-full test -> write `if(Percentage>=1.0f)`; the spotted timer -> def operand first
   (`pGlobalScriptDef->PickpocketSpottedDurationSeconds*Game->GetConstantFPS()`).
5. Last 2 hunks (one exit-epilogue copy placed after the Percentage else-arm; retail merges that arm's terminate check with the
   IsAlive else-arm at 0x00EEB3F7) -> swap the arms: `if(Percentage>=1.0f){..Finished=true;} else {..spot roll..}`.
6. Pick-any: the out-of-line COMDATs IsAlive 0x004AB130 (LEAF-REFERENCED: the post-loop call) and GetPThing 0x004AAA60 loaded the
   pointer into eax then moved it to ecx -> spell them `!PImp.IsNull() && PImp->IsAlive()` (the landed 0x004AB130 text) and
   `if (PImp.IsNull()) return 0; return PImp->GetPThing();`; both copies are now EQ. Main is unchanged by it.
7. Why T58 and not T57: Main matches at T57..T60 with identical decision lists, but only T58..T60 expand ReleaseData inside the
   ShareData copy (0x007044D0, then EQ). T58 is the smallest N for the leaf plus that copy; T57 matches the leaf alone. One token
   on line 2 / `// Flags:` / payload flags if the coordinator prefers T57.

## Pick-any (pickany_vs_retail.py on the final object, pk/final_pickany.txt): 10 EQ, 3 NEQ, none leaf-referenced
- NEQ 0x00EF7AB0 ~CIsThingConscious (ours 25 bytes: calls ~CScriptThing; retail 84: expands it). Needs ~CScriptThing accepted in that
  COMDAT: T68+ (traces d2_68, t75..t100), where Main rejects ~CIsThingConscious (T61..T78) or over-expands (T79+).
- NEQ 0x00704580 CCountedPointer<CScriptThing>::operator= (ours 27, retail 72: ShareData + ReleaseData expanded): needs T61 (trace
  d2_61), where Main breaks.
- NEQ 0x008AB980 CScriptThing::operator= (ours 29, retail 74: everything expanded): no traced threshold gives it (T61 rejects the
  CCountedPointer operator= there).
  No single /d2inlT reproduces these three together with the leaf, so retail's copies come from other objects' decisions. All three
  owners have reloc_audit RELOCATION_MATCH lines (0x00EF7AB0's also carries RELOC_CONFLICT / RELOC_NAME notes on ??1CBase); the
  link must keep the owners' copies (coordinator: link order).
- pk.py ($S/w22/b24c/0070d940/c9/pk.py) is that row's own hard-coded symbol table, not a general checker; pickany_vs_retail.py covers
  every emitted copy with a retail address.

## Names
- All callee / global spellings are the repo's bound ones (reloc_bindings / landed rows); vland shows no RELOC_NAME. No NAME_FIXES.
- Coordinator note (unverified, not touched): the landed Steal Main 0x00EEBDF0 carries the same `PImp.Data && PImp.Data->IsAlive()`
  inline IsAlive spelling that gave this row a NEQ copy at 0x004AB130; its pick-any copy may be NEQ too.

## History (before the match)
## Evidence used
- Ego_d locals (fw/egod_locals.txt, from pending/2026-11-18_egod2/lane/egod_locals.py): TargetedThing, _Fail_Val;
  block {SpottedTimer, BeenSpotted, Terminated, Percentage, Finished, speech_movie, PauseMyEntitiesPlease, TimerDuration,
  PickpocketTimer, LastSecond, {Second, {Percentile}}, {Percentile}}.
- Text form: the landed sibling Steal Main 0x00EEBDF0 (generated quest-script text: `TRetVoid _Fail_Val`, `return _Fail_Val.Return();`).
  That row matched on its first compile.
- New header hdr/engine/CExpression_PickpocketScript.h (the Steal header form). The repo has no header for this class.

## Residue: the CIsThingConscious / CScriptThing destructor split
Retail does three different things with these destructors:
- It expands ~CIsThingConscious at SetPredicate, but calls the nested ~CScriptThing (0x004AA840) there.
- It expands ~CScriptThing for the loop's GetHeroTargetedThing temporary (0x00EEB2CB..0x00EEB307 equals the 0x004AA840 body).
- It calls ~CScriptThing at every exit path.

c2 inline-decision traces (binl/; diagnostic, not grades) on the b2 source (explicit inline `~CIsThingConscious() { }`):
- Default threshold: ~CIsThingConscious is rejected; the whole destructor is called and the frame shifts by 4.
- /d2inlT75..78: rejected.
- /d2inlT79 and /d2inlT80: accepted, but the nested ~CScriptThing is accepted too.
- /d2inlS20 and /d2inlS40: no effect.
- #pragma inline_depth(1) and (2): no effect.
- An implicit ~CIsThingConscious (opt-in FABLE_RETAIL_CISTHINGCONSCIOUS_IMPLICIT_DTOR, t3): accepted at T74, but the nested
  ~CScriptThing is accepted too.
- Changing the definition order of the ~CScriptThing body (t1, t2): no effect.
Caveat: all of these traces ran without FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT. b1/b2 dropped that define, which the
record draft had. Retail expands the operator= at 0x00EEB28A..0x00EEB2C9.
