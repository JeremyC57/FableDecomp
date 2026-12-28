// NScript::CPersonalScript_EmptyScript::COpinionMan::Main() -- the hero-guide "opinion man": filter on Me and the HeroGuideDude, then every time the hero talks to him toggle whether the hero guide shows the quest cards when spoken to
// Leaf: ?Main@COpinionMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Revisit: inline-depth -- byte-exact, but reached with #pragma inline_depth regions retail most likely never wrote; redo pragma-free once the retail mechanism is found (owner 2026-11-02; docs/pipeline/INLINE_DEPTH_REVISIT.md).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF7800, 627 bytes (+ int3 padding); referenced from the COpinionMan
//   vtable 0x012F63B8 (same script TU as the landed CCham::Main 0x00EF84D0).
// Callees: CCharString 0x0099EBF0 / 0x0099EAE0, CScriptThing dtor 0x004AA840 (out of line at two exits, inline at three)
//   and copy 0x004ABE90, CBaseClass dtor 0x0099A2E0, operator delete 0x00BFE9BC, CPredicate_And<CIsThing,CIsThingAlive>
//   ctor 0x00EF7B50, ~CIsThing 0x00EF7AB0 (the landed CScriptThingFunctor_00ef7ab0 dtor), ~CIsThingAlive 0x00E241B0,
//   SetPredicate 0x00F35B10, IsActiveThreadTerminating 0x00F35B30; CScriptThing slot 27 MsgIsTalkedToBy; GameCalls
//   slots 7 NewScriptFrame, 72 GetThingWithScriptName, 544 SetHeroGuideToShowQuestCardsWhenSpokenTo.
// Data: "HeroGuideDude" 0x012F6824, "SCRIPT_NAME_HERO" 0x0125D1C8; vtables CIsThing 0x012C2FE8, CIsThingAlive
//   0x012C32F0, the predicate base 0x012C2FF4, CPredicate_And<CIsThing,CIsThingAlive> 0x012F6818.
// Layout: Ego_r.pdb COpinionMan (28 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: ~CScriptThing is __forceinline and `#pragma inline_depth(0)` wraps exactly the two exits retail calls out of
//   line; the toggle flag is a bool local flipped with `!`; the talk loop is `for (;;) { if (terminating) return; ...}`
//   so the loop-exit expansion jumps into the shared delete tail of the inner-loop exit (retail block order).
//   Predicate (RST2 advisor): the And comes from an inline by-value `And(a, b)` factory (as the landed CCham::Main;
//   the argument address is re-taken, `lea eax,[esp+40h]`). The CIsThing temporary's dtor is expanded inline (own
//   vtable, ~CScriptThing CALLED out of line, base vtable cached in ebx and reused for the And temporary) while the
//   And's member CIsThing goes through the out-of-line copy 0x00EF7AB0 (CIsThingStored). The temporary's CScriptThing
//   sits in a CHeldThing holder whose class definition is wrapped in `#pragma inline_depth(0)`: the holder's inline
//   dtor still expands into ~CIsThing, but calls made from inside the depth-0 body (the forceinline ~CScriptThing)
//   stay out of line, through CScriptThing's own 0x004AA840 symbol. Wrapping CIsThing itself in depth 0 also blocks
//   its implicit CPredicateBase ctor/dtor (643v627), so the region goes one level down. No shadow class: every
//   retail address binds one mangled name.
// Naming wave 35: identity reg 00ef02d2 "OpinionMan" in 00ef0090; Alloc 00ef3660; vtable 012f63b4 slot 1; PDB ?Main@COpinionMan@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified COpinionMan::Main (wave3/labels_alloc.tsv); PDB ?Main@COpinionMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@COpinionMan@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
// TU: thin row of 0x00EF84D0 (register_scripts.obj); included below with no code of its own.
#include "../src/compiled/00/ef/NScriptCPersonalScriptEmptyScriptCFollower_Main_00ef84d0.cpp"
