# Landing c32v_r3 (2026-12-11): six new rows from the Codex pass 32 return (610 to 1447 B)

Agent C32V verified bucket A of the Codex pass 32 return (`pending/2026-12-11_codex_pass32_return/verify/ROWS_C32.tsv`); coordinator account A
landed this run with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. Agent README: AGENT_README.md.

| address | row | grade |
|---|---|---|
| 0x0092CB30 | CAIStateGroup_GoToBed::IsHeroTrespassingPerceived (610 B) | RELOCATION_MATCH |
| 0x00AB1CC0 | C3DAnimationBuilder::BuildBoneInfoTree (612 B) | RELOCATION_MATCH |
| 0x009673B0 | CAIStateGroup_TavernServer::OnReplace (657 B, `/Os`) | RELOCATION_MATCH |
| 0x00837570 | CThingTrackNode::Save (697 B) | RELOCATION_MATCH |
| 0x00699670 | CGameCameraManager::UpdateHeightLimits (761 B, `/Gr`) | RELOCATION_MATCH |
| 0x00DA8BF0 | NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main (1447 B) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/GATES.txt):** own `// Flags:` only, strict headers + strict leaf and without strict; test PASS under the repo contract;
  purity genuine; pk_all 0 NEQ; no LNK2005 against the full landed definer set; vtgate2 where a vftable is emitted; tracker dry run 0 new splits.
- **Coordinator landing (logs/):** vland --land strict 6 of 6 on base flags (no swept tag); catalog CompilerFlags equal each `// Flags:`
  (`/O2 /Oy /W3 /Os` for 0x009673B0, `/O2 /Oy /W3 /Gr` for 0x00699670); objcheck9 0 bad of 6; multi-target 20 -> 20.
- **Table:** one add, `?ReplaceJug@CTCTavernJug@@QAEXXZ` 0x00968090 (witness 0x009673B0, the row's own relocation pair); one line in reloc_bindings.
- **Tracker:** exactly the 2 expected moves (0x009673B0, 0x00DA8BF0 `- -> agree_pdb`); the other four already read agree_pdb. 0 new splits.
- Names: MANIFEST_RELABEL applied (0x00AB1CC0 from BuildEntityScriptBindings_FromVertexIndices, 0x009673B0 from its mangled stand-in).

## Debt
- 0x00DA8BF0: **test body-copy** (the test compiles the row's text over stand-in types, so it runs the row's code but not the landed
  object). Landed under R-HOSTMODEL (`docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5; real-object tests are backlog).
- Held from this run: 0x00766DD0 (row source carries a test-only `FABLE_TEST_AUGMENTATION_MODEL` switch; see `pending/2026-12-11_codex_pass32_return/c32v/`).

## Bookkeeping
The six rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
