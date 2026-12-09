# run mainsb (agent DEF65, 2026-12-09): Dig 0x00EEA7C0, Picklock 0x00EEB7B0, OpenChest 0x00EEC890, GiveHeroItemsFromRewardChest 0x00EEC410 Mains onto the DEF63 headers (PRIORITY beh71 rest)

HAND_TABLE_CHANGES is empty. No header change (HEADERS/ absent), no test change, no self respell. 4 rows, all ACCEPT. Independent of run mainsa and of every other run.

| row (self unchanged) | before | after |
|---|---|---|
| 0x00EEA7C0 `?Main@CExpression_DigScript@NScript@@UAEXXZ` | row-local class on a local CScriptBase / CQuestScriptBase; local CCharString, CRGBColour, CIsThingConscious, CScriptGameResourceObject* | engine/CExpression_DigScript.h + shared headers; `..SCRIPTEDTHINGBASE_OUTOFLINE_DTOR`, `..MOVIEBASE_OUTOFLINE_CTOR` / `_DTOR`, `FABLE_RETAIL_CRGBCOLOUR_CTOR_FORCEINLINE` |
| 0x00EEB7B0 `?Main@CExpression_PicklockScript@NScript@@UAEXXZ` | same kind of local base; local CIsThingConscious, movie model, three one-enumerator enums | engine/CExpression_PicklockScript.h + shared headers in the form of the landed twin Steal Main 0x00EEBDF0 (MINIGAME_PICKLOCK, HERO_STAT_SKILL_STEALTH, OPINION_DEED_TYPE_CRIME_LOCKPICKING) |
| 0x00EEC890 `?Main@CGlobal_OpenChestScript@NScript@@UAEXXZ` | local CScriptBase pad model, local CCharString, CScriptThing (VSLOTS), CGameScriptInterface, vector<CCharString> | engine/CGlobal_OpenChestScript.h + shared headers; scripted-thing / movie ctor + dtor out of line, `FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE` (0x00414EA0); CScriptThing::IsAlive inline body in the row (as Steal Main) |
| 0x00EEC410 `?Main@CGlobal_GiveHeroItemsFromRewardChestScript@NScript@@UAEXXZ` | class on CScriptBase with its own GSI; 845-slot local GameCalls; local CCharString / CBasicString with a same-TU Compare_00411570 body | engine/CGlobal_GiveHeroItemsFromRewardChestScript.h, engine/CGameScriptInterfaceBase.h, fable_string.h (`FABLE_RETAIL_CCHARSTRING_FORCEINLINE_TEXT_EQ`, `FABLE_RETAIL_CBASICSTRING_TEXT_EQ_INLINE`); the two static inline helpers IsThingAlive / DefNameOf stay (typed on the header's CScriptThing) so no CScriptThing::IsAlive / GetDefName copy is gained |

Dig, Picklock and OpenChest matched on the first compile; GiveChest matched on the first compile and was changed once more to drop two gained NEQ copies.

## Tables
- SELF_SYMBOLS / relabel / CATALOG_CHANGES / T3_PULL: none.
- TABLE_CHANGES: 2 deletes, 0 adds (the UAE spellings are already bound at both targets):
  - `??1CScriptGameResourceObjectMovieBase@@QAE@XZ	006e7b80	00eea7c0`
  - `??1CScriptGameResourceObjectScriptedThingBase@@QAE@XZ	007e74d0	00eec890`
- 0x00EEC410 no longer defines the same-TU stand-in `?Compare_00411570@@YIJPBD0@Z` (no table line named it with this witness); it references the header's
  CBasicString<char>::Compare, bound.

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 4 RELOCATION_MATCH PASS. Strict: all four HEADER_POLICY at HEAD -> RELOCATION_MATCH PASS new and after.
- relsym: HEAD 5 problems, new and after 0.
- **Post simulation: 4 holds, all NF532-4, all to waive by the 2026-12-06 gate practice (evidence/SYMEQ.txt: byte-identical, relocations included, to copies landed objects carry):**
  - `??1CIsThingConscious@NScript@@UAE@XZ` (NEQ v 0x00EF7AB0, reach-only) gained by 0x00EEA7C0, 0x00EEB7B0, 0x00EEC890: sha 821df2a421b1 = landed Steal Main 0x00EEBDF0
    and Follow Main 0x00EEA020 (and HEAD 0x00EEC410).
  - `??8?$CBasicString@D@@QBE_NPBD@Z` (NEQ v 0x004115A0, reach-only) gained by 0x00EEC410: sha dbd51c5863f0 = landed 0x00E46D30 (the same two fable_string.h opt-ins).
  - 0x00EEC890's `?IsAlive@CScriptThing@@UBE_NXZ` NEQ at 0x004AB130 is in HEAD (same sha as Steal Main's).
- pk_all (worktree tables; main tables + run): no other NEQ; every other gained copy is NOADDR or EQ.
- ppcheck 4 same. purity genuine / genuine x4. passchk 0 bad. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- vtgate2 / vtmi BAD at HEAD and new for all four, as run mainsa: the shared CScriptGameResourceObjectScriptedThingBase vftable's PDB slot names against the
  seven made-up selves 0x007E72E0 .. 0x007E7480 (root NAME_FIXES.tsv); relsym (ruling 9) 0 problems.
- Witness: control reproduced; 0 rows with a missing leaf pair. The derive stage proposes 10 HP26 slot add lines (evidence/witness/derive/SLOT_TABLE_CHANGES_1.tsv:
  the PDB slot spellings of the ScriptedThingBase / MovieBase vftables these objects now emit). They are NOT in TABLE_CHANGES: 9 are other-spelling lines against
  made-up selves; the coordinator decides at post.
- Tracker against main (fresh before) and at the worktree: no move.

## reloc_bindings lines deleted
The two above. None respelt.
