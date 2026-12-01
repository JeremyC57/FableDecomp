# WH1B notes (wfh1, item F568-6; 2026-12-01)

HEAD at start 53ae959c97 (no landing marker seen during the run; orig/ and the header base cmp-equal to the repo at hand-back).

| unit | item | rows | status | headers |
|---|---|---|---|---|
| wh1b_f568_6 | F568-6 (part) | 0x00BDC180 (closes 0x00BE04F0 / 0x00BF6E20 as relocation targets; narrows 0x00BE06B0) | ready to land | candidates/landscape_background_lod_compiled.h LOD_ENGINE_CLASSES, engine/CEngineStaticMapFileBlockManager.h DELETEUNUSEDBLOCKS, engine/CLandscapeBackgroundTreeNode.h TREE_NODE_UPDATEBACKGROUNDLOD (all add-only, new macros) |

- Finding that changes the item: 0x00BDC000 is mislabelled. Its landed name CLandscapeBackgroundLoadTask::ReleaseFileBlockLoad belongs to
  0x00BF6410 (agree_pdb); 0x00BDC000 is CEngineLandscapeMap::ReleaseLoadingPatchTreeBase (private, both PDBs; layout + PDB order). So no
  CLandscapeBackgroundLoadTask base relation is needed. The relabel + re-port is RULINGS_NEEDED RF568-6-1 (draft line in NAME_FIXES.tsv;
  relabel.tsv is empty because nothing is relabelled in this hand-back).
- 0x00BF62E0 (operator new) needs CEngineLandscapeMap's CMovableResource base in a model the row may use: RF568-6-2 (route proposed, not
  probed). It goes in the same follow-on unit as RF568-6-1 (same row, both need the quarantine header).
- The probe (rows/p1 = the unit row) graded RELOCATION_MATCH at once (witness501s grade_src, overlay). The first vland run on the new side
  was LINK_FAIL because the HEAD test stubs the old spellings; the edited test (unit tests/) PASSes.
- All gates: UNITS/wh1b_f568_6/README.md. Tracker agree_pdb 32,685 -> 32,687, 0 NEW_SPLIT.
- Slip to report: one early shell line (the lock step) ended with `cat /home/user/FableDecomp/.git/HEAD | head -0`, which opened .git/HEAD
  (no output used). No other git or .git access.
- tools/: WH1C's toolkit copied with paths moved here (the job_* scripts from earlier agents that read .git were never run). New: job_a.sh /
  job_b.sh (HEAD grade, payloads, vland), job_c.sh (object gates), job_d.sh (includers, equiv, sample, definer link; expectations stated
  first), job_trk.sh (tracker base + unit dry run); job_ng.sh patched for a row with no `// Leaf:` line.
- Not hand-back: work/, rv/, base/, rows/ (scratch: objects, payloads with oracle, tracker sandboxes, include mirrors).
