# MC2_GR_1: CQ_HobbeCaveScript::CGranny::Main 0x00D92940

Gate (origin/FullDecomp fb7094f780, 2026-12-19): KIT_MC2_GR_1_GATES_PASS. regrade 1/1 RELOCATION_MATCH with PASS (strict headers +
strict leaf); pk_all EQ 25 NOADDR 28 NEQ 0 (7 PK_DEBT copies object-identical to the landed emitters); vtgate2 1 object, 1 as recorded in
VT_ACCEPT; link 0 LNK2005/LNK1169; moves 1/1.

## The row
- 0x00D92940 ?Main@CGranny@CQ_HobbeCaveScript@NScript@@EAEXXZ, 4842 B, RELOCATION_MATCH at the base flags (`/O2 /Oy /W3`), test PASS.
  Ego_r.pdb 0x00DBAA20 + FableWin.pdb 0x037C8880; slot 1 of the entity vtable 0x012D59E8 that the landed Alloc 0x00D8FC70 stores. Second of the
  11 huge script Mains. Written fresh from the retail bytes (FableWin donor for the statement order); every callee is a landed row.
- Compiles to the match, 7: (a) first draft 4711 B; (b) the missing SetQuestCardObjective tail and the inline predicate dtor, 4887 B; (c) `break`
  after the outro, 4839 B, frame equal; (d) do/while outer loop, 4823 B (dropped); (e) outro arm first (`if (James alive) { ...; break; }`), 4826 B,
  8 lines off; (f) FABLE_FORCEINLINE predicate dtor, 4888 B (member dtor over-expanded); (g) the same under `#pragma inline_depth(1)`: RELOCATION_MATCH.
- Inline-budget levers (line 2): `#pragma auto_inline(off)` on the CCountedPointer<CScriptGameResourceObjectMovieBase> dtor (the landed idiom
  of 0x00D524A0 / 0x00E801A0 / 0x00D4DEA0); the CIsThingAlive dtor FABLE_FORCEINLINE under `#pragma inline_depth(1)`, the body and pragma of the
  header's FABLE_RETAIL_MINION_GUARD_CHATTER_PASS29 block (that block cannot be opted into here: it needs ~CScriptThing defined before the
  header, which this TU defines after it, as the landed script Mains do).
- PK_DEBT (EXTRA_RULES 2026-11-24): the movie dtor / deleting dtor copies are object-identical to landed 0x00D524A0's; the four
  map<CCharString,STB> copies to landed 0x00D4A270's; ??_GCIsThingAlive (46 B, member dtor expanded) to landed 0x00DA71E0's (GuardChatter,
  the same inline_depth(1) dtor). ~CPredicateBase is the booked no-home copy, identical to its emitter 0x00E799F0. All checked with comdat_cmp.
- VT_ACCEPT (logs/vt_00d92940.expected): slot 0 of ??_7CScriptGameResourceObjectMovieBase reads BAD only because its ??_G is the 46-byte debt
  copy above (main's 2026-12-19 ruling; precedents r05, a11_d9c680, a11_ddd430, MC2_FO_1, MC2_BKL_1). The auto_inline lever is what gives the
  leaf its 0x006E7AB0 calls; the debt copy follows from it.
- Header: engine/CQ_HobbeCaveScript.h gains the guarded, add-only opt-in FABLE_RETAIL_CQ_HOBBECAVESCRIPT_CGRANNY_MAIN (Ego_r.pdb CGranny,
  40 bytes, private Main / Init / OnPersist / OnPredicateFail declarations; pinned size assert 0x28); no existing line changes.

## Names
- PDB spellings throughout (Ego_r CGranny members, quest BratReturned / ReleaseBrat / MissionSucceeded). Locals house, door, inHouse,
  conversation, jamesWasInHouse, saidComingTowards are descriptive. No NAME_FIXES.

## Landing
- Queue subject: `land: MC2_GR_1, Granny's main loop in the Hobbe Cave quest gets its body, 1 row (missing-code kit MC2_GR_1)`
- Body: `Adds CQ_HobbeCaveScript::CGranny::Main 0x00D92940 (Ego_r + FableWin): the door and doorstep waits, the intro cut-scene and objective, the repeat and outro lines that return the boy, and the closing commentary while James walks home, RELOCATION_MATCH with a passing test. The header gains the CGranny layout as a guarded opt-in.`
