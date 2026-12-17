#!/bin/bash
# kit/land_check.sh [KIT] [OUT] : the shared landing gate of a naming / row kit (tools02 G1, PLAN3 section 6; RULINGS A4.0). It applies the kit
# to the tree it sits in, runs every gate and books the rows; nothing is committed. It is the n12 fork (pending/2026-12-15_advisor_work/n12,
# itself r10 + t04 7c + n02 7d + n12 3a) with r14 / r20's link reading folded in and the tools02 additions marked "(tools02)".
#   KIT: the kit folder (it holds FILES.tsv). A kit carries the two-line land_check.sh (kit/land_check.stub.sh) that passes its own folder.
#        Without a KIT argument the kit is the folder this script sits in: a kit may carry a byte-identical copy of this file (and the
#        helpers in its tools/), which is how a kit gates before tools02 is applied; land_followon accepts that copy (cmp against this file).
#   OUT: the run folder (default $S/land_adv_<kit>; it is removed first). land_followon passes its own.
# Steps (each prints `[step <id>] <utc time> +<seconds>`; $OUT/STEPS.tsv has the table and the log's second-last line the summary):
#   0. tracker baseline (naming_status --dump-rec) of the tree as it is
#   0e (tools02) header-policy snapshot: the shared-header warnings (verify_and_land.shared_header_redefinitions + GENERIC_STRUCT) of the
#      HEAD text of every staged row source / test; a new row listed in HDR_AS_HEAD.txt stops the run
#   1. staged files (FILES.tsv, sha1 checked; read from <kit>/stage/<path>); the row sources and tests carry no __asm / naked / _emit,
#      and a staged shared header spells asm only as an ASM_RULES helper (kit/asm_policy.py, N1_TOOLS4)
#      (N4_TOOLS2) and the include graph: no landed includer outside the kit of a deleted / renamed / replaced source, exact-case
#      `src/compiled` includes (kit/include_gate.py)
#   1e (tools02) header-policy stop: a staged row source with a warning class its HEAD text lacks stops the run, HDR_AS_HEAD or not (a test: note)
#      (the n13 hole); a new local class with no shared header, or a member added to a headered local model, is a note (HDR_GATE.txt)
#   2. new rows: tools/apply_new_rows.py NEW_ROWS.tsv (catalog CRLF, CompilerFlags, manifest line for new starts, oracle), BOUNDS.tsv
#      (c32book bounds), MANIFEST_RELABEL.tsv (relabel_tab), GAPS.tsv (manifest-gaps.tsv), c32book flags / manifest checks
#   3. tables: TABLE_CHANGES.tsv adds (a pair the tree already has is skipped and counted, so kits land in any order), SELF_SYMBOLS.tsv
#      (an address already listed is skipped), DESCRIPTIVE.tsv (add; an address with a line already must carry the same symbol),
#      LABELS.tsv -> ghidra_out/labels_advisor_work_<kit>_<day>.tsv
#   3a SELF_SYMBOLS_DROP.tsv (n12); 3c (tools02i) self_multi_check: one name, one address on self_symbols and descriptive_names; 3b residual-binder census
#   4. regrade: recheck.py --with-includers ROWS.txt, LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1 (HDR_AS_HEAD.txt rows with
#      plain headers): every row MATCH / RELOCATION_MATCH with test PASS, no swept flag or pragma; 4b header equivalence
#   5. pk_all --leaf on every row object: 0 NEQ, and each file's `# leaf` line names the row's own leaf
#   6. vtgate2 on every row object that defines a ??_7: GATE2 OK, or (VT_ACCEPT.tsv rows) exactly the recorded verdict lines
#   6b (tools02) strong-definition pre-check: a row object that defines another landed row's self, with one side strong, stops (LNK2005);
#      (tools02d, S2_CST-2) and each new self of the kit against the landed binders that define it: strong stops, two pick-any copies
#      must be comdat_cmp IDENTICAL or a T3 `pick-any debt (copy)` with the home first in link order (census cache: $S/census/cache)
#   7. real VC7.1 link (c32x/work/lnk.py): the row objects with the landed definers of every symbol they define (DEFINERS.txt, compiled
#      here with their catalog flags) against the same definers alone: no LNK2005 symbol the definers' own link lacks, read from the FULL
#      link.log of each side (r14: lnk.py's stdout stops at 20 lines); only the LNK2005 lines are kept (r20: the full logs pass 400 KB)
#   7c rename equality (RENAME.tsv; column 3 = the owner a line applies to). (tools02) The kit's `$L...` lines are dropped and the
#      compiler-local label map is regenerated here from the two objects (kit/lmap.py), so a header landed after the kit was built
#      cannot leave stale label numbers (n10)
#   7d LEAFEQ.tsv (the graded COMDAT's equality under the map; (tools02) plus the regenerated `$L` map); 7b owner link (full logs)
#   8. tracker after v baseline == EXPECTED_MOVES.tsv (status moves), no address gains a spelling unless EXPECTED_MOVES lists it; 8b T3_ADD
#   9. booking: c32book.py book, plus BOOK_EXTRA.txt
#  10. (tools02) size guard: any file of OUT that land_followon copies into the batch (*.log, *.txt, pk/*.tsv) over 400 KB stops the run
# Kit file formats are the n12 fork's (its header comment, kept below). Env: S (scratch lane root), BATCH (default <day>_landing_adv_<kit>).
# Run from a clean checkout.
# --- the n12 fork's notes ---
# Naming kits n01+ (2026-12-15): this script is r10's plus t04's step 7c (rename equality), RENAME.tsv column 3 = owner address;
# n02+ add step 7d (LEAFEQ.tsv: the graded COMDAT's equality for ports whose class model changes); n12+ add step 3a (SELF_SYMBOLS_DROP.tsv).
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
set -u -o pipefail
: "${S:?set S}"; ME=$(cd "$(dirname "$0")" && pwd)/$(basename "$0")
if [ $# -ge 1 ] && [ -f "$1/FILES.tsv" ]; then N=$(cd "$1" && pwd); shift; else N=$(dirname "$ME"); fi   # (tools02) the kit folder
[ -f "$N/FILES.tsv" ] || { echo "CHAIN_STOP no FILES.tsv in $N (pass the kit folder)"; exit 1; }
cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}; KIT=$(basename $N)
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R FABLE_REPO=$R PYTHONDONTWRITEBYTECODE=1
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; C32=$LC/c32; L=${1:-$S/land_adv_$KIT}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
DAY=${DAY:-$(date -u +%F)}; BATCH=${BATCH:-${DAY}_landing_adv_$KIT}
# (tools02) the helpers: the shared ones beside this script once tools02 is applied, else the kit's own tools/ (a pre-tools02 kit-local copy)
if [ -f $LC/kit/leafeq.py ]; then KT=$LC/kit; OBJEQ=$LC/objeq_rename.py; else KT=$NR/tools; OBJEQ=$NR/tools/objeq_rename.py; fi
for t in apply_new_rows.py catalog_reindent.py comdat_cmp.py leafeq.py lmap.py hdr_gate.py strongdef_check.py lnk_gained.py; do [ -f $KT/$t ] || { echo "CHAIN_STOP helper $KT/$t missing"; exit 1; }; done
[ -f $OBJEQ ] || { echo "CHAIN_STOP $OBJEQ missing"; exit 1; }
# (tools02) per-step timestamps: `[step ID] time +seconds since the start`, STEPS.tsv (step, utc, seconds since start, seconds of the step before)
T0=$(date +%s); TP=$T0; printf 'step\tutc\tsince_start\tprevious_step_s\n' > $L/STEPS.tsv
step() { local t=$(date +%s); printf '%s\t%s\t%s\t%s\n' "$1" "$(date -u +%T)" $((t - T0)) $((t - TP)) >> $L/STEPS.tsv; echo "[step $1] $(date -u +%T) +$((t - T0))s"; TP=$t; }
stop() { step "stop"; echo "CHAIN_STOP $*"; exit 1; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
step 0
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
step 0b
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
step 0e
# 0e. (tools02) header-policy snapshot of the HEAD text of every staged row source / test (kit/hdr_gate.py); a new row in HDR_AS_HEAD.txt stops
python3 $KT/hdr_gate.py snap $NR $L/hdr_snap.json || stop "header policy (new row in HDR_AS_HEAD.txt)"
step 1
# 1. files
asmp=""
while IFS=$'\t' read -r p sha n loc kind old; do
  [ "$p" = staged_path ] && continue
  if [ "${kind:-}" = delete ]; then [ -f "$p" ] || stop "deleted path missing: $p"; [ "$(sha1sum $p | cut -c1-40)" = "$old" ] || stop "deleted path is not the HEAD text the kit was built on: $p"; rm "$p"; continue; fi   # (advisor kits) a renamed file's old path
  if [ "${kind:-}" = replace ]; then [ -f "$p" ] || stop "replaced path missing: $p"; [ "$(sha1sum $p | cut -c1-40)" = "$old" ] || stop "replaced path is not the HEAD text the kit was built on: $p"
  else [ -e "$p" ] && stop "staged path exists already: $p"; fi
  src="$NR/stage/$p"; [ -f "$src" ] || src="$loc"   # (tools02) the kit's own stage/ copy; column 4 names the folder the kit was built in
  mkdir -p "$(dirname $p)"; cp "$src" "$p" || stop "copy $p"; [ "$(sha1sum $p | cut -c1-40)" = "$sha" ] || stop "sha1 $p"
  asmp="$asmp $p"
done < $NR/FILES.tsv
# (N1_TOOLS4) __asm / naked / _emit: kit/asm_policy.py keeps step 1's grep for row sources, tests and every file outside rebuild/include
# (ASM_RULES rule 5); a shared header passes when its asm code is an ASM_RULES helper (Retail-asm-helper + purity's evidence rule, the
# asm only in the branch FABLE_PORTABLE switches off, a FABLE_PORTABLE twin, a rebuild/tests/portable dual-path test) or the mention is a
# comment. Run after the loop, so a header and its new portable test staged by one kit are both in the tree.
[ -z "$asmp" ] || python3 -I $LC/kit/asm_policy.py --root . $asmp || stop "banned text (asm_policy.py; ASM_RULES)"
# (N4_TOOLS2) the include graph (kit/include_gate.py; FINDINGS 2026-12-16 N1_E1C, EXTRA_RULES "A row made thin carries its includers"):
# a landed source or test that #includes a file the kit deletes, renames or replaces under rebuild/src or rebuild/tests (matched
# case-insensitively, transitively) stops unless it is a kit row / owner (step 4 regrades it) or, with no row, the kit stages it; every
# staged, owner and kit-row `#include "...src/compiled/..."` names its target in exact case; an add may not collide by case with a kept file.
python3 -I $LC/kit/include_gate.py --root . $NR > $L/INCLUDE_GATE.txt 2>&1 || { grep -vP '\tcarried$' $L/INCLUDE_GATE.txt | head -40; stop "include graph (include_gate.py; $L/INCLUDE_GATE.txt)"; }
grep '^include_gate:' $L/INCLUDE_GATE.txt
step 1e
# 1e. (tools02) header-policy stop: a staged row source (tests: a note) whose text gains a shared-header warning its HEAD text lacks (HDR_AS_HEAD or not)
python3 $KT/hdr_gate.py check $NR $L/hdr_snap.json || stop "header policy: a row gains a SHARED_HEADER_AVAILABLE / GENERIC_STRUCT warning it lacks at HEAD"
step 1b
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
if [ -s $NR/CATALOG_REINDENT.txt ]; then python3 $KT/catalog_reindent.py $NR/CATALOG_REINDENT.txt || stop catalog_reindent; fi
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
step 2
# 2. new rows
python3 $KT/apply_new_rows.py $NR/NEW_ROWS.tsv | tee $L/new_rows.log || stop new_rows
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
step 3
# 3. tables
python3 - $NR/TABLE_CHANGES.tsv $L/table_changes.tsv <<'PY' || stop table_filter
import sys, re
NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)   # (tools02f) an ?A0x hash follows the build path: a pair is present up to it
have = set((NA(l.split('\t')[0]), l.split('\t')[1]) for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:] if l.count('\t'))
L = open(sys.argv[1]).read().splitlines(); keep = [L[0]]; skip = 0
for l in L[1:]:
    q = l.split('\t')
    if q and q[0] == 'add' and (NA(q[1]), q[2].lower()) in have: skip += 1; continue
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
# 3c. (tools02i) one name, one address: no self_symbols symbol gains an address over HEAD (the HEAD conflicts are the baseline; the
#     kit's SELF_MULTI_OK.tsv `symbol address reason` excuses a pair), and a respelt self leaves no descriptive_names line on its old spelling
git show HEAD:rebuild/oracles/self_symbols.tsv > $L/self_symbols_head.tsv || stop "self_symbols at HEAD"
python3 $LC/kit/self_multi_check.py $L/self_symbols_head.tsv rebuild/oracles/self_symbols.tsv rebuild/oracles/descriptive_names.tsv $NR/SELF_MULTI_OK.tsv > $L/SELF_MULTI.txt 2>&1 || { head -20 $L/SELF_MULTI.txt; stop "self_multi_check: one name, one address (SELF_MULTI.txt)"; }; head -2 $L/SELF_MULTI.txt
if [ "$(grep -v '^address' $NR/LABELS.tsv | grep -c .)" -gt 0 ]; then LF=ghidra_out/labels_$(basename $(dirname $N) | sed -E "s/^[0-9-]+_//")_${KIT}_$DAY.tsv; [ -f $LF ] || printf 'address\tname\tevidence\n' > $LF; grep -v '^address' $NR/LABELS.tsv | grep . >> $LF; fi
# 3n. (N1_TOOLS3) NOHOME_BOOK.tsv (symbol shape source note): no-home copy bookings added to rebuild/oracles/nohome_copies.tsv, the one table step 5
#     and step 3d grade against. A shape is `addr:<8 hex>` (a retail address the copy must equal) or `emitter:<8 hex>` (a landed row whose
#     copy it must equal, comdat_cmp); a symbol already booked must carry the same shape.
if [ -s $NR/NOHOME_BOOK.tsv ]; then python3 - $NR/NOHOME_BOOK.tsv <<'PY' || stop "NOHOME_BOOK.tsv"
import sys, csv, re
p = 'rebuild/oracles/nohome_copies.tsv'; t = open(p, encoding='utf-8', newline='').read(); have = {}
for r in csv.DictReader(t.splitlines(), delimiter='\t', quoting=csv.QUOTE_NONE): have[r['symbol']] = r['shape']
add = []; same = 0
for r in csv.DictReader(open(sys.argv[1], encoding='utf-8'), delimiter='\t', quoting=csv.QUOTE_NONE):
    assert re.fullmatch(r'(addr|emitter):[0-9a-f]{8}', r['shape']), ('shape', r['symbol'], r['shape'])
    if r['symbol'] in have: assert have[r['symbol']] == r['shape'], ('booked with another shape', r['symbol']); same += 1; continue
    add.append('\t'.join([r['symbol'], r['shape'], r.get('source') or '-', r.get('note') or ''])); have[r['symbol']] = r['shape']
open(p, 'w', encoding='utf-8', newline='').write((t if t.endswith('\n') else t + '\n') + ''.join(l + '\n' for l in add)); print('no-home bookings added', len(add), '(already present', same, ')')
PY
fi
step dry4o
# (agent C lane, round 5) the kit's measured-oracle lines (gate steps 4w / 4p append them after measuring), appended here UNMEASURED so the
# dry run's tracker reads the state the gate writes: DATUM_WITNESSES.tsv, EINIT_ANCHORS.tsv, EINIT_THUNKS.tsv (header checked, add-only).
python3 - $NR <<'PY' || stop "dry oracle lines"
import os, sys
for kf, of in (('DATUM_WITNESSES.tsv', 'datum_witnesses.tsv'), ('EINIT_ANCHORS.tsv', 'einit_anchors.tsv'), ('EINIT_THUNKS.tsv', 'einit_thunks.tsv')):
    p = os.path.join(sys.argv[1], kf)
    if not os.path.exists(p): continue
    k = open(p, encoding='utf-8').read().rstrip('\n').split('\n'); o = 'rebuild/oracles/' + of
    t = open(o, encoding='utf-8').read().rstrip('\n').split('\n'); assert k[0] == t[0], ('header', kf)
    add = [l for l in k[1:] if l.strip() and l not in t]
    open(o, 'w', encoding='utf-8').write('\n'.join(t + add) + '\n'); print('dry oracle lines', kf, len(add))
PY
step dry8
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk1 --dump-rec $L/after.json >/dev/null 2>&1 || stop "tracker dump"
python3 - $L/base.json $L/after.json $DRYREC <<'PY' > $L/tracker_dry.txt
import json, sys
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2]))
st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
print('moves', len(mv))
for x, v in sorted(mv.items()): print('MOVE', x, v[0], '->', v[1], (a.get(x) or {}).get('n_spellings'), (a.get(x) or {}).get('self_leaf'), sep='\t')
g = [x for x in a if x in b and (a[x].get('n_spellings') or 0) > (b[x].get('n_spellings') or 0)]
print('gain_spelling', len(g), *g)
for x in sys.argv[3:]:
    print('REC', x, st(b.get(x)), (b.get(x) or {}).get('n_spellings'), '->', st(a.get(x)), (a.get(x) or {}).get('n_spellings'), (a.get(x) or {}).get('spellings','')[:200], sep='\t')
PY
cat $L/tracker_dry.txt
echo DRY_DONE
