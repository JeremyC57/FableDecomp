# tools02h: lane writers write into the current directory's checkout, never a FABLE_ROOT that names another one

One patch against origin 3be049dc49. `git apply --check` is clean. Nothing changes until the coordinator applies it.

| file | what |
|---|---|
| `patches/01_write_root.patch` | new `lane_tools/lane_root.py`; `naming_batch/apply_table.py`, `naming_batch/apply_rows.py` and `naming_batch/respell_batch.py` use it |
| `test_tools02h.sh WT [OUT]` | seven cases in throwaway git checkouts, with and without the patch; prints `TEST_TOOLS02H_OK` (`logs/test_tools02h.log`) |

## The gap (V01-2, 2026-12-15)
`source $S/wine/env.sh` exports `FABLE_ROOT=/home/user/FableDecomp`, the shared checkout. Two things followed from that:
- `apply_table.py` read `FABLE_ROOT`, and defaulted to the shared checkout when it was unset.
- `respell_batch.py` ran `apply_table.py` (in `verify_moves`), `cc.py` and `pk_all.py` under the inherited environment.

So a `respell_batch.py build` in a worktree, run after `env.sh`, wrote the kit's table lines into the shared
`rebuild/oracles/reloc_bindings.tsv`. It then restored only the worktree's copy. Its compiles also took the shared checkout's
`rebuild/include` (`verify_and_land.env()` puts `ROOT/rebuild/include` on the include path).

V01's build did this, and it broke the S2_SIZE2 landing gate's tracker step. The coordinator restored the file, and no commit carries
foreign lines. `land_check.sh` itself was never affected: it re-exports `FABLE_ROOT=$R` after `env.sh`.

## The patch
- **`lane_root.write_root(tool)`** returns the git toplevel of the current directory.
  - A `FABLE_ROOT` naming the same checkout is fine.
  - So is a `FABLE_ROOT` naming a directory that is not a git checkout (the scratch trees tests build; the tools02f D form).
  - A `FABLE_ROOT` that is **another** checkout stops the tool (exit 1) with the fix in the message, unless `FABLE_ROOT_FORCE=1`.
  - With no checkout and no `FABLE_ROOT` it stops too.
- **`apply_table.py`** and **`apply_rows.py`** take their root from it, in place of `os.environ.get('FABLE_ROOT', '/home/user/FableDecomp')`.
  `apply_table.py` prints the table path it writes.
- **`respell_batch.py`**: `main()` sets `FABLE_ROOT` and `W` to the worktree (`ROOT`, the cwd) before `prep` / `build`, and prints a line
  when it changed them. Every tool it runs (cc.py's include path, apply_table, pk_all, the tracker) then reads and writes the worktree.
  `verify_moves` also passes `FABLE_ROOT=ROOT` to `apply_table` explicitly.

## Other lane tools with a hard-coded `/home/user/FableDecomp` (grep of `tools/`, 2,490 files mention the path)
Only two of the tools the gate and the respell flow run write into a checkout: apply_table and apply_rows, both patched. The rest:
- **Read-side defaults.** Each reads the shared checkout when `FABLE_ROOT` is unset, but writes only to its own output directory:
  `pk_all/pk_all.py`, `pk_all/one.py`, `pk_all/select_rows.py`, `pk_all/audit_run.py` (`os.environ.get('FABLE_ROOT', ...)`),
  `bounds/extent.py`, `name_gate.py`, `layout/laymove.py` (the include path), `c2probe/c2dbg.py`. The gate exports `FABLE_ROOT`, so
  under it they read the right tree. Left as they are; a later round may point their defaults at the git toplevel too.
- **Coordinator tools meant for the shared checkout:** `coordinator/land_check.py`, `coordinator/witness501s.py`,
  `coordinator/pick_parked.py` (it writes under `$S`).
- **Archived one-off agent tools** under `naming_batch/agent_tools/`, `retry_tools/` and `agent_kits/` (fixed `R` / `cd`). These are not on
  any current path.
- `naming_status.py` and `hdr_gate.py` take their root from their own file location or the cwd, which is already right.
- `c32x/fx/cc.py`, `c32x/work/lnk.py` and `c32x/tools/vgrade.py` require `FABLE_ROOT`, and only read. Their callers set it
  (`respell_batch` now does).

## Test (`logs/test_tools02h.log`)
Two throwaway checkouts are made under OUT: "mine" (the cwd) and "other" (standing for the shared checkout). Each has a two-line table,
a one-row catalog and its landed source. There is also a plain directory with no git. The tip's tools are copied out, patched and
unpatched.

| case | unpatched | patched |
|---|---|---|
| A apply_table, `FABLE_ROOT=other` | writes other (the bug) | exit 1 with the refusal; both tables unchanged |
| B `FABLE_ROOT_FORCE=1` | | writes other |
| C `FABLE_ROOT` unset | | writes mine |
| D `FABLE_ROOT=mine` | | writes mine |
| E `FABLE_ROOT=plain` (no git) | | writes plain |
| F apply_rows, `FABLE_ROOT=other` | copies into other's landed file (the bug) | refuses, copies nothing; with `FABLE_ROOT=mine` copies into mine |
| G respell_batch `main()` (prep stubbed), `FABLE_ROOT=other` | FABLE_ROOT stays other | FABLE_ROOT = W = mine; verify_moves passes FABLE_ROOT=ROOT |

Nothing in the test touches WT or the shared checkout.
