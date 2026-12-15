#!/bin/bash
# land_check.sh [OUT] : apply this advisor-work kit (pending/2026-12-15_advisor_work/rNN, forked from pass 33 g61 + g45 PK_DEBT) to the tree the script sits in, run every gate and book the rows; nothing is
# committed. Steps (README.md has the gate table):
#   0. tracker baseline (naming_status --dump-rec) of the tree as it is
#   1. staged files (FILES.tsv, sha1 checked); the row sources and tests carry no __asm / naked / _emit
#   2. new rows: tools/apply_new_rows.py NEW_ROWS.tsv (catalog CRLF, CompilerFlags, manifest line for new starts, oracle), BOUNDS.tsv
#      (c32book bounds), MANIFEST_RELABEL.tsv (relabel_tab), GAPS.tsv (manifest-gaps.tsv), c32book flags / manifest checks
#   3. tables: TABLE_CHANGES.tsv adds (a pair the tree already has is skipped and counted, so kits land in any order), SELF_SYMBOLS.tsv
#      (an address already listed is skipped), DESCRIPTIVE.tsv (add; an address with a line already must carry the same symbol),
#      LABELS.tsv -> ghidra_out/labels_advisor_work_<kit>_<day>.tsv
#   4. regrade: recheck.py --with-includers ROWS.txt, LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1 (HDR_AS_HEAD.txt rows with
#      plain headers): every row MATCH / RELOCATION_MATCH with test PASS, no swept flag or pragma
#   5. pk_all --leaf on every row object: 0 NEQ, and each file's `# leaf` line names the row's own leaf
#   6. vtgate2 on every row object that defines a ??_7: GATE2 OK, or (VT_ACCEPT.tsv rows) exactly the recorded verdict lines
#   7. real VC7.1 link (c32x/work/lnk.py): the row objects with the landed definers of every symbol they define (DEFINERS.txt, compiled
#      here with their catalog flags) against the same definers alone: no LNK2005 symbol the definers' own link lacks
#   8. tracker after v baseline == EXPECTED_MOVES.tsv (status moves), no address gains a spelling unless EXPECTED_MOVES lists it
#   9. booking: c32book.py book (UNMATCHED_ROWS / UNMATCHED_NOW lines dropped, pass 32 RESERVED.tsv notes marked landed), plus
#      BOOK_EXTRA.txt addresses dropped from UNMATCHED_NOW.tsv (non-start orphans this kit settles)
# Naming kits n01+ (2026-12-15): this script is r10's plus t04's step 7c (rename equality), RENAME.tsv column 3 = owner address;
# n02+ add step 7d (LEAFEQ.tsv: the graded COMDAT's equality for ports whose class model changes); n12+ add step 3a (SELF_SYMBOLS_DROP.tsv).
# Plan 3 kits o01+ / S2_*: r25's script (full-log LNK2005 sets, LNK2005-only logs) plus n12's step 3a; the default OUT is $S/rows4/lc_<kit>.
# Advisor kits: FILES.tsv kind `delete` (column 6 = HEAD sha1) removes a renamed file's old path; OPTION_S.tsv rows link one object per TU (onetu).
# In-place owner ports (R-LNK2005-HEADER kits): FILES.tsv lines of kind `replace` carry the landed file's HEAD sha1 in column 6 and replace
# it; OWNERS.tsv (address leaf) lists the landed rows so changed: they are regraded with the rows (4), pk_all'd (5) and vtgate2'd (6), and
# 7b links the new owner objects with OWNER_DEFINERS.txt against HEAD's owner objects (compiled before step 1) with the same definers.
# Kits g50+ (2026-12-14, naming agent) add: SELF_SYMBOLS lines of OWNERS.tsv rows replace the address's line; DESCRIPTIVE.tsv replace / delete
#   actions (note `was:<old symbol>`); RENAMED.tsv (old_symbol target) feeds respelled selves with no table line to the census (3b).
# Kits g11+ (2026-12-14) add: CATALOG_EDITS.tsv (address field old new; old `-` = field absent) applied after the files, in-place
#   changes of landed rows go in OWNERS.tsv (HEAD object compiled first; pk_all and vtgate2 count only what HEAD lacks), an empty
#   ROWS.txt skips the row link, ORACLE_EDITS.tsv edits auto-re-candidates.tsv (step 1c), and TABLE_CHANGES.tsv replace / delete
#   lines get a residual-binder census (step 3b, lane env); OPTION_S.tsv (thin parent) lets a thin row's object stand in for its parent
#   in the row link; a replaced shared header gets an exact-text equivalence check of its landed includers (step 4b); CATALOG_REINDENT.txt re-indents catalog blocks the regex readers merge (step 1d).
# Env: S (scratch lane root), BATCH (batch name for the RESERVED note; default <day>_landing_adv_<kit>). Run from a clean checkout.
set -u -o pipefail
: "${S:?set S}"; N=$(cd "$(dirname "$0")" && pwd); cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}; KIT=$(basename $N)
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R FABLE_REPO=$R PYTHONDONTWRITEBYTECODE=1
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; C32=$LC/c32; L=${1:-$S/rows4/lc_$KIT}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
DAY=${DAY:-$(date -u +%F)}; BATCH=${BATCH:-${DAY}_landing_adv_$KIT}
stop() { echo "CHAIN_STOP $*"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
# 0b. HEAD objects of the owners (7b's baseline)
owners=$(awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv 2>/dev/null | tr '\n' ' ')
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
# 0c. header equivalence baseline: HEAD's include tree, when the kit replaces a shared header (step 4b compares includers against it)
hdrs=$(awk -F'\t' '$5=="replace" && $1 ~ /^rebuild\/include\//{print $1}' $NR/FILES.tsv | tr '\n' ' ')
if [ -n "$hdrs" ]; then mkdir -p $L/oldinc; git archive HEAD rebuild/include | tar -x -C $L/oldinc || stop "include snapshot"; fi
# 0d. (advisor kits) PK_DEBT.tsv (address symbol emitter): EXTRA_RULES 2026-11-24 debt. The landed emitter's HEAD object is compiled here; step 5
#     excuses a gained NEQ copy of <symbol> in <address>'s object only when tools/comdat_cmp.py finds it object-identical to that emitter's
#     copy (selection, size, bytes, relocation symbols). Every other gained NEQ still stops the run.
if [ -s $NR/PK_DEBT.tsv ]; then mkdir -p $L/debt; awk -F'\t' 'NR>1 && $3!=""{print $3}' $NR/PK_DEBT.tsv | sort -u > $L/debt/emitters.txt; plan $L/debt/emitters.txt > $L/debt/plan.tsv
  while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/debt/$a.obj $fl > $L/debt/$a.log 2>&1 || stop "debt emitter $a does not compile"; done < $L/debt/plan.tsv; fi
# 1. files
while IFS=$'\t' read -r p sha n loc kind old; do
  [ "$p" = staged_path ] && continue
  if [ "${kind:-}" = delete ]; then [ -f "$p" ] || stop "deleted path missing: $p"; [ "$(sha1sum $p | cut -c1-40)" = "$old" ] || stop "deleted path is not the HEAD text the kit was built on: $p"; rm "$p"; continue; fi   # (advisor kits) a renamed file's old path
  if [ "${kind:-}" = replace ]; then [ -f "$p" ] || stop "replaced path missing: $p"; [ "$(sha1sum $p | cut -c1-40)" = "$old" ] || stop "replaced path is not the HEAD text the kit was built on: $p"
  else [ -e "$p" ] && stop "staged path exists already: $p"; fi
  mkdir -p "$(dirname $p)"; cp "$loc" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  grep -nE '__asm|\bnaked\b|\b_emit\b' "$p" && stop "banned text in $p"
done < $NR/FILES.tsv
# 1b. catalog edits of landed rows (flags the census found, funclet names): the HEAD value must be the one the kit was built on
if [ -s $NR/CATALOG_EDITS.tsv ]; then python3 - $NR/CATALOG_EDITS.tsv <<'PY' || stop catalog_edits
import re, sys, csv
p = 'rebuild/build_candidates.ps1'; raw = open(p, 'rb').read(); bom = raw[:3] == b'\xef\xbb\xbf'; t = raw.decode('utf-8-sig'); n = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE):
    m = re.search(r"\[pscustomobject\]@\{(\r?\n)        Address = '%s'\r?\n" % r['address'].lower(), t); assert m, r['address']
    nl = m.group(1); s = m.start(); e = t.index('    }', m.end()); blk = t[s:e]; f, old, new = r['field'], r['old'], r['new']
    cur = re.search(r"^        %s = '([^']*)'\r?$" % f, blk, re.M)
    if old == '-':
        assert cur is None, (r['address'], f, 'present at HEAD'); i = blk.index('        PassPattern'); blk = blk[:i] + f"        {f} = '{new}'" + nl + blk[i:]
    else:
        assert cur and cur.group(1) == old, (r['address'], f, cur.group(1) if cur else None); blk = blk[:cur.start(1)] + new + blk[cur.end(1):]
    t = t[:s] + blk + t[e:]; n += 1
open(p, 'wb').write(('\ufeff' if bom else '').encode() + t.encode('utf-8')); print('catalog edits', n)
PY
fi
# 1d. catalog re-indent (CATALOG_REINDENT.txt: addresses; tools/catalog_reindent.py): blocks the regex readers of build_candidates.ps1
#     merge into the next block are rewritten in the catalog's 4 / 8 / 4 form, one key per line, keys and values unchanged
if [ -s $NR/CATALOG_REINDENT.txt ]; then python3 $NR/tools/catalog_reindent.py $NR/CATALOG_REINDENT.txt || stop catalog_reindent; fi
# 1c. oracle catalog edits (rebuild/oracles/auto-re-candidates.tsv, e.g. an EH funclet's `Unwind@` name): the HEAD value must match
if [ -s $NR/ORACLE_EDITS.tsv ]; then python3 - $NR/ORACLE_EDITS.tsv <<'PY' || stop oracle_edits
import sys, csv
p = 'rebuild/oracles/auto-re-candidates.tsv'; L = open(p, encoding='utf-8', newline='').read().split('\n'); col = {'name': 1, 'length': 2, 'bytes': 3}
idx = {l.split('\t')[0]: i for i, l in enumerate(L)}; n = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE):
    a = r['address'].lower(); q = L[idx[a]].split('\t'); c = col[r['field']]
    assert q[c] == r['old'], (a, q[c], r['old']); q[c] = r['new']; L[idx[a]] = '\t'.join(q); n += 1
open(p, 'w', encoding='utf-8', newline='').write('\n'.join(L)); print('oracle edits', n)
PY
fi
rows=$(grep . $NR/ROWS.txt | tr '\n' ' '); echo "rows: $(echo $rows | wc -w); owners: $(echo $owners | wc -w)"; cat $NR/ROWS.txt > $L/rows.txt; for a in $owners; do echo $a >> $L/rows.txt; done
# 2. new rows
python3 $NR/tools/apply_new_rows.py $NR/NEW_ROWS.tsv | tee $L/new_rows.log || stop new_rows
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
python3 - $NR/SELF_SYMBOLS.tsv $NR/OWNERS.tsv <<'PY' || stop self_symbols
import sys
p = 'rebuild/oracles/self_symbols.tsv'; t = open(p, encoding='utf-8').read(); have = {l.split('\t')[0] for l in t.split('\n')}
new = [l for l in open(sys.argv[1], encoding='utf-8').read().split('\n') if l.strip()]
own = set(l.split('\t')[0] for l in open(sys.argv[2]).read().splitlines()[1:] if l.strip())
rep = {l.split('\t')[0]: l for l in new if l.split('\t')[0] in have and l.split('\t')[0] in own}
L = [rep.get(l.split('\t')[0], l) for l in t.rstrip('\n').split('\n')]
add = [l for l in new if l.split('\t')[0] not in have]
open(p, 'w', encoding='utf-8').write('\n'.join(L) + '\n' + ''.join(l + '\n' for l in add)); print('self_symbols lines added', len(add), 'replaced (in-place rows)', len(rep))
PY
python3 - $NR/DESCRIPTIVE.tsv <<'PY' || stop descriptive
import sys, csv
p = 'rebuild/oracles/descriptive_names.tsv'; s = open(p).read().rstrip('\n').split('\n')
rows = [r for r in csv.reader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE) if r and any(x.strip() for x in r)]
have = {l.split('\t')[0]: i for i, l in enumerate(s)}; n = 0; same = 0
for r in rows[1:]:
    a, q = r[0], r[1:]; q[0] = q[0].lower()
    if a in ('replace', 'delete'):   # kits g50+: a respelled descriptive row; column 5 is `was:<old symbol>`
        i = have.get(q[0]); assert i is not None, ('no descriptive line to replace', q[0]); was = q[3].split('was:', 1)[1].split()[0] if 'was:' in q[3] else None
        assert was and s[i].split('\t')[1] == was, ('descriptive line is not the one the kit was built on', q[0], s[i].split('\t')[1])
        if a == 'delete': s[i] = None; n += 1; continue
        s[i] = '\t'.join(q[:4]); n += 1; continue
    if a != 'add': sys.exit('unknown action ' + a)
    if q[0] in have:
        assert s[have[q[0]]].split('\t')[1] == q[1], ('one address one name', q[0]); same += 1; continue
    s.append('\t'.join(q[:4])); have[q[0]] = len(s) - 1; n += 1
open(p, 'w').write('\n'.join(x for x in s if x is not None) + '\n'); print('descriptive lines added/replaced', n, '(already present', same, ')')
PY
# 3a. (naming kits n12+) SELF_SYMBOLS_DROP.tsv (address symbol kept): stale rebuild/oracles/self_symbols.tsv lines. Every line with that exact
#     (address, symbol) is removed. The address must keep a line spelling `kept`, and `kept` must be the row's own `// Leaf:` symbol (anonymous-
#     namespace ?A0x hashes normalised; a Leaf line cut short may be a prefix of it). A dropped symbol that is the row's Leaf stops the run.
if [ -s $NR/SELF_SYMBOLS_DROP.tsv ]; then python3 - $NR/SELF_SYMBOLS_DROP.tsv <<'PY' || stop self_symbols_drop
import sys, re, csv
AN = re.compile(r"\?A0x[0-9a-f]{8}"); N = lambda s: AN.sub('?A0x', s)
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
p = 'rebuild/oracles/self_symbols.tsv'; L = open(p, encoding='utf-8').read().rstrip('\n').split('\n')
drop = [r for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE)]
kill = {(r['address'], r['symbol']) for r in drop}; bad = []
for r in drop:
    a, k = r['address'], r['kept']
    m = re.search(r'^// Leaf:\s*(\S+)', open('rebuild/src/compiled/' + ent[a]['Source'], encoding='utf-8', errors='replace').read(), re.M)
    leaf = m.group(1) if m else ''
    if not leaf.startswith('?') or not (N(k) == N(leaf) or N(k).startswith(N(leaf))): bad.append(f'{a}: kept {k[:80]} is not the Leaf {leaf[:80]}')
    if leaf and (N(r['symbol']) == N(leaf)): bad.append(f'{a}: dropped symbol is the Leaf')
    if not any(l.split('\t')[0] == a and l.split('\t')[1:2] == [k] for l in L): bad.append(f'{a}: no line spells kept')
    if not any(l.split('\t')[0] == a and l.split('\t')[1:2] == [r['symbol']] for l in L): bad.append(f'{a}: no line spells the dropped symbol (stale kit?)')
if bad: print(*bad[:20], sep='\n'); sys.exit(1)
K = [l for l in L if (l.split('\t')[0], (l.split('\t') + [''])[1]) not in kill]
open(p, 'w', encoding='utf-8').write('\n'.join(K) + '\n'); print('self_symbols stale lines dropped', len(L) - len(K), 'for', len({r['address'] for r in drop}), 'addresses')
PY
fi
if [ "$(grep -v '^address' $NR/LABELS.tsv | grep -c .)" -gt 0 ]; then LF=ghidra_out/labels_advisor_work_${KIT}_$DAY.tsv; [ -f $LF ] || printf 'address\tname\tevidence\n' > $LF; grep -v '^address' $NR/LABELS.tsv | grep . >> $LF; fi
# 3b. residual-binder census (lane env, tree with the kit applied): each symbol a TABLE_CHANGES.tsv replace / delete line takes off
#     an address must be spelt by no landed source or test outside FILES.tsv (text scan of its `Class::member` / bare name) and keep
#     no table line at that address; RESIDUAL_OK.tsv (symbol reason) records a hit proven to be another function
if grep -qP '^(replace|delete)\t' $NR/TABLE_CHANGES.tsv || [ -s $NR/RENAMED.tsv ]; then python3 - $NR/TABLE_CHANGES.tsv $NR/FILES.tsv $NR/RESIDUAL_OK.tsv $NR/RENAMED.tsv > $L/CENSUS.tsv <<'PY' || { cat $L/CENSUS.tsv; stop census; }
import sys, csv, re, subprocess, os
mine = {r['staged_path'] for r in csv.DictReader(open(sys.argv[2]), delimiter='\t', quoting=csv.QUOTE_NONE)}
ok = {l.split('\t')[0] for l in open(sys.argv[3]).read().splitlines()[1:]} if os.path.exists(sys.argv[3]) else set()
tab = [l.split('\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
bad = 0; print('old_symbol\ttarget\ttable_lines_left\tsources_outside_kit')
todo = [(r['symbol'].split(' -> ')[0], r['target'].lower()) for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE) if r['action'] in ('replace', 'delete')]
if os.path.exists(sys.argv[4]): todo += [(q[0], q[1].lower()) for q in (l.split('\t') for l in open(sys.argv[4]).read().splitlines()[1:] if l.strip())]
for old, tgt in todo:
    left = [q for q in tab if len(q) > 1 and q[0] == old and q[1].lower() == tgt]
    dm = subprocess.run(['llvm-undname', old], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    m = re.search(r'(\w+)::(~?\w+)\(', dm) or re.search(r'(\w+)::(\w+)$', dm)
    pat = r'\b%s::%s\b' % (m.group(1), m.group(2)) if m else re.escape(old)
    hits = subprocess.run(['grep', '-rlE', pat, 'rebuild/src/compiled', 'rebuild/tests'], capture_output=True, text=True).stdout.split()
    hits = [h for h in hits if h not in mine]
    flag = (left or hits) and old not in ok; bad += bool(flag)
    print(old, tgt, len(left), ';'.join(hits[:8]) or '-', 'RESIDUAL' if flag else 'ok', sep='\t')
print('# residual binders:', bad); sys.exit(1 if bad else 0)
PY
tail -1 $L/CENSUS.tsv; fi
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
# 4b. header equivalence (lane_merge/equiv_check.py, exact text): every landed row whose source or test names a replaced header, or a
#     header that includes it, preprocesses to the same text against HEAD's and the kit's include trees, except the kit's own rows
if [ -n "$hdrs" ]; then python3 - $L/eqrows.txt $hdrs <<'PY' || stop eq_rows
import sys, re, os, subprocess
out = sys.argv[1]; hs = [os.path.basename(h) for h in sys.argv[2:]]
names = set(hs)
for _ in range(3):   # headers that include a replaced header, transitively (3 levels)
    r = subprocess.run(['grep', '-rlE', '#include "(engine|libpk|stlport)?/?(%s)"' % '|'.join(re.escape(n) for n in names), 'rebuild/include'], capture_output=True, text=True).stdout.split()
    names |= {os.path.basename(x) for x in r}
pat = '#include "[^"]*(%s)"' % '|'.join(re.escape(n) for n in names)
files = set(subprocess.run(['grep', '-rlE', pat, 'rebuild/src/compiled', 'rebuild/tests'], capture_output=True, text=True).stdout.split())
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); rows = set()
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'rebuild/src/compiled/' + kv.get('Source', '-') in files or 'rebuild/tests/' + kv.get('TestSource', '-') in files: rows.add(kv['Address'].lower())
open(out, 'w').write('\n'.join(sorted(rows)) + '\n'); print('header includers to check', len(rows), 'via', len(names), 'headers')
PY
  S=$S timeout 5400 python3 $LT/lane_merge/equiv_check.py $L/oldinc/rebuild/include rebuild/include $L/EQUIV.tsv $L/eqrows.txt > $L/equiv.log 2>&1 || stop equiv_check
  bad=$(cut -f1 $L/EQUIV.tsv | sort -u | grep -vxF -f $L/rows.txt | tr '\n' ' '); echo "header equivalence: $(cat $L/eqrows.txt | grep -c .) includers, $(cut -f1 $L/EQUIV.tsv | sort -u | grep -c .) differ (kit rows only: ${bad:-yes})"
  [ -z "$bad" ] || stop "header change reaches landed rows outside the kit: $bad"; rm -rf $L/oldinc; fi
# 5. pk_all
# PK_DEBT (EXTRA_RULES 2026-11-24, extended to respells / header ports by the 2026-12-15 ruling): a gained NEQ copy listed for this address is
# excused only when tools/comdat_cmp.py finds it object-identical (selection, size, bytes, relocation symbols) to the HEAD emitter's copy
pkdebt() { [ -s $NR/PK_DEBT.tsv ] || return 0; : > $L/pk/gained_$1.kept; while IFS=$'\t' read t sym; do e=$(awk -F'\t' -v a=$1 -v s="$sym" '$1==a && $2==s{print $3}' $NR/PK_DEBT.tsv | head -1)
    if [ -n "$e" ] && python3 $NR/tools/comdat_cmp.py "$sym" $2 $L/debt/$e.obj > $L/COMDAT_CMP_${1}_$e.txt 2>&1; then echo "$1 pk debt (EXTRA_RULES 2026-11-24): $sym @ $t object-identical to landed $e's copy" | tee -a $L/PK_DEBT_used.txt
    else printf '%s\t%s\n' "$t" "$sym" >> $L/pk/gained_$1.kept; fi; done < $L/pk/gained_$1.tsv; mv $L/pk/gained_$1.kept $L/pk/gained_$1.tsv; }
neq=0; debt=0; eq=0; na=0; mkdir -p $L/pk; for a in $rows $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $o ] || stop "no object $a"
  leaf=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/SELF_SYMBOLS.tsv $NR/OWNERS.tsv | head -1); python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv > $L/pk/pk_$a.tsv 2>&1
  pl=$(grep -m1 '^# leaf ' $L/pk/pk_$a.tsv | awk '{print $3}'); [ "$(echo "$pl" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/g')" = "$(echo "$leaf" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/g')" ] || stop "pk leaf line $a: $pl"   # anonymous-namespace hashes follow the compile directory
  if [[ " $owners " == *" $a "* ]]; then   # an owner: only NEQ copies its HEAD object lacks count (NF532-4 gained); the rest is HEAD's debt
    # advisor kits: HEAD's object defines the row under its HEAD spelling; a respelt row (RENAMED.tsv old_symbol -> address, or
    # HEAD_LEAF.tsv address substr) gives pk_all that leaf, so HEAD's pick-any copies are listed as copies, not taken for the leaf
    hleaf=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/HEAD_LEAF.tsv 2>/dev/null | head -1); [ -n "$hleaf" ] || hleaf=$(awk -F'\t' -v a=$a '$2""==a""{print $1}' $NR/RENAMED.tsv 2>/dev/null | head -1 | sed -E 's/\?A0x[0-9a-f]{8}.*$/?A0x/'); [ -n "$hleaf" ] || hleaf=$leaf
    python3 -I -B $LT/pk_all/pk_all.py $L/own_head/$a.obj $a "--leaf=$hleaf" --tsv > $L/pk/pkhead_$a.tsv 2>&1
    # kits g57+: a HEAD copy whose symbol this kit respells (TABLE_CHANGES `replace old -> new`) is compared under its new spelling: the same
    # copy at the same target, renamed by the kit, is HEAD's debt, not a gained NEQ
    rmap() { python3 -c "import sys,csv
m={r['symbol'].split(' -> ')[0]:r['symbol'].split(' -> ')[1] for r in csv.DictReader(open('$NR/TABLE_CHANGES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['action']=='replace'}
for l in sys.stdin:
    q=l.rstrip('\n').split('\t'); q[-1]=m.get(q[-1],q[-1]); print('\t'.join(q))"; }
    comm -23 <(awk -F'\t' '$1=="NEQ"{print $3"\t"$NF}' $L/pk/pk_$a.tsv | sort -u) <(awk -F'\t' '$1=="NEQ"{print $3"\t"$NF}' $L/pk/pkhead_$a.tsv | rmap | sort -u) > $L/pk/gained_$a.tsv
    pkdebt $a $o; g=$(grep -c . $L/pk/gained_$a.tsv)
    debt=$((debt + $(grep -c '^NEQ' $L/pk/pk_$a.tsv) - g)); neq=$((neq + g))
  else awk -F'\t' '$1=="NEQ"{print $3"\t"$NF}' $L/pk/pk_$a.tsv | sort -u > $L/pk/gained_$a.tsv; pkdebt $a $o; neq=$((neq + $(grep -c . $L/pk/gained_$a.tsv))); fi; eq=$((eq + $(grep -c '^EQ' $L/pk/pk_$a.tsv))); na=$((na + $(grep -c '^NOADDR' $L/pk/pk_$a.tsv))); done
pkd=$(cat $L/PK_DEBT_used.txt 2>/dev/null | grep -c .); echo "pk_all EQ $eq NOADDR $na NEQ $neq (gained; owners' NEQ copies their HEAD objects also have: $debt; PK_DEBT copies object-identical to the landed emitter's: $pkd)"; [ $neq -eq 0 ] || stop "pk NEQ $neq"
# 6. vtgate2
: > $L/VT.txt; for a in $rows $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue   # grep -c, not -q: -q closes the pipe early and pipefail reads that as a failure
  timeout 600 python3 $LC/vtgate2.py $o > $L/vt_$a.txt 2>&1; v=$(tail -1 $L/vt_$a.txt); echo "$a $v" >> $L/VT.txt
  if [ "$v" != "GATE2 OK" ] && [[ " $owners " == *" $a "* ]]; then   # an owner: the verdict must be its HEAD object's, line for line
    timeout 600 python3 $LC/vtgate2.py $L/own_head/$a.obj > $L/vthead_$a.txt 2>&1
    if diff <(grep -vE '^\s*[0-9]+ OK ' $L/vt_$a.txt | sed 's/^[0-9a-f]*\.obj //') <(grep -vE '^\s*[0-9]+ OK ' $L/vthead_$a.txt | sed 's/^[0-9a-f]*\.obj //') > /dev/null; then
    echo "$a (owner) same verdict as its HEAD object" >> $L/VT_owner_same.txt; v="GATE2 OK"; sed -i "\$s/.*/$a GATE2 OK (owner: HEAD verdict unchanged)/" $L/VT.txt
    else grep -qP "^$a\t" $NR/VT_ACCEPT.tsv 2>/dev/null || stop "vtgate2 owner $a differs from its HEAD verdict"; fi; fi   # (advisor kits) a differing owner verdict may still be the one VT_ACCEPT records
  if [ "$v" != "GATE2 OK" ]; then grep -qP "^$a\t" $NR/VT_ACCEPT.tsv 2>/dev/null || stop "vtgate2 $a: $v"
    diff <(grep -vE '^\s*[0-9]+ OK ' $L/vt_$a.txt | sed 's/^[0-9a-f]*\.obj //') <(grep -vE '^\s*[0-9]+ OK ' $NR/logs/vt_$a.expected | sed 's/^[0-9a-f]*\.obj //') > /dev/null || stop "vtgate2 $a differs from the recorded verdict"; fi; done
echo "vtgate2: $(grep -c . $L/VT.txt) objects with a vftable, $(grep -c 'GATE2 OK' $L/VT.txt) OK, $(grep -vc 'GATE2 OK' $L/VT.txt) as recorded in VT_ACCEPT.tsv"
# onetu ADDR... : the objects of these rows, one per translation unit. An Option S thin row (OPTION_S.tsv: thin parent) compiles its parent's whole
# unit, so of a parent and its thin rows only one object enters a link (the parent's own when it is in the list, else the first thin row's;
# GOTCHAS 2026-11-24 Option S line: two objects of one unit show duplicate strong definitions that are not real)
onetu() { python3 - "$NR/OPTION_S.tsv" "$L" "$@" <<'PY'
import sys, os
p, L, rows = sys.argv[1], sys.argv[2], sys.argv[3:]
par = dict(l.split('\t')[:2] for l in open(p).read().splitlines()[1:] if l.strip()) if os.path.exists(p) else {}
seen = set(); out = []
for a in sorted(rows, key=lambda a: (a not in set(par.values()), rows.index(a))):
    k = par.get(a, a)
    if k in seen: continue
    seen.add(k); out.append(f"{L}/lv/{a[:2]}/{a[2:4]}/{a}/{a}.obj")
print(' '.join(out))
PY
}
sy() { grep -oP 'LNK2005: .*\(\K[^()\s]+(?=\) already defined)' $1 | sort -u; }
# 7. real link against the landed definers
if [ -n "$rows" ]; then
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
dobjs=$(ls $L/def/*.obj 2>/dev/null | tr '\n' ' '); robjs=$(onetu $rows)
# Option S thin rows (OPTION_S.tsv: thin parent): the thin row's object is its parent's translation unit, so in the row link it stands in for
# the parent's definer object (one object per TU in link sets, OPTION_S_REVIEW / GOTCHAS 2026-11-24); the definers-alone link keeps the parent
dwith=$dobjs; if [ -s $NR/OPTION_S.tsv ]; then for p in $(awk -F'\t' 'NR>1{print $2}' $NR/OPTION_S.tsv); do dwith=$(echo $dwith | tr ' ' '\n' | grep -v "/$p.obj$" | tr '\n' ' '); done; echo "option S: the row link drops the parent objects $(awk -F'\t' 'NR>1{print $2}' $NR/OPTION_S.tsv | tr '\n' ' ')"; fi
python3 -I $LT/c32x/work/lnk.py $L/lnk_with $robjs $dwith > $L/LINK_with.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $L/lnk_head $dobjs > $L/LINK_head.txt 2>&1
# (advisor kits r14+) the symbol sets come from the full link logs: lnk.py prints only its first 20 LNK2005 lines, so with more than 20 the
# stdout lists differ by truncation alone (r14 measured 18 v 18 identical symbols in the logs, 1 'new' one in the truncated stdout)
newd=$(comm -23 <(sy $L/lnk_with/link.log) <(sy $L/lnk_head/link.log) | tee $L/LINK_new.txt | grep -c .)
grep 'LNK2005' $L/lnk_with/link.log > $L/LINK_with_lnk2005.log || true; grep 'LNK2005' $L/lnk_head/link.log > $L/LINK_head_lnk2005.log || true   # (coordinator) LNK2005 lines only: the full logs pass 400k (fin refuses them)
echo "link: $(echo $robjs | wc -w) row objects + $(echo $dobjs | wc -w) definers: $(head -1 $L/LINK_with.txt); definers alone: $(head -1 $L/LINK_head.txt); LNK2005 symbols $(sy $L/lnk_with/link.log | grep -c .) v $(sy $L/lnk_head/link.log | grep -c .), new $newd"
[ "$newd" = 0 ] || { cat $L/LINK_new.txt; stop "new LNK2005"; }
rm -rf $L/lnk_with $L/lnk_head $L/def/*.obj
else echo "link: no new row objects (in-place kit; the owner link 7b covers the changed rows)"; fi
# 7c. (advisor t04+) RENAME.tsv (old_symbol new_symbol): each owner recompiled with cc.py from its new text equals its HEAD object (0b) under
#     the map, applied simultaneously to whole symbol names: same symbol table, section bytes and relocations (tools/objeq_rename.py;
#     RULINGS A4.3 / GOTCHAS R11). A respell that changes any byte or any relocation other than the mapped names stops here.
#     (naming kits n01+) RENAME.tsv column 3, when set, is the owner address a line applies to (objeq_rename requires every map line used).
if [ -s $NR/RENAME.tsv ] && [ -n "$owners" ]; then mkdir -p $L/own_new; plan $L/owners.txt > $L/own_new/plan.tsv
  while IFS=$'\t' read a src fl; do grep -qP "^$a\t" $NR/LEAFEQ.tsv 2>/dev/null && continue   # (n03+) a LEAFEQ.tsv owner is proven by 7d instead
    python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/own_new/$a.obj $fl > $L/own_new/$a.log 2>&1 || stop "new owner $a does not compile"
    awk -F'\t' -v a=$a 'NR==1 || $3=="" || $3==a' $NR/RENAME.tsv > $L/own_new/RENAME_$a.tsv; python3 $NR/tools/objeq_rename.py $L/own_head/$a.obj $L/own_new/$a.obj $L/own_new/RENAME_$a.tsv > $L/OBJEQ_$a.txt 2>&1 || { cat $L/OBJEQ_$a.txt; stop "objeq_rename $a"; }
    echo "rename equality $a: $(tail -1 $L/OBJEQ_$a.txt)"; done < $L/own_new/plan.tsv; rm -rf $L/own_new; fi
# 7d. (naming kits n02+) LEAFEQ.tsv (address head_leaf new_leaf [map_old map_new]): for a port whose class model changes (so 7c's whole-object
#     equality does not apply), the graded function's own COMDAT recompiled from the new text equals HEAD's: size, characteristics, raw bytes and
#     relocations under the map (the leaf pair plus the optional callee pair), tools/leafeq.py. The rest of the object is covered by 4-7b.
if [ -s $NR/LEAFEQ.tsv ] && [ -n "$owners" ]; then mkdir -p $L/own_leq; plan $L/owners.txt > $L/own_leq/plan.tsv
  while IFS=$'\t' read a src fl; do grep -qP "^$a\t" $NR/LEAFEQ.tsv || continue
    python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/own_leq/$a.obj $fl > $L/own_leq/$a.log 2>&1 || stop "new owner $a does not compile (7d)"
    awk -F'\t' -v a=$a 'BEGIN{print "old\tnew"} $1==a && NF>4{print $4"\t"$5}' $NR/LEAFEQ.tsv > $L/own_leq/map_$a.tsv
    hl=$(awk -F'\t' -v a=$a '$1==a{print $2}' $NR/LEAFEQ.tsv | head -1); nl=$(awk -F'\t' -v a=$a '$1==a{print $3}' $NR/LEAFEQ.tsv | head -1)
    python3 $NR/tools/leafeq.py $L/own_head/$a.obj $L/own_leq/$a.obj "$hl" "$nl" $L/own_leq/map_$a.tsv > $L/LEAFEQ_$a.txt 2>&1 || { cat $L/LEAFEQ_$a.txt; stop "leafeq $a"; }
    echo "leaf equality $a: $(tail -1 $L/LEAFEQ_$a.txt)"; done < $L/own_leq/plan.tsv; rm -rf $L/own_leq; fi
# 7b. the owner ports against the landed definers of what their new objects define, v HEAD's owner objects with the same definers
if [ -n "$owners" ]; then mkdir -p $L/odef; plan $NR/OWNER_DEFINERS.txt > $L/odef/plan.tsv
  while IFS=$'\t' read a src fl; do python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/odef/$a.obj $fl > $L/odef/$a.log 2>&1 || stop "owner definer $a does not compile"; done < $L/odef/plan.tsv
  odobjs=$(ls $L/odef/*.obj 2>/dev/null | tr '\n' ' '); nobjs=""; hobjs=""; for a in $owners; do hobjs="$hobjs $L/own_head/$a.obj"; done; nobjs=$(onetu $owners)
  python3 -I $LT/c32x/work/lnk.py $L/lnk_on $nobjs $odobjs > $L/LINK_owners_new.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $L/lnk_oh $hobjs $odobjs > $L/LINK_owners_head.txt 2>&1
  onew=$(comm -23 <(sy $L/lnk_on/link.log) <(sy $L/lnk_oh/link.log) | tee $L/LINK_owners_gained.txt | grep -c .)   # (advisor kits r14+) full logs, as step 7
  grep 'LNK2005' $L/lnk_on/link.log > $L/LINK_owners_new_lnk2005.log || true; grep 'LNK2005' $L/lnk_oh/link.log > $L/LINK_owners_head_lnk2005.log || true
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
# 8b. (advisor kits, from g45) T3_ADD.tsv: lines appended to rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv (an identical line already there is skipped)
if [ -s $NR/T3_ADD.tsv ]; then python3 - $NR/T3_ADD.tsv <<'PY' || stop t3_add
import sys
p = 'rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'; t = open(p, encoding='utf-8', newline='').read(); have = set(t.split('\n'))
add = [l for l in open(sys.argv[1], encoding='utf-8').read().split('\n') if l.strip() and l not in have]
open(p, 'w', encoding='utf-8', newline='').write((t if t.endswith('\n') else t + '\n') + ''.join(l + '\n' for l in add)); print('T3_PORT_QUEUE lines added', len(add))
PY
fi
# 9. booking
python3 $C32/c32book.py book $NR $BATCH | tee $L/book.log || stop book
if [ -s $NR/BOOK_EXTRA.txt ]; then python3 - $NR/BOOK_EXTRA.txt <<'PY' || stop book_extra
import sys
p = 'rebuild/candidates/manual/UNMATCHED_NOW.tsv'; L = open(p, encoding='utf-8', newline='').read().split('\n'); rs = set(open(sys.argv[1]).read().split())
K = [l for l in L if l.split('\t')[0].lower() not in rs]; open(p, 'w', encoding='utf-8', newline='').write('\n'.join(K)); print('UNMATCHED_NOW orphans dropped', len(L) - len(K))
PY
fi
rm -rf $L/trk0 $L/trk1
echo "ADV_${KIT^^}_GATES_PASS"
