# land_followon.sh GROUP "SUBJECT" "BODY" : land one naming follow-on kit (rebuild/candidates/manual/pending/2026-12-14_naming_followon/<GROUP>/)
#   by running the kit's own land_check.sh in the shared tree (it applies the files and tables and runs every gate; it never commits), then
#   write the batch record and commit with fin.sh. A failed check restores the landing paths. Env: S, CLAUDE_SESSION_URL, DAY (default today).
#   Labels (LABELS.tsv) go to ghidra_out/labels_naming_followon_<DAY>.tsv; BOUNDARY_RESPELL.tsv, if present, respells boundary-starts.tsv names.
set -u -o pipefail
: "${S:?set S}" "${CLAUDE_SESSION_URL:?set CLAUDE_SESSION_URL}"; G=$1; SUBJ=$2; BODY=$3; C=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$C" rev-parse --show-toplevel)"
# rows with `Compiler = 'rtm-vs2003'` (libpk) need the genuine VS 2003 view; a runner without the variable refused B_LOGICERROR_1 with 0/21 (2026-12-22)
[ -z "${FABLE_VC71_VS2003:-}" ] && [ -d "$S/wine/vc71rtm_vs2003" ] && export FABLE_VC71_VS2003=$S/wine/vc71rtm_vs2003
DAY=${DAY:-$(date -u +%F)}; KD=${KIT_DIR:-rebuild/candidates/manual/pending/2026-12-14_naming_followon}; T=${TAG:-nfo}   # KIT_DIR / TAG: another hand-back root (e.g. pending/2026-12-14_pass33_rows, tag p33)
N=$KD/$G; B=rebuild/candidates/manual/batches/${DAY}_landing_${T}_$G; L=$S/land_${T}_$G
TOUCH="rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1 rebuild/candidates/manual/naming/status ghidra_out"
# booking files a row kit edits (UNMATCHED lists, the pass 32 RESERVED notes, the T3 port queue, the hand-back root's GAPS_HELD.tsv): restored on a stop, and not counted as another agent's files
BOOK="rebuild/candidates/manual/UNMATCHED_ROWS.tsv rebuild/candidates/manual/UNMATCHED_NOW.tsv rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv"
git ls-files --error-unmatch $KD/GAPS_HELD.tsv >/dev/null 2>&1 && BOOK="$BOOK $KD/GAPS_HELD.tsv"   # only where tracked: an unmatched pathspec aborts the whole stop() checkout
waitlock() { for i in $(seq 1 60); do [ -e .git/index.lock ] || return 0; sleep 2; done; return 1; }
stop() { echo "CHAIN_STOP $*"; waitlock; git reset -q -- $B ghidra_out 2>/dev/null; git checkout -q -- $TOUCH $BOOK rebuild/COVERAGE.json rebuild/COVERAGE.md README.md 2>/dev/null
  git clean -fdq rebuild/src rebuild/tests ghidra_out $B 2>/dev/null; [ -z "$(git status --porcelain -- $TOUCH $B)" ] || echo "RESTORE_INCOMPLETE: check git status"; exit 1; }
[ -f $N/land_check.sh ] || { echo "no land_check.sh in $N"; exit 1; }
# (tools02 G1) one shared kit gate: the kit's land_check.sh is the two-line stub (coordinator/kit/land_check.stub.sh), a byte copy of
# coordinator/kit/land_check.sh (a kit built before tools02 was applied), or a fork listed in coordinator/kit/LEGACY_FORKS.txt; any other fork
# carries exceptions nobody reviewed (RULINGS A4.0) and stops here unless the coordinator sets ALLOW_KIT_FORK=1
KG=$C/../kit; if [ -d $KG ] && [ "${ALLOW_KIT_FORK:-0}" != 1 ] && ! cmp -s $N/land_check.sh $KG/land_check.stub.sh && ! cmp -s $N/land_check.sh $KG/land_check.sh \
  && ! grep -qP "^$(sha1sum $N/land_check.sh | cut -c1-40)\t" $KG/LEGACY_FORKS.txt; then echo "CHAIN_STOP $N/land_check.sh is a new fork (use coordinator/kit/land_check.stub.sh)"; exit 1; fi
[ -z "$(git status --porcelain -- $TOUCH $BOOK)" ] || { echo "CHAIN_STOP dirty tree under the landing paths"; exit 1; }
bash $N/land_check.sh $L > $S/land_${T}_$G.log 2>&1 || { tail -15 $S/land_${T}_$G.log; stop "land_check"; }
grep -qE '_GATES_PASS$' $S/land_${T}_$G.log || { tail -15 $S/land_${T}_$G.log; stop "land_check did not report its gates passed"; }
# a ONE_GATE kit (owner 2026-12-21: the full gate runs once, here) has had no 6b reading before: ship.sh's test on it moves here
if [ -f $N/ONE_GATE ]; then ns=$(grep -h "new-self check" $S/land_${T}_$G.log | tail -1); echo "ONE_GATE ${ns:0:240}"
  if [[ "$ns" =~ ([0-9]+)\ define\ the\ self:\ ([0-9]+)\ identical ]]; then [ "${BASH_REMATCH[1]}" = "${BASH_REMATCH[2]}" ] || [ -f $N/DIFFCOPY_OK.txt ] || stop "land_check: 6b reads ${BASH_REMATCH[1]} definers of a new self, only ${BASH_REMATCH[2]} identical (review, then DIFFCOPY_OK.txt)"
  elif [ -s $N/SELF_SYMBOLS.tsv ] && [ "$(grep -c . $N/SELF_SYMBOLS.tsv)" -gt 1 ]; then stop "land_check: no 6b new-self reading"; fi
fi
if [ -f $N/LABELS.tsv ] && [ "$(grep -vc '^address' $N/LABELS.tsv)" -gt 0 ] && ! grep -q 'ghidra_out/labels' $N/land_check.sh; then   # skip when the kit writes its own labels file LF=ghidra_out/labels_naming_followon_$DAY.tsv
  [ -f $LF ] || printf 'address\tname\tevidence\n' > $LF; grep -v '^address' $N/LABELS.tsv | grep . >> $LF; git add $LF; fi
if [ -f $N/BOUNDARY_RESPELL.tsv ]; then python3 - $N/BOUNDARY_RESPELL.tsv <<'PY' || stop boundary
import sys, csv
p = 'rebuild/manifest/boundary-starts.tsv'; lines = open(p, encoding='utf-8', newline='').read().split('\n'); n = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t'):
    for i, l in enumerate(lines):
        q = l.split('\t')
        if q[0] == r['address'] and len(q) > 2:
            assert q[1] == r['module'] and q[2] == r['old_name'], q[:3]; q[2] = r['new_name']; lines[i] = '\t'.join(q); n += 1
open(p, 'w', encoding='utf-8', newline='').write('\n'.join(lines)); print('boundary respelt', n)
PY
fi
mkdir -p $B/logs; cp $N/README.md $B/AGENT_README.md; [ -f $N/NAME_REVIEW.md ] && cp $N/NAME_REVIEW.md $B/; cp $S/land_${T}_$G.log $B/land_check.log
[ -f $N/ROWS.txt ] && cp $N/ROWS.txt $B/; for f in $L/*.log $L/*.txt; do [ -f "$f" ] && cp "$f" $B/logs/; done; [ -d $L/pk ] && { mkdir -p $B/logs/pk; cp $L/pk/*.tsv $B/logs/pk/ 2>/dev/null; }
sed -i "s|$S|\$S|g" $B/logs/* $B/land_check.log 2>/dev/null
cat > $B/README.md <<EOF
# Landing ${T}_$G ($DAY): ${TITLE:-naming follow-on group} $G

Prepared and gated by the agent (\`${N#rebuild/candidates/manual/}/\`, copied here as AGENT_README.md). Landed by the coordinator
(account ${LAND_ACCOUNT:-A}) with \`coordinator/c32/land_followon.sh\`, which runs that folder's \`land_check.sh\` in the shared tree. Its output is \`land_check.log\`.
Its gates (regrade of ROWS.txt with includers, residual-binder census with the lane env, pk_all, link, tracker against EXPECTED_MOVES) are summarised there.

$(grep -vE '^(rows:|  )' $S/land_${T}_$G.log | sed 's|^|    |' | tail -20)
EOF
git add -A ghidra_out   # a kit's land_check may write its own labels file there; fin.sh stages rebuild/ docs/ tools/ only
other=$(git status --porcelain | awk '{print $NF}' | grep -E '^rebuild/candidates/manual/pending/' | grep -v "^$N/" | grep -vxF -f <(echo $BOOK | tr ' ' '\n') | head -5)
[ -z "$other" ] || stop "uncommitted files of another agent: $other"
bash $C/fin.sh "$SUBJ" "$BODY" || stop fin
rm -rf $L/lv; echo LANDED_${T}_$G
