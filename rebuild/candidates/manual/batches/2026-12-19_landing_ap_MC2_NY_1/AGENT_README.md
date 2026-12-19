# MC2_NY_1: CQ_HobbeCaveScript::CNymph::Main 0x00D93C30

Gate: (origin/FullDecomp aff44cca7d, 2026-12-19): KIT_MC2_NY_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 30 NOADDR 44 NEQ 0 (5 PK_DEBT copies object-identical to the landed emitters); vtgate2 1 object, 1 as recorded in
VT_ACCEPT; strong-definition pre-check 0 clashes, 1 identical copy of a NODUPLICATES home fixed next (HOME_FIX_NEXT.txt 0x004AA8B0);
link 0 LNK2005/LNK1169; moves 1/1. Log: logs/land_check.log.

## The row
- 0x00D93C30 ?Main@CNymph@CQ_HobbeCaveScript@NScript@@EAEXXZ, 7386 B, RELOCATION_MATCH at the base flags (`/O2 /Oy /W3`), test PASS.
  Ego_r.pdb 0x00DBC240 + FableWin.pdb 0x037CBE50; slot 1 of the entity vtable 0x012D5A00 that the landed Alloc 0x00D8FE30 stores.
  No Codex pass 33 source exists for it. Written from the retail bytes with the FableWin Debug body as the donor for statement order.
- Compiles to the match, 5 shapes: (n1) `while (!hit)` outer loop with the hostile arm after it, 7335 B, 511 lines off; (n2) `for (;;) { if
  (hit) break; }`, 7302 B, 330 off; (n3) the donor's shape: the frame loop `if (false) {} else for (;; NewScriptFrame())` with the terminate
  check first and the hostile arm inside it, both follower loops with the same head, `found` set before the follower copy, 7306 B, 317 off
  (what was left: the name tests called CBasicString<char>::operator== out of line); (n4) the equality expanded
  (FABLE_RETAIL_CBASICSTRING_TEXT_EQ_COMPARE_ZERO): RELOCATION_MATCH, but its standalone operator== copy was 19 B against retail's 88;
  (n9) with FABLE_RETAIL_CBASICSTRING_COMPARE_BODY + FABLE_RETAIL_BEARDY_ORIGINAL_TEXT_COMPARISON_PASS27 (the landed idiom of 0x00E01900):
  RELOCATION_MATCH and both the 0x004115A0 and 0x00411570 copies EQ.
- `if (false) {} else for` loop heads, each with its donor address in the source (standing rule): the frame loop FableWin 0x037CC055, the
  cut-scene follower loop 0x037CCEF9, the talk follower loop 0x037CE3F5; all three show `xor ecx,ecx ; je`.
- Inline-budget levers (line 3): the CIsThingAlive temporary's dtor FABLE_FORCEINLINE under `#pragma inline_depth(1)` (the landed idiom of
  0x00D92940 / 0x00DA71E0; without it the leaf is 23 lines off), and the forced-inline equality above.
- PK_DEBT (EXTRA_RULES 2026-11-24): the four map<CCharString,STB> copies (ReleaseData, ~pair, _M_erase, clear) are object-identical to landed
  0x00D4A270's, and ??_GCIsThingAlive (46 B, member dtor expanded) to landed 0x00DA71E0's. Checked with comdat_cmp. The same five as MC2_GR_1.
- Header: engine/CQ_HobbeCaveScript.h gains the guarded, add-only opt-in FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CNYMPH_MAIN (Ego_r.pdb CNymph, 32 bytes:
  ParentClass, PMasterData, AttackWarning; private Main / Init / OnPredicateFail declarations; GetMasterData, FableWin.pdb 0x037CBE30; pinned
  size assert 0x20 with FABLE_STATIC_ASSERT_AT). No existing line changes.

## Names
- PDB spellings throughout (Ego_r CNymph members; quest BanditHitCount / NymphAngry / DoneIntro / BratInCutscene / ReleaseBrat; master data
  HobbeCaveInnocentSacrificed; script def HC_SacrificeToNymphExperienceGain / HC_SacrificeToNymphMoralityLoss). Locals followers, sacrifice,
  found, answer, conversation, effect and the NY_ macro names are descriptive. No NAME_FIXES.

## Vtable gate
- VT_ACCEPT (1 line): vtgate2 finds no RTTI for the NScript predicate tables this TU emits (CIsThingAlive, CPredicateBase). vtnortti
  (logs/vtnortti_00d93c30.txt) reads CPredicateBase and the four engine tables OK. Slot 2 of the CIsThingAlive table reads BAD only
  because its ??_G is the booked 46-byte PK_DEBT copy, object-identical to the landed emitter 0x00DA71E0's (standing ruling, as MC2_GR_1).
  logs/vt_00d93c30.expected is the recorded vtgate2 verdict.

## Home fixed next
- CScriptThing::GetName 0x004AA8B0 (slot 1): retail inlines it in this Main; FABLE_RETAIL_CSCRIPTTHING_INLINE_NAME_PASS33 (already in HEAD, used by
  five landed rows) gives the in-class body, so the TU also emits a pick-any copy. With FABLE_RETAIL_CSCRIPTTHING_PROTECTED_NULLSTRING_PASS32
  (the home's own NullString spelling) that copy is comdat_cmp identical to the home's in size, bytes and relocation; only the selection differs
  (home NODUPLICATES, copy pick-any). Per EXTRA_RULES "A caller copy identical to a NODUPLICATES home", HOME_FIX_NEXT.txt lists 0x004AA8B0
  (the MC2_WA_1 precedent for 0x004AB060). The home change itself is a rule 3 slot and is not in this kit.

## Landing
- Queue subject: `land: MC2_NY_1, the Hobbe Cave nymph gets her main loop, 1 row (missing-code kit MC2_NY_1)`
- Body: `Adds CQ_HobbeCaveScript::CNymph::Main 0x00D93C30 (Ego_r + FableWin; 7386 bytes): she turns hostile when the hero or two bandit hits strike her, warns after the first bandit hit, plays the entrance cut-scene once and asks for a follower as a sacrifice to release the boy. RELOCATION_MATCH with a passing behaviour test, written from the retail bytes with the FableWin Debug body as the donor for the loop shapes. engine/CQ_HobbeCaveScript.h gains the guarded CNymph declarations.`
