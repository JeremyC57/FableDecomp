# MC2_SCRIPT_1: four missing referenced bodies (three script threads, one DXUT IME wrapper) and one landed leaf respelled

Gated KIT_MC2_SCRIPT_1_GATES_PASS on origin/FullDecomp 8f8e785bd3 (logs/land_check.log).

| address | function | bytes | grade | flags |
|---|---|---|---|---|
| 0x00F09830 | NScript::CQ_AmbushTradersScript::WatchForContactDeath(CScriptThing) | 278 | RELOCATION_MATCH | - |
| 0x00D2D410 | NScript::CQ_EndGameFocalSitesScript::FadeCreatureUp(CScriptThing) | 282 | RELOCATION_MATCH | - |
| 0x00CB2440 | WA_ImmGetCompositionString (DXUT ImeUi.cpp, WINAPI) | 323 | RELOCATION_MATCH | /Gr /GS |
| 0x00D68AE0 | NScript::CQ_GuildTrainingWoodsWillScript::DoMission() | 365 | RELOCATION_MATCH | - |
| 0x00D68CD0 | NScript::CQ_GuildTrainingWoodsWillScript::EndMission() (landed, owner) | 59 | RELOCATION_MATCH | - |

Names: all four new names are in Ego_r.pdb and FableWin.pdb. 0x00CB2440 was a wrong manifest CAND label, `_ImmGetCandidateListA@16`.
It is ImeUi.obj's WA_ImmGetCompositionString, in donor order after the landed WA_GetCandidateList 0x00CB2310, and its body calls
ImmGetCompositionStringA.

Changes beyond new rows:
- `engine/CQ_GuildTrainingWoodsWillScript.h` (replace): new opt-in `FABLE_RETAIL_GUILD_WOODS_WILL_DOMISSION_PASS34` declares
  WatchForLeaving / EndMission. It is declarations only, and the 4 includers are byte-equivalent (step 4b).
- 0x00D68CD0 EndMission (OWNERS, replace): this is a name fix. The landed leaf was `?EndMission@CQ_GuildTrainingWoodsWillScript@@QAEXXZ`, which has no namespace.
  It is now the PDB spelling `...@NScript@@QAEXXZ`, the symbol DoMission calls, built on the shared header. The bytes are the same.
  RENAMED + RESIDUAL_OK: the census hits are text only.
- NOHOME_BOOK: the CSpawnedFunc<CQ_GuildTrainingWoodsWillScript> table slots ??_G -> addr:00d67870 and SuspendableProcess ->
  addr:00d67860. Both are landed bodies with no self line, and both grade EQ.
- VT_ACCEPT 00d68ae0: the template vftable has no RTTI. vtnortti against the bound 0x012D1E1C is GATE2 OK (logs/vtnortti_00d68ae0.txt).
- EXPECTED_MOVES: 00d68cd0 agree_unverified -> agree_pdb. 00f09830 agree_unverified -> split_fixable, because CAT_BanditContact::Init
  0x00F09640 binds a CScriptThingRuntime stand-in spelling for it, the same as its landed twin 0x00F09950. NAME_FIXES.tsv records this.
  Porting Init onto engine/CScriptThing.h clears both, and that port is not in this kit.

Levers: 0x00F09830 uses the established `#pragma inline_depth(0)` around its two flag-block terminate returns. That gives the one
out-of-line ~CScriptThing, the same as the 0x00F09950 twin, and the row carries the Revisit line. 0x00CB2440 spells the attribute copy
`*pOut++ = pszMb[i];`. The other rows have no levers. Every row has a behaviour test, and the 0x00F09830 test was mutation-checked.

## Landing
- Queue subject: `land: MC2_SCRIPT_1, three referenced script threads and the DXUT WA_ImmGetCompositionString get their missing bodies, 4 rows (missing-code kit MC2_SCRIPT_1)`
- Body: `Adds WatchForContactDeath 0x00F09830, FadeCreatureUp 0x00D2D410, WA_ImmGetCompositionString 0x00CB2440 (/Gr /GS) and DoMission 0x00D68AE0. All are RELOCATION_MATCH with passing tests, and all are named in both PDBs. The landed EndMission 0x00D68CD0 is respelled into NScript (same bytes) so DoMission links to it, and the Guild Woods Will header gains a declarations-only opt-in. Moves: 00d68cd0 -> agree_pdb; 00f09830 -> split_fixable, from Init's CScriptThingRuntime stand-in binding (NAME_FIXES.tsv).`
