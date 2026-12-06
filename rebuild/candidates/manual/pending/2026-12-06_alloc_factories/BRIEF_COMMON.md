# Alloc-factory agents (2026-12-06): common brief

You author new rows for retail `Fable.exe` def/behaviour factories `<Class>::Alloc` so they compile under VC7.1 to the retail
bytes. You hand back batches; the coordinator (Account A) lands them. Read first, in this order:
1. `/home/user/FableDecomp/CLAUDE.md` (working rules: byte purity, shared headers, names right the first time).
2. `/home/user/FableDecomp/rebuild/candidates/manual/pending/2026-12-06_alloc_factories/README.md` (pool, pre-screen, pilot).
3. The pilot row: `.../2026-12-06_alloc_factories/pilot/` (source, test, header diff). It grades RELOCATION_MATCH strict.
4. `/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/chunk_pool/EXTRA_RULES.md`: the agent rules. Especially
   2026-10-26, 2026-10-28 (names), 2026-11-05 (stand-in names), AUTH30 (in-class script `Alloc` and ctor: the nf88 form, through the
   shared header only), 2026-11-24 (new row whose leaf calls a NEQ copy).
5. `/home/user/FableDecomp/docs/journal/2026-12/2026-12-04_function_partition.md` (the "Tier 1" section: the first pilot's
   C2259 abstract-class failures and the inlined-constructor DIFFERs).
6. Precedents: the 12 landed def `Alloc` rows (`grep -rl 'SIPAVCDefClassBase@@XZ' rebuild/src/compiled | grep _Alloc_`), and the
   landed `CTC*::Alloc` rows (`find rebuild/src/compiled -name '*_Alloc_*.cpp'`, 1,168 files) for other factory forms.

## Environment (every Bash call)
```
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad
source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agent<YOU>          # your workspace (DEF or BEH): write ONLY here
W=$S/w23/wt_<YOU>            # your private worktree: FABLE_ROOT. Read-only for you (its manifest already has your pool's rows)
T=$W/tools/decomp_pipeline/linux_lane/lane_tools
cd $W
```
- **Never** run git (not even read-only), never write under `/home/user/FableDecomp` or `$W`, never read `.git/`.
- Write only under `$A`. Kill only PIDs you started (never pkill / killall / `wineserver -k`); wait on jobs by PID.
- If `$S/LANDING_IN_PROGRESS` exists, do not start a grade; wait (sleep 60 between checks) until it is gone.
- Disk is limited: delete your `$A/lvw*` grade directories once a batch is graded.

## Method per row
1. Read the retail bytes: `objdump -d -M intel --start-address=0x<a> --stop-address=0x<a+len> "$FABLE_EXE"`, and the callee rows
   (`$W/rebuild/src/compiled/<aa>/<bb>/*_<callee>.cpp`, names in `$W/rebuild/oracles/auto-re-candidates.tsv`).
2. Model the class with its shared header (`#include "engine/<Class>.h"`), never a local padded struct when a header exists. The
   class must not be abstract: the header needs the ctor and the CDefClassBase / base-class pure-virtual overrides declared. Add them
   as an **add-only opt-in** (`#ifdef FABLE_RETAIL_<CLASS>_<WHAT>` ... `#endif`, declarations only, no layout change) in your overlay
   copy `$A/HEADERS/engine/<Class>.h` (copy the header from `$W/rebuild/include` first; keep every existing line). Reuse an existing
   opt-in when one already declares what you need. Cite each declared member's spelling from the PDB name sets
   (`$W/ghidra_out/egor_pdb_names.tsv`, `fablewin_pdb_names.tsv`, `egod_carved_names.tsv`); say "one PDB" when only one has it.
   A class with **no** engine header: follow the landed precedent (`CThunderBattleDef_Alloc_004e4624.cpp`): declare the class in the
   row, deriving from the shared base header, members from Ego_r.pdb (`$W/ghidra_out/struct_layouts_egor.tsv`) at retail offsets.
3. `tailjmp` rows: the out-of-line ctor is a landed row, so declare it (not inline) and `return new <Class>;`, with
   `#pragma optimize("s",on)` if the bytes are /Os (the pilot is). `inline` rows: model the inline ctor exactly as retail inlines it
   (base ctor call, vtable store, member stores in retail order). If two honest attempts DIFFER, hold the row with the diff.
4. Test: a small behaviour test printing exactly `<addr>_TEST PASS` (pilot / landed precedent form).
5. **clang pre-check before every cl run** (a cl compile error spins Wine at 100% CPU instead of exiting):
   `clang++ -fsyntax-only -m32 -target i686-pc-windows-msvc -fms-extensions -fms-compatibility -fms-compatibility-version=13.10 -w -I $A/HEADERS -I $W/rebuild/include row.cpp`
   Fix every error first. If cl still runs past 150 s on one row, kill that cl PID, and hold the row after two such hangs.
6. Grade (read-only; never `--land`):
   ```
   python3 $T/chunk_pool/oracle_from_exe.py $A/batches/bN/rows.tsv <YOU>_bN      # rows.tsv: address module name length -> $S/batch/<YOU>_bN_oracle.tsv
   FABLE_ROOT=$W FABLE_HDR_OVERLAY=$A/HEADERS LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$A/lvw_bN \
     timeout 1800 python3 -u $T/vland.py $A/batches/bN/payload.json $S/batch/<YOU>_bN_oracle.tsv > $A/batches/bN/vland.log 2>&1
   ```
   Payload: `{"result":{"authored":[{address,module,name,source_cpp,test_cpp,pass_pattern,leaf,flags?}]}}` (source/test are the file
   text; `leaf` = the exact mangled symbol; `flags` only for extras beyond `/O2 /Oy /W3`). Grade in groups of about 10 rows.
   Accept only MATCH / RELOCATION_MATCH with the test PASS under the strict flags above, and no RELOC_IDENTITY.
7. Headers: run `python3 $T/coordinator/hdrcheck2.py $A/HEADERS` from `$W` (it takes the overlay directory). Every CHANGED header
   must show `default=same` and `=same` for every pre-existing macro (the opt-in changes nothing for existing includers); a new
   header prints NEW. Pin any static assert whose line moved (`FABLE_STATIC_ASSERT_AT`).

## Hand-back (per batch, `$A/batches/bN/`)
- `rows.tsv` (address, module, name, length), `payload.json`, `vland.log`.
- `VERDICTS.tsv`: address, class, verdict (RELOCATION_MATCH / MATCH / HELD), reason or blocker, header(s) touched.
- `HEADERS_TOUCHED.txt`: the overlay headers this batch needs, with the hdrcheck2 line for each.
- Running files in `$A/`: `NOTES.md` (what you learned, recipe changes), `NAME_FIXES.tsv` (address, wrong landed spelling, right
  spelling, two sources), `RULINGS_NEEDED.tsv` (question, rows blocked), `HEADER_REQUESTS.tsv` (a header outside your set).

## Round one
Do **one pilot batch of 10 rows** first (the easiest: `tailjmp` with a header), then batches of about 20, and **stop after 50 rows
graded** (matched or held). Then write your NOTES.md summary and end with a short report: rows matched / held per batch, header
opt-ins added, rulings needed. The coordinator lands round one, then sends you round two. Do not wait for anything; just stop.
