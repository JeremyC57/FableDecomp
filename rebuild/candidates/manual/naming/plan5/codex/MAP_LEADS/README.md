# Symbol-map leads for Codex's own records

Decision leads from the retail symbol map for the open records of `plan5/assign/codex/*.tsv`, and only those. This is not a map dump.
The map itself is PDB-derived and stays out of the repo.

- **Map head:** FullDecomp `8ab1461a9d`. The tracker and assign files are read at that commit, with the refreshed map built on 2026-12-18.
- **Converter:** `map_to_decisions.py <map out> <OUT> --lane CODEX`, run at the default tiers `P3,P2,P1,LIB`. A copy will be in
  `tools/decomp_pipeline/linux_lane/lane_tools/pipeline5/` (`init` reads these files directly). CAND rows are left out: they are leads only and
  never a basis.
- **Filters:**
  - Every line passed `plan5/tools/decisions_check.py --pending` at that head. 6 FAIL lines were dropped: 5 `ONE_ADDRESS` (the name
    is bound at another address already) and 1 `BASIS`.
  - `current_symbol` is HEAD's `rebuild/oracles/self_symbols.tsv` spelling.
  - `shape` is recomputed against it, and nothing was already spelt.
  - Every `plan5/RESERVED.tsv` line is lane CODEX, so the reservation filter removed nothing.
- **Count:** 248 leads in 31 files: P1 183, P2 38, P3 1, LIB 26 (24 `sdk:vendor signature`, 2 `compiler`). By shape: signature 192,
  token 53, binders 3.

## Files
- `<unit>.tsv`: one owner unit (`plan5/OWNER_UNITS.tsv`) with 2 or more leads.
- `singles_<family>.tsv`: the single-lead units of one family, bundled into one file (196 of the 248 leads; most of your units hold one record).
- Columns: `address  current_symbol  proposed_symbol  basis  evidence  shape`.
  - `evidence`: `symbol map <tier>: <source tags>`. Each tag is an evidence family: `vt` (retail RTTI / vftable slot), `ref` /
    `ref1` (Ego_r reference propagation), `cf` (the candidate's own references confirmed in a donor), `byt` (exact bytes or unique
    shape), `cdx` / `cdxr` (your own retail map), `lib` / `libm` / `libx` (library signature tables).
  - `shape`:
    - `token`: only the name part changes, so it is a plain respell.
    - `binders`: the self row already has the name and only binder rows and table lines change.
    - `signature`: the code after the name differs, so it is a port (T3_ADD.tsv, or an autoport route) and not a rename.

## Precision and what counts as proven
Precision comes from the map README's PRECISION section. The holdout withheld 15 % of the tracker's `agree_pdb` seeds.

| Basis in this list | Measured | Counts as |
|---|---|---|
| P3 / P2: three or two evidence families agree | 100 % on the holdout | **Proven** (two sources). Basis `pdb`, no DESCRIPTIVE line. |
| P1 by `ref`: strong position votes or shape-confirmed | 100 % (275 / 0) | **Proven, one source**: the name is in a PDB set (one-PDB ruling). Basis `pdb`; write "one source" in the README. |
| P1 by the slot family (`vt`, `cdx`, `rtti`) | 100 % (1,718 / 0); `cdx` is no true holdout | Proven, one source, as above. |
| P1 by `cf` | 99.7 % (592 / 2) | Proven, one source, as above. |
| LIB `compiler` (`??_` names) | library signature, toolchain grade | Proven as a compiler name: basis `compiler`, no DESCRIPTIVE line. |
| LIB `sdk:vendor signature`: a vendor library match (strmbase, libvorbis, zlib, libogg, LZO) for a name no PDB set holds | proven = confidence high, whole section; very likely = a unique medium match that a second source agrees with | **Best-guess (SDK name)**: one `DESCRIPTIVE.tsv` line each, basis `sdk:vendor signature` plus the library. |

The map was also checked on open records: its proven-tier names agreed with an existing evidence target 2,408 times and differed 16
times (99.3 %). Some of the 16 are donor folds. A lead is a decision line, not a proof: the row still goes through its build round
and the gate.
