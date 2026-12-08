# Landing BEH67 (2026-12-08): the DebugCycle / CLevelScriptNoMasterBase debt re-ports (uDC), first of BEH67's runs

| row | change |
|---|---|
| 0x00EE90F0 | `??0CGlobal_DebugCycleThroughSpeechScript@NScript@@QAE@AAVCGameScriptInterfaceBase@@@Z` (FableWin) re-ported onto engine/CGlobal_DebugCycleThroughSpeechScript.h (ALLOC + base CTOR_INLINE opt-ins, existing) with 0x00CDD2F0's NF542 emitter form (`Fidelity: scaffolding`, as landed) |
| 0x00EE9480 | `??_GCGlobal_DebugCycleThroughSpeechScript@NScript@@UAEPAXI@Z` (FableWin): thin row on 0x00EE90F0 |
| 0x00CDD310 | `??_GCLevelScriptNoMasterBase@@UAEPAXI@Z` (FableWin): thin row on 0x00CDD2F0; the strong made-up `NewLevelScriptNoMasterBase` helper is gone |

Closes the BEH66 DEBT lines RN66-2 (0x00EE90F0 / 0x00EE9480 row-local models whose `??_7` named CScriptBase stand-ins) and 0x00CDD310. The
vftable COMDATs now name the class's own RegisterMain / Init / Main. Link census (agent, `agent_logs/LINK_census.txt`): HEAD's 2 LNK2005 on the
DebugCycle ctor go to 0. No table line; three new self lines.

## Coordinator checks
- Synced with FullDecomp-B first (fast-forward to 3dce433a83; docs only). Row files and headers equal the agent's base.
- land_check (`session_kit/run_template.sh`): pre PASS; land 3 / 3, 0 held; multi-target 21 → 21; tracker exactly the 0 expected moves
  (agree_pdb 34,133); pk_all --leaf OK; witness OK (control 1 / 1).
- vtgate2 cannot find no-RTTI vftables; the agent's vtnortti read (evidence, `agent_logs/vtnortti.txt`) is every modelled slot OK (R56-1 reading).

BEH67's other runs (uNM, uHV, uPC, uLR) land in separate records; its rulings RN67-1..5 are recorded with them.
