# 0x00DC93F0 -- MATCHED (B12A run 9): RELOCATION_MATCH, vt PASS, vland strict PASS (no WARN / RELOC_ lines)
What made it match (symptom -> source form): 3 implicit STB operator= sites called at sc 74 = default c2 threshold (retail expands)
-> per-row flag /d2inlT75 (owner 2026-11-08 inline control, preference 2; smallest N: T74 = stock DIFFER(4269v4507)) on b24b's
FableWin-text base (for-scope prolog both loops, cut_scene, count). Final: $W/00dc93f0.cpp, test $W/00dc93f0_test.cpp.
- Ablations under T75: local ~CScriptThing -> header opt-in FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31 (same bytes);
  dropping the CSpawnedFunc1 inline_depth(0) device -> DIFFER(4590v4507) (kept); EScriptAIPriority.h is gated by unrelated opt-ins
  (local enum kept, as 392 landed rows).
- Pick-any: added FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY + FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY (leaf-referenced NEQ 00cd3d2e / 00cd344a
  gone, still RELOCATION_MATCH). Left: ~MovieBase 0x006E7B80 25-byte call-form copy, leaf-referenced, identical at object level to landed
  0x00D62480's (bytes, reloc symbols, select-any) -> 2026-11-24 debt rule (as 0x00ED8680), `// Pick-any:` note in source; copy-EQ probe
  (no CP<MovieBase> out-of-line decl) = copy EQ but Main DIFFER(4536v4507). Unreferenced NEQ: _Rb_tree::clear 00cd3699 and
  CP<STB>::ReleaseData 007e70e0 (identical to 00d6d080's copies), ~CSpawnedFuncBase 00cdd4c0 (76 B). Lander: add 00DC93F0 as an emitter on the
  ~MovieBase T3 line.

# 0x00DC93F0 CSecretPassageSkeleton::Main -- B12A run 9 notes
Lessons that apply (from b24b NOTES/ESCALATE, GOTCHAS 374, EXTRA_RULES 2026-11-08):
1. FableWin text is the base (b24b/b9/d2.cpp): both for loops `if (false) {} else for`, cut_scene, count -> ~MovieBase map = retail.
2. Only residue: 3 implicit ??4CScriptGameResourceObjectScriptedThingBase sites at f .7910, sc 74 = threshold T 74 (expand iff sc < T) -> called; retail expands.
3. Forcing exactly those 3 sites (c2 override) = RELOCATION_MATCH: a pure inline-budget residue.
4. Owner 2026-11-08: inline-budget residues may use an inline control; per-row /d2inlT<N> flag is preference 2 (source untouched).
5. /d2inlT34/37/39 were measured only on the OLD r0 base (negative there); never on the FableWin base. T is the score threshold (GOTCHAS 374).

## Run 9 follow-up (advisor review)
- k1 (no `bool cut_scene`) under T75 = RELOCATION_MATCH too: kept (FableWin.pdb local, Inferred note); lander may drop it.
- Both NF343 copy-EQ texts measured: D (decl removed) DIFFER(4536v4507), M (inline decl + body at row end) DIFFER(4536v4507).
- Local CP<MovieBase> dtor decl -> header FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50: RELOCATION_MATCH (adopted; final v2).
- Final regraded RELOCATION_MATCH, vt PASS, vland strict PASS clean, pick-any as above. name_gate.py: source side only FAIL = 0x00CD344A
  _M_erase split_unknown (landed stand-in spellings; NAME_FIXES.tsv); the other 8 FAILs are the self-contained test's mock classes.
- LOCAL_OK (no local class bodies): kept local = EScriptAIPriority enum (EScriptAIPriority.h gated by unrelated opt-ins), the
  row-local inline_depth(0) FABLE_FORCEINLINE CSpawnedFunc1 ctor specialization (Inline-budget device; as 5 landed rows).
- Grades this lane: 12.
