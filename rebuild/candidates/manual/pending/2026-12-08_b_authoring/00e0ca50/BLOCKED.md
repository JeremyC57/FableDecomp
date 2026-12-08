# 00e0ca50 CUndeadRisingFirefly::Main -- BLOCKED (object mode / ruling), B12A 2026-12-08, 1 grade
Regrade today: AUTH30 c0 (v/c0.cpp) + park50 overlay (hdr/engine/CQ_UndeadRisingScript.h) = RELOCATION_MATCH 1223.
pk_all --row-length=1223: the only non-EQ copy is ??4CScriptThing 51 v 74 at 0x008AB980, leaf=y reach=y (leaf-called).
Why it is outside a row's reach:
- The 1223-byte leaf needs CScriptThing::operator= expanded at two sites and called at one. c0 gets that split only by defining the
  row-local inline operator= under `#pragma optimize("s", on)` (a size-mode inliner decision); the side effect is the 51-byte size-built
  out-of-line copy. Every speed-mode form gives the 74-byte copy but a different leaf: park50 COMPILER_PROFILES.tsv, 158 RTM builds
  (thresholds 65-600, depths, noinline/forceinline, implicit forms, counted-pointer spellings): best 1221 bytes with 769 positional
  differences (/d2inlT84-88), plain speed 1151 (one expanded, two called), all out-of-line 1090.
- No landed object emits the 51-byte copy (AUTH30: 183 row-local definers of CScriptThing::operator=, none size-built), so the
  2026-11-24 identical-copy debt route does not apply; the size-pragma scaffolding rule's condition 2 fails (owner 0x008AB980 is the
  speed build, Ego_r game_script_interface_actions.obj).
- Ego_r puts this Main in register_scripts.obj (one object for every quest script); the expand-two / call-one split is the same
  object-level inline-budget class the owner assigned to object mode on 2026-11-24 (0x00E93EB0, 0x00E20600: retail compiled the inline
  callees after Main). A row device that reaches it (c0's size pragma) changes a pick-any copy, which the rules hold.
Needed: either object mode (owner 2026-11-24) or a ruling that a size-built leaf-called NEQ copy may land as debt when its leaf is exact
(the AUTH30 ESCALATE question, still unanswered: pending/2026-11-28_codex_pass31/auth30b_archive/00e0ca50/ESCALATE.md).
Also open in c0 (to fix before any landing): row-text optimize("gt")/("s") toggles and row-local definitions of shared inline members
(CScriptThing ctor/dtor/GetPos/IsAlive, CTimer, CCountedPointer<CScriptThing> specialisations); the overlay's quest_status enumerator
names (NOT_ACTIVE / GRUNT_BATTLE / ...) differ from HEAD's (QUEST_STATUS_*) under the opt-in.
SUPERSEDED (advisor, same run): not proven blocked. See NOTES.md "Advisor follow-up": /d2inlT85 without row-text pragmas is 1221v1223
with the copies EQ; that route is open. State: working.
