#!/bin/bash
# chain.sh [tests]: the build link's generated parts from a probe folder, all steps of README.md in order. Without `tests` about six minutes, 200 MB in $OUT.
#   LP        probe folder (obj, rows.tsv, self.tsv, coff.tsv, coffanon/unresolved.tsv), only read
#   FABLE_ROOT  the source tree of its commit (probe/carry.py makes both)            OUT  output folder, a new one for each snapshot
#   PDBDIR    folder with Ego_r.pdb, Ego_d.pdb, FableWin.pdb, FableWin.exe            UUID  uuid.lib of the VC 7.1 lane
#   DXLIB     Lib folder of the DirectX SDK (Summer 2004): dinput8.lib, dxguid.lib, strmiids.lib; the xiph sources of vendor_libs.tsv under FABLE_THIRDPARTY
#   FABLE_EXE, FABLE_VC71, FABLE_VS2003_LIB, FABLE_THIRDPARTY, WINEPREFIX as for the lane; FABLE_LIBSIG_LIBDIRS as lib_verify.py wants it (vs2003rtm=<dir>:coda=<dir>)
#   CENSUS    the census cache of the same commit (tests)                              WORK  work folder of the tests, emptied by them
#   All paths absolute. Stops at the first step that fails.
#   FROM      name of a step as printed: leaves out the steps before it, to go on after a repair
#   BEFORE, TABLES  lists of names and tables that were open before: then open_report.py runs; it only reports, so the chain goes on when it fails and says so at the end. REPORT  its further arguments (--kits, --inflight, --claims, --known), paths without spaces
#   EXE       folder outside every git tree for the exe (chain.sh exe); FORCE=/FORCE and PARTIAL=--partial for a link of some objects
#   SITES     list of places (WRONG_BODY.tsv) for which check_copies.py states the verdict
# `exe` links the exe from an existing $OUT and checks it: gen_exe.py, check_link.py on the sorted objects, link.exe, check_exe.py; `exetests` runs test_exe.py on it.
# `tests` runs the test programs on an existing $OUT, one after the other.
set -u -o pipefail
# bash reads a script while it runs: an edit during a run would change the run. So it goes on in a copy of its own.
if [ -z "${CHAIN_HOME:-}" ]; then c=$(mktemp) && cp "$0" "$c" && CHAIN_HOME=$(cd "$(dirname "$0")" && pwd) exec bash "$c" "$@"; exit 1; fi
trap 'rm -f "$0"' EXIT
mkdir -p "$OUT"; G=$CHAIN_HOME; O=$(cd "$OUT" && pwd); R=$FABLE_ROOT; UNRES=$LP/coffanon/unresolved.tsv
STUBS=strmbase-dxsdk-sum2004                                                         # its landed stubs in rows.tsv
LINKEXE=$FABLE_VC71/bin/link.exe; SYS=$WINEPREFIX/drive_c/windows/system32
export PYTHONDONTWRITEBYTECODE=1; unset LINK
step() { local t=$SECONDS n=$1; shift; [ -z "${FROM:-}" ] || [ "$FROM" = "$n" ] || return 0; FROM=; echo "== $n"; nice -n 15 "$@" 2>&1 | tail -${TAIL:-12}; local rc=$?; echo "   rc $rc, $((SECONDS - t)) s"; [ $rc = 0 ] || BAD="${BAD:-FAILED:} [$n]"; [ $rc = 0 ] || [ -n "${TESTS:-}" ] || { echo "CHAIN FAILED at $n"; exit 1; }; }
py() { local s=$1; shift; step "${LABEL:-$s}" python3 "$G/$s.py" "$@"; }
SRC=(--exe "$FABLE_EXE" --root "$R" --rows "$LP/rows.tsv" --self "$LP/self.tsv")
# the vendor objects of the link: those that vendor.tsv calls a MATCH. VLIB: of them the ones for names of the link; WHOLE: vendor sources taken whole (gen_dropped.py)
loose() {
  LOOSE=(); VLIB=(); WHOLE=(); local d x
  for d in vendor strmbase; do
    [ -e "$O/$d/vendor.tsv" ] || continue
    for x in $(awk -F'\t' 'NR > 1 && $4 == "MATCH" {print $1}' "$O/$d/vendor.tsv" | sort -u); do
      [ -s "$O/$d/$x" ] || { echo "CHAIN FAILED: $d/$x is not there"; exit 1; }
      LOOSE+=(--loose "$O/$d/$x"); [ $d = strmbase ] || VLIB+=(--lib "$O/$d/$x")
      case $x in lzo1x_f1.obj|inflate.obj) WHOLE+=(--loose "$O/$d/$x");; esac
    done
  done
  REACH=(--rows "$LP/rows.tsv" --self "$LP/self.tsv" "${OBJ[@]}" "${NAMES[@]}" "${DROPT[@]}" ${LOOSE[@]+"${LOOSE[@]}"})
  CLINK=("${SRC[@]}" "${NAMES[@]}" "${LIBS[@]}" ${LOOSE[@]+"${LOOSE[@]}"} "${DROPT[@]}")
  COPIES=("${SRC[@]}" "${OBJ[@]}" "${NAMES[@]}" "${DROPT[@]}" ${LOOSE[@]+"${LOOSE[@]}"} --objs "$O/reach/objs.txt" --alias "$O/data/alias.rsp" --cut "$O/cut" --link "$O/link_reach")
  FADDR=("${SRC[@]}" "${OBJ[@]}" "${NAMES[@]}" "${DROPT[@]}" ${LOOSE[@]+"${LOOSE[@]}"} --objs "$O/reach/objs.txt" --alias "$O/data/alias.rsp")
  DATA=("${SRC[@]}" --unreached "$O/list/functions.tsv" "${OBJ[@]}" "${COFF[@]}" --uses "$O/uses_all.tsv" --alias "$O/alias" --vft "$O/vft" --cut "$O/cut" --vars "$O/vars"
        --open "$O/link/open.tsv" --layouts "$O/layouts.tsv" "${NAMES[@]}" "${DROP[@]}" ${LOOSE[@]+"${LOOSE[@]}"} "${PDBX[@]}")
  CDATA=("${SRC[@]}" "${OBJ[@]}" "${NAMES[@]}" "${LIBS[@]}" ${LOOSE[@]+"${LOOSE[@]}"} "${PDBX[@]}" --objs "$O/data/objs.txt" --alias "$O/data/alias.rsp" --data "$O/data/data.obj" --vars "$O/vars/vars.tsv" --layouts "$O/layouts.tsv")
}
COFF=(--coff "$LP/coff.tsv"); OBJ=(--objdir "$LP/obj"); NAMES=(--libnames "$O/check/names.tsv"); LIBS=(--libs "$O/libs/imports.rsp" --lib "$FABLE_VS2003_LIB/oldnames.lib" --lib "$UUID"); DROP=(--dropped "$O/dropped/dropped.txt"); DROPT=(--dropped "$O/dropped/dropped.tsv")
PDB2=(--pdb "$PDBDIR/Ego_r.pdb" --pdb "$PDBDIR/FableWin.pdb"); PDBX=("${PDB2[@]}" --pdb-exe "$PDBDIR/FableWin.exe")
CHECK=(--exe "$FABLE_EXE" --root "$R" --uses "$O/uses.tsv" --unresolved "$UNRES" "${COFF[@]}" --rows "$LP/rows.tsv" --libs "$O/libs/imports.rsp"
       --lib "$FABLE_VS2003_LIB/oldnames.lib" --lib "$UUID")
LAY=(--exe "$FABLE_EXE" --root "$R" --alias "$O/alias" --open "$O/link/open.tsv" --vendor "$O/vendor" --vendor "$O/strmbase" --source libogg-1.1.1 --source libvorbis-1.0.1
     --lib "$DXLIB/dinput8.lib" --lib "$DXLIB/dxguid.lib" --lib "$DXLIB/strmiids.lib" --lib "$UUID")
export FABLE_VENDOR_OBJ=$O/vendor/cache
loose
if [ "${1:-}" = exe ] || [ "${1:-}" = exetests ]; then
  E=${EXE:?}; mkdir -p "$E"; E=$(cd "$E" && pwd)
  CE=(--built "$E/build.exe" --map "$E/build.map" "${SRC[@]}" "${OBJ[@]}" --objs "$E/objs_sorted.txt" ${LOOSE[@]+"${LOOSE[@]}"} --gaps "$O/data/gaps.tsv" ${PARTIAL:-})
  if [ "$1" = exetests ]; then TESTS=1; TAIL=${TAIL:-90}; py test_exe --work "$E/test" "${CE[@]}"
    py test_run_link --link "$LINKEXE" --objs "$E/objs_sorted.txt" --rsp "$E/exe.rsp" --work "$E/test"
    py test_lists --work "$E/test" --data "$O/data" --built "$E/build.exe" --map "$E/build.map" --cut "$O/cut" "${FADDR[@]/#$O\/reach\/objs.txt/$E/objs_sorted.txt}"; echo "TESTS ${BAD:-OK}"; [ -z "${BAD:-}" ]; exit; fi
  py gen_exe "${SRC[@]}" "${OBJ[@]}" --objs "$O/reach/objs.txt" --alias "$O/data/alias.rsp" --libs "$O/libs/imports.rsp" --lib "$FABLE_VS2003_LIB/oldnames.lib" --lib "$UUID" ${LOOSE[@]+"${LOOSE[@]}"} --out "$E"
  LABEL="check_link of the sorted objects" py check_link "${CLINK[@]}" "${OBJ[@]}" --vft "$O/vft/vft_names.tsv" --objs "$E/objs_sorted.txt" --alias "$O/data/alias.rsp" --reach "$O/reach" --out "$E/link"
  TAIL=60 LABEL="link.exe" py run_link "$LINKEXE" "$E/exe.rsp" "$E/link.log" ${FORCE:-}
  py check_exe "${CE[@]}" --out "$E/check"
  py exe_size --built "$E/build.exe" --map "$E/build.map" --cut "$O/cut" "${FADDR[@]/#$O\/reach\/objs.txt/$E/objs_sorted.txt}" --out "$E/size.tsv"
  echo "CHAIN ${BAD:-OK}"; exit
fi
if [ "${1:-}" = tests ]; then
  TESTS=1; TAIL=${TAIL:-90}
  W=${WORK:?}; mkdir -p "$W"
  py check_alias "$R" "$LP/rows.tsv" "$CENSUS" "$O/alias/names_alias.tsv"
  TEST_OTHER_DLL=$SYS/oleaut32.dll py test_implibs "$(realpath "$O/libs")" -- "${CHECK[@]}" --out "$W/ti"
  py test_slots "$LP" "$O" "$R" "$CENSUS" "$W/ts"
  py test_cut "${OBJ[@]}" --cut "$O/cut" --link "$LINKEXE" --work "$W/tc" -- "${CLINK[@]}"
  py test_names --cut "$O/cut" --link "$LINKEXE" --work "$W/tn" -- "${CLINK[@]}" "${OBJ[@]}"
  py test_vendor --exe "$FABLE_EXE" --root "$R" --stubs "$O/strmbase/vendor.stubs" --work "$W/tv" --cut "$O/cut" --link "$LINKEXE"
  py test_layouts --work "$W/tl" "${LAY[@]}"
  py test_small --pdb "$PDBDIR/FableWin.pdb" --pdb-exe "$PDBDIR/FableWin.exe"
  py test_vars --link "$LINKEXE" --work "$W/tr" --cut "$O/cut" --made "$O/vars" "${CDATA[@]}" --out "$W/cd"
  py test_data --link "$LINKEXE" --work "$W/td" "${CDATA[@]}" --out "$W/cd" -- "${DATA[@]:2}"
  py test_blocks --work "$W/tb" "${CDATA[@]}" --out "$W/cd"
  py test_reach --link "$LINKEXE" --work "$W/tz" --reach "$O/reach" --data "$O/data" --cut "$O/cut" -- "${CLINK[@]}" --vft "$O/vft/vft_names.tsv" "${OBJ[@]}"
  py test_private_names --work "$W/tp" --exe "$FABLE_EXE" --root "$R" --link "$LINKEXE" "${NAMES[@]}" "${PDBX[@]}"
  py test_open_report
  py test_row_data "${OBJ[@]}" --rows "$LP/rows.tsv" --self "$LP/self.tsv" --exe "$FABLE_EXE" --work "$W/trd"
  py test_addresses "${FADDR[@]}"
  py test_lists --work "$W/tli" --data "$O/data" "${FADDR[@]}"
  py test_copies --work "$W/tcopies" "${COPIES[@]}"
  echo "TESTS ${BAD:-OK}"; [ -z "${BAD:-}" ]; exit
fi
mkdir -p "$O/trap"
tail -n +2 "$UNRES" | cut -f2 > "$O/unres_names.txt"
py uses "$LP/obj" "$LP/rows.tsv" "$LP/self.tsv" "$FABLE_EXE" "$O/unres_names.txt" "$O/uses.tsv"
py uses "$LP/obj" "$LP/rows.tsv" "$LP/self.tsv" "$FABLE_EXE" "+$O/unres_names.txt" "$O/uses_all.tsv"
py gen_implibs --exe "$FABLE_EXE" --root "$R" --uses "$O/uses.tsv" --out "$O/libs" --libdir "$FABLE_VS2003_LIB" --libdir "$FABLE_VC71/lib" \
  --ordinals "$SYS/wsock32.dll" --ordinals "$SYS/oleaut32.dll"
TAIL=2 LABEL="check_implibs, for the vendor objects" py check_implibs "${CHECK[@]}" --out "$O/check" --link "$LINKEXE"
py gen_vendor_objs --exe "$FABLE_EXE" --root "$R" --names "$O/check/names.tsv" --not "$STUBS" --out "$O/vendor"
LABEL="gen_vendor_objs, stubs" py gen_vendor_objs --exe "$FABLE_EXE" --root "$R" --stubs "$STUBS" --rows "$LP/rows.tsv" --out "$O/strmbase"
tail -n +2 "$O/strmbase/vendor.tsv" | cut -f2 > "$O/strmbase/vendor.stubs"
loose
py check_implibs "${CHECK[@]}" ${VLIB[@]+"${VLIB[@]}"} --out "$O/check" --link "$LINKEXE"
py gen_dropped "${SRC[@]}" "${OBJ[@]}" "${COFF[@]}" --members "$O/check/members.tsv" ${WHOLE[@]+"${WHOLE[@]}"} --out "$O/dropped"
py gen_alias "${SRC[@]}" --uses "$O/uses_all.tsv" --defined --unresolved "$UNRES" "${COFF[@]}" "${OBJ[@]}" "${NAMES[@]}" "${DROP[@]}" ${LOOSE[@]+"${LOOSE[@]}"} --out "$O/alias"
py vft_census "$LP/obj" "$LP/rows.tsv" "$LP/self.tsv" "$FABLE_EXE" "$O/alias/names_alias.tsv" "$O/check/names.tsv" "$R" "$O/vft" "${DROP[@]}" ${LOOSE[@]+"${LOOSE[@]}"}
py gen_cut "${SRC[@]}" "${OBJ[@]}" "${COFF[@]}" --alias "$O/alias" --vft "$O/vft" "${NAMES[@]}" "${LIBS[@]}" "${DROP[@]}" ${LOOSE[@]+"${LOOSE[@]}"} \
  --pdb "$PDBDIR/Ego_r.pdb" --pdb "$PDBDIR/Ego_d.pdb" --pdb "$PDBDIR/FableWin.pdb" --out "$O/cut"
LABEL="check_link after the cuts" py check_link "${CLINK[@]}" "${OBJ[@]}" --vft "$O/vft/vft_names.tsv" --objs "$O/cut/objs.txt" --alias "$O/cut/alias.rsp" --out "$O/link"
py gen_vars "${SRC[@]}" "${OBJ[@]}" --cut "$O/cut" "${PDB2[@]}" --out "$O/vars"
LABEL="gen_reach, the list" py gen_reach "${REACH[@]}" --objs "$O/vars/objs.txt" --alias "$O/cut/alias.rsp" --list --out "$O/list"
py gen_layouts "${LAY[@]}" --out "$O/layouts.tsv"
py gen_data "${DATA[@]}" --out "$O/data"
cp "$G/lk_unreached.cpp" "$O/trap/"; cd "$O/trap" || exit 1
step "lk_unreached.obj" wine "$FABLE_VC71/bin/cl.exe" /nologo /c /O2 lk_unreached.cpp
py gen_reach "${REACH[@]}" --objs "$O/data/objs.txt" --alias "$O/data/alias.rsp" --trap "$O/trap/lk_unreached.obj" --again "$O/data/discounted.tsv" --out "$O/reach"
LABEL="check_link of the finished objects" py check_link "${CLINK[@]}" "${OBJ[@]}" --vft "$O/vft/vft_names.tsv" --objs "$O/reach/objs.txt" --alias "$O/data/alias.rsp" --reach "$O/reach" --out "$O/link_reach"
py check_data "${CDATA[@]}" --out "$O/check_data"
if [ -n "${BEFORE:-}" ]; then
  TESTS=1 TAIL=60 py open_report --before "$BEFORE" --alias "$O/alias" --cut "$O/cut" --data "$O/data" --reach "$O/reach" "${NAMES[@]}" --link "$O/link_reach" ${TABLES:+--tables "$TABLES"} \
    "${COFF[@]}" --uses "$O/uses.tsv" --root "$R" ${REPORT:-} --out "$O/report"
fi
py find_addresses "${FADDR[@]}" --out "$O/plain_addresses.tsv"
py gap_words --data "$O/data" "${FADDR[@]}" --out "$O/gap_words.tsv"
LABEL="check_copies, four lists" py check_copies "${COPIES[@]}" ${SITES:+--sites "$SITES"} --out "$O/copies"
echo "CHAIN ${BAD:-OK}"; [ -z "${BAD:-}" ]
