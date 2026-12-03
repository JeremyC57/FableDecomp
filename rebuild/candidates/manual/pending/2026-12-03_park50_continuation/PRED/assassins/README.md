# Unit assassins (P50PRED, park50 round 2, 2026-12-03, base HEAD d126d2b44d)

Land with land_all: two NEW rows plus four landed co-rows re-sourced, and HEADERS_assassins.diff (add-only, 232 added, 0 removed).
Source: account B's 2026-12-02_park50/assassin-unit (treated as untrusted; every text re-read and re-graded here).

| address | row | kind | grade (ns / strict) | test |
|---|---|---|---|---|
| 0x00D05A60 | NScript::CQ_BanditCampBossBattleScript::CAssassin2::Main | NEW | RELOCATION_MATCH / RELOCATION_MATCH | PASS |
| 0x00D06130 | NScript::CQ_BanditCampBossBattleScript::CAssassin3::Main | NEW | RELOCATION_MATCH / RELOCATION_MATCH | PASS |
| 0x00D05910 | CAssassin2::Alloc | landed, re-sourced | RELOCATION_MATCH / RELOCATION_MATCH | PASS |
| 0x00D059B0 | CAssassin2::GetParentScript | landed, re-sourced | MATCH / MATCH | PASS |
| 0x00D05FE0 | CAssassin3::Alloc | landed, re-sourced | RELOCATION_MATCH / RELOCATION_MATCH | PASS |
| 0x00D06080 | CAssassin3::GetParentScript | landed, re-sourced | MATCH / MATCH | PASS |

## What changes
- **Header opt-in FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30** (engine/CQ_BanditCampBossBattleScript.h): CAssassin2 / CAssassin3
  ctor, Alloc, GetParentScript and Main defined in the class. Evidence in the block comment: Ego_d.pdb and FableWin.pdb line records put
  both Main bodies in q_banditcampbossbattle.hpp (lines 997-1037 / 1053-1092) after the one-line boilerplate. FableWin register_scripts.obj
  S_FRAMEPROC marks Main, Alloc, the ctor, GetParentScript and Init inline. Its own LoadDataFromMarker / ConsolePlayCutscene /
  RegisterScripts are not marked; that is the control.
- **engine/CIsThingAlive.h**: an inline `~CIsThingAlive() {}` under the same macro. This is account B's plain block. The landed OWNER_P50
  block (inline_depth(1)) was probed instead and gives Main DIFFER 1400v1400, so the plain block was kept.
- **Constructor declaration for the tests:** account B widened the GATE2 `#ifdef` to also cover FABLE_RETAIL_ASSASSIN2_PARENT_DECL_PASS29,
  which only the tests define. That edit is rewritten here as a separate added block, `#if PARENT_DECL && !GATE2`, so the diff is add-only.
  cl /EP output is identical before and after the rewrite for both Main tests, and identical HEAD v overlay for the landed GATE2 test
  0x00D0D910 (evidence/ep/EP.txt).
- **Rows:** all six rows have the same TU text and differ only in the description and Leaf lines. The TU is a registration harness: an
  anonymous-namespace `GetAssassinAlloc()` takes `&CAssassin2::Alloc`, and the vtable then emits the inline members. It carries
  `// Fidelity: scaffolding` and a Pick-any debt line. HEAD's Alloc / GetParentScript sources are replaced. At HEAD the GetParentScript
  objects also define a strong Alloc, which is an LNK2005 against the Alloc rows (evidence/link/link_asn0.txt).
- **Tests:** account B's 10,404-case fixtures for the Mains. Each co-row test includes its Main test, and the Main tests sit in
  tests/00/d0/ so the relative include resolves. The GetParentScript tests print the catalog PassPattern `PASS_00d059b0` / `PASS_00d06080`, as at HEAD. My first copy changed it to
  `<addr>_TEST PASS` and the lander's recheck caught it (behaviour FAIL); it is restored, and mk.py now takes the catalog pattern for landed rows. The 00d06130 test has
  `#pragma inline_depth(2)` / `()` around a test-local FABLE_FORCEINLINE ~CIsThingAlive. That is account B's test text compiled at /Od,
  and it is not in any row.

## Gates (all at HEAD d126d2b44d, no LANDING_IN_PROGRESS; logs in evidence/grade)
- vland non-strict and strict: see the table (FINAL_GATES.txt; RL=1 --recheck-landed).
- name_gate: NAME_GATE PASS on all six rows.
- Purity: genuine for every source and test, with asm=0, volatile=0, no baked addresses and no pragmas in rows (PURITY.txt). The header
  diff has no asm or volatile.
- pk_all --leaf (land_check form, --merge-anon --fold-eg): Mains 8 EQ / 12 NOADDR, Allocs 7 EQ / 13 NOADDR, GetParentScript 8 EQ /
  12 NOADDR, and **0 NEQ** everywhere. NOADDR copies:
  - CCPPointerInfo ctor, ~CCountedPointer<CScriptThing>, the CEntityScriptBase ctor / ??_G, the CAssassin ctor / ??_G, and the ??_G of
    MovieBase / CIsThingAlive / CPredicateBase;
  - the in-class Main / GetParentScript copies in the other co-row objects, which become same-text EQ once the Mains land;
  - **??_GCScriptGameResourceObjectScriptedThingBase (30 bytes)**, booked as debt below;
  - the anonymous harness.
- Negative controls, header mutants run through vland ns (evidence/negctl):
  - m1, CAssassin2 `AssassinsUnderAttack = true` changed to `false`: DIFFER + FAIL;
  - m2, CAssassin2 `"..._INTRO"` changed to `"..._REPEAT"`: bytes still RELOCATION_MATCH (relocated literal), **test FAIL**;
  - m3, CAssassin3 `AssassinsUnderAttack = true` changed to `false`: DIFFER + FAIL.
- Header includer closure: no landed source or test defines FABLE_RETAIL_BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30 or
  FABLE_RETAIL_ASSASSIN2_PARENT_DECL_PASS29 (grep census). Every includer therefore preprocesses identically; the EP check above was run on one
  of the 4 landed GATE2 includers, 0x00D0D910. objeq sample, HEAD v HEADERS overlay: 0x00D04AE0 (CAssassin1 Main) OBJEQ, 0x00D038E0 (script Main)
  OBJEQ, 0x00E241B0 (CIsThingAlive owner) OBJEQ modulo the anonymous-namespace token.
- Relocation pairs (evidence/relpairs): Mains 19 pairs, Allocs 5, GetParentScript 0. All are present in the table except the two
  vtables `??_7CAssassin2@CQ_BanditCampBossBattleScript@NScript@@6B@` 0x012C8D28 and `??_7CAssassin3@...` 0x012C8D84 (NEW, 0 other
  spellings at either target; both names are in the Ego_d carved set). TABLE_CHANGES.tsv lists them; land_all / verify_and_land record them.
- Definer link (evidence/link): HEAD set (00e50fd0, 00ea2720, 007e7520 and the four HEAD co-row objects) has **2 duplicates**: the strong
  Alloc in 00d059b0.obj v 00d05910.obj, and in 00d06080.obj v 00d05fe0.obj. Unit set (the same three landed definers plus the six unit
  objects) has **0 duplicates**.
- Tracker (evidence/trk, EXPECTED.txt written first): H (sandbox at HEAD) equals BASE_latest.json exactly (agree_pdb 33,062, 0 status
  differences: base_vs_H.txt). H -> U: **4 moves**: 0x00D05A60, 0x00D06130, 0x012C8D28 and 0x012C8D84 go from none to agree_pdb.
  There are 0 changed and 0 new or wider splits. EXPECTED.txt predicted the two Main moves and at most a new record for the vtables;
  both vtables in fact resolve to agree_pdb (one-PDB name, Ego_d), so U has agree_pdb 33,066.
- T3_PULL: 13 T3_PORT_QUEUE lines name relocation targets of the unit objects (0x007E74D0, 0x004AA840, ...). None names a unit row,
  so there is no action.

## R-LINKORDER-1 debt (R-P50HELD-2): ??_GCScriptGameResourceObjectScriptedThingBase, all four conditions
1. **Compiler-generated:** `??_G` scalar deleting destructor, reached only through the CScriptGameResourceObjectScriptedThingBase vtable,
   which Main's inline seh_me construction emits.
2. **Retail's own bytes prove the cause** (evidence/stb_00d05a60.dis, stb_00d06130.dis, stb_007e7520.dis):
   - retail Main stores the ScriptedThingBase vtable 0x0127094C (at 0x00D05AC4 / 0x00D06194), so its TU emitted that vtable and its
     ??_G;
   - retail Main calls the out-of-line destructor 0x007E74D0 (for example at 0x00D05B79) instead of inlining it, so that TU's ??_G is
     the 30-byte call form;
   - retail vtable 0x0127094C slot 0 is 0x007E7520, an 87-byte copy with the destructor inlined, so the linker kept another TU's copy.
3. **The EQ copy is landed pick-any and the definer link adds 0:**
   - landed 0x00E50FD0's HEAD object emits the 87-byte copy, masked-EQ to 0x007E7520 (4 relocations: operator delete, the
     ScriptGameResourceObjectBase vtable, ~CBaseObject), selection Any (stb_00e50fd0.dis, mcmp.py);
   - this unit's 30-byte copy is disassembly- and relocation-identical to landed 0x00EA2720's copy (Any), so it is not a new form;
   - unit definer link: 0 duplicates.
4. **No single-TU form gives both:**
   - my probe (implicit ScriptedThingBase dtor): Main about 1491 bytes and the ??_G 46 bytes, both NEQ;
   - account B's measurements (assassin-unit SCRIPTED_THING_DTOR.md): an implicit dtor plus an inline counted-pointer dtor gives the
     ??_G 87 EQ but Main 1381 (DIFFER); an ordinary out-of-line dtor gives 72 / 93.
   - Retail Main needs the call form and the retail ??_G needs the inlined form, and one TU cannot have both.
- land_check reads the copy NOADDR n/n because 0x007E7520 is landed under the stand-in `??_GCScriptGameResourceObjectScriptedThingBaseRetail`
  (rtti_conflict), so it is a note (R524-1), not a hold. DEBT.tsv books it on both Mains.
- Follow-up (not in this unit): respelling owner 0x007E7520 to the RTTI name `??_GCScriptGameResourceObjectScriptedThingBase@@UAEPAXI@Z`
  would make pk read this copy as NEQ against an address. The debt line then still applies under the same four conditions.

## Locks
P50PRED holds 00d05a60, 00d06130, 00d05910, 00d059b0, 00d05fe0 and 00d06080; release them at landing.
