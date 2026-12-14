#!/bin/bash
# land_check.sh [OUT] : apply this group to the tree the script sits in and run its gates; nothing is committed.
#   Steps as coordinator/c32/land_naming33.sh (files, tables, self_symbols, relabel, descriptive, labels, flags, regrade, pk_all, tracker),
#   plus: strict headers for every row not in HDR_AS_HEAD.txt, objects compared with HEAD's by the caller (RENAMES.tsv), a real link,
#   the header equivalence check and the residual-binder census. Env: S (scratch lane root). Run from a clean checkout.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; L=${1:-$S/land_followon}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
stop() { echo "CHAIN_STOP $*"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
# 0. census, on the clean tree and WITH the lane env: every old self spelling of RENAMES.tsv must have no binding line, and no landed
#    source outside the group may spell it (a text scan; a hit would need a compile to decide)
python3 - $NR/RENAMES.tsv $NR/FILES.tsv > $L/CENSUS.tsv <<'PY' || { cat $L/CENSUS.tsv; stop census; }
import csv, sys, subprocess, re
ren = list(csv.DictReader(open(sys.argv[1]), delimiter='\t')); mine = {r['staged_path'] for r in csv.DictReader(open(sys.argv[2]), delimiter='\t')}
tab = {}
for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q = l.split('\t'); tab.setdefault(q[0], []).append(q)
bad = 0; print('old_self\ttarget\tbinding_lines\tbindings_at_target\tother_sources_naming_the_method')
for r in ren:
    old = r['old_self']; at = [q for qs in tab.values() for q in qs if q[1] == r['address']]
    m = re.match(r'\?(\w+)@(\w+)@@', old); meth, cls = m.group(1), m.group(2)
    hits = []
    if cls != 'T':   # `T::Set` is a generic local model name: only the binding table can decide
        out = subprocess.run(['grep', '-rlE', r'%s::%s\b' % (cls, meth), 'rebuild/src/compiled', 'rebuild/tests'], capture_output=True, text=True).stdout.split()
        # a row that compiles a group source through `#include "../src/compiled/..."` (an EH funclet) and its test are regraded as includers
        inc = lambda h: any(('src/compiled/' + m.split('rebuild/src/compiled/')[1]) in open(h.replace('rebuild/tests/', 'rebuild/src/compiled/').replace('_test.cpp', '.cpp'), encoding='utf-8', errors='replace').read() for m in mine if 'rebuild/src/compiled/' in m)
        hits = [h for h in out if h not in mine and r['address'] not in h and not inc(h)]
    n = len(tab.get(old, [])); bad += bool(n or at or hits)
    print(old, r['address'], n, len(at), ','.join(hits) or '-', sep='\t')
print('# residual binders:', bad); sys.exit(1 if bad else 0)
PY
tail -1 $L/CENSUS.tsv
# 1. files
rows=""
while IFS=$'\t' read -r p sha n loc rest; do
  [ "$p" = staged_path ] && continue
  mkdir -p "$(dirname $p)"; cp "$loc" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  a=$(echo "$p" | grep -oE '_[0-9a-f]{8}(_test)?\.cpp$' | grep -oE '[0-9a-f]{8}'); [ -n "$a" ] && rows="$rows $a"
done < $NR/FILES.tsv
rows=$(echo $rows | tr ' ' '\n' | sort -u | tr '\n' ' '); echo "rows: $(echo $rows | wc -w)"; echo $rows | tr ' ' '\n' > $L/rows.txt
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
# 2b. catalog flags == `// Flags:` line (the lander's rule)
python3 - $L/rows.txt > $L/flags.txt <<'PY' || { cat $L/flags.txt; stop flags; }
import re, sys
bc = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); bad = []; BASE = ['/O2', '/Oy', '/W3']
for a in open(sys.argv[1]).read().split():
    blk = re.search(r"Address = '%s'\r?\n(.*?)\n    \}" % a, bc, re.S).group(1); src = 'rebuild/src/compiled/' + re.search(r"Source = '([^']+)'", blk).group(1)
    f = re.search(r"^// Flags:\s*(.*?)\s*$", open(src, encoding='utf-8').read(), re.M); c = re.search(r"CompilerFlags = '([^']*)'", blk)
    fs = [x for x in f.group(1).split() if x.startswith('/')] if f else []; cs = c.group(1).split() if c else []
    if frozenset(BASE + fs) != frozenset(BASE + cs): bad.append((a, fs, cs))
print('flags bad', len(bad), *bad); sys.exit(1 if bad else 0)
PY
head -1 $L/flags.txt
# 3. regrade: strict headers + strict leaf, HDR_AS_HEAD rows strict leaf + plain headers (HEAD's own text is refused by strict headers too)
hp=$(cat $NR/HDR_AS_HEAD.txt); st=$(grep -v -x -F -f $NR/HDR_AS_HEAD.txt $L/rows.txt | tr '\n' ' ')
mkdir -p $L/rs $L/rp; python3 $LT/recheck.py $L/rs --with-includers $st > $L/recheck.txt 2>&1 || stop recheck
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rs/payload.json $L/rs/oracle.tsv --recheck-landed > $L/vland_strict.log 2>&1 </dev/null
python3 $LT/recheck.py $L/rp --with-includers $hp >> $L/recheck.txt 2>&1 || stop recheck_hp
LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rp/payload.json $L/rp/oracle.tsv --recheck-landed > $L/vland_hdr_as_head.log 2>&1 </dev/null
n=$(python3 -c "import json;print(sum(len(json.load(open('$L/%s/payload.json' % d))['result']['authored']) for d in ('rs','rp')))")
ok=$(cat $L/vland_strict.log $L/vland_hdr_as_head.log | grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS '); echo "regrade $ok / $n (rows + funclet includers)"; [ "$ok" = "$n" ] || stop "regrade $ok/$n"
w=$(cat $L/vland_strict.log $L/vland_hdr_as_head.log | grep -c 'WARN STANDIN_LEAF'); echo "STANDIN_LEAF warnings $w"; [ "$w" = 0 ] || stop standin_leaf
# 4. pk_all
neq=0; eq=0; na=0; mkdir -p $L/pk; for a in $rows; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1)
  leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $L/pk/pk_$a.tsv 2>&1
  grep -q "^# leaf $leaf " $L/pk/pk_$a.tsv || stop "pk leaf line $a"
  neq=$((neq + $(grep -c '^NEQ' $L/pk/pk_$a.tsv))); eq=$((eq + $(grep -c '^EQ' $L/pk/pk_$a.tsv))); na=$((na + $(grep -c '^NOADDR' $L/pk/pk_$a.tsv))); done
echo "pk_all EQ $eq NOADDR $na NEQ $neq"; [ $neq -eq 0 ] || stop "pk NEQ $neq"
# 4b. real link of the group's objects
objs=""; for a in $rows; do objs="$objs $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj"; done
python3 -I $LT/c32x/work/lnk.py $L/lnk $objs > $L/LINK.txt 2>&1; echo "link ($(echo $objs | wc -w) objects): $(head -1 $L/LINK.txt)"; grep -q '^rc=0 LNK2005/LNK1169 lines=0' $L/LINK.txt || stop link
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
