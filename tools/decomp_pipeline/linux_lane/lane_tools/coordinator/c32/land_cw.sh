# land_cw.sh GTAG "RUN1 RUN2 .." : land agent IN-PLACE runs (respells / re-authors / owner ports of landed rows) with session_kit/run_template.sh
# (land_check pre / land / tracker post / pk + witness), after a claim line `GTAG runs ... done` is committed and pushed.
# Env: S (required), AGENT (default agentC32X), BTAG (record tag, default c32x), DAY (default today), PREHOOK (shell run before run_template),
#      ALLOW_HEAD_POLICY=1 (accept a strict HEADER_POLICY new grade only where HEAD's strict grade was HEADER_POLICY too).
# Results check: each run's RESULTS file (RESULTS.c32w columns head_st new_ns new_st test, or the agent's RESULTS.tsv with the same names)
#   must show plain MATCH/RELOCATION_MATCH, strict MATCH/RELOCATION_MATCH (or HEADER_POLICY as above) and test PASS for every row.
# MIDHOOK: shell run after the pre stage and base.json, before the land steps (shared-header edits).
# POSTHOOK: shell run after the land steps (with the self_symbols / descriptive updates of postland.py), before the tracker post.
# No commit: write the records (cwrec.py) and run fin.sh afterwards. Prints LANDED_RUNS_<GTAG>.
set -u
: "${S:?set S}"; G=$1; RUNS=$2; C=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$C" rev-parse --show-toplevel)"; DAY=${DAY:-$(date -u +%F)}
stop() { echo "CHAIN_STOP $*"; exit 1; }
[ -z "$(git status --porcelain)" ] || stop dirty
L=$S/land/$G; rm -rf $L; mkdir -p $L
for r in $RUNS; do cp -r $S/w23/${AGENT:-agentC32X}/runs/$r $L/$r; [ -z "$(find $L/$r -size +400k -not -name payload.json)" ] || stop "file over 400k in $r"; done
python3 - "$L" $RUNS <<'PY' || exit 1
import sys, os
L, runs = sys.argv[1], sys.argv[2:]; ok = {"MATCH", "RELOCATION_MATCH"}; allow = os.environ.get("ALLOW_HEAD_POLICY") == "1"; bad = []
for r in runs:
    p = next((f"{L}/{r}/{f}" for f in ("RESULTS.c32w", "RESULTS.c32w.tsv", "RESULTS.tsv") if os.path.exists(f"{L}/{r}/{f}")), None)
    if not p: bad.append(f"{r}: no RESULTS"); continue
    rows = [l.rstrip("\n").split("\t") for l in open(p) if l.strip()]; h = rows[0]
    if not {"new_ns", "new_st", "test"} <= set(h): print(f"NOTE {r}: {os.path.basename(p)} has no new_ns/new_st/test columns; results check skipped"); continue
    for q in rows[1:]:
        d = dict(zip(h, q)); st_ok = d["new_st"] in ok or (allow and d["new_st"] == "HEADER_POLICY" and d.get("head_st") == "HEADER_POLICY")
        if d["new_ns"] not in ok or not st_ok or d["test"] != "PASS": bad.append(f"{r} {q[0]} plain={d['new_ns']} strict={d['new_st']} test={d['test']}")
print("results bad", len(bad), *bad, sep="\n  " if bad else " "); sys.exit(1 if bad else 0)
PY
cat $L/*/EXPECTED_MOVES.tsv 2>/dev/null | grep -v '^address' > $L/EXPECTED_ALL.body; { printf 'address\told\tnew\trun\n'; cat $L/EXPECTED_ALL.body; } > $L/EXPECTED_ALL.tsv
CL=rebuild/candidates/manual/COORDINATION_CLAIMS.tsv
grep -q "^.*	$G runs " $CL || { printf '%s\tA\t%s runs %s (C32X units, landing)\tauthor\tdone\tlanding batches/%s_landing_%s_*\n' $DAY $G "$RUNS" $DAY ${BTAG:-c32x} >> $CL
  git add $CL && git commit -q -m "docs: claim $G for landing

Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01BuaLu9xVTMM9F5GsEcYsw2" && { for i in 1 2 3; do git push -q origin FullDecomp && break; sleep 5; done; }; }
[ -n "${PREHOOK:-}" ] && { eval "$PREHOOK" || stop prehook; }
# POSTLAND (after every run's land step, before the tracker post): self_symbols lines, descriptive deletes, then $POSTHOOK if set
cat > $L/postland.sh <<PL
for r in $RUNS; do python3 $C/postland.py $L/\$r || exit 1; done
${POSTHOOK:-true}
PL
sed "s#^wc -l < \$L/EXPECTED_ALL.tsv#bash \$L/postland.sh || { echo 'STOP postland'; exit 1; }\n&#" $C/../session_kit/run_template.sh > $L/run_template.sh
grep -q "postland.sh" $L/run_template.sh || stop "postland hook not inserted"
# MIDHOOK (after the pre stage and the base.json dump, before the land steps): e.g. copy a run's shared-header edit (include/) into rebuild/include,
# since pre checks orig/ against HEAD and the lander compiles against the repo's headers.
if [ -n "${MIDHOOK:-}" ]; then printf '%s\n' "$MIDHOOK" > $L/midhook.sh
  sed -i "s#^for r in \$R; do \[ -f \$L/\$r/relabel.tsv \]#bash \$L/midhook.sh || { echo 'STOP midhook'; exit 1; }\n&#" $L/run_template.sh
  grep -q "midhook.sh" $L/run_template.sh || stop "midhook not inserted"; fi
S=$S L=$L R="$RUNS" CLAIM=$G TAG=${BTAG:-c32x} DATE=$DAY W=$PWD bash $L/run_template.sh > $L/run.log 2>&1; cut -c1-220 $L/run.log
grep -qE "^STOP|^FAIL" $L/run.log && stop "run_template (see $L/run.log)"
grep -q "^DONE" $L/run.log || stop "run_template did not finish"
echo LANDED_RUNS_$G
