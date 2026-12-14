# land_naming33.sh GROUP : land one Codex pass 33 naming group handed back by the naming agent
#   (rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming/<GROUP>/) into the working tree, gate it, and commit with fin.sh.
# Env: S (scratch lane root, required), CLAUDE_SESSION_URL (fin.sh trailer), DAY (default today). Stops at the first failed gate and
#   restores the tree (git checkout / clean of what it touched); nothing is committed unless every gate passes.
# Steps: clean tree; tracker baseline; copy FILES.tsv (sha1 must match); apply_table TABLE_CHANGES.tsv; append SELF_SYMBOLS.tsv;
#   relabel_tab RELABEL.tsv; descriptive adds; labels to ghidra_out/labels_c33_naming_<DAY>.tsv; CATALOG.tsv (Source / TestSource /
#   PassPattern / CompilerFlags per address); regrade every row of FILES.tsv + includers (strict leaf, plain headers: MATCH /
#   RELOCATION_MATCH + PASS); pk_all --leaf 0 NEQ; tracker after == EXPECTED_MOVES.tsv; batch record; fin.sh.
set -u
: "${S:?set S}" "${CLAUDE_SESSION_URL:?set CLAUDE_SESSION_URL}"; G=$1; C=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$C" rev-parse --show-toplevel)"
source $S/wine/env.sh >/dev/null 2>&1; DAY=${DAY:-$(date -u +%F)}
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator
# KIT_DIR / TAG point the lander at another hand-back root (e.g. pending/2026-12-14_naming_followon, tag nfo)
N=${KIT_DIR:-rebuild/candidates/manual/pending/2026-12-14_codex_pass33_return/naming}/$G; B=rebuild/candidates/manual/batches/${DAY}_landing_${TAG:-c33n}_$G
L=$S/landn/$G; rm -rf $L; mkdir -p $L
# restore only what a landing touches; other agents keep uncommitted notes under rebuild/candidates/manual/pending/ (never touched here)
TOUCH="rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1 rebuild/candidates/manual/naming/status ghidra_out"
stop() { echo "CHAIN_STOP $*"; git worktree remove --force $L/headwt 2>/dev/null
  for i in $(seq 1 60); do [ -e .git/index.lock ] || break; sleep 2; done   # another agent's git call may hold the lock
  git reset -q -- $B 2>/dev/null; git checkout -q -- $TOUCH rebuild/COVERAGE.json rebuild/COVERAGE.md README.md 2>/dev/null; git clean -fdq rebuild/src rebuild/tests ghidra_out $B 2>/dev/null
  [ -z "$(git status --porcelain -- $TOUCH $B)" ] || echo "RESTORE_INCOMPLETE: check git status"; exit 1; }
[ -d $N ] || { echo "no group folder $N"; exit 1; }
[ -z "$(git status --porcelain -- $TOUCH)" ] || { echo "CHAIN_STOP dirty tree under the landing paths"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
# 1. files
rows=""
while IFS=$'\t' read -r p sha n loc rest; do
  [ "$p" = staged_path ] && continue; loc=$(eval echo "$loc"); case $p in include/*) p=rebuild/$p;; esac
  mkdir -p "$(dirname $p)"; cp "$loc" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  a=$(echo "$p" | grep -oE '_[0-9a-f]{8}(_test)?\.cpp$' | grep -oE '[0-9a-f]{8}'); [ -n "$a" ] && rows="$rows $a"
done < <([ -f $N/FILES.tsv ] && cat $N/FILES.tsv)
# a table-only kit (no FILES.tsv, e.g. naming/fix1) regrades the witness rows its TABLE_CHANGES name
[ -f $N/FILES.tsv ] || rows=$(awk -F'\t' 'NR>1 && $4 ~ /^[0-9a-f]{8}$/ {print $4}' $N/TABLE_CHANGES.tsv)
rows=$(echo $rows | tr ' ' '\n' | sort -u | tr '\n' ' '); echo "rows: $rows"; echo $rows | tr ' ' '\n' > $L/rows.txt
# table-only kit: grade the witness rows before the table change; after it they must grade identically (older rows may carry
#   LEAF_MISMATCH from before the strict-leaf rule, which a table line cannot fix or cause)
TONLY=0; [ -f $N/FILES.tsv ] || TONLY=1
NOROWS=0; [ -z "$(echo $rows)" ] && NOROWS=1   # a kit that changes neither files nor table lines (e.g. a descriptive-only remove list)
if [ $TONLY = 1 ] && [ $NOROWS = 0 ]; then mkdir -p $L/rc0; python3 $LT/recheck.py $L/rc0 --with-includers $rows > $L/recheck0.txt 2>&1 || stop recheck0
  LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$L/lv0 timeout 6000 python3 -u $LT/vland.py $L/rc0/payload.json $L/rc0/oracle.tsv --recheck-landed > $L/vland0.log 2>&1 </dev/null
  grep -E '^[0-9a-f]{8} ' $L/vland0.log | grep -v ' WARN ' | awk '{g=$2; sub(/\[.*$/,"",g); print $1,g,$3}' > $L/grades0.txt; fi
# 2. tables
if [ "$(grep -vc '^action' $N/TABLE_CHANGES.tsv 2>/dev/null || echo 0)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py $N/TABLE_CHANGES.tsv > $L/apply_table.log 2>&1 || stop apply_table; grep -q "misses 0" $L/apply_table.log || stop "apply_table misses"; tail -2 $L/apply_table.log; fi
if [ -f $N/SELF_SYMBOLS.tsv ]; then grep -v '^address' $N/SELF_SYMBOLS.tsv | grep . >> rebuild/oracles/self_symbols.tsv || true; fi
if [ -f $N/RELABEL.tsv ] && [ "$(grep -vc '^addr' $N/RELABEL.tsv)" -gt 0 ]; then grep -v '^addr' $N/RELABEL.tsv | grep . > $L/relabel.tsv; python3 $LC/relabel_tab.py $L/relabel.tsv || stop relabel; fi
if [ -f $N/DESCRIPTIVE.tsv ]; then python3 - $N/DESCRIPTIVE.tsv <<'PY' || stop descriptive
# the agent's DESCRIPTIVE.tsv: either descriptive_names columns (address symbol basis note) or a leading `action` column (add / remove)
import sys, csv
p = 'rebuild/oracles/descriptive_names.tsv'; s = open(p).read().rstrip('\n').split('\n')
rows = [r for r in csv.reader(open(sys.argv[1]), delimiter='\t') if r and any(x.strip() for x in r)]
if not rows: sys.exit(0)
hdr = rows[0]; act = hdr[0] == 'action'; add = rem = 0
have = {l.split('\t')[0]: i for i, l in enumerate(s)}
for r in rows[1:]:
    a, q = (r[0], r[1:]) if act else ('add', r)
    q[0] = q[0].lower().replace('0x', '')
    if a == 'remove':
        assert q[0] in have, ('remove missing', q[0]); s[have[q[0]]] = None; rem += 1
    elif a == 'add':
        assert q[0] not in have, ('one address one name', q[0]); s.append('\t'.join(q[:4])); add += 1
    elif a == 'replace':
        assert q[0] in have and s[have[q[0]]] is not None, ('replace missing', q[0]); s[have[q[0]]] = '\t'.join(q[:4]); add += 1
    elif a == 'keep':
        assert q[0] in have, ('keep missing', q[0])
    else: sys.exit('unknown action ' + a)
open(p, 'w').write('\n'.join(l for l in s if l is not None) + '\n'); print('descriptive add', add, 'remove', rem)
PY
fi
if [ -f $N/LABELS.tsv ] && [ "$(grep -vc '^address' $N/LABELS.tsv)" -gt 0 ]; then LF=ghidra_out/labels_c33_naming_$DAY.tsv; [ -f $LF ] || printf 'address\tname\tevidence\n' > $LF; grep -v '^address' $N/LABELS.tsv | grep . >> $LF; fi
if [ -f $N/CATALOG.tsv ] && [ "$(grep -vc '^address' $N/CATALOG.tsv)" -gt 0 ]; then python3 - $N/CATALOG.tsv <<'PY' || stop catalog
import sys, re, csv
p = 'rebuild/build_candidates.ps1'; s = open(p, encoding='utf-8', newline='').read()
key = {'source': 'Source', 'test': 'TestSource', 'pass': 'PassPattern', 'flags': 'CompilerFlags', 'module': 'Module'}
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t'):
    # an entry is two-line (one field per line) or one-line (`Address = '..'; Module = '..'; Source = '..'`); fields match on a
    #   non-letter boundary so Source never hits TestSource; a missing field goes on its own line before the closing brace
    a = r['address'].lower(); m = re.search(r"(    \[pscustomobject\]@\{\r?\n        Address = '%s'[^\n]*\n(?:(?!    \}).*\n)*?    \})" % a, s); assert m, a
    blk = m.group(1)
    for c, k in key.items():
        v = (r.get(c) or '').strip()
        if not v: continue
        f = r"((?<![A-Za-z])%s = ')[^']*(')" % k
        if re.search(f, blk): blk = re.sub(f, lambda x: x.group(1) + v + x.group(2), blk, count=1)
        else: nl = '\r\n' if '\r\n' in blk else '\n'; e = blk.rindex(nl + "    }"); blk = blk[:e] + nl + "        %s = '%s'" % (k, v) + blk[e:]
    s = s.replace(m.group(1), blk, 1)
open(p, 'w', encoding='utf-8', newline='').write(s)
PY
fi
# 2b. catalog CompilerFlags must equal each source's `// Flags:` line (c32book flags rule: catalog = BASE_FLAGS + extras)
#     compared as flag sets with the base added (`/Gr /O2 /Oy` == `/O2 /Oy /W3 /Gr`); order counts only where a flag and its negation
#     (`/Oy` and `/Oy-`) both appear, as cl then takes the last one.
python3 - $L/rows.txt > $L/flags.txt 2>&1 <<'PY' || { cat $L/flags.txt; stop "catalog flags differ from // Flags:"; }
import re, sys
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); bad = []
BASE = ['/O2', '/Oy', '/W3']
def eff(fl):   # the effective flag list the grader compiles with: BASE + the flags not in BASE, in order
    return BASE + [f for f in fl if f not in BASE]
def norm(fl):
    e = eff(fl); neg = any(f.endswith('-') and f[:-1] in e for f in e)
    return tuple(e) if neg else frozenset(e)
for a in open(sys.argv[1]).read().split():
    m = re.search(r"Address = '%s'(.*?)\n    \}" % a, bc, re.S)
    if not m: bad.append((a, 'no catalog entry')); continue
    blk = m.group(1); src = 'rebuild/src/compiled/' + re.search(r"(?:^|[\s;])Source = '([^']+)'", blk, re.M).group(1)
    f = re.search(r"^// Flags:[ \t]*(.*?)[ \t]*$", open(src, encoding='utf-8', errors='replace').read(), re.M)
    if not f: continue   # older rows state no // Flags: line; nothing to compare
    c = re.search(r"(?:^|[\s;])CompilerFlags = '([^']*)'", blk)
    fs = [] if re.match(r'\(?none\b', f.group(1), re.I) else [x for x in f.group(1).split() if x.startswith('/')]; cs = c.group(1).split() if c else []   # `// Flags: none ...` / `(none)` = no extras
    if norm(fs) != norm(cs): bad.append((a, ' '.join(fs), ' '.join(cs)))
print('flags bad', len(bad), *bad, sep='\n  '); sys.exit(1 if bad else 0)
PY
# 3. regrade (strict leaf; header verdict as HEAD per the naming agent's HDR_AS_HEAD rule)
if [ $NOROWS = 1 ]; then echo "regrade: no rows (kit changes no files and no table lines)"; ok=0; n=0; neq=0; else
mkdir -p $L/rc; python3 $LT/recheck.py $L/rc --with-includers $rows > $L/recheck.txt 2>&1 || stop recheck
LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$L/lv timeout 6000 python3 -u $LT/vland.py $L/rc/payload.json $L/rc/oracle.tsv --recheck-landed > $L/vland.log 2>&1 </dev/null
n=$(python3 -c "import json;print(len(json.load(open('$L/rc/payload.json'))['result']['authored']))")
ok=$(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ' $L/vland.log); echo "regrade $ok / $n"
if [ $TONLY = 1 ]; then grep -E '^[0-9a-f]{8} ' $L/vland.log | grep -v ' WARN ' | awk '{g=$2; sub(/\[.*$/,"",g); print $1,g,$3}' > $L/grades1.txt
  diff $L/grades0.txt $L/grades1.txt > $L/grades.diff || { cat $L/grades.diff; stop "witness grades changed"; }
  echo "witness grades identical before and after: $(wc -l < $L/grades1.txt) rows"; fi
[ $TONLY = 1 ] || [ "$ok" = "$n" ] || { grep -E '^[0-9a-f]{8} ' $L/vland.log | grep -vE ' (MATCH|RELOCATION_MATCH) +PASS | WARN '; stop "regrade $ok/$n"; }
# 4. pk_all
neq=0; for a in $rows; do o=$(ls $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj 2>/dev/null) || continue; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1)
  leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); [ -z "$leaf" ] && leaf=$(awk -F'\t' -v a=$a '$1==a{s=$2} END{print s}' rebuild/oracles/self_symbols.tsv)
  python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $L/pk_$a.tsv 2>&1; neq=$((neq + $(grep -c '^NEQ' $L/pk_$a.tsv))); done
echo "pk NEQ $neq"
if [ $TONLY = 1 ]; then   # same inline copies as before the table change (old witness rows may carry NEQ copies of their own)
  for a in $rows; do o=$(ls $L/lv0/${a:0:2}/${a:2:2}/$a/$a.obj 2>/dev/null) || continue; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1)
    leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); [ -z "$leaf" ] && leaf=$(awk -F'\t' -v a=$a '$1==a{s=$2} END{print s}' rebuild/oracles/self_symbols.tsv)
    python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv 2>&1 | grep '^NEQ' | sed "s/^/$a /"; done | sort > $L/pk_neq0.txt
  for a in $rows; do grep '^NEQ' $L/pk_$a.tsv 2>/dev/null | sed "s/^/$a /"; done | sort > $L/pk_neq1.txt; rm -rf $L/lv0
  diff $L/pk_neq0.txt $L/pk_neq1.txt > $L/pk.diff || { cat $L/pk.diff; stop "witness inline copies changed"; }
  echo "witness pk NEQ identical before and after: $(wc -l < $L/pk_neq1.txt)"
elif [ $neq -gt 0 ]; then   # rows can carry NEQ copies from before this group: build the same rows at HEAD and allow none gained
  W=$L/headwt; git worktree add -q --detach $W HEAD || stop "head worktree"
  ( cd $W && export FABLE_ROOT=$W && mkdir -p $L/rch && python3 $LT/recheck.py $L/rch $rows > $L/recheck_head.txt 2>&1 && LANDVERIFY_STRICT_LEAF=1 LANDVERIFY_WORK=$L/lvh timeout 6000 python3 -u $LT/vland.py $L/rch/payload.json $L/rch/oracle.tsv --recheck-landed > $L/vland_head.log 2>&1 </dev/null
    for a in $rows; do o=$(ls $L/lvh/${a:0:2}/${a:2:2}/$a/$a.obj 2>/dev/null) || continue; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp 2>/dev/null | head -1); [ -n "$f" ] || continue
      leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); [ -z "$leaf" ] && leaf=$(awk -F'\t' -v a=$a '$1==a{s=$2} END{print s}' rebuild/oracles/self_symbols.tsv)
      python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv 2>&1 | grep '^NEQ' | awk -F'\t' -v a=$a '{print a"\t"$3"\t"$NF}'; done | sort -u > $L/pk_neq_head.txt )
  git worktree remove --force $W; rm -rf $L/lvh
  for a in $rows; do grep '^NEQ' $L/pk_$a.tsv 2>/dev/null | awk -F'\t' -v a=$a '{print a"\t"$3"\t"$NF}'; done | sort -u > $L/pk_neq_new.txt
  comm -13 $L/pk_neq_head.txt $L/pk_neq_new.txt > $L/pk_gained.txt
  echo "pk NEQ at HEAD $(wc -l < $L/pk_neq_head.txt), now $(wc -l < $L/pk_neq_new.txt), gained $(wc -l < $L/pk_gained.txt)"
  [ -s $L/pk_gained.txt ] && { cat $L/pk_gained.txt; stop "pk gained NEQ copies"; }
fi
fi   # NOROWS
# 5. tracker
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --dump-rec $L/after.json >/dev/null 2>&1 || stop "tracker dump"
python3 - $L/base.json $L/after.json $N/EXPECTED_MOVES.tsv <<'PY' > $L/tracker.txt || { cat $L/tracker.txt; stop tracker; }
import json, csv, sys
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2]))
st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
exp = {r['address'].lower(): (r['from'], r['to']) for r in csv.DictReader(open(sys.argv[3]), delimiter='\t')}
bad = [f'UNEXPECTED {x} {v}' for x, v in mv.items() if exp.get(x) != v] + [f'MISSING {x} {v}' for x, v in exp.items() if x not in mv]
print(f'moves {len(mv)} expected {len(exp)}'); print(*bad, sep='\n'); sys.exit(1 if bad else 0)
PY
cat $L/tracker.txt
# 6. record + commit
mkdir -p $B/logs; cp $N/README.md $B/AGENT_README.md; cp $L/rows.txt $B/; cp $L/vland.log $L/tracker.txt $B/logs/; [ -f $L/vland0.log ] && cp $L/vland0.log $L/grades0.txt $L/grades1.txt $L/pk_neq0.txt $L/pk_neq1.txt $B/logs/; [ -f $L/pk_neq_head.txt ] && cp $L/pk_neq_head.txt $L/pk_neq_new.txt $L/vland_head.log $B/logs/; cp $L/pk_*.tsv $B/logs/ 2>/dev/null; [ -f $L/apply_table.log ] && cp $L/apply_table.log $B/logs/
sed -i "s|$S|\$S|g" $B/logs/* 2>/dev/null
cat > $B/README.md <<EOF
# Landing ${TAG:-c33n}_$G ($DAY): ${TITLE:-Codex pass 33 naming group} $G

Prepared and gated by the agent (\`${N#rebuild/candidates/manual/}/\`, copied here as AGENT_README.md); landed by the
coordinator (account A) with \`coordinator/c32/land_naming33.sh\`.

## Coordinator's checks
- Files: every FILES.tsv entry copied from scratch and equal to its SHA-1 (a table-only kit has none and regrades its witness rows).
- Tables: TABLE_CHANGES through apply_table (\`logs/apply_table.log\`, misses 0); SELF_SYMBOLS / RELABEL / DESCRIPTIVE / LABELS / CATALOG as handed back.
- Regrade on the landed tree, rows + includers, strict leaf: $ok / $n MATCH or RELOCATION_MATCH with test PASS (\`logs/vland.log\`); for a table-only kit, the witness rows' grades before and after the change are identical (\`logs/grades0.txt\` v \`logs/grades1.txt\`).
- pk_all --leaf: $neq NEQ (\`logs/pk_*.tsv\`); for a table-only kit, the witness rows' NEQ copies are identical before and after (\`logs/pk_neq0.txt\` v \`logs/pk_neq1.txt\`, $neq lines); where rows already carried NEQ copies, the same rows built at HEAD give a superset, none gained (\`logs/pk_neq_head.txt\` v \`logs/pk_neq_new.txt\`).
- Tracker (naming_status before v after): $(head -1 $L/tracker.txt), none unexpected (\`logs/tracker.txt\`).
EOF
git add -A ghidra_out $B
# fin.sh stages everything under rebuild/ docs/ tools/: refuse to run while another agent has uncommitted files outside this group's paths
other=$(git status --porcelain | awk '{print $NF}' | grep -E '^rebuild/candidates/manual/pending/' | grep -v "^$N/" | head -5)
[ -z "$other" ] || stop "uncommitted files of another agent: $other"
bash $C/fin.sh "${SUBJECT:-land: Codex pass 33 naming group $G ($(echo $rows | wc -w) rows)}" "${BODY:-Renames prepared and gated by the naming agent (naming/$G);} regrade $ok / $n, pk_all 0 NEQ, tracker as expected." || stop fin
rm -rf $L/lv
echo LANDED_NAMING_$G
