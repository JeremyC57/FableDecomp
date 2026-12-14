#!/bin/bash
# land_check.sh [OUT] : apply this pass 33 new-row kit to the tree the script sits in, run every gate and book the rows; nothing is
# committed. g20 = g10's in-place script for 0x00BF4570 plus one in-place owner port (OWNERS.tsv: 0x00BF3860 now emits ClipPatch
# pick-any, route R-LNK2005-HEADER; steps 0b / 5 / 6 / 7b compare it with its HEAD object) and two HEAD duplicates (HEAD_DUPLICATES.tsv:
# landed 0x00B9A4A0 in DEFINERS.txt already duplicates the strong owners 0x00B9C2E0 / 0x00B38890, the g03 condition); booking also
# moves the 0x00BF5880 gap out of ../GAPS_HELD.tsv (GAPS.tsv carries it into manifest-gaps.tsv in step 2).
# The row is a LANDED row re-authored at its own address, so
# FILES.tsv lines are all kind `replace` (column 6 = the HEAD sha1 the kit was built on; any other text stops the run), step 2b grows
# its oracle line in place to the retail extent the new text matches (tools/apply_oracle.py ORACLE_CHANGES.tsv: old length + sha1
# checked, the old bytes a prefix of the new), step 3 REPLACES its self_symbols.tsv line (tools/replace_self.py: the symbol must stay
# the same, only the grade status changes), and step 4b checks crawl/purity.py's grade of the row against PURITY.tsv. Steps:
#   0. tracker baseline (naming_status --dump-rec) of the tree as it is
#   1. staged files (FILES.tsv, sha1 checked); the row sources and tests carry no __asm / naked / _emit
#   2. new rows: tools/apply_new_rows.py NEW_ROWS.tsv (catalog CRLF, CompilerFlags, manifest line for new starts, oracle), BOUNDS.tsv
#      (c32book bounds), MANIFEST_RELABEL.tsv (relabel_tab), GAPS.tsv (manifest-gaps.tsv), c32book flags / manifest checks
#   3. tables: TABLE_CHANGES.tsv adds (a pair the tree already has is skipped and counted, so kits land in any order), SELF_SYMBOLS.tsv
#      (an address already listed is skipped), DESCRIPTIVE.tsv (add; an address with a line already must carry the same symbol),
#      LABELS.tsv -> ghidra_out/labels_pass33_rows_<kit>_<day>.tsv
#   4. regrade: recheck.py --with-includers ROWS.txt, LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1 (HDR_AS_HEAD.txt rows with
#      plain headers): every row MATCH / RELOCATION_MATCH with test PASS, no swept flag or pragma
#   5. pk_all --leaf on every row object: 0 NEQ, and each file's `# leaf` line names the row's own leaf
#   6. vtgate2 on every row object that defines a ??_7: GATE2 OK, or (VT_ACCEPT.tsv rows) exactly the recorded verdict lines
#   7. real VC7.1 link (c32x/work/lnk.py): the row objects with the landed definers of every symbol they define (DEFINERS.txt, compiled
#      here with their catalog flags) against the same definers alone: no LNK2005 symbol the definers' own link lacks
#   8. tracker after v baseline == EXPECTED_MOVES.tsv (status moves), no address gains a spelling unless EXPECTED_MOVES lists it
#   9. booking: c32book.py book (UNMATCHED_ROWS / UNMATCHED_NOW lines dropped, pass 32 RESERVED.tsv notes marked landed), plus
#      BOOK_EXTRA.txt addresses dropped from UNMATCHED_NOW.tsv (non-start orphans this kit settles)
# In-place owner ports (R-LNK2005-HEADER kits): FILES.tsv lines of kind `replace` carry the landed file's HEAD sha1 in column 6 and replace
# it; OWNERS.tsv (address leaf) lists the landed rows so changed: they are regraded with the rows (4), pk_all'd (5) and vtgate2'd (6), and
# 7b links the new owner objects with OWNER_DEFINERS.txt against HEAD's owner objects (compiled before step 1) with the same definers.
# Env: S (scratch lane root), BATCH (batch name for the RESERVED note; default <day>_landing_pass33_<kit>). Run from a clean checkout.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}; KIT=$(basename $N)
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R FABLE_REPO=$R PYTHONDONTWRITEBYTECODE=1
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; C32=$LC/c32; L=${1:-$S/land_p33_$KIT}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
DAY=${DAY:-$(date -u +%F)}; BATCH=${BATCH:-${DAY}_landing_pass33_$KIT}
stop() { echo "CHAIN_STOP $*"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
# 0b. HEAD objects of the owners (7b's baseline)
owners=$( [ -f $NR/OWNERS.tsv ] && awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv | tr '\n' ' ')
plan() { python3 - "$1" <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
for a in open(sys.argv[1]).read().split():
    e = ent[a]; fl = [f for f in e.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
    print(a, e['Source'], ' '.join(fl), sep='\t')
PY
}
if [ -n "$owners" ]; then mkdir -p $L/own_head; echo $owners > $L/owners.txt; plan $L/owners.txt > $L/own_head/plan.tsv
  while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/own_head/$a.obj $fl > $L/own_head/$a.log 2>&1 || stop "HEAD owner $a does not compile"; done < $L/own_head/plan.tsv; fi
# 1. files
while IFS=$'\t' read -r p sha n loc kind old; do
  [ "$p" = staged_path ] && continue
  if [ "${kind:-}" = replace ]; then [ -f "$p" ] || stop "replaced path missing: $p"; [ "$(sha1sum $p | cut -c1-40)" = "$old" ] || stop "replaced path is not the HEAD text the kit was built on: $p"
  else [ -e "$p" ] && stop "staged path exists already: $p"; fi
  mkdir -p "$(dirname $p)"; cp "$loc" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  if [ "${kind:-}" = "helper header" ]; then { grep -q '^// Retail-asm-helper: ' "$p" && grep -q '^// Retail-asm: ' "$p"; } || stop "helper header without its evidence lines: $p"
  else grep -nE '__asm|\bnaked\b|\b_emit\b' "$p" && stop "banned text in $p"; fi
done < $NR/FILES.tsv
rows=$(grep . $NR/ROWS.txt | tr '\n' ' '); echo "rows: $(echo $rows | wc -w); owners: $(echo $owners | wc -w)"; cat $NR/ROWS.txt > $L/rows.txt; for a in $owners; do echo $a >> $L/rows.txt; done
# 2. new rows
python3 $NR/tools/apply_new_rows.py $NR/NEW_ROWS.tsv | tee $L/new_rows.log || stop new_rows
# 2b. in-place extent: grow the rows' oracle lines (auto-re-candidates.tsv) to the retail extent their new text matches
python3 $NR/tools/apply_oracle.py $NR/ORACLE_CHANGES.tsv | tee $L/oracle.log || stop oracle
python3 $C32/c32book.py bounds $NR || stop bounds
if [ "$(grep -vc '^address' $NR/MANIFEST_RELABEL.tsv)" -gt 0 ]; then python3 $C32/c32book.py relabel $NR >/dev/null || stop relabel_in; python3 $LC/relabel_tab.py $NR/relabel_in.tsv > $L/relabel.log 2>&1 || { cat $L/relabel.log; stop relabel; }; rm -f $NR/relabel_in.tsv; echo "relabel $(grep -vc '^address' $NR/MANIFEST_RELABEL.tsv) rows"; fi
python3 - $NR/GAPS.tsv <<'PY' || stop gaps
import sys
p = 'rebuild/manifest/manifest-gaps.tsv'; t = open(p, encoding='utf-8', newline='').read(); have = set(l.split('\t')[0] + '\t' + (l.split('\t')[4] if len(l.split('\t')) > 4 else '') for l in t.split('\n'))
L = [l for l in open(sys.argv[1]).read().split('\n')[1:] if l.strip()]; add = [l for l in L if l.split('\t')[0] + '\t' + l.split('\t')[4] not in have]
open(p, 'w', encoding='utf-8', newline='').write((t if t.endswith('\n') else t + '\n') + ''.join(l + '\n' for l in add)); print('manifest gaps added', len(add), 'of', len(L))
PY
python3 $C32/c32book.py flags $NR || stop flags
python3 $C32/c32book.py manifest $NR || stop manifest
# 3. tables
python3 - $NR/TABLE_CHANGES.tsv $L/table_changes.tsv <<'PY' || stop table_filter
import sys
have = set(tuple(l.split('\t')[:2]) for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:])
L = open(sys.argv[1]).read().splitlines(); keep = [L[0]]; skip = 0
for l in L[1:]:
    q = l.split('\t')
    if q and q[0] == 'add' and (q[1], q[2].lower()) in have: skip += 1; continue
    if l.strip(): keep.append(l)
open(sys.argv[2], 'w').write('\n'.join(keep) + '\n'); print('table lines', len(keep) - 1, 'to apply;', skip, 'adds already in the table')
PY
if [ "$(grep -vc '^action' $L/table_changes.tsv)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py $L/table_changes.tsv > $L/apply_table.log 2>&1 || { tail -5 $L/apply_table.log; stop apply_table; }; grep -q "misses 0" $L/apply_table.log || stop "apply_table misses"; tail -2 $L/apply_table.log; fi
python3 $NR/tools/replace_self.py $NR/SELF_SYMBOLS.tsv | tee $L/self_symbols.log || stop self_symbols
python3 - $NR/DESCRIPTIVE.tsv <<'PY' || stop descriptive
import sys, csv
p = 'rebuild/oracles/descriptive_names.tsv'; s = open(p).read().rstrip('\n').split('\n')
rows = [r for r in csv.reader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE) if r and any(x.strip() for x in r)]
have = {l.split('\t')[0]: i for i, l in enumerate(s)}; n = 0; same = 0
for r in rows[1:]:
    a, q = r[0], r[1:]; q[0] = q[0].lower()
    if a != 'add': sys.exit('unknown action ' + a)
    if q[0] in have:
        assert s[have[q[0]]].split('\t')[1] == q[1], ('one address one name', q[0]); same += 1; continue
    s.append('\t'.join(q[:4])); have[q[0]] = len(s) - 1; n += 1
open(p, 'w').write('\n'.join(s) + '\n'); print('descriptive lines added', n, '(already present', same, ')')
PY
if [ "$(grep -vc '^address' $NR/LABELS.tsv)" -gt 0 ]; then LF=ghidra_out/labels_pass33_rows_${KIT}_$DAY.tsv; [ -f $LF ] || printf 'address\tname\tevidence\n' > $LF; grep -v '^address' $NR/LABELS.tsv | grep . >> $LF; fi
# 4. regrade
hp=$(cat $NR/HDR_AS_HEAD.txt 2>/dev/null); st=$(grep -v -x -F -f <(grep . $NR/HDR_AS_HEAD.txt 2>/dev/null || echo NONE) $L/rows.txt | tr '\n' ' ')
mkdir -p $L/rs; python3 $LT/recheck.py $L/rs --with-includers $st > $L/recheck.txt 2>&1 || stop recheck
LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 timeout 9000 python3 -u $LT/vland.py $L/rs/payload.json $L/rs/oracle.tsv --recheck-landed > $L/vland_strict.log 2>&1 </dev/null
n=$(python3 -c "import json;print(len(json.load(open('$L/rs/payload.json'))['result']['authored']))"); logs=$L/vland_strict.log
if [ -n "$hp" ]; then mkdir -p $L/rp; python3 $LT/recheck.py $L/rp --with-includers $hp >> $L/recheck.txt 2>&1 || stop recheck_hp
  LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $LT/vland.py $L/rp/payload.json $L/rp/oracle.tsv --recheck-landed > $L/vland_hdr_as_head.log 2>&1 </dev/null
  n=$((n + $(python3 -c "import json;print(len(json.load(open('$L/rp/payload.json'))['result']['authored']))"))); logs="$logs $L/vland_hdr_as_head.log"; fi
ok=$(cat $logs | grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ')
echo "regrade $ok / $n MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)"; [ "$ok" = "$n" ] || stop "regrade $ok/$n"
cat $logs | grep -E '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH)[A-Z_]*\[' && stop "a row won on a swept flag or pragma"
# 4b. purity: crawl/purity.py's grade of every row source in this tree == PURITY.tsv; no test spells asm
python3 -B $NR/tools/purity_check.py $NR/PURITY.tsv | tee $L/purity.txt || stop purity
for t in $(awk -F'\t' 'NR>1 && $5 ~ /test/{print $1}' $NR/FILES.tsv); do grep -nE '__asm|\bnaked\b|\b_emit\b' $t && stop "asm text in the test $t"; done
# 5. pk_all
neq=0; debt=0; eq=0; na=0; mkdir -p $L/pk; for a in $rows $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $o ] || stop "no object $a"
  leaf=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/SELF_SYMBOLS.tsv $NR/OWNERS.tsv | head -1); python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $L/pk/pk_$a.tsv 2>&1
  pl=$(grep -m1 '^# leaf ' $L/pk/pk_$a.tsv | awk '{print $3}'); [ "$(echo "$pl" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/g')" = "$(echo "$leaf" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/g')" ] || stop "pk leaf line $a: $pl"   # anonymous-namespace hashes follow the compile directory
  if [[ " $owners " == *" $a "* ]]; then   # an owner: only NEQ copies its HEAD object lacks count (NF532-4 gained); the rest is HEAD's debt
    python3 -I -B $LT/pk_all/pk_all.py $L/own_head/$a.obj $a "--leaf=$leaf" --tsv > $L/pk/pkhead_$a.tsv 2>&1
    g=$(comm -23 <(awk -F'\t' '$1=="NEQ"{print $3"\t"$NF}' $L/pk/pk_$a.tsv | sort -u) <(awk -F'\t' '$1=="NEQ"{print $3"\t"$NF}' $L/pk/pkhead_$a.tsv | sort -u) | grep -c .)
    debt=$((debt + $(grep -c '^NEQ' $L/pk/pk_$a.tsv) - g)); neq=$((neq + g))
  else neq=$((neq + $(grep -c '^NEQ' $L/pk/pk_$a.tsv))); fi; eq=$((eq + $(grep -c '^EQ' $L/pk/pk_$a.tsv))); na=$((na + $(grep -c '^NOADDR' $L/pk/pk_$a.tsv))); done
echo "pk_all EQ $eq NOADDR $na NEQ $neq (gained; owners' NEQ copies their HEAD objects also have: $debt)"; [ $neq -eq 0 ] || stop "pk NEQ $neq"
# 6. vtgate2
: > $L/VT.txt; for a in $rows $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue   # grep -c, not -q: -q closes the pipe early and pipefail reads that as a failure
  timeout 600 python3 $LC/vtgate2.py $o > $L/vt_$a.txt 2>&1; v=$(tail -1 $L/vt_$a.txt); echo "$a $v" >> $L/VT.txt
  if [ "$v" != "GATE2 OK" ] && [[ " $owners " == *" $a "* ]]; then   # an owner: the verdict must be its HEAD object's, line for line
    timeout 600 python3 $LC/vtgate2.py $L/own_head/$a.obj > $L/vthead_$a.txt 2>&1
    diff <(grep -vE '^\s*[0-9]+ OK ' $L/vt_$a.txt | sed 's/^[0-9a-f]*\.obj //') <(grep -vE '^\s*[0-9]+ OK ' $L/vthead_$a.txt | sed 's/^[0-9a-f]*\.obj //') > /dev/null || stop "vtgate2 owner $a differs from its HEAD verdict"
    echo "$a (owner) same verdict as its HEAD object" >> $L/VT_owner_same.txt; v="GATE2 OK"; sed -i "\$s/.*/$a GATE2 OK (owner: HEAD verdict unchanged)/" $L/VT.txt; fi
  if [ "$v" != "GATE2 OK" ]; then grep -qP "^$a\t" $NR/VT_ACCEPT.tsv 2>/dev/null || stop "vtgate2 $a: $v"
    diff <(grep -vE '^\s*[0-9]+ OK ' $L/vt_$a.txt | sed 's/^[0-9a-f]*\.obj //') <(grep -vE '^\s*[0-9]+ OK ' $NR/logs/vt_$a.expected | sed 's/^[0-9a-f]*\.obj //') > /dev/null || stop "vtgate2 $a differs from the recorded verdict"; fi; done
echo "vtgate2: $(grep -c . $L/VT.txt) objects with a vftable, $(grep -c 'GATE2 OK' $L/VT.txt) OK, $(grep -vc 'GATE2 OK' $L/VT.txt) as recorded in VT_ACCEPT.tsv"
# 7. real link against the landed definers
mkdir -p $L/def; python3 - $NR/DEFINERS.txt > $L/def/plan.tsv <<'PY'
import re, sys
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
for a in open(sys.argv[1]).read().split():
    e = ent[a]; fl = [f for f in e.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
    print(a, e['Source'], ' '.join(fl), sep='\t')
PY
while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/def/$a.obj $fl > $L/def/$a.log 2>&1 || stop "definer $a does not compile"; done < $L/def/plan.tsv
dobjs=$(ls $L/def/*.obj 2>/dev/null | tr '\n' ' '); robjs=""; for a in $rows; do robjs="$robjs $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj"; done
python3 -I $LT/c32x/work/lnk.py $L/lnk_with $robjs $dobjs > $L/LINK_with.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $L/lnk_head $dobjs > $L/LINK_head.txt 2>&1
sy() { grep -oP 'LNK2005: .*\(\K[^()\s]+(?=\) already defined)' $1 | sort -u; }
newd=$(comm -23 <(sy $L/LINK_with.txt) <(sy $L/LINK_head.txt) | tee $L/LINK_new.txt | grep -c .)
echo "link: $(echo $robjs | wc -w) row objects + $(echo $dobjs | wc -w) definers: $(head -1 $L/LINK_with.txt); definers alone: $(head -1 $L/LINK_head.txt); new LNK2005 symbols $newd"
[ "$newd" = 0 ] || { cat $L/LINK_new.txt; stop "new LNK2005"; }
rm -rf $L/lnk_with $L/lnk_head $L/def/*.obj
# 7b. the owner ports against the landed definers of what their new objects define, v HEAD's owner objects with the same definers
if [ -n "$owners" ]; then mkdir -p $L/odef; plan $NR/OWNER_DEFINERS.txt > $L/odef/plan.tsv
  while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/odef/$a.obj $fl > $L/odef/$a.log 2>&1 || stop "owner definer $a does not compile"; done < $L/odef/plan.tsv
  odobjs=$(ls $L/odef/*.obj 2>/dev/null | tr '\n' ' '); nobjs=""; hobjs=""; for a in $owners; do nobjs="$nobjs $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj"; hobjs="$hobjs $L/own_head/$a.obj"; done
  python3 -I $LT/c32x/work/lnk.py $L/lnk_on $nobjs $odobjs > $L/LINK_owners_new.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $L/lnk_oh $hobjs $odobjs > $L/LINK_owners_head.txt 2>&1
  onew=$(comm -23 <(sy $L/LINK_owners_new.txt) <(sy $L/LINK_owners_head.txt) | tee $L/LINK_owners_gained.txt | grep -c .)
  echo "owner link: $(echo $owners | wc -w) new owner objects + $(echo $odobjs | wc -w) definers: $(head -1 $L/LINK_owners_new.txt); HEAD owner objects: $(head -1 $L/LINK_owners_head.txt); LNK2005 symbols gained $onew"
  [ "$onew" = 0 ] || { cat $L/LINK_owners_gained.txt; stop "owner ports gain LNK2005"; }
  rm -rf $L/lnk_on $L/lnk_oh $L/odef/*.obj $L/own_head/*.obj; fi
# 8. tracker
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
g = [x for x in a if x in b and (a[x].get('n_spellings') or 0) > (b[x].get('n_spellings') or 0) and x not in exp]
print('addresses that gain a spelling outside EXPECTED_MOVES:', len(g), *g)
sys.exit(1 if bad or g else 0)
PY
head -1 $L/tracker.txt; tail -1 $L/tracker.txt
# 9. booking
python3 $C32/c32book.py book $NR $BATCH | tee $L/book.log || stop book
if [ -s $NR/BOOK_EXTRA.txt ]; then python3 - $NR/BOOK_EXTRA.txt <<'PY' || stop book_extra
import sys
p = 'rebuild/candidates/manual/UNMATCHED_NOW.tsv'; L = open(p, encoding='utf-8', newline='').read().split('\n'); rs = set(open(sys.argv[1]).read().split())
K = [l for l in L if l.split('\t')[0].lower() not in rs]; open(p, 'w', encoding='utf-8', newline='').write('\n'.join(K)); print('UNMATCHED_NOW orphans dropped', len(L) - len(K))
PY
fi
# 9b. the 0x00BF5880 gap is no longer a held row's: drop its ../GAPS_HELD.tsv line (GAPS.tsv put it in manifest-gaps.tsv in step 2)
python3 -c "
import sys
p = sys.argv[1]; g = [l.split('\t')[0] for l in open(sys.argv[2]).read().split('\n')[1:] if l.strip()]
L = open(p).read().split('\n'); K = [l for l in L if l.split('\t')[0] not in g]; open(p, 'w').write('\n'.join(K)); print('GAPS_HELD lines moved', len(L) - len(K))
" $(dirname $NR)/GAPS_HELD.tsv $NR/GAPS.tsv | tee -a $L/book.log || stop gaps_held
rm -rf $L/trk0 $L/trk1
echo "P33_${KIT^^}_GATES_PASS"
