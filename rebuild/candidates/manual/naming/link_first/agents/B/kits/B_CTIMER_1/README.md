# B_CTIMER_1: 27 rows, no row defines CTimer's constructor or destructor strongly, or calls a copy of its own that differs

Account B link-first kit (B6), from the object census of B_DELDTOR_4's pre-check. Built at bfafb86bb4. Gated at 27804902f0. No header edit.

**Problem.**
- 14 script rows define `CTimer::CTimer` 0x00CD4450, `CTimer::~CTimer` 0x00CD4470 or both as strong functions. Two such objects in one link stop it.
- Seven rows call an inline copy that differs from the home: it goes through a stand-in for the global interface pointer (`g_pGameScriptInterface`, with other types) instead of `pDSTGame` 0x0143E8F8.

**Fix.**
- **Strong definitions.** They become `inline`, as in the units of the homes, so the copies are pick-any. Both functions: 0x00D51520, 0x00D56790, 0x00D83FA0, 0x00D9F6C0, 0x00DB5330, 0x00DE6C20, 0x00DEB280, 0x00E0F8A0, 0x00E11670 and 0x00E7C8E0.
  The constructor only: 0x00E10E60. The destructor only: 0x00D08790, 0x00DF2F90 and 0x00E02E50.
- **0x00D08790.** Its destructor called an invented function `UnregisterScriptTimer`, which nothing defines. It has the home's body now, and `__declspec(noinline)`, because VC7.1 expands it otherwise and Main no longer matches.
- **Differing copies.** All seven use `pDSTGame`, a `CGameScriptInterfaceBase*`, as the home does.
  - 0x00E96110: the pointer only.
  - 0x00D00050, 0x00D8FA30 and 0x00EA0B10: a local interface model with 845 slots, and with it the local script-thing, entity-base and string models, give way to the shared headers.
  - 0x00DAABD0, 0x00E5D110 and 0x00E9FBA0 are deleting destructors. They are thin rows now, on the constructor that stores their class table (0x00DA30B0, 0x00E57BB0, 0x00E9C360).
- **Units with copies of those three deleting destructors.** 0x00DA30B0, 0x00DAAB70, 0x00E57BB0, 0x00E5D0B0, 0x00E9C360 and 0x00E9FB40 define FABLE_RETAIL_CLEVELSCRIPTBASE before engine/CLevelScriptBase.h. Their copies call `~CScriptBase` 0x00CBD510, as retail does; before, they called `~CLevelScriptBase<..>`.

**Names.** Three `Main` rows take their PDB owner and access (FableWin.pdb and Ego_r.pdb); nothing calls them by name:
- 0x00D00050: `CQ_AwakeningTheOracleScript::CNecropolisGate`
- 0x00D8FA30: `CQ_HobbeCaveScript::CHobbeLeader`
- 0x00EA0B10: `CV_KnotholeGladeGatesScript::CKGG_SurpriseBalverine`

The three deleting destructors 0x00DAABD0, 0x00E5D110 and 0x00E9FBA0 keep their names and get a line in self_symbols.tsv, which they lacked, so the copies in the six other units are compared with them.

**Homes.** No home changes from strong to pick-any; 0x00CD4450 and 0x00CD4470 are pick-any already and are not edited. Every copy of the two functions in the kit, and every copy of the three deleting destructors, was compiled and compared with its home: all identical (`logs/DEFINERS.tsv`).

**Copies.** No kit row gains a copy that differs from its home, and no landed copy of the kit's names outside the kit differs. These rows keep pick-any copies that differ from the retail body of their home, exactly as at HEAD and not judged in this kit (list from one.py, by home address):
- 0x00E241B0 `~CIsThingAlive`: 0x00D8FA30, 0x00D83FA0, 0x00D9F6C0, 0x00E0F8A0, 0x00E02E50, 0x00DEB280, 0x00DE6C20, 0x00E10E60, 0x00E11670, 0x00D08790.
- 0x00CDF160: 0x00D83FA0, 0x00D9F6C0, 0x00DE6C20, 0x00D08790, 0x00E7C8E0, 0x00EA0B10.
- 0x007E7520 `??_G` of CScriptGameResourceObjectScriptedThingBase: 0x00E0F8A0, 0x00DEB280, 0x00E10E60, 0x00E11670, 0x00E7C8E0.
- 0x006E7B80 `~CScriptGameResourceObjectMovieBase`: 0x00D56790, 0x00DE6C20. 0x006E7BD0, its `??_G`: 0x00D56790, 0x00DE6C20, 0x00DB5330.
- 0x00CD344A and 0x00CD3699 (tree of scripted things): 0x00D51520, 0x00E7C8E0.
- One row each: 0x007E70E0 and 0x00CD27B4 (0x00D51520), 0x00CDD4C0 (0x00DE6C20), 0x00415DD0 (0x00E02E50), 0x004115A0 (0x00E7C8E0), 0x00CDDB10 and 0x00EF7AB0 (0x00DB5330).
Three differing copies go: 0x007E7520 in 0x00D8FA30 and in 0x00EA0B10, and 0x00CD4470 in 0x00D08790.

**Tests.** Unchanged. All 27 pass.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00D85B40.

**Left.**
- 0x00DB5330 keeps FABLE_RETAIL_CPREDICATEBASE_NOVTABLE, so its unreached copy of `??_GCIsThingConscious` 0x00CDDB10 still has 30 bytes where the home has 45. The two header forms tried for this do not match.
- The three Alloc rows 0x00DAAB70, 0x00E5D0B0 and 0x00E9FB40 emit a pick-any copy of the script's constructor, whose home defines it strongly, as at HEAD. The homes have to become inline for that; other scripts have the same pair.
- Other script constructors and Alloc rows still emit deleting destructors that call `~CLevelScriptBase<..>`. They are a sheet of their own.

**Moves.** EXPECTED_MOVES.tsv (3).

## Landing
- Queue subject: `land: 27 rows, script units no longer define CTimer's constructor and destructor strongly or call differing copies, 3 tracker moves`
- Body: `Link-first (account B, B6, kit B_CTIMER_1): 14 rows make their strong CTimer::CTimer 0x00CD4450 and ~CTimer 0x00CD4470 inline, seven rows go through pDSTGame so their copies equal the homes, three Main rows take their PDB owner, and three script deleting destructors become thin rows. No header edit. Built at bfafb86bb4.`
