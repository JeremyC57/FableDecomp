#!/bin/bash
# land_check.sh [OUT] : apply this group to the tree the script sits in and run its gates; nothing is committed.
#   Steps as coordinator/c32/land_naming33.sh (files, tables, self_symbols, relabel, descriptive, labels, flags, regrade, pk_all, tracker),
#   plus: the rows are ROWS.txt (the edited rows and every landed row whose preprocessed text the header rename changes), strict headers
#   for every row not in HDR_AS_HEAD.txt, a residual-binder census on the compiled objects (lane env on), and a real link. Generic: SELF_SYMBOLS / RELABEL / HDR_AS_HEAD / KNOWN_NONMATCH may be empty, TABLE_CHANGES and DESCRIPTIVE header only. Env: S (scratch lane root). Run from a clean checkout.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; L=${1:-$S/land_followon3}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
stop() { echo "CHAIN_STOP $*"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
# 1. files
rows0=""
while IFS=$'\t' read -r p sha n loc rest; do
  [ "$p" = staged_path ] && continue
  mkdir -p "$(dirname $p)"; cp "$loc" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  a=$(echo "$p" | grep -oE '_[0-9a-f]{8}(_test)?\.cpp$' | grep -oE '[0-9a-f]{8}'); [ -n "$a" ] && rows0="$rows0 $a"
done < $NR/FILES.tsv
rows=$(cat $NR/ROWS.txt | tr '\n' ' '); echo "rows: $(echo $rows | wc -w) (files touch $(echo $rows0 | tr ' ' '\n' | sort -u | grep -c .))"; cp $NR/ROWS.txt $L/rows.txt
# 2. tables
if [ "$(grep -vc '^action' $NR/TABLE_CHANGES.tsv)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py $NR/TABLE_CHANGES.tsv > $L/apply_table.log 2>&1 || stop apply_table; grep -q "misses 0" $L/apply_table.log || stop "apply_table misses"; fi
grep . $NR/SELF_SYMBOLS.tsv >> rebuild/oracles/self_symbols.tsv
python3 $LC/relabel_tab.py $NR/RELABEL.tsv > $L/relabel.log 2>&1 || { cat $L/relabel.log; stop relabel; }
python3 - $NR/DESCRIPTIVE.tsv > $L/descriptive.log <<'PY' || { cat $L/descriptive.log; stop descriptive; }
import sys, csv
p = 'rebuild/oracles/descriptive_names.tsv'; s = open(p).read().rstrip('\n').split('\n')
rows = [r for r in csv.reader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE) if r and any(x.strip() for x in r)]
have = {l.split('\t')[0]: i for i, l in enumerate(s)}; n = 0
for r in rows[1:]:
    a, q = r[0], r[1:]; q[0] = q[0].lower()
    if a == 'replace': assert q[0] in have, ('replace missing', q[0]); s[have[q[0]]] = '\t'.join(q[:4]); n += 1
    elif a == 'add': assert q[0] not in have, ('one address one name', q[0]); s.append('\t'.join(q[:4])); n += 1
    else: sys.exit('unknown action ' + a)
open(p, 'w').write('\n'.join(s) + '\n'); print('descriptive lines', n)
PY
cat $L/descriptive.log
# (no flag step: the edits are token renames; no `// Flags:` line or catalog flag changes)
# 3. regrade: strict headers + strict leaf, HDR_AS_HEAD rows strict leaf + plain headers (HEAD's own text is refused by strict headers too)
hp=$(cat $NR/HDR_AS_HEAD.txt); st=$(grep -v -x -F -f $NR/HDR_AS_HEAD.txt $L/rows.txt | tr '\n' ' ')
mkdir -p $L/rs $L/rp; python3 $LT/recheck.py $L/rs --with-includers $st > $L/recheck.txt 2>&1 || stop recheck
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rs/payload.json $L/rs/oracle.tsv --recheck-landed > $L/vland_strict.log 2>&1 </dev/null
python3 $LT/recheck.py $L/rp --with-includers $hp >> $L/recheck.txt 2>&1 || stop recheck_hp
LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rp/payload.json $L/rp/oracle.tsv --recheck-landed > $L/vland_hdr_as_head.log 2>&1 </dev/null
n=$(python3 -c "import json;print(sum(len(json.load(open('$L/%s/payload.json' % d))['result']['authored']) for d in ('rs','rp')))")
kn=$(grep -c . $NR/KNOWN_NONMATCH.txt || true)   # funclet rows recheck cannot grade at HEAD either (audits/2026-11-24_includer_baseline/KNOWN_NONMATCH.tsv); their tests must pass
ok=$(cat $L/vland_strict.log $L/vland_hdr_as_head.log | grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ')
kok=$(cat $L/vland_strict.log $L/vland_hdr_as_head.log | grep -E '^[0-9a-f]{8} +DIFFER\([0-9v]+\) +PASS ' | awk '{print $1}' | grep -c -x -F -f $NR/KNOWN_NONMATCH.txt)
kok=${kok:-0}; kn=${kn:-0}
echo "regrade $ok / $((n - kn)) MATCH or RELOCATION_MATCH with PASS; known funclet non-matches with test PASS $kok / $kn"; [ "$ok" = "$((n - kn))" ] && [ "$kok" = "$kn" ] || stop "regrade $ok/$n"
# 3b. census on the compiled objects (lane env on): no regraded object may define or reference a symbol of CENSUS_OLD.txt, no binding
#     line may keep one, and no source may spell a token of CENSUS_TOKENS.txt (a `was <name>` note is not a use)
python3 - $NR $L > $L/CENSUS.txt <<'PY' || { cat $L/CENSUS.txt; stop census; }
import sys, glob, subprocess, re, os
N, L = sys.argv[1:]; rd = lambda f: [x for x in open(os.path.join(N, f)).read().split('\n') if x.strip()] if os.path.exists(os.path.join(N, f)) else []
old = rd('CENSUS_OLD.txt'); toks = rd('CENSUS_TOKENS.txt'); bad = 0; n = 0
for o in sorted(glob.glob(L + '/lv/*/*/*/*.obj')):
    if o.endswith('.t.obj'): continue
    n += 1; t = subprocess.run(['llvm-objdump', '-t', '-r', o], capture_output=True, text=True).stdout
    for s in old:
        if s in t: bad += 1; print('RESIDUAL', o.split('/')[-1], s)
tab = open('rebuild/oracles/reloc_bindings.tsv').read()
for s in old:
    if s + '\t' in tab: bad += 1; print('TABLE', s)
if toks:
    T = r'\b(' + '|'.join(toks) + r')\b'
    out = subprocess.run(['grep', '-rnwE', '|'.join(toks), 'rebuild/src', 'rebuild/tests', 'rebuild/include'], capture_output=True, text=True).stdout.splitlines()
    for l in out:
        if re.search(T, re.sub(r'[Ww]as ' + T, '', l)): bad += 1; print('SOURCE', l[:160])
print('objects read', n, 'residual binders', bad); sys.exit(1 if bad else 0)
PY
tail -1 $L/CENSUS.txt
# 4. pk_all
neq=0; eq=0; na=0; mkdir -p $L/pk; for a in $rows; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1)
  leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); [ -z "$leaf" ] && leaf=$(awk -F'\t' -v a=$a '$1==a{s=$2} END{print s}' rebuild/oracles/self_symbols.tsv); [ -f $o ] || continue; python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $L/pk/pk_$a.tsv 2>&1
  neq=$((neq + $(grep -c '^NEQ' $L/pk/pk_$a.tsv))); eq=$((eq + $(grep -c '^EQ' $L/pk/pk_$a.tsv))); na=$((na + $(grep -c '^NOADDR' $L/pk/pk_$a.tsv))); done
echo "pk_all EQ $eq NOADDR $na NEQ $neq"
# the edits are comment lines, so every NEQ copy must be one HEAD's own object has (PK_HEAD_NEQ.tsv, pk_all on HEAD's objects with the same leaf)
for a in $rows; do grep "^NEQ" $L/pk/pk_$a.tsv | sed "s/^/$a\t/"; done | sort > $L/pk_neq.tsv
cmp -s $L/pk_neq.tsv $NR/PK_HEAD_NEQ.tsv && echo "pk NEQ lines equal to HEAD's ($neq)" || stop "pk NEQ differs from HEAD"
# 4b. real link of the regraded rows (funclet rows left out: they compile their parent)
objs=""; for a in $rows; do case $a in 012*) continue;; esac; [ -f $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj ] && objs="$objs $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj"; done
python3 -I $LT/c32x/work/lnk.py $L/lnk $objs > $L/LINK.txt 2>&1; echo "link ($(echo $objs | wc -w) objects): $(head -1 $L/LINK.txt)"; grep -q '^rc=0 LNK2005/LNK1169 lines=0' $L/LINK.txt || echo "LINK_NOTE duplicates: compare with HEAD (LINK.txt)"
# 5. tracker
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk1 --dump-rec $L/after.json >/dev/null 2>&1 || stop "tracker dump"
python3 - $L/base.json $L/after.json $NR/EXPECTED_MOVES.tsv <<'PY' > $L/tracker.txt || { cat $L/tracker.txt; stop tracker; }
import json, csv, sys
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2]))
st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
exp = {r['address'].lower(): (r['from'], r['to']) for r in csv.DictReader(open(sys.argv[3]), delimiter='\t')}
bad = [f'UNEXPECTED {x} {v}' for x, v in mv.items() if exp.get(x) != v] + [f'MISSING {x} {v}' for x, v in exp.items() if x not in mv]
print(f'moves {len(mv)} expected {len(exp)}'); print(*bad, sep='\n')
for x, v in sorted(mv.items()): print('MOVE', x, v[0], '->', v[1], a[x].get('n_spellings'), a[x].get('self_leaf'), sep='\t')
g = sum(1 for x in a if x in b and (a[x].get('n_spellings') or 0) > (b[x].get('n_spellings') or 0)); print('addresses that gain a spelling:', g)
sys.exit(1 if bad or g else 0)
PY
head -1 $L/tracker.txt; tail -1 $L/tracker.txt
rm -rf $L/trk0 $L/trk1
echo FOLLOWON_GATES_PASS
