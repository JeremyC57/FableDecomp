# marker -- `Compiler = 'rtm-vs2003'` (item 1b)

A catalog row may now say `Compiler = 'rtm-vs2003'`: it is built with the RTM cl 13.10.3077 but against the genuine
VS .NET 2003 `Vc7/include` (and `Vc7/lib`), not the WinDDK 3790.1830 headers the Wine lane's `FABLE_VC71` carries.
The marker is honoured everywhere `qfe4035` already is.

## Files
- `MARKER.patch` -- unified diff, `patch -p1` from the repo root. 9 files. The ps1 hunks are LF (main's checkout form and
  the blob form; `.gitattributes` makes ps1 CRLF on a fresh checkout). Applies to main as of this run (ps1 at offset 245).
- `MARKER_ps1_crlf.patch` -- the same ps1 hunks in CRLF, for a CRLF checkout (`patch -p1 --binary`).
- `MARKER_TEST.txt` -- test log (T1-T5 + dry-runs).

## What changes
- `verify_and_land.py`: `VS2003` root (`FABLE_VC71_VS2003`; on Windows it falls back to `FABLE_VC71`, which already is the
  VS 2003 tree), `TOOLSETS`, `use_vs2003()`, `use_default()`, `use_toolset(name)` (unknown value -> ValueError),
  `toolset_env()` swaps INCLUDE and prepends LIB for cl and both link calls. Per row the toolset follows the catalog
  `compiler` field (or `--qfe` / new `--vs2003` for the whole run); a missing view prints `NO_TOOLSET` and skips the row
  (no silent fall back to WinDDK). The landing writes `Compiler = '<name>'` for any non-default toolset.
- `reloc_audit.py`, `reloc_rename.py` (2 places), `retype_landed.py` (catalog_block reads `Compiler`; selection by
  `use_toolset`), `lane_tools/recheck.py`, `coordinator/witness501s.py`, `coordinator/mk_recheck_payload.py`,
  `coordinator/mk_recheck_extra.py`: carry and honour the field.
- `rebuild/build_candidates.ps1`: `$vcVs2003Root` (`FABLE_VC71_VS2003` else `$vcRoot`), `rtm-vs2003` branch (throws if
  `bin\cl.exe` / `include\vector` missing; unknown Compiler throws), INCLUDE/LIB swapped for the row and restored after.

## Behaviour note (intended)
Before the patch, `recheck.py` did not carry `Compiler`, so `--recheck-landed` regraded qfe4035 rows on RTM. Now they
regrade on QFE (00c7b8f0: RELOCATION_MATCH PASS both ways).

## Tests (MARKER_TEST.txt)
- T1 patched, view set: 6 marked rows PASS (strict and non-strict); qfe row and default rows unchanged vs T2.
- T2 original tools: qfe and default verdicts (reference).
- T3 patched, view unset: marked rows `NO_TOOLSET`, default/qfe rows unchanged (00c28fa0 is default-toolset and passes).
- T4 patched reloc_audit with a private bindings copy: same parity; file unchanged.
- T5 unit: switching, env rewrite, unknown value, retype_landed catalog parse, imports.
- Not run: the ps1 (no pwsh here); retype_landed / reloc_rename / witness501s end-to-end (they write into the repo).

## Lane setup (needed before c298 lands)
The view does not exist in this container (FLAGS F-NFB1-2). Recipe (what this run used, privately):
```
mkdir -p $S/sdk/vs2003 && unzip -q $S/vs2003/VisualStudio2003.zip '*/Vc7/include/*' -d <tmp>   # then copy Vc7/include to $S/sdk/vs2003/include
(cd $S/sdk/vs2003/include && sha1sum -c $FABLE_ROOT/tools/decomp_pipeline/libsig/vs2003_include.sha1)   # 0 failures
mkdir -p $S/wine/vc71rtm_vs2003 && cd $S/wine/vc71rtm_vs2003 && ln -s $S/wine/vc71rtm/bin bin && ln -s $S/sdk/vs2003/include include && ln -s $S/wine/vs2003lib lib
echo 'export FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003' >> $S/wine/env.sh
```
