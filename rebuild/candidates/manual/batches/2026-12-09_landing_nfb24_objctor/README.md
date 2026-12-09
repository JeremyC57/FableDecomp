# Landing nfb24_objctor (2026-12-09): 0x00C4CF20 is the CCodaObject constructor; seven callers ported calls-only

Agent NFB24 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB24.md`, SalSw wave), coordinator account A. Agent README: AGENT_README.md.
This is the prerequisite of the Release / dtor / ctor unit (0x00C5B1A0), not the unit.

- Respell: 0x00C4CF20 `??0CBase_00c4cf20@@QAE@XZ` -> `??0CCodaObject@@QAE@XZ` (SDK 2.10 Object.obj COMDAT byte-identical, 17 bytes;
  basis one-source:gamecoda-sdk, descriptive line added).
- Calls-only ports, selves unchanged: 0x00C3C590, 0x00C3CE50, 0x00C3CEA0, 0x00C3DCD0, 0x00C3DDE0, 0x00C42D60, 0x00C59BA0.
  The eighth caller 0x00C596A0 stays out (T3 hold nf370); it has no table line for 0x00C4CF20.
- Header `engine/CCodaObject.h`: opt-in `FABLE_RETAIL_CCODAOBJECT_CTOR` (declares the ctor; a TU that defines it does not see the nine
  stand-in Is* virtuals). The default branch is unchanged for every TU that does not define the macro (0 landed files do). Coordinator ppid
  (direct + one level, 33 files): differ_raw=0; agent ppid over all 16,810 transitive includers: 16,799 same, 11 differ only in a `__FILE__`
  path string of the method's symlink copy (logs/ppid.txt).
- Tables: 5 deletes + 1 add; by hand 1 delete (stale `??0C3DAnimationBlendState@@QAE@XZ 00c59ba0`, witness 00c72600).
  T3: the nf348x line for 0x00C59BA0 is resolved by that delete and removed from naming/T3_PORT_QUEUE.tsv.
- Gates: pre PASS; lander 8 landed, 0 held; multi-target 21 -> 21; tracker exactly the 3 expected moves (00c4cf20, 012b8778 split_unknown ->
  agree_descriptive; 00c59ba0 split_fixable -> agree_unverified); pk --leaf OK (0 NEQ).
- Witness: control 16 of 17. The miss `??_7CMorphAction_00c3dde0@@6B@ 012b5a84` (witness 00c3dde0) is accepted as debt that predates the run:
  the HEAD source of 0x00C3DDE0 already names the class CListenerState (checked with `git show HEAD:`), so the line was stale before the
  port (F-NFB24-7). It goes with a listener-class respell cut. The three derived add lines (DERIVED_NOT_APPLIED.tsv: `??_7CListenerState@@6B@`
  and two made-up data spellings) are not applied: they would add second spellings.
- Also in this commit: the descriptive note of 0x00C5A9D0 now says call site 0x00C5B449 is in the unlanded 0x00C5B440 (F-NFB24-8).
