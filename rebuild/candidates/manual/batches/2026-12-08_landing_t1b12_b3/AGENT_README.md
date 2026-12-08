# T1B12 b3: 0x00D45DD0 NScript::CQ_GuildTrainingScript::RunTutorials (new row, 14610 B)

Oracle `T1B12_b3` ($S/batch/T1B12_b3_oracle.tsv), prefix T1B12_, run name b3. Overlay HEADERS/ (engine/CQ_GuildTrainingScript.h,
add-only FABLE_RETAIL_CQ_GUILDTRAININGSCRIPT_RUNTUTORIALS). EXPECTED_MOVES `- -> agree_pdb` (two-PDB leaf). Not in UNMATCHED_ROWS.tsv.

- Strict grade: RELOCATION_MATCH, test PASS (`00d45dd0_TEST PASS`), no WARN. relsym 0 problems; ppcheck same; hdrcheck2 =same for default and
  every existing opt-in (new macro DIFF only).
- Form: generated-script C++ over shared headers (CLevelScriptBase<CQ_SunnyvaleMasterData>, CQ_GuildTrainingScript, handle / movie / cast map,
  CWideScreenMagicPauseEntities, CTimer). The three cutscene members it calls are landed rows; the header opt-in declares them.
- Probes (logged): v1 14530 (plain inline CTimer::operator= / GetTime called out of line; `mov bl,al` in the quest waits); v2 14610 with
  FABLE_FORCEINLINE timer + `IsQuestActive(...) != false`, left: frame order and the second FadeScreenOut push order; v3 EQ with the departure
  opening the bookcase (OpenDoor / SetThingPersistent on it) and FadeScreenOut(0.0f, 0.5f). Without FABLE_RETAIL_CWIDESCREENMAGICPAUSEENTITIES_
  FORCEINLINE_CTOR: NEQ at +0x2af7.
- Pick-any: pk_all 12 EQ / 1 NEQ / 22 NOADDR, pvr 11 / 1. The NEQ is ReleaseData 0x007E70E0 (not leaf-referenced, bound at HEAD, symeq to the
  landed 0x00D6D670 / 0x00D8BCD0 copies): 2026-11-21 case, booked in T3_PROPOSED.tsv and DEBT. The out-of-line handle / movie opt-ins remove the
  ??_G copies that differed from the landed emitters; ??_GCScriptThing EQ and symeq c147841e7212 to the landed 0x00D20A40 (logs/SYMEQ.txt).
- vtgate2: GATE2 BAD on ??_7CScriptThing only, the same 15 slots the landed 0x00D20A40 object shows (FLAGS.tsv; not this row).
- reloc_bindings: added 0, deleted 0, respelt 0.
