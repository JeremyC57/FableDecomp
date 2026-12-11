# Landing c32w_c2 (2026-12-11): six new rows from the Codex pass 32 return, after the C32WH2 owner ports

Agent C32W prepared this run from bucket A of the Codex pass 32 return (`pending/2026-12-11_codex_pass32_return/verify/ROWS_C32.tsv`).
Coordinator account A landed it with `session_kit/batch_template.sh` (route R56-2) plus the C32 wrapper gates. The rows depend on the owner
ports h5 (commit c4e57eb222) and h9 / h10 / h11 / h13 (commit d18c23f555); evidence/OWNER_DEPENDS.tsv lists row -> owner -> unit.
Agent README: AGENT_README.md. 0x00D67890 (CQ_GuildTrainingWoodsWillScript::Main) was gated in the same agent run and is held (vtgate2);
the run-wide evidence files still show its lines.

| address | row | grade |
|---|---|---|
| 0x007D2FF0 | CTCTavernGameCoinGolf::FrameUpdate (1192 B, `/Gr`) | RELOCATION_MATCH |
| 0x00871A80 | NCreatureAction::CActionEventTriggerParticle::Dispatch (547 B) | RELOCATION_MATCH |
| 0x009FB110 | CTexture::SaveToDataStream (732 B) | RELOCATION_MATCH |
| 0x00A68690 | CVolumeTexture::InitialiseSlicesFromTextureList (626 B) | RELOCATION_MATCH |
| 0x00A68DE0 | CVolumeTexture::LoadFromDataStream (919 B) | RELOCATION_MATCH |
| 0x00DE4710 | NScript::CQ_RansomVictimScript::DisappearFollowers (1428 B) | RELOCATION_MATCH |

## Gates
- **Agent (evidence/GATES.txt):** own `// Flags:` only, strict headers + strict leaf and without strict; test PASS under the repo contract;
  purity genuine; pk_all 0 NEQ; full-definer /FORCE link 0 duplicates with the ported owners' new objects; vtgate2 OK (0x00A68690);
  objcheck9 0 bad; tracker simulation 0 new splits.
- **Coordinator landing (logs/):** vland --land strict 6 of 6 on base flags (no swept tag); objcheck 0 bad; catalog CompilerFlags equal
  each `// Flags:` (`/O2 /Oy /W3 /Gr` 0x007D2FF0); manifest lines OK; multi-target 20 -> 20.
- **Tracker:** exactly the 5 expected moves (new self bindings to agree_pdb), 0 new splits (logs/tracker.txt).
- `keypayload.py` (retail class keys) changed one text: 0x00DE4710's test declares its stand-in types with `class ... { public:` instead
  of `struct`. The row graded and its test passed after the change.

## Table
Four bindings, written by vland --land from the compiled objects: `?AddDependentThing@CCreatureActionBase@@QAEXAAVCThing@@@Z` 0x00871CC0,
`?UpdateCoins@CTCTavernGameCoinBase@@QAEXM@Z` 0x008EF520, `?AtRest@CTCTavernGameCoinBase@@QAE_NM@Z` 0x008EF1B0 and
`?UpdateMeshes@CTCTavernGameCoinBase@@QAEXXZ` 0x008EF2F0 (witness 0x00871A80 / 0x007D2FF0). The wrapper's apply_table pass over the same
four TABLE_CHANGES lines then read them as duplicates and wrote nothing (its log shows the last MISS line only).

## Names, flags and the function list
- MANIFEST_RELABEL applied (0x00871A80's module to NCreatureAction::CActionEventTriggerParticle).
- BOUNDS: 0x00871CB0 (11 B) and 0x00A69180 (855 B), the code after 0x00871A80 / 0x00A68DE0 (function_partition lists each MISSING),
  added to boundary-starts.tsv and functions.tsv as discovered boundaries.
- 0x007D2FF0's test: Codex printed `007D2FF0_TEST PASS`; the landed test prints the repo-contract `007d2ff0_TEST PASS` (one line).

## Debt
- 0x00DE4710: **test exercises the header instance** (R-HOSTMODEL, `docs/journal/2026-11/2026-11-20_ADVISOR_DECISIONS_B.md` item 5).

## Bookkeeping
The six rows leave UNMATCHED_ROWS.tsv / UNMATCHED_NOW.tsv; their pass 32 RESERVED.tsv lines read `landed`.
