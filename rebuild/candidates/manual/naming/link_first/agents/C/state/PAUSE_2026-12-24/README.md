# Pause of 2026-12-24: state of C's three builders

The owner paused the builders so that the readers of the second round can finish first. This folder is a safety copy; the lanes stand in the session's own scratch folder.

| Folder | What it holds |
|---|---|
| CB2/RESUME.md | state of every open kit, next commands, questions, claims |
| CB2/trial_tree_text.patch.xz | all changes of CB2's trial tree in rebuild/src, include and tests, against fbdbb63ea5 (566 files). `xz -d`, then `patch -p1` |
| CB2/text/ | one more source of that tree (0x00AC6D50) |
| CB2/tools, extra, later | CB2's scripts, README drafts and later texts |
| CB3/RESUME.md | the same for CB3 |
| CB3/in/ | inputs of the kits not built yet: C_OWNNAMES_1, C_IPTR_1, C_DISKFILE_1, C_CTCTAB_1, C_TABFN_2 and later ones |
| CB3/nv/act1, act2 | trial texts of the action tables |
| CB3/tools, later | CB3's scripts and later texts |

CB1's note follows when its last gate has ended. Paths in the scripts and notes are those of the session. Nothing here is a finished kit; finished ones are in agents/C/kits.

Left out: compiled objects, copies of the repository, files over 150 KB, and the oracle tables and tools of the trial tree (made again by the build).
