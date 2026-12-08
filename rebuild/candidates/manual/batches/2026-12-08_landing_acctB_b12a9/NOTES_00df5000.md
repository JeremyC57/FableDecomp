# 0x00DF5000 -- MATCHED (B12A run 9): RELOCATION_MATCH, vt PASS (mutation FAILs), vland strict PASS (no WARN / RELOC_); 8 grades
What made it match: b24e's evidenced p2 (FableWin text + forced push_back) ported onto the repo's header opt-ins that now exist:
FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31 (forceinline push_back) + FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31 (forceinline operator=, original
default ctor) -> RELOCATION_MATCH on the first grade (no overlay; the repo header has the class). Both devices measured on the final text:
-PUSH_BACK DIFFER(3007v3071), -THING_MEMBERS DIFFER(2814v3071). Cleanups (all still match): local EScriptAIPriority enum instead of
`#define FABLE_RETAIL_PHASE1_ARCHER_PASS26` (an unrelated opt-in used only to unlock EScriptAIPriority.h); local ~CScriptThing ->
EMPTY_SCRIPT_THING_CLEANUP_PASS31; (EMusicSetType)0x17 -> MUSIC_SET_BOSS. Pick-any: MAP_INDEX / TREE_MERASE decl-only + local decl-only
vector<CScriptThing>::_M_insert_overflow (header GROW_EXTERNAL_PASS30 needs vector before CScriptThing.h): no leaf-referenced NEQ left;
unreferenced NEQ (bound at HEAD, debt): ~MovieBase 006e7b80 (= landed 0x00D62480 copy), _Rb_tree::clear 00cd3699, CP<STB>::ReleaseData 007e70e0.
name_gate: source side all OK (8 FAILs = the self-contained test's mock classes).
COORDINATOR: the repo header also carries an in-class PhaseOne body (FABLE_RETAIL_KRAKEN_PHASE_ONE_PASS31, "Inferred: FableWin marks
PhaseOne inline"; AUTH30 R1 route). This hand-back is the out-of-line definition on the header's default declaration; the header body uses
`if (true) { for ... }` where FableWin has the for-scope prolog. Choose the route; the R1 route needs an emission scaffold for a non-virtual inline.
LOCAL_OK (no local class bodies): EScriptAIPriority enum; decl-only specializations (CP<MovieBase> dtor 0x006E7AB0, ~map 0x00CDBFB0,
~vector 0x008AC970, _M_insert_overflow 0x008AD5F0).

# 0x00DF5000 CQ_TentacleKrakenBossFightScript::PhaseOne -- B12A run 9
Lessons that apply (b24e NOTES/ESCALATE, EXTRA_RULES 2026-11-08 / 2026-11-27 R1):
1. FableWin text (c1/v4): TRetVoid exits, for-scope `if (false) {} else for (long i ...)` both loops, PDB local names.
2. Residue = inline budget only: 4 CScriptThing::operator= + vector<CScriptThing>::push_back called, retail expands; no /d2inlT separates
   them from ~CScriptThing (dtor cheaper). v9 forceinline operator= (26 landed rows) leaves push_back; p2 (+forced push_back) = fg RELOCATION_MATCH.
3. Repo now has header opt-ins FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31 (forceinline push_back, "Retail 00DF5000 expands") and
   FABLE_RETAIL_KRAKEN_THING_MEMBERS_PASS31 (ctor + forceinline operator=, "PhaseOne expands all four assignments") and an in-class
   PhaseOne body FABLE_RETAIL_KRAKEN_PHASE_ONE_PASS31 (Inferred: FableWin marks PhaseOne inline).
4. Owner 2026-11-08: pure inline-budget residues may use an inline control (preference 3: forceinline scoped).
- Run 9 later: inherited opt-ins ablated on the final: WideScreen FORCEINLINE_CTOR not needed (removed -> RELOCATION_MATCH; final v3),
  STB FORCEINLINE_ASSIGN needed (DIFFER(3007v3071)). Final v3 regraded, vt PASS, vland strict PASS clean, pick-any unchanged. Grades: 11 (count_grades.py).
