# 0x00F0A960 -- MATCHED (B12A run 9): RELOCATION_MATCH, vt PASS (mutation FAILs), vland strict PASS (no WARN / RELOC_ lines); 12 grades
What made it match (symptom -> source form), from the hand838 text DIFFER(2142v1985):
1. predicate CScriptThing copy expanded (retail calls 0x004ABE90) -> repo opt-in FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY + CPREDICATEBASE_NOVTABLE
   (local plain-inline CIsThingAlive ctor dropped): 2142, 53 -> 41 hunks.
2. attack-branch SetScriptingStateGroup(Me) copy expanded (retail calls it) + frame/scheduling -> FableWin for-scope prolog on the main loop
   (`if (false) {} else for (;; Game->NewScriptFrame())`, FableWin 0x0363E872, the only for): DIFFER(2010v1985) 7 hunks.
3. intro-branch MovieBase ctor expanded (retail calls 0x006E7B60, attack site expanded) -> drop MOVIEBASE_FORCEINLINE_CTOR (implicit ctor,
   c2 decides per site): RELOCATION_MATCH. (Lesson: compiler-generated members left implicit.)
Cleanups, all still RELOCATION_MATCH: shared engine/ETextGroupSelectionMethod.h + EScriptingStateGroups.h (ESSG_WANDER_NEAR = 4; the draft's
SCRIPTING_STATE_GROUP_WANDER was invented) + fable_script_def_global.h for the local decls; header FABLE_RETAIL_CBASICSTRING_COMPARE_BODY +
CCHARSTRING_SAVE_SECTION_COMPARE instead of a row-local `template<> inline __declspec(noinline)` Compare (Compare copy EQ 0x00411570).
Kept local: EScriptAIPriority enum (EScriptAIPriority.h is gated by unrelated opt-ins), inline CScriptThing default ctor / dtor (no header
opt-in gives exactly that pair), map ctor/dtor + CP<MovieBase> dtor out-of-line declarations.
Pick-any: MAP_INDEX_DECL_ONLY + TREE_MERASE_DECL_ONLY added (leaf-referenced NEQ 00cd3d2e / 00cd344a gone). Left: ~MovieBase 0x006E7B80
25-byte copy, leaf-referenced, = landed 0x00D62480's at object level (bytes, reloc symbols, select-any) -> 2026-11-24 debt rule, `// Pick-any:`
note; copy-EQ probe DIFFER(1968v1985). Unreferenced NEQ (bound at HEAD, debt): _Rb_tree::clear 00cd3699, CBasicString<char>::operator== 004115a0.
Overlay: hdr/engine/CQ_AmbushTradersScript.h, add-only BANDITCONTACT block (touches A-area script header), README.md.

# 0x00F0A960 CAT_BanditContact::Main -- B12A run 9
Lessons that apply:
1. Old residue = CIsThingAlive / by-value CScriptThing nested-copy blocker (GOTCHAS 786/810/835): retail CALLS 0x004ABE90 inside the inlined
   CIsThingAlive ctor (and at the 5th by-value Me copy) and expands the other copies. Repo now has FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY
   (00ee3140, this lane, run 6) = exactly this form (pair with CSCRIPTTHING_IMPLICIT_COPY + CPREDICATEBASE_NOVTABLE).
2. FableWin first: for-scope prolog (`if (false) {} else for`), exact locals, return structure, implicit members.
3. Codex pass13 probes (16 families) all DIFFER 2047..2176; hand838 2142; record 2015.

## Run 9 follow-up (advisor review)
- Device ablation on the final text: -NOVTABLE DIFFER(1986v1985) 4 hunks; CALLED_THING_COPY -> plain inline ctor DIFFER(1983v1985) 46 hunks:
  both kept, Inline-budget line moved right after Leaf with these numbers.
- Both NF343 copy-EQ texts: D DIFFER(1968v1985), M DIFFER(1968v1985). Local CP<MovieBase> dtor decl + forward class decl -> header
  FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50: RELOCATION_MATCH (adopted, final v2).
- Final regraded RELOCATION_MATCH, vt PASS, vland strict PASS clean; name_gate.py source side all OK (7 FAILs = test mock classes).
- LOCAL_OK (no local class bodies): kept local = EScriptAIPriority enum, inline CScriptThing default ctor / dtor (no header opt-in gives
  exactly that pair), map ctor/dtor out-of-line template declarations (0x00CDBF70 / 0x00CDBFB0).
- Grades this lane: 17.
- Inherited inline opt-ins ablated on the final (one each): WideScreen FORCEINLINE_CTOR 1982, CCHARSTRING_FORCEINLINE_TEXT_EQ 1903, SAVE_SECTION_COMPARE 1978: all kept; marker line updated. Grades this lane: 21 (count_grades.py).
