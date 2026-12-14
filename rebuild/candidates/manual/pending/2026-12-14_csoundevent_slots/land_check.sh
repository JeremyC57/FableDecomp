#!/bin/bash
# land_check.sh [OUT] : apply this hand-back to the tree the script sits in and run its gates; nothing is committed.
#   The steps are those of coordinator/c32/land_naming33.sh, with three differences: (1) new rows, so apply_new_rows.py NEW_ROWS.tsv
#   creates the catalog / manifest / oracle / boundary-start entries after the files are copied; (2) the regrade is strict headers +
#   strict leaf for every row; (3) SELF_SYMBOLS_REMOVE.tsv lines are deleted from self_symbols.tsv (a stale line; the lander only appends).
# Env: S (scratch lane root). Run from a clean checkout (the shared tree, or a worktree: FABLE_ROOT is set to the tree the script is in).
set -u
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; L=${1:-$S/land_slots}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
stop() { echo "CHAIN_STOP $*"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
# 1. files
rows=""
while IFS=$'\t' read -r p sha n loc rest; do
  [ "$p" = staged_path ] && continue
  mkdir -p "$(dirname $p)"; cp "$loc" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  a=$(echo "$p" | grep -oE '_[0-9a-f]{8}(_test)?\.cpp$' | grep -oE '[0-9a-f]{8}'); [ -n "$a" ] && rows="$rows $a"
done < $NR/FILES.tsv
rows=$(echo $rows | tr ' ' '\n' | sort -u | tr '\n' ' '); echo "rows: $rows"; echo $rows | tr ' ' '\n' > $L/rows.txt
# 1b. new rows: catalog, manifest, oracle, boundary starts
python3 $NR/apply_new_rows.py $NR/NEW_ROWS.tsv | tee $L/new_rows.log || stop new_rows
# 2. tables
if [ "$(grep -vc '^action' $NR/TABLE_CHANGES.tsv)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py $NR/TABLE_CHANGES.tsv > $L/apply_table.log 2>&1 || stop apply_table; grep -q "misses 0" $L/apply_table.log || stop "apply_table misses"; fi
if [ -f $NR/SELF_SYMBOLS_REMOVE.tsv ]; then python3 - $NR/SELF_SYMBOLS_REMOVE.tsv <<'PY' || stop self_remove
import sys
p = 'rebuild/oracles/self_symbols.tsv'; s = open(p, encoding='utf-8').read().split('\n'); n = 0
for l in open(sys.argv[1], encoding='utf-8').read().split('\n'):
    q = l.split('\t')
    if len(q) < 4 or q[0] == 'address': continue
    key = '\t'.join(q[:4]); assert s.count(key) == 1, ('stale line not found exactly once', key); s.remove(key); n += 1
open(p, 'w', encoding='utf-8').write('\n'.join(s)); print('self_symbols lines removed', n)
PY
fi
grep . $NR/SELF_SYMBOLS.tsv >> rebuild/oracles/self_symbols.tsv
python3 - $NR/DESCRIPTIVE.tsv <<'PY' || stop descriptive
import sys, csv
p = 'rebuild/oracles/descriptive_names.tsv'; s = open(p).read().rstrip('\n').split('\n')
rows = [r for r in csv.reader(open(sys.argv[1]), delimiter='\t') if r and any(x.strip() for x in r)]
have = {l.split('\t')[0]: i for i, l in enumerate(s)}; n = 0
for r in rows[1:]:
    a, q = r[0], r[1:]; q[0] = q[0].lower()
    if a == 'replace': assert q[0] in have, ('replace missing', q[0]); s[have[q[0]]] = '\t'.join(q[:4]); n += 1
    elif a == 'add': assert q[0] not in have, ('one address one name', q[0]); s.append('\t'.join(q[:4])); n += 1
    else: sys.exit('unknown action ' + a)
open(p, 'w').write('\n'.join(s) + '\n'); print('descriptive lines', n)
PY
DAY=${DAY:-$(date -u +%F)}; LF=ghidra_out/labels_csoundevent_slots_$DAY.tsv; [ -f $LF ] || printf 'address\tname\tevidence\n' > $LF; grep -v '^address' $NR/LABELS.tsv | grep . >> $LF
# 3. regrade: every row of FILES.tsv + includers, strict headers + strict leaf; then the rest of the c33_csoundevent landing (strict leaf)
mkdir -p $L/rc; python3 $LT/recheck.py $L/rc --with-includers $rows > $L/recheck.txt 2>&1 || stop recheck
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rc/payload.json $L/rc/oracle.tsv --recheck-landed > $L/vland.log 2>&1 </dev/null
n=$(python3 -c "import json;print(len(json.load(open('$L/rc/payload.json'))['result']['authored']))")
ok=$(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ' $L/vland.log); echo "regrade (strict headers + strict leaf) $ok / $n"; [ "$ok" = "$n" ] || stop "regrade $ok/$n"
others=$(grep -v -x -F -f $L/rows.txt rebuild/candidates/manual/batches/2026-12-14_landing_c33_csoundevent/rows.txt | tr '\n' ' ')
mkdir -p $L/rw $L/rx; python3 $LT/recheck.py $L/rw --with-includers $others > $L/recheck_w.txt 2>&1 || stop recheck_w
LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rw/payload.json $L/rw/oracle.tsv --recheck-landed > $L/vland_window.log 2>&1 </dev/null
# the two landed rows outside that landing the unit binds or is bound by (0x00C11230 CheckExisting, 0x00C20C80 SetUserGain(float)), without
# includers: 0x00C11230's funclet 0x012114F4 is a known recheck non-match at HEAD (audits/2026-11-24_includer_baseline/KNOWN_NONMATCH.tsv)
python3 $LT/recheck.py $L/rx 00c11230 00c20c80 >> $L/recheck_w.txt 2>&1 || stop recheck_x
LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rx/payload.json $L/rx/oracle.tsv --recheck-landed >> $L/vland_window.log 2>&1 </dev/null
nw=$(python3 -c "import json;print(sum(len(json.load(open('$L/%s/payload.json' % d))['result']['authored']) for d in ('rw','rx')))")
okw=$(grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ' $L/vland_window.log); echo "regrade window rows, callers and funclets (strict leaf) $okw / $nw"; [ "$okw" = "$nw" ] || stop "regrade window $okw/$nw"
# 4. pk_all on every unit object; each row's `# leaf` line must name its own Leaf
neq=0; eq=0; na=0; mkdir -p $L/pk; for a in $rows; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; f=$(ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp | head -1)
  leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\?\S+' $f); python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $L/pk/pk_$a.tsv 2>&1
  grep -q "^# leaf $leaf " $L/pk/pk_$a.tsv || stop "pk leaf line $a"
  neq=$((neq + $(grep -c '^NEQ' $L/pk/pk_$a.tsv))); eq=$((eq + $(grep -c '^EQ' $L/pk/pk_$a.tsv))); na=$((na + $(grep -c '^NOADDR' $L/pk/pk_$a.tsv))); done
echo "pk_all EQ $eq NOADDR $na NEQ $neq"; [ $neq -eq 0 ] || stop "pk NEQ $neq"
# 4b. Option S unit, vftable, real link
python3 $LC/s_unit_check.py $R --objdir $L/lv > $L/s_unit.log 2>&1; grep "owner 00c213c0" $L/s_unit.log | cut -c1-60; grep -q "^OK   owner 00c213c0 .*DEF checked" $L/s_unit.log || stop s_unit
tail -1 $L/s_unit.log
python3 $NR/tools/vft.py $L/lv/00/c2/00c213c0/00c213c0.obj $L/lv/00/c2/00c21ba0/00c21ba0.obj > $L/VFTABLE_012b3674.txt 2>&1 || stop vftable; tail -1 $L/VFTABLE_012b3674.txt
objs="$L/lv/00/c2/00c213c0/00c213c0.obj"; for a in $others 00c11230 00c20c80; do objs="$objs $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj"; done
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
for x in sorted(set(a)):
    if (b.get(x) or {}).get('landed') != a[x].get('landed'): print('landed', x, (b.get(x) or {}).get('landed'), '->', a[x].get('landed'), a[x].get('status'), a[x].get('n_spellings'), 'spelling(s)')
sys.exit(1 if bad else 0)
PY
cat $L/tracker.txt
# 6. booking: the rows are not in UNMATCHED_ROWS / UNMATCHED_NOW / pass 32 RESERVED (nothing to drop)
for p in rebuild/candidates/manual/UNMATCHED_ROWS.tsv rebuild/candidates/manual/UNMATCHED_NOW.tsv rebuild/candidates/manual/pending/2026-12-10_codex_pass32/RESERVED.tsv; do echo "booking $(basename $p): $(cut -f1 $p | tr A-F a-f | sed 's/^0x//' | grep -c -x -F -f <(cut -f1 $NR/NEW_ROWS.tsv | tail -n +2)) of the new rows listed"; done
rm -rf $L/trk0 $L/trk1
echo SLOTS_GATES_PASS
