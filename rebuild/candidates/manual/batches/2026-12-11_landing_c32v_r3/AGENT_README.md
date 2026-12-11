# C32V run r3: six new rows from Codex pass 32 bucket A (610 to 1447 B)

Rows (smallest first): 0x0092CB30 CAIStateGroup_GoToBed::IsHeroTrespassingPerceived (610 B), 0x00AB1CC0 C3DAnimationBuilder::BuildBoneInfoTree
(612), 0x009673B0 CAIStateGroup_TavernServer::OnReplace (657), 0x00837570 CThingTrackNode::Save (697), 0x00699670
CGameCameraManager::UpdateHeightLimits (761), 0x00DA8BF0 NScript::CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main (1447). All are
RELOCATION_MATCH. All are new rows (no build_candidates.ps1 entry): route R56-2 (`session_kit/batch_template.sh`). Every extent ends in
padding (PAD), so there is no BOUNDS line.

Left out: 0x00766DD0 CTCObjectAugmentations::FrameUpdate (its gates pass). Its row source carries a test-only switch
(`#ifndef FABLE_TEST_AUGMENTATION_MODEL` around its real headers), and its test defines that macro and compiles the row over model types.
No landed row source has a `FABLE_TEST_*` switch. It is held in $A/HELD.tsv (gate: test) and listed under ruling R-HOSTMODEL.

## What changed against Codex's return
Nothing in the sources or tests. payload.json module / name come from the demangled `// Leaf:`. MANIFEST_RELABEL.tsv lists two manifest lines:
0x00AB1CC0 is now `BuildEntityScriptBindings_FromVertexIndices` / `_global` (a wrong stand-in), and 0x009673B0's name is the mangled symbol.

## Lines
- TABLE_CHANGES.tsv: one add, `?ReplaceJug@CTCTavernJug@@QAEXXZ` (witness 0x009673B0).
- CATALOG_CHANGES.tsv: full flag strings for 0x009673B0 (`/Os`) and 0x00699670 (`/Gr`).
- 0x009673B0's source keeps Codex's two `#pragma optimize("t",on)` lines around `engine/CThingObject.h`; 23 landed rows use the same pattern.
- No T3_PORT_QUEUE line names these rows; no DESCRIPTIVE line is needed (all six are in Ego_r + FableWin).

## Gates (evidence/GATES.txt)
- Grade: strict headers + strict leaf, and again without the strict env, on each row's own `// Flags:` (sweep off). Test prints `<addr>_TEST PASS`.
- Tests: five `#include` the row source. **0x00DA8BF0 is body-copy**: its test compiles the row's function text verbatim over stand-in types
  (tools/bodycopy.py), so it falls under R-HOSTMODEL with r1's and r2's model tests. If the ruling says no, drop 0x00DA8BF0: nothing else
  in the run depends on it.
- Purity genuine. No `__asm` / `naked` / `_emit` / `/alternatename` / `#pragma comment(linker` in any row or test.
- pk_all: 0 NEQ, 0 NEQ_AMBIG. Every EQ address is a landed definer.
- Link: 39 definers (self/Leaf definers plus the landed rows at pk_all EQ addresses), all compiled from HEAD. deflink.py `/FORCE` finds no
  duplicate involving a row object.
- vftables: vtgate2 GATE2 OK on 0x009673B0, the only row that emits one.
- objcheck9: 0 findings.
- Tracker dry run: 2 moves (0x009673B0 and 0x00DA8BF0 go `- -> agree_pdb`), 0 new splits. The other four are already agree_pdb at HEAD.
- Ownership (evidence/OWNERSHIP.txt): no T3 line, lock or open claim names a row. The CODEX32 reservation covers them.
