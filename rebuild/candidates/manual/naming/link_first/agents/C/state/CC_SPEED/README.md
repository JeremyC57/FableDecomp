# The compile helper takes half the time (proposal to A)

`c32x/fx/cc.py` runs once for every compile of the lane tools. Its `catalog_toolset` decodes the whole `rebuild/build_candidates.ps1` (19 MB) and searches it for the 30 rows that have a `Compiler` value, so every compile paid about 0.3 s of processor time before cl started.

`cc.patch` looks for the row's own `Source` value first, in bytes, and reads `Compiler` in that block only. Nothing else changes.

| Check | Result |
|---|---|
| `fast_toolset.py ROOT`: every row with a `Compiler` value, about 700 others from the whole catalog, one source that is not there | same answer, 17 ms a call |
| Six rows compiled by both versions | same objects, except the one letter of the object's own file name |
| Processor time of the six whole compiles, without wineserver, on a busy machine | 2.6 s before, 1.2 s after |

In 50 seconds of our normal work cc.py took 15 % of the processors, more than cl.exe itself (10 %).

Also seen: `land_check.py` `head_path` starts `git ls-files` once for each row (about 0.15 s of processor time); one call for all paths and a table would do.
