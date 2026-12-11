# Claude handoff · FullDecomp-B · Pass 32

The corrected assignment covers 216 retail addresses. Matching and verification stopped at the user's request. This archive preserves the local work, including the six unfinished primaries. No branch commit or push was made.

| State at handoff | Assigned rows |
| --- | ---: |
| Primary matches and full verification recorded | 122 |
| Primary matches, full verification remains open | 88 |
| Primary differs | 6 |
| Total | 216 |

The 88 open rows comprise 75 under verification, eight with naming open, three held on selectable copies, and two with inferred source. The last group has byte identity and an explicitly documented source inference. Counts exclude neighbors, repaired callers, templates and fixtures.

## Where to start

1. Open `pass32/ROW_INDEX.tsv` for the source and evidence directories for every address. Paths in that index are relative to `pass32/`. `pass32/ROWS.tsv` is the original assignment. `pass32/STATUS.tsv` gives the final recorded grade, extent, selectable copies, vtable checks, test coverage and outstanding work. A blank address-named fixture entry means the index found no separate file of that name. Check the status and row folder for other test arrangements.
2. Use `pass32/HANDOFF.md` and the row's latest receipts for the evidence behind each result. The handoff log also preserves earlier trials, some of which were later superseded. The status table and the source index reflect the stopping point.
3. Review `pass32/NEW_NAMES.tsv`, `LABELS.tsv`, `DESCRIPTIVE.tsv`, `NAME_CONFLICTS.tsv` and `REGISTRY_REMOVE.tsv` under `pass32/`. The row directories include spelling evidence, resolutions and proposed source patches. Caller edits and their bindings are under `respell/` or beside their row. The two final physics name corrections have their own ledger in `pass32/rows/00723e50/companions/NAME_CORRECTIONS.tsv`. The final mesh caller correction is documented in `pass32/rows/00bd3070/caller-context/README.md`.
4. The compiled objects, operand maps, comparison logs, fixtures and integration checks are preserved in their working directories. The chronological files in `pass32/hdr/` record the header equivalence and rebuild results. The last two primary matches are 0092F310 GetGossipPhrase and 007D00F0 Shove Ha'Penny FrameUpdate. Their latest complete rebound receipts are under their respective `rows/` folders. Both still require verification of other emitted functions or integration work.

## Unfinished primaries

| Address | Function | Retained difference |
| --- | --- | --- |
| 00671600 | CThingCreatureDef::Transfer | 1,449 of 1,450 bytes in the compiled extent. The remaining code-generation differences start at the bit-7 transfer. |
| 00723E50 | CTCPhysicsStandard::SetRHSetAsFlushOnNormal | 310 bytes on both sides. Two instruction moves account for 23 different bytes after binding all seven fields. Eight neighboring methods verified byte for byte. |
| 00A7A8D0 | CNavQuadTree::Initialise | 1,659 bytes against 1,665 in retail. The recorded vendor dispatch variant reaches retail length with 687 differing bytes. |
| 00BAA870 | CEnginePrimitiveManagerRepeatedZSprites::RenderFromSortList | 4,600 bytes on both sides, 42 differing bytes. |
| 00BD3070 | CEnginePrimitiveManagerAnimatedMeshesBase::RenderMeshPrimitive | 11,288 bytes on both sides, all 343 fields resolved, 32 differing bytes. The 146-byte typed caller matches retail. The private primary headers are in `pass32/rows/00bd3070/replay/include/`. The separate caller replay contains the four further header changes. |
| 00F1EED0 | NScript::CQ_ArenaScript::PlayWave | 9,262 bytes on both sides. One addressing byte at +0x10EA differs after the 321 operand fields are accounted for. |

## Reproducing and checking the archive

The included `pass32/include/` is the working header snapshot. For a fresh reconstruction use `python pass32/hdr/restore_include.py fresh-include` with a new output path. The stock header archive and ordered edits live in `pass32/hdr/`. Use the per-row private include overlay when its receipt specifies one.

The corrected assignment ZIP has SHA-256 `986dc9c6c17eb6a88978eb07b46db374b4bac3953b76be5af4cc1f1c9ea57795`. Replay uses the FullDecomp stock headers at `9aa0c635abf54ff4423768d78a9f47793a4fcb00`, the corrected input packet, VC7.1 RTM cl 13.10.3077, the retail EXE, and the debug files supplied separately. `symbols/` contains the input identity receipts. The original lane environment settings are in `wine/env.sh`. Graders refer to the original local paths, including `/workspace/fable-lane`, `/workspace/FableDecomp` and `/tmp/fable-pass32-input`. Restore or remap those paths for a new checkout. A copy of the packet tools used in this lane is under `packet-tools/`. The detailed original layout and compiler flags are documented in `pass32/HANDOFF.md` and individual row receipts.

For an integrity check after extraction, run `sha256sum --check CHECKSUMS.sha256` from the archive root. The checksum inventory covers every other member.
