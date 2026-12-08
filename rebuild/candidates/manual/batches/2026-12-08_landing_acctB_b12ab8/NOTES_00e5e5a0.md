# 00e5e5a0 NScript::CV_BodyGuardScript::MakeHenchmanPerformIdleComment -- RUN 9 (B12B): MATCHED, RELOCATION_MATCH, 5 grades (b0 b1 b1 b2 b3)
What made it match (symptom -> source form):
- Lessons applied: run-842 park = per-site ~CScriptThing inline split (T60 meter); B24 brief: FableWin's VC6 for-scope macro changes
  c2's block frequencies and so its inline decisions; FableWin statement order first.
- per-site ~CScriptThing split (b0 DIFFER(1594v1580) h22) -> FableWin's for-scope macro on both loops, `if (0) ; else for (...)`
  (FableWin xor eax,eax / je / jmp at 0x0399FB1A and 0x0399FC9E): b1 DIFFER(1577v1580) h3. No inline control / flag needed.
- shared `return false` epilogue placed after the first loop (ours) vs last (retail) -> FableWin's ending: the idle branch ends with
  `return true;`, the function with `return false;` (FableWin `xor al,al` at 0x039A00C8, the target of the idle-timer test's je). This
  is also a behaviour fix: the draft returned true while the idle timer was running. b2 RELOCATION_MATCH.
- b3 = b2 respelled `if(false){} else for` (the landed precedent 006b97e0) with a `// Loop form:` line 3: RELOCATION_MATCH (same bytes).
Final: 00e5e5a0.cpp (= v/b3.cpp), test 00e5e5a0_test.cpp (prior 842 test with the corrected ending) vt PASS,
  payload.json + oracle.tsv, vland strict PASS, no WARN / RELOC_. Pick-any: leaf-referenced copies all EQ (CCounter::operator> 0x00D90670,
  CCountedPointer<CScriptThing> copy 0x00704430, CScriptThing copy / default ctor / dtor / GetDataString, vector::operator[] 0x00CD1FB1);
  NEQ ??8?$CBasicString@D@@QBE_NPBD@Z 0x004115A0 not leaf-referenced (debt, bound at HEAD).
No header overlay. Row-local inline bodies (CTimer::operator= / GetTime / operator==, CCounter, CScriptThing ctors / dtor / GetDataString)
  are the draft's, as in 76 / 165 landed NScript rows; coordinator may want them moved to the CTimer.h / CScriptThing.h opt-ins.
EXTRA_RULES: no Inferred statement (the loop form is FableWin-evidenced on both loops, marked `// Loop form:` as in 006b97e0), no bracket, no pick-any hold, no Inline-budget line (for-scope macro only), no R3 duplicate.
Retail-form doubt: FableWin's `rand()%4` test computes `!(x)` then jne (neg/sbb/add 1): the retail source may be spelled as a negated test;
  bytes are identical for `&& rand()%4`.
