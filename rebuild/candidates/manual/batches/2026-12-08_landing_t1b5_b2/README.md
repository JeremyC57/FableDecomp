# Landing t1b5_b2 (2026-12-08): 0x00EC29F0 NScript::CV_RandomPopulationSimScript::HighDetailPopulationSim (1849 B)

Agent T1B5, coordinator account A. Batch recipe (oracle `T1B5_b2`): RELOCATION_MATCH + test PASS under strict headers + strict leaf,
objcheck9 0 bad, no tracker move.

- **Header (add-only):** engine/NScript_CV_RandomPopulationSimScript.h FABLE_RETAIL_RANDOMPOPULATIONSIMSCRIPT_HIGHDETAIL (declarations of
  HighDetailPopulationSim, ChooseRandomVillagerFromDefs, ChooseRandomGuardFromDefs; Ego_r + FableWin spellings). ppid (logs/ppid.txt):
  2 includers, 0 differ; existing macros unchanged.
- **Bindings:** four direct-call adds onto 0x00EC3270 / 0x00EC3130 / 0x00EC3230 / 0x00EC32F0 (vland added them; the agent's identical
  TABLE_CHANGES add for 0x00EC32F0 was refused as a duplicate, harmless).
- Scaffolding: `__declspec(noinline) inline` CTimer::~CTimer (landed 0x00E11670 form, GOTCHAS 2026-11-24).
