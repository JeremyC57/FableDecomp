# MC2_ET_1: CQR_EscortTraderScript::CTraderToEscort::Main 0x00E20600 + the escort registration-unit owner swaps + the IsOpenDoor home fix (rule 3 pilot home 1 of 20)

Credit: the row source, its test and the registration-unit shape are Codex pass 33 work (owner-checks/escort-nav63/work/standard,
rows/00e20600, REPLACEMENTS.tsv). This kit packages that work and applies the coordinator's 2026-12-19 rulings on it.

Gate: (origin/FullDecomp 245a742caf, 2026-12-19): KIT_MC2_ET_1_GATES_PASS. regrade 16/16 MATCH or RELOCATION_MATCH with PASS (strict headers +
strict leaf; header includer check: 5469 includers via 121 headers); pk_all EQ 701 NOADDR 407 NEQ 0; vtgate2 14 objects with a vftable, all 14 as recorded in
VT_ACCEPT.tsv (no-RTTI NScript tables; logs/vtnortti_<addr>.txt reads every slot OK); strong-definition pre-check 16 row objects, 574 self
hits, 0 clashes; row link 0 LNK2005; owner link 15 new owner objects 0 LNK2005 (their HEAD objects: 9), gained 0; tracker moves 2 expected 2
(0x00E20600 new agree_pdb, 0x00E1E850 standin to agree_pdb). Log: logs/land_check.log.

## The row
- 0x00E20600 ?Main@CTraderToEscort@CQR_EscortTraderScript@NScript@@EAEXXZ, 14510 B, RELOCATION_MATCH at `/O2 /Oy /W3`. Test PASS: the pass33
  standalone fixture, 14,559 trader cases.
  Identity: Ego_r.pdb 0x00E6B7B0 + FableWin.pdb 0x039079C0. It is slot 1 of the entity vtable 0x012E151C that Alloc 0x00E1E7A0 stores.
- Body: the in-class Main of engine/NScript_CQR_EscortTraderScript.h (FABLE_RETAIL_ESCORT_SPEECH_PASS33, already in HEAD). FableWin
  register_scripts.obj module 23 marks Main, the constructor, Alloc and GetParentScript inline.
- Scaffolding: the anonymous Reference* functions take the three factory addresses so that the unit emits its tables and the in-class members.
  They are marked `Fidelity: scaffolding, not retail`. Without them Main is never emitted. Emitting only the trader table changes the leaf
  (14751 B), so pass33's form is kept.
- The `if (false) {} else for (;; NSF)` frame-loop head belongs to the landed header block (HEAD), not to this kit.

## Owner swaps (ruling 2026-12-19: owner swaps, no retirement)
Retail defined the escort rows in one unit (register_scripts.obj). With the row in the tree, thirteen landed homes emitted NODUPLICATES
copies of members that the row's unit emits pick-any (or, for the four destructor homes, carried a strong constructor / Alloc definition only
to emit their vtable), and comdat_cmp reads each pair identical. Each home now carries the same registration-unit text as the row, with its
own leaf. HEAD's evidence block is kept verbatim, and each reworded line is marked `(pass33 respell, 2026-12-19)`. Each home stays at its
grade (q2 at the base flags) and its test is unchanged:
- 0x00E1DB00 parent ctor RELOCATION_MATCH 291; 0x00E24C30 parent Alloc RELOCATION_MATCH 40 (retail still calls the ctor out of line);
- 0x00E1E7A0 / 0x00E1ED50 trader / bandit Alloc RELOCATION_MATCH 145; 0x00E1E840 / 0x00E1EDF0 GetParentScript MATCH 4;
- 0x00E1EE30 CAttackingBandit::Main RELOCATION_MATCH 656; 0x00E1EE00 bandit OnPredicateFail MATCH 1;
- 0x00E1E850 CTraderToEscort::OnPredicateFail MATCH 1: a self respell, from the gapscan stand-in `Hook` on a local struct to the PDB member.
  Ego_r.pdb (raw name present) + FableWin.pdb 0x039079A0. Recorded in RENAMED.tsv and CATALOG_EDITS (name, module). The file path is kept.
- 0x00E24C60 / 0x00E1E860 / 0x00E1EE10 the three scalar deleting destructors RELOCATION_MATCH 30, and 0x00E24C80 ~CQR_EscortTraderScript
  RELOCATION_MATCH 321. These four came in at the strong-definition pre-check (coordinator fallback of 2026-12-19, CF_1 pattern): their old
  units defined the parent constructor (0x00E24C60, 0x00E24C80) or the entity Alloc (0x00E1E860, 0x00E1EE10) strongly, against the in-class
  pick-any copies of the registration unit. As owners they gain their SELF_SYMBOLS lines (HEAD had none), so no ??_G booking is needed.

## 0x004AB000 CScriptThing::IsOpenDoor: home fix folded in (EXTRA_RULES 2026-12-18 rule 3, pilot home 1 of 20)
The row's inline IsOpenDoor carries the leaf: retail inlines two door checks and calls 0x004AB000 for the other two. Removing the definition
gives 14494 v 14510. Because the unit emits ??_7CScriptThing, slot 64 pulls in a pick-any copy that is comdat_cmp identical to the home.
The coordinator booked 0x004AB000 as HOME_FIX_NEXT on condition that the row link shows no LNK2005 for ?IsOpenDoor@CScriptThing@@UBE_NXZ.
The gate's own row link has no definers, so it reads 0; a link of the row object with HEAD's home object does report it (Link items below).
The condition fails, so the planned next kit MC2_SCRIPTTHING_1 is folded into this one, as ruled:
- engine/CScriptThing.h: guarded, add-only opt-in FABLE_RETAIL_CSCRIPTTHING_INLINE_ISOPENDOOR. With it slot 64 has its body in the class
  (the text of the home's body). Without it the header is HEAD's, so no other includer changes.
- Home 0x004AB000 (owner, MATCH 18, test unchanged): defines the opt-in and emits the pick-any copy through one anonymous-namespace helper
  under `#pragma inline_depth(0)`, marked `Fidelity: scaffolding, not retail`, with an `// Inline-budget:` line. This is the form the
  coordinator approved (not an Option S thin row). The home's selection goes from NODUPLICATES to pick-any: that is the pilot change.
- 0x00E20600 and its thirteen owners define the opt-in; the local `FABLE_FORCEINLINE` IsOpenDoor definition is gone. Leaf unchanged.
- 0x00D129C0 CQ_BanditCampHoldingScriptScript::Main (owner, RELOCATION_MATCH 416, test unchanged) defines the opt-in in place of its local
  inline definition. As an owner it is regraded under strict headers, so its local class is ported onto the shared
  engine/CQ_BanditCampHoldingScriptScript.h (the virtual slot 2 Main; its self leaf goes from the short `Main` to the PDB symbol). Ruling 2026-12-19: "bytes unchanged" means the graded leaf, which is identical. Its out-of-line IsOpenDoor copy goes
  from HEAD's 21 B (it reread PImp, and already clashed with the NODUPLICATES home) to the retail 18 B form: a fix, not a change.
- Definers of ?IsOpenDoor@CScriptThing@@UBE_NXZ in rebuild/src/compiled and rebuild/include at the base (grep): the home, 0x00D129C0 and the
  escort unit rows of this kit. No other row or header defines it.

### Link items, before and after
- Before, row object + HEAD home object 0x004AB000 (link test, lnk.py): 1 LNK2005, `004ab000.obj : error LNK2005: ?IsOpenDoor@CScriptThing@@UBE_NXZ
  already defined in 00e20600.obj` (the row with its local definition, as first staged).
- Before, HEAD owner objects (gate step 7b, LINK_owners_head): 9 LNK2005 lines. One is `00d129c0.obj : error LNK2005:
  ?IsOpenDoor@CScriptThing@@UBE_NXZ already defined in 004ab000.obj`; the other eight are the escort unit's ctor and Alloc clashes
  between the HEAD homes, which the owner swaps above clear.
- After, kit row object + kit home 0x004AB000 + kit 0x00D129C0 (link test, lnk.py): rc 0, 0 LNK2005 / LNK1169.
- After, gate: row link 0 LNK2005; owner link, all 15 new owner objects: rc 0, 0 LNK2005; symbols or definers gained 0.

## Bookings
- NOHOME_BOOK (addr:): CPredicate_And<CIsThingAlive,CIsThingAlive> operator() 0x00E23F00, ??_G 0x00E245A0 and Clone 0x00E247A0. These are
  landed rows with no self line, reached through the predicate table of the SetPredicate temporary. pk grades them EQ.
- The three ??_G homes 0x00E24C60 / 0x00E1E860 / 0x00E1EE10 were first booked addr: and pk graded them EQ. The strong-definition pre-check
  then stopped on their units' strong constructor / Alloc definitions, so they are owners now and the bookings are dropped.
- VT_ACCEPT, fourteen objects (the row and the thirteen escort owners): NScript classes have no RTTI (standing ruling). vtnortti reads
  every slot OK (logs/vtnortti_*.txt). Its only BAD lines are RETAIL_LONGER, where the next dword is slot 0 of the adjacent table:
  CLevelScriptBase<CQ_SunnyvaleMasterData> 0x012C2EEC + 5 -> ??_7CLevelScriptBase<CalextestData> 0x012C2F00; CIsThingAlive 0x012C32F0 + 3
  -> ??_7CKG_Gate 0x012C32FC; CPredicateBase 0x012C2FF4 + 3 -> ??_7CPersonalScriptMainScript 0x012C3000; CQR_EscortTraderScript 0x012E12E0
  + 5 -> ??_7CSpawnedFunc<CQR_EscortTraderScript> 0x012E12F4; CTraderToEscort 0x012E151C + 7 -> ??_7CM_BanditTrigger 0x012E1538
  (reloc_bindings; each next dword is that table's landed ??_G).
- EXPECTED_MOVES: 0x00E20600 new agree_pdb; 0x00E1E850 standin -> agree_pdb (the respell above).

## Landing
- Queue subject: `land: MC2_ET_1, the escorted trader gets its Main with the Codex pass 33 escort unit, and IsOpenDoor's home stops clashing (missing-code kit MC2_ET_1)`
- Body: `Adds CQR_EscortTraderScript::CTraderToEscort::Main 0x00E20600 (14510 bytes, RELOCATION_MATCH, test PASS) from the Codex pass 33 source, and replaces its thirteen companion owners (the parent ctor, destructor, scalar deleting destructor and Alloc, the trader and bandit Allocs, deleting destructors, GetParentScripts and OnPredicateFails, CAttackingBandit::Main) with the same registration-unit text so every copy the shared header emits is one pick-any definition; 0x00E1E850 is respelt from a gapscan stand-in to the PDB CTraderToEscort::OnPredicateFail. Folds in the CScriptThing::IsOpenDoor home fix (rule 3 pilot home 1 of 20): a guarded add-only opt-in in engine/CScriptThing.h puts slot 64 in the class, the home 0x004AB000 emits the pick-any copy, and 0x00D129C0 uses the opt-in (leaf unchanged; its stale 21-byte copy becomes the retail 18-byte one). Row source and unit shape: Codex pass 33.`
