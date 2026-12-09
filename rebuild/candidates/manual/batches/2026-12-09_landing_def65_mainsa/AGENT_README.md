# run mainsa (agent DEF65, 2026-12-09): Follow Main 0x00EEA020, Wait Main 0x00EEA460, WatchForHeroDeath 0x00EE8FE0 onto the DEF63 headers (PRIORITY beh71 rest)

HAND_TABLE_CHANGES is empty. No header change (HEADERS/ absent), no test change, no self respell. 3 rows, all ACCEPT. Independent of every other run.

| row | before | after |
|---|---|---|
| 0x00EEA020 `?Main@CExpression_FollowScript@NScript@@UAEXXZ` | row-local class on CLevelScriptBase<CQ_SunnyvaleMasterData>; local CCharString / CRGBColour / CScriptGameResourceObject* models | engine/CExpression_FollowScript.h (PDB base CLevelScriptNoMasterBase) + fable_string.h, engine/CRGBColour.h, engine/CScriptGameResourceObjectScriptedThingBase.h (`..._OUTOFLINE_DTOR`), engine/CScriptGameResourceObjectMovieBase.h (`FABLE_RETAIL_MURDER_GUARD_MOVIE_PIMP_DECL_P50`: the PImp release 0x006E7AB0 declared only). The SpawnFunction source helper is now a file-local forced-inline function (the shared class has no such member) |
| 0x00EEA460 `?Main@CExpression_WaitScript@NScript@@UAEXXZ` | row-local class on a local CScriptBase / CQuestScriptBase (pad model), local CIsThingConscious etc. | engine/CExpression_WaitScript.h + the same shared headers, `FABLE_RETAIL_CRGBCOLOUR_CTOR_FORCEINLINE`, engine/CIsThingConscious.h (inline ctor / dtor bodies in the row, as the landed Steal Main) |
| 0x00EE8FE0 `?WatchForHeroDeath@CGlobal_WatchForHeroDeathScript@NScript@@QAEXXZ` | local CScriptBase_Retail / CGameScriptInterface_Calls / CScriptThing_Calls stand-ins | engine/CGlobal_WatchForHeroDeathScript.h, engine/CGameScriptInterfaceBase.h, engine/CScriptThing.h. The local labels were wrong: slot 75 is CScriptThing::IsAlive (not "IsValid"), slot 61 IsUnconscious (not "IsDead"), interface slot 7 NewScriptFrame (not "Pump") |

Every row matched on its first compile. Row opt-in macros are existing ones; no shared header is edited.

## Tables
- SELF_SYMBOLS / relabel / CATALOG_CHANGES / T3_PULL: none.
- TABLE_CHANGES: 2 deletes, 0 adds (the header spellings are already bound at both targets):
  - `?SetPredicate@CScriptBase@@QAEXAAUCIsThingConscious@@@Z	00cb7920	00eea460`
  - `?IsActiveThreadTerminating@CScriptBase_Retail@@QAE_NXZ	00cb7940	00ee8fe0`

## Gates (evidence/)
- Grades non-strict: HEAD, new, after tables: 3 RELOCATION_MATCH PASS. Strict: all three HEADER_POLICY at HEAD -> RELOCATION_MATCH PASS new and after.
- relsym: HEAD 3 problems (0x00EEA460's `??RCIsThingConscious@@UBE_NXZ`, two `?v01@...` pads), new and after 0.
- pk_all (worktree tables; main tables + run): 0x00EEA020 7 EQ / 3 NEQ / 14 NOADDR, the same as HEAD. 0x00EEA460 4 EQ / 2 NEQ / 12 NOADDR (HEAD 4 / 1 / 8).
- **Post simulation: 1 hold, NF532-4, to waive by the 2026-12-06 gate practice:** 0x00EEA460 gains the pick-any `??1CIsThingConscious@NScript@@UAE@XZ`
  (NEQ against retail 0x00EF7AB0, reach-only). It is byte-identical, relocations included, to the copy the landed 0x00EEA020 object already carries
  (and Steal Main 0x00EEBDF0: the same in-row inline definition): evidence/SYMEQ.txt, sha 821df2a421b1 in HEAD 00eea020.obj and new 00eea460.obj. The other
  gained copies are NOADDR or EQ. The movie destructor copy NEQ at 0x006E7B80 is in HEAD for both rows.
- ppcheck 3 same. purity genuine / genuine x3. passchk 0 bad. land_check pre: screen OK, stops at the claim check; lcrest PASS.
- vtgate2 / vtmi: 0x00EE8FE0 OK. 0x00EEA020 / 0x00EEA460 BAD at HEAD and new (evidence/VTGATE2_detail.txt). New: `??_7CScriptGameResourceObjectScriptedThingBase` is now the shared
  header's full vftable with PDB slot spellings; vtgate2 flags the seven slots whose landed rows still carry made-up selves on a local model `S`
  (0x007E72E0 0x007E7370 0x007E7380 0x007E73A0 0x007E73B0 0x007E7470 0x007E7480: root NAME_FIXES.tsv). The HEAD BADs (pad slots `?v01@...`, short vftables) are gone.
  relsym (PDB spellings allowed, ruling 9) has 0 problems.
- Witness: control 2 / 2 reproduced. Tracker against main (fresh before) and at the worktree: no move.

## reloc_bindings lines deleted
The two above. None respelt.
