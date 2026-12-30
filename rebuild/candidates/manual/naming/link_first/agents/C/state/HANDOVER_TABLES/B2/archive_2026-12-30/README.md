# What stood only on the second builder machine, 30 December 2026

Text bundles, each under 380 kB; `INDEX.tsv` has one line per file (class, bundle, path on that machine, sha1, other places with the same text). `python3 unpack.py OUTDIR [TEXT]` writes them out again.

| Class | What |
|---|---|
| scripts | every own script of the work folders (`swarm`, `lanes/CB3`, `lanes/CD2`, `lanes/GATE`, `lanes/ahead`, `research`): once per text. The ones in use on the last day are also loose in `B2/swarm` |
| notes | README drafts, state pages, plans |
| drafts | sources and headers that are no text of the repository: rows that no kit has changed, trial forms, instantiation tests. Not reviewed; compare with the head before use |
| lists | input lists and tables of the kits, small lists of the work folders |

Paths are neutral (`SCRATCH`, `NNN`, `TASKS`, `SESSION`, `MODEL`). Not here, on purpose: objects, logs, caches and measurement output (made again by the scripts), earlier drafts of rows that have landed in a kit, copies of the tree, foreign packages.
