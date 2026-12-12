# land_c32.sh RUN : land one agent run of NEW rows (route R56-2) into the repo working tree; every gate stops; no commit (commit_c32.sh does that).
# Env: S (scratch lane root, required), AGENT (agent folder under $S/w23, default agentC32X), NOCLEAN=1 to land on a dirty tree.
# Prints LANDED_OK_C32_<RUN> at the end. Log it to $S/c32land/<RUN>.log (commit_c32.sh reads that file).
set -u
: "${S:?set S}"; r=$1; C=$(cd "$(dirname "$0")" && pwd)
cd "$(git -C "$C" rev-parse --show-toplevel)"; source $S/wine/env.sh >/dev/null 2>&1; pgrep -x wineserver32 >/dev/null || wine cmd /c exit </dev/null >/dev/null 2>&1
T=tools/decomp_pipeline/linux_lane/lane_tools; LC=$T/coordinator; K=$LC/session_kit
stop() { echo "CHAIN_STOP $*"; exit 1; }
[ -f "$FABLE_EXE" ] || stop "no retail exe at FABLE_EXE"
[ "${NOCLEAN:-}" = 1 ] || [ -z "$(git status --porcelain)" ] || stop dirty
L=$S/land/C32_$r; rm -rf $L; mkdir -p $L $S/batch; cp -r $S/w23/${AGENT:-agentC32X}/runs/$r $L/$r; R=$L/$r
[ -z "$(find $L -name oracle.tsv)" ] && [ ! -d $R/rows/rebuild ] && [ -z "$(find $L -size +400k)" ] || stop layout
n=$(grep -c . $R/rows.txt); echo "rows $n"
python3 tools/decomp_pipeline/naming_status.py --dump-rec $L/base.json 2>&1 | tail -1 | cut -c1-80
mkdir -p $L/ob/C32_$r; cp $R/rows.tsv $L/ob/C32_$r/; (cd $L/ob/C32_$r && S=$S python3 $OLDPWD/$T/chunk_pool/oracle_from_exe.py rows.tsv C32_$r) || stop oracle
python3 $C/c32book.py bounds $R || stop bounds
S=$S L=$L P=C32_ RUNS=$r bash $K/batch_template.sh > $L/batch_template.log 2>&1; cut -c1-200 $L/batch_template.log
grep -q "^LANDED $n wins" $L/batch_template.log && grep -q "^WINS: $n$" $L/vland_$r.log && ! grep -q "LOSSES" $L/vland_$r.log || { git checkout -q -- . ; git clean -fdq rebuild; stop "vland not $n wins"; }
grep -E "^[0-9a-f]{8} +(MATCH|RELOCATION)" $L/vland_$r.log | cut -c1-120 | tee $L/grades.txt
grep -E "^[0-9a-f]{8} +(MATCH|RELOCATION)[A-Z_]*\[" $L/vland_$r.log && stop "a row won on a swept flag or pragma"
python3 $C/c32book.py relabel $R >/dev/null && [ -s $R/relabel_in.tsv ] && { python3 $LC/relabel_tab.py $R/relabel_in.tsv 2>&1 | tail -1; }
python3 $C/c32book.py bsname $R
[ -f $R/DESCRIPTIVE_NAMES.tsv ] && [ "$(grep -vc '^address' $R/DESCRIPTIVE_NAMES.tsv)" -gt 0 ] && { python3 $K/desc_add.py $R/DESCRIPTIVE_NAMES.tsv 2>&1 | tail -1; }
python3 $C/c32book.py flags $R || stop flags
python3 $C/c32book.py manifest $R || stop manifest
python3 $LC/land_check.py post $R x --work $L/lc_t --base $L/base.json --expected $R/EXPECTED_MOVES.tsv --stages tracker 2>&1 | grep -E '^(OK|FAIL|PASS|STOPPED)|^  ' | cut -c1-200 | tee $L/tracker.txt
grep -q "^PASS post" $L/tracker.txt || stop tracker
rm -rf $L/vw_$r
echo LANDED_OK_C32_$r
