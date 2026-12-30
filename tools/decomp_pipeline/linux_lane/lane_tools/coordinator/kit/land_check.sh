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
#   2b rows that step 4 would refuse with HEADER_POLICY or LEAF_MISMATCH stop here already, also in a pre-check (kit/hdr_gate.py listed)
#   3. tables: TABLE_CHANGES.tsv adds (a pair the tree already has is skipped and counted, so kits land in any order), SELF_SYMBOLS.tsv
#      (an address already listed is skipped), DESCRIPTIVE.tsv (add; an address with a line already must carry the same symbol),
#      LABELS.tsv -> ghidra_out/labels_advisor_work_<kit>_<day>.tsv
#   3a SELF_SYMBOLS_DROP.tsv (n12); 3c (tools02i) self_multi_check: one name, one address on self_symbols and descriptive_names; 3b residual-binder census
#   4. regrade: recheck.py --with-includers ROWS.txt, LANDVERIFY_STRICT_HEADERS=1 + LANDVERIFY_STRICT_LEAF=1 (HDR_AS_HEAD.txt rows with
#      plain headers): every row MATCH / RELOCATION_MATCH with test PASS, no swept flag or pragma; 4b header equivalence
#   4c. (2026-12-22) call targets of each row's own function against retail and the homes of the names and the value of each __real@ constant (kit/calltargets.py); CALLTARGET_OK.tsv
#   4d. (2026-12-23) texts, constants, exception records and tables behind a row's relocated fields against retail (kit/rowdata.py)
#   5. pk_all --leaf on every row object: 0 NEQ, and each file's `# leaf` line names the row's own leaf
#   6. vtgate2 on every row object that defines a ??_7: GATE2 OK, or (VT_ACCEPT.tsv rows) exactly the recorded verdict lines; an owner: HEAD's
#      verdict, or one that only got better (coordinator/vtbetter.py; a table the object no longer emits needs a line in VT_GONE.tsv)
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
#   8. tracker after v baseline == EXPECTED_MOVES.tsv (status moves), no address gains a spelling unless EXPECTED_MOVES lists it (from = to: a first spelling without a status move); 8b T3_ADD
#   9. booking: c32book.py book, plus BOOK_EXTRA.txt
#  10. (tools02) size guard: any file of OUT that land_followon copies into the batch (*.log, *.txt, pk/*.tsv) over 400 KB stops the run
# Kit file formats are the n12 fork's (its header comment, kept below). Env: S (scratch lane root), BATCH (default <day>_landing_adv_<kit>).
# Run from a clean checkout.
# LAND_PRE=1 (owner 2026-12-21, "once per kit"): the builder's pre-check. It runs steps 0 to 3, 3b and 8 (files, policy, tables, residual binders, tracker
#   against EXPECTED_MOVES), skips the compile and link steps 0b, 3d and 4 to 7b, and ends with KIT_<kit>_PRECHECK_PASS, never GATES_PASS. The full gate then
#   runs once, at landing (land_followon.sh), which accepts only GATES_PASS.
# LAND_BUILDER=1 (owner 2026-12-30, "Allow one full check"): account C's check before the hand-over, by this script itself. Everything as in the full gate up to
#   and with step 6b, the tracker (8) and the size guard (10); it leaves out the links 7 and 7b, the comparisons with HEAD's objects 7c and 7d, and the booking.
#   The last line is KIT_<kit>_BUILDER_PASS <fingerprint of the staged files>, never GATES_PASS: the full gate still runs, once, at landing.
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
[ "${LAND_PRE:-0}" != 1 ] || [ "${LAND_BUILDER:-0}" != 1 ] || { echo "CHAIN_STOP LAND_PRE=1 and LAND_BUILDER=1 are two runs"; exit 1; }
: "${S:?set S}"; ME=$(cd "$(dirname "$0")" && pwd)/$(basename "$0")
if [ $# -ge 1 ] && [ -f "$1/FILES.tsv" ]; then N=$(cd "$1" && pwd); shift; else N=$(dirname "$ME"); fi   # (tools02) the kit folder
[ -f "$N/FILES.tsv" ] || { echo "CHAIN_STOP no FILES.tsv in $N (pass the kit folder)"; exit 1; }
[ "$(tail -n +2 "$N/FILES.tsv" | grep -c .)" -gt 0 ] || [ -f "$N/TABLE_ONLY" ] || { echo "CHAIN_STOP empty FILES.tsv in $N: a kit whose staging failed (B report 2026-12-20); a table-only kit says so with a TABLE_ONLY file"; exit 1; }   # empty-kit guard
cd "$(git -C "$N" rev-parse --show-toplevel)"; R=$PWD; NR=${N#$R/}; KIT=$(basename $N)
source $S/wine/env.sh >/dev/null 2>&1; export FABLE_ROOT=$R W=$R FABLE_REPO=$R PYTHONDONTWRITEBYTECODE=1
LT=tools/decomp_pipeline/linux_lane/lane_tools; LC=$LT/coordinator; C32=$LC/c32; L=${1:-$S/land_adv_$KIT}; rm -rf $L; mkdir -p $L; export LANDVERIFY_WORK=$L/lv
DAY=${DAY:-$(date -u +%F)}; BATCH=${BATCH:-${DAY}_landing_adv_$KIT}
# (tools02) the helpers: the shared ones beside this script once tools02 is applied, else the kit's own tools/ (a pre-tools02 kit-local copy)
if [ -f $LC/kit/leafeq.py ]; then KT=$LC/kit; OBJEQ=$LC/objeq_rename.py; else KT=$NR/tools; OBJEQ=$NR/tools/objeq_rename.py; fi
for t in apply_new_rows.py catalog_reindent.py comdat_cmp.py leafeq.py size_stretch.py leafeq_eh.py leafeq_site.py number_symbol.py text_site.py funclet_row.py home_change.py lmap.py hdr_gate.py strongdef_check.py vland_par.py lnk_gained.py datum_witness.py einit_proc_anchor.py rowdata.py harmless_copy.py nohome_group.py anon_hash.py; do [ -f $KT/$t ] || { echo "CHAIN_STOP helper $KT/$t missing"; exit 1; }; done
[ -f $OBJEQ ] || { echo "CHAIN_STOP $OBJEQ missing"; exit 1; }
# (tools02) per-step timestamps: `[step ID] time +seconds since the start`, STEPS.tsv (step, utc, seconds since start, seconds of the step before)
T0=$(date +%s); TP=$T0; printf 'step\tutc\tsince_start\tprevious_step_s\n' > $L/STEPS.tsv
step() { local t=$(date +%s); printf '%s\t%s\t%s\t%s\n' "$1" "$(date -u +%T)" $((t - T0)) $((t - TP)) >> $L/STEPS.tsv; echo "[step $1] $(date -u +%T) +$((t - T0))s"; TP=$t; }
# headgrade ADDR SOURCE: HEAD's grade of a landed row for the two step-7d guards (R-B2-1, R1c). First the census's reading of HEAD's exact source
# (cache/<addr>.<sha1 of HEAD's file>.tsv, first line field 2), then reloc_audit.tsv at HEAD. (2026-12-22, B_LISTSWAP_1) That table was last
# regenerated 2026-12-09, so its line may describe an older source: 0x004E74F8 reads DIFFER(30v27) there and RELOCATION_MATCH today. Empty = stop.
headgrade() { local hs c g=; if git cat-file -e "HEAD:rebuild/src/compiled/$2" 2>/dev/null; then hs=$(git show "HEAD:rebuild/src/compiled/$2" | sha1sum | cut -c1-40); c=${CENSUS_CACHE:-$S/census/cache}/$1.$hs.tsv; [ -f "$c" ] && g=$(head -1 "$c" | cut -f2); fi
  [ -n "$g" ] || g=$(git show HEAD:rebuild/oracles/reloc_audit.tsv 2>/dev/null | awk -F'\t' -v a="$1" '$1""==a""{print $2}' | head -1); echo "$g"; }
stop() { step "stop"; echo "CHAIN_STOP $*"; exit 1; }
# (2026-12-22, owner: "try it") GATE_JOBS (default 3): the slow independent inputs of steps 0b, 3b, 4, 5, 6b, 7, 7b, 7c and 7d are made ahead in parallel; the
# verdict code reads the same files as before, in the same order, and makes any file that is missing itself, one by one. GATE_JOBS=1 turns it off.
export GATE_JOBS=${GATE_JOBS:-3}
# ccpre PLAN DIR: compiles the plan's rows (addr, source, flags) into DIR/<addr>.obj, GATE_JOBS at a time. A failed compile leaves no object: the
# serial loop behind it compiles the row again and stops with its own message.
ccone() { local a src fl; IFS=$'\t' read -r a src fl <<< "$1"; python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $2/$a.obj $fl > $2/$a.log 2>&1 || rm -f $2/$a.obj; }
ccpre() { [ $GATE_JOBS -gt 1 ] || return 0; export LT; export -f ccone; tr '\n' '\0' < $1 | xargs -0 -r -P $GATE_JOBS -I{} bash -c 'ccone "$1" "$2"' _ {} $2 || true; }
pgrep -x wineserver32 >/dev/null || { (setsid wineserver -p </dev/null >/dev/null 2>&1 &); sleep 1; (setsid wine cmd /c echo boot </dev/null >/dev/null 2>&1 &); sleep 6; }
[ -z "$(git status --porcelain -- rebuild/src rebuild/tests rebuild/include rebuild/oracles rebuild/manifest rebuild/build_candidates.ps1)" ] || stop "dirty tree under the landing paths"
step 0
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk0 --dump-rec $L/base.json >/dev/null 2>&1 || stop baseline
step 0b
# 0b. HEAD objects of the owners (7b's baseline)
owners=$(awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv 2>/dev/null | tr '\n' ' ')
# (NE2_STREAMER_1, 2026-12-22) an owner without a leaf stops here, also in a pre-check: step 5 would refuse it after three minutes
noleaf=$(awk -F'\t' 'FILENAME ~ /SELF_SYMBOLS/{if($2!="")s[$1""]=1; next} FNR>1 && $1!="" && $2=="" && !($1"" in s){printf "%s ",$1}' $(ls $NR/SELF_SYMBOLS.tsv $NR/OWNERS.tsv 2>/dev/null) /dev/null)
[ -z "$noleaf" ] || stop "OWNERS.tsv: no leaf for $noleaf"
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
if [ -n "$owners" ] && [ "${LAND_PRE:-0}" != 1 ]; then mkdir -p $L/own_head; echo $owners > $L/owners.txt; plan $L/owners.txt > $L/own_head/plan.tsv
  ccpre $L/own_head/plan.tsv $L/own_head; while IFS=$'\t' read a src fl; do [ -f $L/own_head/$a.obj ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/own_head/$a.obj $fl > $L/own_head/$a.log 2>&1 || stop "HEAD owner $a does not compile"; done < $L/own_head/plan.tsv; fi
# 0c. header equivalence baseline: HEAD's include tree, when the kit replaces a shared header (step 4b compares includers against it)
hdrs=$(awk -F'\t' '$5=="replace" && $1 ~ /^rebuild\/include\//{print $1}' $NR/FILES.tsv | tr '\n' ' ')
if [ -n "$hdrs" ]; then mkdir -p $L/oldinc; git archive HEAD rebuild/include | tar -x -C $L/oldinc || stop "include snapshot"; fi
# 0d. (advisor kits) PK_DEBT.tsv (address symbol emitter): EXTRA_RULES 2026-11-24 debt. The landed emitter's HEAD object is compiled here; step 5
#     excuses a gained NEQ copy of <symbol> in <address>'s object only when tools/comdat_cmp.py finds it object-identical to that emitter's
#     copy (selection, size, bytes, relocation symbols). Every other gained NEQ still stops the run.
if [ -s $NR/PK_DEBT.tsv ]; then mkdir -p $L/debt; awk -F'\t' 'NR>1 && $3!=""{print $3}' $NR/PK_DEBT.tsv | sort -u > $L/debt/emitters.txt; plan $L/debt/emitters.txt > $L/debt/plan.tsv
  ccpre $L/debt/plan.tsv $L/debt; while IFS=$'\t' read a src fl; do [ -f $L/debt/$a.obj ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/debt/$a.obj $fl > $L/debt/$a.log 2>&1 || stop "debt emitter $a does not compile"; done < $L/debt/plan.tsv; fi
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
# (PLAN5 audit pass, 2026-12-17) kit/placeholder_gate.py: a staged file may not add a placeholder identifier (Unproven*, CClass_<addr>,
# sub_<addr>, field_<n>, ...) that the HEAD text of the files the kit replaces or deletes lacks; PLACEHOLDER_OK.tsv lists a justified one.
python3 -I $LC/kit/placeholder_gate.py $NR > $L/PLACEHOLDER_GATE.txt 2>&1 || { head -40 $L/PLACEHOLDER_GATE.txt; stop "new placeholder identifier (placeholder_gate.py; $L/PLACEHOLDER_GATE.txt)"; }
tail -1 $L/PLACEHOLDER_GATE.txt
step 1e
# 1e. (tools02) header-policy stop: a staged row source (tests: a note) whose text gains a shared-header warning its HEAD text lacks (HDR_AS_HEAD or not)
python3 $KT/hdr_gate.py check $NR $L/hdr_snap.json || stop "header policy: a row gains a SHARED_HEADER_AVAILABLE / GENERIC_STRUCT warning it lacks at HEAD"
step 1b
# 1b. catalog edits of landed rows (flags the census found, funclet names): the HEAD value must be the one the kit was built on
#     (2026-12-22) kit/catalog_edits.py: NEW `-` removes a Grade toolchain_library line, LIBSIG_RETIRE.tsv (address symbol reason) takes the row's record out of library_signatures.tsv
python3 $LC/kit/catalog_edits.py $NR || stop catalog_edits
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
step 2b
# 2b. (GEN_OPEN_1, 2026-12-23) the header policy of step 4's strict regrade, without a compile, so that a pre-check sees it too: a kit row or a
#     landed row that includes one keeps a local model of a class with a shared header and HDR_AS_HEAD.txt does not list it, or an
#     owner's // Leaf: line is not its whole symbol (kit/hdr_gate.py listed)
python3 $KT/hdr_gate.py listed $NR $L/rows.txt || stop "step 4 would refuse a row (HEADER_POLICY / LEAF_MISMATCH)"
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
# (B_PRIMHANDLE_4, 2026-12-23) names bound to more than one address: the count c32/fin.sh compares at booking, read here before the compiles, also in a pre-check
git show HEAD:rebuild/oracles/reloc_bindings.tsv > $L/multi_head_rb.tsv; mh=$(python3 $LC/bindings_multi_check.py $L/multi_head_rb.tsv > $L/multi_head.txt; head -1 $L/multi_head.txt); mn=$(python3 $LC/bindings_multi_check.py rebuild/oracles/reloc_bindings.tsv > $L/multi_new.txt; head -1 $L/multi_new.txt)
echo "names with several addresses: $mn (HEAD $mh)"; [ -n "$mh" ] && [ -n "$mn" ] && [ "$mn" -le "$mh" ] || stop "booking would refuse the kit: names with several addresses $mh -> $mn (a per-file name such as _\$E1 belongs into self_symbols.tsv only)"
if [ "${LAND_PRE:-0}" != 1 ]; then   # 3d: compiles the units that name a removed symbol (not in a builder's pre-check)
step 3d
# 3d. (N1_TOOLS3) orphaned spellings (kit/orphan_check.py): every symbol whose last address the kit removes (an old self, a reloc_bindings
#     delete / replace) is censused over the landed rows whose translation units name it; an object outside the kit that still defines or
#     references it stops the run, unless it defines a copy booked in nohome_copies.tsv that grades against its shape. The stop is taken at
#     the end of step 5, with step 5's own reasons, so one run reports every reason (no step after 5 runs)
git show HEAD:rebuild/oracles/reloc_bindings.tsv > $L/reloc_bindings_head.tsv || stop "reloc_bindings at HEAD"
python3 $LC/kit/orphan_check.py $NR $L $L/self_symbols_head.tsv $L/reloc_bindings_head.tsv $(cat $L/rows.txt 2>/dev/null) $owners > $L/ORPHAN.txt 2>&1; orc=$?; cat $L/ORPHAN.txt
ostop=""; [ $orc = 0 ] || { grep -P '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $L/ORPHANS.tsv | head -40; ostop="orphaned spellings: $(grep -cP '\t(ORPHAN|COMPILE_FAIL|booked, shape DIFFERENT)$' $L/ORPHANS.tsv) landed objects outside the kit still define or reference a symbol whose address the kit removes ($L/ORPHANS.tsv); "; [ -s $L/ORPHANS.tsv ] || ostop="orphan check stopped without a verdict: $(tail -1 $L/ORPHAN.txt); "; echo "step 3d: ${ostop}the stop is taken after step 5"; }
rm -rf $L/orphan
fi   # LAND_PRE (3d)
step 3b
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
NA = lambda s: re.sub(r'\?A0x[0-9a-f]{8}', '?A0x', s)   # (tools02f) table spellings compared up to the ?A0x hash
def pattern(old):   # the pattern of one old symbol, and the text that every file it hits holds
    dm = subprocess.run(['llvm-undname', old], capture_output=True, text=True).stdout.strip().splitlines()[-1]
    m = re.search(r'(\w+)::(~?\w+)\(', dm) or re.search(r'(\w+)::(\w+)$', dm)
    return (r'\b%s::%s\b' % (m.group(1), m.group(2)), '%s::%s' % (m.group(1), m.group(2))) if m else (re.escape(old), old)
DIRS = ['rebuild/src/compiled', 'rebuild/tests']
def scan(pat, files=None):   # the text hits of one pattern, in the whole tree or in these files of it
    if files is None: return subprocess.run(['grep', '-rlE', pat] + DIRS, capture_output=True, text=True).stdout.split()
    out = []
    for i in range(0, len(files), 2000): out += subprocess.run(['grep', '-lE', pat, '--'] + files[i:i + 2000], capture_output=True, text=True).stdout.split()
    return out
from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(int(os.environ.get('GATE_JOBS', '3'))) as ex:
    olds = sorted({o for o, _ in todo}); pats = dict(zip(olds, ex.map(pattern, olds)))
    # (2026-12-30, account C's proposal) one search of the tree for all the texts, then each pattern over the files that hold its text: the same hits in the same order
    # (test_census_scan.py). When that one search reports an error, each pattern searches the whole tree as before
    one = subprocess.run(['grep', '-rlF', '-f', '-'] + DIRS, input='\n'.join(sorted({t for _, t in pats.values()})), capture_output=True, text=True) if olds else None
    if one is None or one.returncode not in (0, 1): found = dict(zip(olds, ex.map(lambda o: scan(pats[o][0]), olds)))
    else:
        body = [(f, open(f, 'rb').read()) for f in one.stdout.split()]
        found = dict(zip(olds, ex.map(lambda o: scan(pats[o][0], [f for f, b in body if pats[o][1].encode() in b]), olds)))
lines = {}
for q in tab:
    if len(q) > 1: lines.setdefault((NA(q[0]), q[1].lower()), []).append(q)
for old, tgt in todo:
    left = lines.get((NA(old), tgt), [])
    hits = [h for h in found[old] if h not in mine]
    flag = (left or hits) and old not in ok; bad += bool(flag)
    print(old, tgt, len(left), ';'.join(hits[:8]) or '-', 'RESIDUAL' if flag else 'ok', sep='\t')
print('# residual binders:', bad); sys.exit(1 if bad else 0)
PY
tail -1 $L/CENSUS.tsv; fi
if [ "${LAND_PRE:-0}" != 1 ]; then   # 4 to 7b: the compile and link gates
# (2026-12-26) the rows step 7d may give section alignment 1 at a multiple of 16 are the coordinator's list; a kit that changes it would open the next kit's way
git diff --quiet HEAD -- rebuild/oracles/size_stretch.tsv && [ -f rebuild/oracles/size_stretch.tsv ] || stop "the kit changes rebuild/oracles/size_stretch.tsv, the coordinator's list"
# (2026-12-28) and for the rows that may go from section alignment 1 to 16 (size_stretch.py, pad)
git diff --quiet HEAD -- rebuild/oracles/pad_align.tsv && [ -f rebuild/oracles/pad_align.tsv ] || stop "the kit changes rebuild/oracles/pad_align.tsv, the coordinator's list"
# (2026-12-26) the same for the slots of class tables that may hold a differing copy (harmless_copy.py, condition b)
git diff --quiet HEAD -- rebuild/oracles/slot_copy.tsv && [ -f rebuild/oracles/slot_copy.tsv ] || stop "the kit changes rebuild/oracles/slot_copy.tsv, the coordinator's list"
step 4
# 4. regrade
hp=$(cat $NR/HDR_AS_HEAD.txt 2>/dev/null); st=$(grep -v -x -F -f <(grep . $NR/HDR_AS_HEAD.txt 2>/dev/null || echo NONE) $L/rows.txt | tr '\n' ' ')
mkdir -p $L/rs; python3 $LT/recheck.py $L/rs --with-includers $st > $L/recheck.txt 2>&1 || stop recheck
LANDVERIFY_CLEANUP_DIR=$NR LANDVERIFY_STRICT_HEADERS=1 LANDVERIFY_STRICT_LEAF=1 timeout 9000 python3 -u $KT/vland_par.py $L/rs/payload.json $L/rs/oracle.tsv --recheck-landed > $L/vland_strict.log 2>&1 </dev/null
n=$(python3 -c "import json;print(len(json.load(open('$L/rs/payload.json'))['result']['authored']))"); logs=$L/vland_strict.log
if [ -n "$hp" ]; then mkdir -p $L/rp; python3 $LT/recheck.py $L/rp --with-includers $hp >> $L/recheck.txt 2>&1 || stop recheck_hp
  LANDVERIFY_STRICT_LEAF=1 timeout 6000 python3 -u $KT/vland_par.py $L/rp/payload.json $L/rp/oracle.tsv --recheck-landed > $L/vland_hdr_as_head.log 2>&1 </dev/null
  n=$((n + $(python3 -c "import json;print(len(json.load(open('$L/rp/payload.json'))['result']['authored']))"))); logs="$logs $L/vland_hdr_as_head.log"; fi
ok=$(cat $logs | grep -cE '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH) +PASS ')
echo "regrade $ok / $n MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf)"; [ "$ok" = "$n" ] || stop "regrade $ok/$n"
cat $logs | grep -E '^[0-9a-f]{8} +(MATCH|RELOCATION_MATCH)[A-Z_]*\[' && stop "a row won on a swept flag or pragma"
step 4c
# 4c. (account B, 2026-12-22) call targets: every reference of a row's own function goes to the retail address its name stands for (home or table
#     binding). RELOCATION_MATCH does not judge a name without a binding. CALLTARGET_OK.tsv (address symbol reason): a wrong target HEAD has too.
python3 -I $LC/kit/calltargets.py $NR $L --exe "$FABLE_EXE" > $L/CALLTARGETS.txt 2>&1; rc=$?; grep '^BAD' $L/CALLTARGETS.txt | cut -c1-300 | head -20; tail -1 $L/CALLTARGETS.txt
[ $rc = 0 ] || stop "a row's own function names another target than retail has"
step 4d
# 4d. (LK2, 2026-12-23) what a row's code points at: texts, constants, exception records, jump tables and read-only data equal Fable.exe's at the
#     address retail holds there (kit/rowdata.py). The regrade masks these fields. No exemption file: a wrong one is repaired in the kit.
python3 -I $KT/rowdata.py $NR $L --exe "$FABLE_EXE" > $L/ROWDATA.txt 2>&1; rc=$?; grep -E '^(DIFFERS|NOT READ|NO OBJECT)' $L/ROWDATA.txt | cut -c1-300 | head -20; tail -1 $L/ROWDATA.txt
[ $rc = 0 ] || stop "a row's code points at other data than retail's (ROWDATA.txt)"
step 4b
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
step 4w
# 4w. (P4B_TOOLS_DW, PLAN4 ruling R1b) DATUM_WITNESSES.tsv (row datum_target symbol row_sha1 note): rebuild/oracles/datum_witnesses.tsv lines
#     (naming_status R501-1: the row's compiled leaf binds that datum; one table witness per pair hides it). Each line is measured, never
#     taken as asserted (kit/datum_witness.py): a kit row that is an Option S thin row including its parent's file, with the recomputed
#     naming_status.row_sha1; its step-4 object's `_$E2` relocates to the symbol at datum_target in retail's bytes; the symbol is the table's
#     only name at that target after step 3; add-only (a refresh only for a row or included file the kit changes). Written before step 8, so
#     EXPECTED_MOVES reads the moves the landing commits (land_followon.sh runs this script in the shared tree; fin.sh commits rebuild/).
python3 $KT/datum_witness.py $NR $L || stop "datum witnesses (DATUM_WITNESS.txt): a line the objects or tables do not bear out"
step 4p
# 4p. (P4B_TOOLS_PROC, PLAN4 ruling R10) EINIT_ANCHORS.tsv (the oracle's columns; `P` lines only): rebuild/oracles/einit_anchors.tsv lines for
#     anonymous-namespace statics whose initializer both PDBs place by order (naming_status agree_proc). Measured (kit/einit_proc_anchor.py):
#     naming_status.proc_anchor_line (the tracker's own check: PDB uniqueness, objects, basename, hash-stripped name == X, row_sha1); a kit
#     row whose step-4 object's `_$E1` relocates only to that static (modulo the hash), resolving to one datum, and defines it once; every
#     table spelling at the datum after step 3 is that symbol modulo the hash; the datum's descriptive line is retired; add-only. Written
#     before step 8 (einit_proc/lines.py regenerates the lines; a kit's lines are its output).
#     (P4B_TOOLS_PROC2) and EINIT_THUNKS.tsv (row thunk row_sha1 note): rebuild/oracles/einit_thunks.tsv lines for the Option S thin `_$E2`
#     thunks of P-anchored initializers (naming_status anch_th; the thin thunk's own spelling of the static cannot get a table line beside
#     the initializer's). Measured: the row is P-anchored (a kit P line that passed, or an oracle P line that passes now); its step-4
#     object's `_$E1` relocation to `_$E2` resolves to the line's thunk; the thunk is a kit row (staged), OPTION_S names the row, its source is one
#     #include of the row's file and nothing else, its object defines `_$E2`; row_sha1 is the row's now; add-only on row and thunk. Both
#     files are measured before either oracle is written.
python3 $KT/einit_proc_anchor.py $NR $L || stop "einit proc anchors (EINIT_PROC.txt, EINIT_THUNKS.txt): a line the objects or tables do not bear out"
step 5
# 5. pk_all
# PK_LEAF_INDEX (2026-12-23): the names of the landed rows without a self_symbols line, read once for this gate (after steps 1-4 wrote the kit's texts)
export PK_LEAF_INDEX=$PWD/$L/pk_leaf_index.tsv; case $L in /*) PK_LEAF_INDEX=$L/pk_leaf_index.tsv;; esac; rm -f $PK_LEAF_INDEX
# PK_DEBT (EXTRA_RULES 2026-11-24, extended to respells / header ports by the 2026-12-15 ruling): a gained NEQ copy listed for this address is
# excused only when tools/comdat_cmp.py finds it object-identical (selection, size, bytes, relocation symbols) to the HEAD emitter's copy
pkdebt() { [ -s $NR/PK_DEBT.tsv ] || return 0; : > $L/pk/gained_$1.kept; while IFS=$'\t' read t sym; do e=$(awk -F'\t' -v a=$1 -v s="$sym" '$1""==a"" && $2==s{print $3}' $NR/PK_DEBT.tsv | head -1)
    if [ -n "$e" ] && python3 $KT/comdat_cmp.py "$sym" $2 $L/debt/$e.obj > $L/COMDAT_CMP_${1}_$e.txt 2>&1; then echo "$1 pk debt (EXTRA_RULES 2026-11-24): $sym @ $t object-identical to landed $e's copy" | tee -a $L/PK_DEBT_used.txt
    else printf '%s\t%s\n' "$t" "$sym" >> $L/pk/gained_$1.kept; fi; done < $L/pk/gained_$1.tsv; mv $L/pk/gained_$1.kept $L/pk/gained_$1.tsv; }
# HARMLESS (owner, 2026-12-23, "harmless copies may stay"; conditions of account A): a gained NEQ copy, new under its name or a HEAD copy whose bytes change, that
# DIFFCOPY_REF.tsv names for this row is excused only when kit/harmless_copy.py measures every condition on the objects of this run (proof with all blocks run and every
# mistake explained, the hash of the reviewed copy, own function and class tables, pick-any, the home first in rebuild/oracles/link_order.txt, landed home, cures named).
# The builder calls the same function. A refused copy stays in gained_<row>.tsv and stops the run as before; HARMLESS_refused.txt says why.
harmless() { [ -s $NR/DIFFCOPY_REF.tsv ] && [ -s $L/pk/gained_$1.tsv ] || return 0; local t sym ho src fl pa; mkdir -p $L/harmless; : > $L/pk/gained_$1.keep
  while IFS=$'\t' read -r t sym; do if ! python3 -B $KT/harmless_copy.py named $NR $1 $t "$sym"; then printf '%s\t%s\n' "$t" "$sym" >> $L/pk/gained_$1.keep; continue; fi
    ho=$L/lv/${t:0:2}/${t:2:2}/$t/$t.obj; if [ ! -f $ho ]; then ho=$L/harmless/$t.obj; if [ ! -f $ho ]; then echo $t > $L/harmless/$t.txt; plan $L/harmless/$t.txt > $L/harmless/$t.plan 2> $L/harmless/$t.log
      IFS=$'\t' read -r pa src fl < $L/harmless/$t.plan; [ -z "${src:-}" ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $ho $fl > $L/harmless/$t.log 2>&1 || rm -f $ho; fi; fi
    if python3 -B $KT/harmless_copy.py check $NR $1 $t "$sym" $2 $L/pk/pk_$1.tsv $ho > $L/harmless/one.txt 2>&1; then cat $L/harmless/one.txt | tee -a $L/HARMLESS_used.txt
    else tail -1 $L/harmless/one.txt | tee -a $L/HARMLESS_refused.txt; printf '%s\t%s\n' "$t" "$sym" >> $L/pk/gained_$1.keep; fi; done < $L/pk/gained_$1.tsv; mv $L/pk/gained_$1.keep $L/pk/gained_$1.tsv; }
# (N1_TOOLS3) NQ: pk_all's NEQ and NEQ_AMBIG verdicts (NEQ_AMBIG: the symbol has two or more table homes, none EQ) count alike (N1_DIS-1).
# An owner's NEQ copy that its HEAD object also has is HEAD's debt only when it is the same copy (kit/debt_changed.py: comdat_cmp IDENTICAL to
# HEAD's own copy under the kit's respells); a changed one is gained (`debt copy changed`, PK_DEBT_changed.txt).
# No-home copies (N1_DIS-3; advisor ruling on N1_TOOLS3 fix 2): pk_all --nohome grades a NOADDR copy booked in rebuild/oracles/nohome_copies.tsv
# (the one machine-read booking table; a kit adds lines through NOHOME_BOOK.tsv, step 3n) against its booked shape, and --reach-vtables
# makes reach follow the leaf's stored vftables (??_E aliases resolved). Per object, the pick-any no-home copies it gained (all of a new row's;
# an owner's that its HEAD object lacks, or kept by name but changed, kit/debt_changed.py) are graded: a copy the graded leaf reaches
# (leafref or reach y) has a retail address by construction, so it clears only by a reloc_bindings line (then it is not NOADDR) or an
# `addr:` booking that grades EQ; an unreached copy clears by an `emitter:` booking that is comdat_cmp IDENTICAL, or is listed (a note,
# counted in the step line) when unbooked. A booked shape that differs stops the run.
# --class-tables (2026-12-24, account C's reader R5): a class table names ??_E, the linker takes the ??_G copy, so such a copy is used. One without a table line gets its home
# from the slot of Fable.exe's class table; a gained copy that differs from it stops the kit as NEQ.
NQ='$1=="NEQ" || $1=="NEQ_AMBIG"'; NH=rebuild/oracles/nohome_copies.tsv; [ -f $NH ] || stop "no $NH"; : > $L/NOHOME_gained.txt
# emitter:<hex>,<hex> (2026-12-23, owner "harmless copies may stay"): a function retail never emits alone, with two landed shapes that behave the same; IDENTICAL to one of them clears.
# Only the coordinator writes a list, by hand in nohome_copies.tsv: a kit's NOHOME_BOOK.tsv takes one emitter (step 3n). A reached copy still stops.
nohome_emitter() { local x; for x in ${1//,/ }; do nohome_emitter1 $x "$2" $3 && return 0; done; return 1; }
nohome_emitter1() { local e=$1 sym=$2 obj=$3 pa src fl; mkdir -p $L/nohome; if [ ! -f $L/nohome/$e.obj ]; then echo $e > $L/nohome/$e.txt; plan $L/nohome/$e.txt > $L/nohome/$e.plan
    IFS=$'\t' read pa src fl < $L/nohome/$e.plan; python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/nohome/$e.obj $fl > $L/nohome/$e.log 2>&1 || return 1; fi
  python3 $KT/comdat_cmp.py "$sym" $obj $L/nohome/$e.obj > $L/nohome/CMP_${e}_$(echo "$sym" | sha1sum | cut -c1-8).txt 2>&1; }
neq=0; debt=0; chg=0; eq=0; na=0; nhstop=0; nhlist=0; mkdir -p $L/pk
# pkleaf / pkhleaf ADDR: the graded symbol of the kit's object and of HEAD's object; pknew / pkold write pk_all's readings of the two (made ahead by pkpre)
pkleaf() { awk -F'\t' -v a=$1 '$1""==a""{print $2}' $NR/SELF_SYMBOLS.tsv $NR/OWNERS.tsv | head -1; }
pkhleaf() { local h; h=$(awk -F'\t' -v a=$1 '$1""==a""{print $2}' $NR/HEAD_LEAF.tsv 2>/dev/null | head -1); [ -n "$h" ] || h=$(awk -F'\t' -v a=$1 '$2""==a""{print $1}' $NR/RENAMED.tsv 2>/dev/null | head -1 | sed -E 's/\?A0x[0-9a-f]{8}.*$/?A0x/'); [ -n "$h" ] || h=$(pkleaf $1); echo "$h"; }
pknew() { python3 -I -B $LT/pk_all/pk_all.py $L/lv/${1:0:2}/${1:2:2}/$1/$1.obj $1 "--leaf=$(pkleaf $1)" --tsv --nohome=$NH --reach-vtables --class-tables > $L/pk/pk_$1.tsv 2>&1; }
pkold() { python3 -I -B $LT/pk_all/pk_all.py $L/own_head/$1.obj $1 "--leaf=$(pkhleaf $1)" --tsv --nohome=$NH --reach-vtables --class-tables > $L/pk/pkhead_$1.tsv 2>&1; }
pkpre() { [ -f $L/lv/${1:0:2}/${1:2:2}/$1/$1.obj ] && pknew $1; [[ " $owners " == *" $1 "* ]] && [ -f $L/own_head/$1.obj ] && pkold $1; return 0; }
if [ $GATE_JOBS -gt 1 ]; then export LT NR NH L owners; export -f pkleaf pkhleaf pknew pkold pkpre; printf '%s\n' $rows $owners | sort -u | xargs -r -P $GATE_JOBS -I{} bash -c 'pkpre {}' || true; fi
for a in $rows $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ -f $o ] || stop "no object $a"
  leaf=$(pkleaf $a); [ -s $L/pk/pk_$a.tsv ] || pknew $a
  pl=$(grep -m1 '^# leaf ' $L/pk/pk_$a.tsv | awk '{print $3}'); [ "$(echo "$pl" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/g')" = "$(echo "$leaf" | sed -E 's/\?A0x[0-9a-f]{8}/?A0x/g')" ] || stop "pk leaf line $a: $pl"   # anonymous-namespace hashes follow the compile directory
  awk -F'\t' '($1=="NOADDR" || $1 ~ /^NOHOME_/) && $5=="pickany"{print $NF}' $L/pk/pk_$a.tsv | sort -u > $L/pk/nohome_$a.tsv
  if [[ " $owners " == *" $a "* ]]; then   # an owner: only NEQ copies its HEAD object lacks count (NF532-4 gained); the rest is HEAD's debt
    # advisor kits: HEAD's object defines the row under its HEAD spelling; a respelt row (RENAMED.tsv old_symbol -> address, or
    # HEAD_LEAF.tsv address substr) gives pk_all that leaf, so HEAD's pick-any copies are listed as copies, not taken for the leaf
    [ -s $L/pk/pkhead_$a.tsv ] || pkold $a
    # kits g57+: a HEAD copy whose symbol this kit respells (TABLE_CHANGES `replace old -> new`) is compared under its new spelling: the same
    # copy at the same target, renamed by the kit, is HEAD's debt, not a gained NEQ
    rmap() { python3 -c "import sys,csv
m={r['symbol'].split(' -> ')[0]:r['symbol'].split(' -> ')[1] for r in csv.DictReader(open('$NR/TABLE_CHANGES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['action']=='replace'}
for l in sys.stdin:
    q=l.rstrip('\n').split('\t'); q[-1]=m.get(q[-1],q[-1]); print('\t'.join(q))"; }
    # (P4A_U228) pkhead grades HEAD's object on the kit's tables, so a copy whose old spelling a replace line took out grades NOADDR there
    # and never reached nqhead: it enters under the new spelling at the replace line's target, and the comm -12 / debt_changed.py check
    # below still requires it to be comdat_cmp IDENTICAL to the kit's copy (same copy, same target: same grade), else it is gained
    rtgt() { python3 -c "import sys,csv
m={}
for r in csv.DictReader(open('$NR/TABLE_CHANGES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE):
    if r['action']=='replace': o,n=r['symbol'].split(' -> '); m.setdefault(o,[]).append((r['target'],n))
for l in sys.stdin:
    for tg,n in m.get(l.rstrip('\n'),[]): print(tg+'\t'+n)"; }
    # (account C, 2026-12-27) the ?A0x hash of an anonymous namespace follows the compile path (lv against own_head): HEAD's names are written with the
    # new object's hash, so the comm lines below compare the same copy with itself; debt_changed.py still compares each kept copy with HEAD's own
    ah=$(python3 $KT/anon_hash.py $o $L/own_head/$a.obj) || stop "anon_hash $a: $ah"
    amap() { if [ -n "$ah" ]; then sed "s/?A0x${ah#* }/?A0x${ah% *}/g"; else cat; fi; }
    awk -F'\t' "$NQ"'{print $3"\t"$NF}' $L/pk/pk_$a.tsv | sort -u > $L/pk/nq_$a.tsv; { awk -F'\t' "$NQ"'{print $3"\t"$NF}' $L/pk/pkhead_$a.tsv | rmap; awk -F'\t' '$1=="NOADDR" && $5=="pickany"{print $NF}' $L/pk/pkhead_$a.tsv | rtgt; } | amap | sort -u > $L/pk/nqhead_$a.tsv
    comm -23 $L/pk/nq_$a.tsv $L/pk/nqhead_$a.tsv > $L/pk/gained_$a.tsv
    # (N1_TOOLS3) HEAD's debt is the same copy only: each copy kept by key is comdat_cmp'd with HEAD's own (kit/debt_changed.py)
    mkdir -p $L/pk/debtcmp; comm -12 $L/pk/nq_$a.tsv $L/pk/nqhead_$a.tsv | cut -f2 | sort -u | python3 $LC/kit/debt_changed.py $NR $a $o $L/own_head/$a.obj $L/pk/debtcmp > $L/pk/changed_$a.txt || stop "debt_changed $a"
    while read -r s; do [ -n "$s" ] || continue; echo "$a debt copy changed: $s (comdat_cmp DIFFERENT from HEAD's own copy, $L/pk/debtcmp)" | tee -a $L/PK_DEBT_changed.txt; chg=$((chg + 1))
      awk -F'\t' -v s="$s" '$2==s' $L/pk/nq_$a.tsv >> $L/pk/gained_$a.tsv; done < $L/pk/changed_$a.txt
    pkdebt $a $o; g=$(grep -c . $L/pk/gained_$a.tsv)
    debt=$((debt + $(grep -c . $L/pk/nq_$a.tsv) - g)); harmless $a $o; neq=$((neq + $(grep -c . $L/pk/gained_$a.tsv)))
    awk -F'\t' '($1=="NOADDR" || $1 ~ /^NOHOME_/) && $5=="pickany"{print $NF}' $L/pk/pkhead_$a.tsv | rmap | amap | sort -u > $L/pk/nohomehead_$a.tsv
    comm -23 $L/pk/nohome_$a.tsv $L/pk/nohomehead_$a.tsv > $L/pk/nohome_gained_$a.tsv
    # a no-home copy HEAD's object also emitted stays debt only when it is the same copy (the debt-copy check above)
    mkdir -p $L/pk/nhcmp; comm -12 $L/pk/nohome_$a.tsv $L/pk/nohomehead_$a.tsv | python3 $LC/kit/debt_changed.py $NR $a $o $L/own_head/$a.obj $L/pk/nhcmp > $L/pk/nhchanged_$a.txt || stop "debt_changed $a (no-home)"
    while read -r s; do [ -n "$s" ] || continue; echo "$a no-home debt copy changed: $s" | tee -a $L/PK_DEBT_changed.txt; echo "$s" >> $L/pk/nohome_gained_$a.tsv; done < $L/pk/nhchanged_$a.txt
  else awk -F'\t' "$NQ"'{print $3"\t"$NF}' $L/pk/pk_$a.tsv | sort -u > $L/pk/gained_$a.tsv; pkdebt $a $o; harmless $a $o; neq=$((neq + $(grep -c . $L/pk/gained_$a.tsv))); cp $L/pk/nohome_$a.tsv $L/pk/nohome_gained_$a.tsv; fi
  eq=$((eq + $(grep -c '^EQ' $L/pk/pk_$a.tsv))); na=$((na + $(grep -cE '^(NOADDR|NOHOME_)' $L/pk/pk_$a.tsv)))
  # (a11_db1f00, EXTRA_RULES 2026-12-18) a no-home copy the leaf reaches only through this row's PK_DEBT copies (object-identical to a landed
  # emitter's, PK_DEBT_used.txt) grades `debt-only`: pk_all is re-run with those copies as --reach-stop, and a copy it then reads leafref n,
  # reach n clears only by an `emitter:` booking that comdat_cmp finds IDENTICAL (never listed, never by name alone)
  # (coordinator, 2026-12-23, asked by account B) accepted harmless copies count like PK_DEBT copies here: the linker drops them, their proof hash covers what they reach
  : > $L/pk/debtonly_$a.txt; { grep -F "$a pk debt " $L/PK_DEBT_used.txt 2>/dev/null | grep "^$a " | sed -E 's/^[^)]*\): //; s/ @ [0-9a-f]+ object-identical to landed .*$//'
    grep "^$a harmless copy " $L/HARMLESS_used.txt 2>/dev/null | sed -E 's/^[^)]*\): //; s/ @ [0-9a-f]+$//'; } | sort -u > $L/pk/debtstop_$a.txt
  if [ -s $L/pk/debtstop_$a.txt ] && [ -s $L/pk/nohome_gained_$a.tsv ]; then
    python3 -I -B $LT/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv --nohome=$NH --reach-vtables --class-tables --reach-stop=$L/pk/debtstop_$a.txt > $L/pk/pkstop_$a.tsv 2>&1
    awk -F'\t' '($1=="NOADDR" || $1 ~ /^NOHOME_/) && $5=="pickany" && $8=="n" && $9=="n"{print $NF}' $L/pk/pkstop_$a.tsv | sort -u > $L/pk/debtonly_$a.txt; fi
  # (N1_TOOLS3) the no-home copies this object gained, graded
  ne=0; nl=0; nx=0; while read -r s; do [ -n "$s" ] || continue; ln=$(awk -F'\t' -v s="$s" '$NF==s' $L/pk/pk_$a.tsv | head -1); v=$(echo "$ln" | cut -f1); src=$(echo "$ln" | cut -f4)
    rch=$(echo "$ln" | awk -F'\t' '{print ($8=="y" || $9=="y") ? "reached" : "unreached"}')
    [ $rch = reached ] && grep -qxF -- "$s" $L/pk/debtonly_$a.txt && rch=debt-only
    if [ "$v" = NOHOME_EQ ]; then ne=$((ne + 1)); r="booked addr EQ ($(echo "$ln" | cut -f3), $rch)"
    elif [ "$v" = NOHOME_NEQ ]; then nx=$((nx + 1)); r="STOP booked addr DIFFERENT ($(echo "$ln" | cut -f3), $rch)"
    elif [ "$v" = NOHOME_BOOKED ] && [ $rch = reached ]; then nx=$((nx + 1)); r="STOP reached, and a $src booking does not clear a reached copy"
    elif [ "$v" = NOHOME_BOOKED ] && [[ "$src" == emitter:* ]]; then if nohome_emitter ${src#emitter:} "$s" $o; then ne=$((ne + 1)); r="booked $src IDENTICAL ($rch)"; else nx=$((nx + 1)); r="STOP booked $src DIFFERENT (or not compiled)"; fi
    elif [ "$v" = NOHOME_BOOKED ]; then nx=$((nx + 1)); r="STOP booked with no gradable shape ($src)"
    elif [ $rch = reached ]; then nx=$((nx + 1)); r="STOP unbooked and reached by the leaf (its retail address is the leaf's call or slot: book it or bind it)"
    elif [ $rch = debt-only ]; then nx=$((nx + 1)); r="STOP unbooked, reached only through PK_DEBT or harmless copies (clears by an emitter: booking that is comdat_cmp IDENTICAL, EXTRA_RULES 2026-12-18)"
    else nl=$((nl + 1)); r="listed: unbooked, unreached"; fi; printf '%s\t%s\t%s\n' "$a" "$s" "$r" >> $L/NOHOME_gained.txt; done < $L/pk/nohome_gained_$a.tsv
  ns=$(awk -F'\t' '($1=="NOADDR" || $1 ~ /^NOHOME_/) && $5!="pickany"' $L/pk/pk_$a.tsv | grep -c .)
  echo "$a no-home pick-any copies gained $((ne + nl + nx)): booked and graded EQ $ne, listed (unbooked, unreached) $nl, stopping $nx (static / strong copies with no address, not graded: $ns)"
  nhstop=$((nhstop + nx)); nhlist=$((nhlist + nl)); done
pkd=$(cat $L/PK_DEBT_used.txt 2>/dev/null | grep -c .); echo "pk_all EQ $eq NOADDR $na NEQ $neq (gained, NEQ_AMBIG included, of them debt copies changed: $chg; owners' NEQ copies their HEAD objects also have, unchanged: $debt; PK_DEBT copies object-identical to the landed emitter's: $pkd)"
echo "harmless copies accepted: $(cat $L/HARMLESS_used.txt 2>/dev/null | grep -c .) (HARMLESS_used.txt); refused: $(cat $L/HARMLESS_refused.txt 2>/dev/null | grep -c .) (HARMLESS_refused.txt)"
echo "no-home pick-any copies gained: $nhstop stopping, $nhlist listed (unbooked, unreached; NOHOME_gained.txt)"; [ $nhstop -eq 0 ] || grep -P '\tSTOP ' $L/NOHOME_gained.txt
[ $neq -eq 0 ] && [ $nhstop -eq 0 ] && [ -z "$ostop" ] || stop "${ostop}pk NEQ $neq; no-home pick-any copies gained that stop: $nhstop"
# (account C, 2026-12-25) the rows of one unit list the same copies: the `listed` lines grouped by copy, none dropped (a unit of 78 rows passed the size guard's 400 KB)
python3 $KT/nohome_group.py $L/NOHOME_gained.txt || stop "nohome_group"
step 6
# 6. vtgate2
export VTG_HEAD_BINDINGS=$L/reloc_bindings_head.tsv   # tables without a type descriptor are found by a binding whose address HEAD has already
# vtemit ADDR...: vtgate2 on the objects of the rows VT_GONE.tsv names as emitters: the kit's own object when the row is in the kit, else the landed row compiled here
vtemit() { local e o pa src fl; mkdir -p $L/vtem; for e in "$@"; do [ -f $L/vtem/vt_$e.txt ] && continue; o=$L/lv/${e:0:2}/${e:2:2}/$e/$e.obj
  if [ ! -f $o ]; then echo $e > $L/vtem/$e.txt; plan $L/vtem/$e.txt > $L/vtem/$e.plan 2> $L/vtem/$e.log || continue; IFS=$'\t' read -r pa src fl < $L/vtem/$e.plan; o=$L/vtem/$e.obj
    python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $o $fl > $L/vtem/$e.log 2>&1 || continue; fi
  timeout 600 python3 $LC/vtgate2.py $o > $L/vtem/vt_$e.txt 2>&1; done; return 0; }
: > $L/VT.txt; for a in $rows $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; [ "$(llvm-objdump -t $o 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue   # grep -c, not -q: -q closes the pipe early and pipefail reads that as a failure
  timeout 600 python3 $LC/vtgate2.py $o > $L/vt_$a.txt 2>&1; v=$(tail -1 $L/vt_$a.txt); echo "$a $v" >> $L/VT.txt
  if [ "$v" != "GATE2 OK" ] && [[ " $owners " == *" $a "* ]]; then   # an owner: the verdict must be its HEAD object's, line for line
    timeout 600 python3 $LC/vtgate2.py $L/own_head/$a.obj > $L/vthead_$a.txt 2>&1
    # the ?A0x hash of an anonymous namespace follows the compile path (lv against own_head): masked on both sides (account B, 2026-12-22)
    if diff <(grep -vE '^\s*[0-9]+ OK ' $L/vt_$a.txt | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g') <(grep -vE '^\s*[0-9]+ OK ' $L/vthead_$a.txt | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g') > /dev/null; then
    echo "$a (owner) same verdict as its HEAD object" >> $L/VT_owner_same.txt; v="GATE2 OK"; sed -i "\$s/.*/$a GATE2 OK (owner: HEAD verdict unchanged)/" $L/VT.txt
    # (owner, 2026-12-22) a landed row also passes when its result only got better: vtbetter.py, table by table; a table that left the object needs its line in VT_GONE.tsv
    elif vtemit $(python3 $LC/vtbetter.py --emitters $a $NR/VT_GONE.tsv); VTB_HEAD_OBJ=$L/own_head/$a.obj python3 $LC/vtbetter.py $a $L/vthead_$a.txt $L/vt_$a.txt $NR/VT_GONE.tsv $L/vtem > $L/VTBETTER_$a.txt 2>&1; then
      cat $L/VTBETTER_$a.txt; v="GATE2 OK"; sed -i "\$s/.*/$a GATE2 OK (owner: better than HEAD, VTBETTER_$a.txt)/" $L/VT.txt
    else cat $L/VTBETTER_$a.txt; grep -qP "^$a\t" $NR/VT_ACCEPT.tsv 2>/dev/null || stop "vtgate2 owner $a differs from its HEAD verdict"; fi; fi   # (advisor kits) a differing owner verdict may still be the one VT_ACCEPT records
  if [ "$v" != "GATE2 OK" ]; then grep -qP "^$a\t" $NR/VT_ACCEPT.tsv 2>/dev/null || stop "vtgate2 $a: $v"
    diff <(grep -vE '^\s*[0-9]+ OK ' $L/vt_$a.txt | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g') <(grep -vE '^\s*[0-9]+ OK ' $NR/logs/vt_$a.expected | sed -E 's/^[0-9a-f]*\.obj //; s/A0x[0-9a-f]{8}/A0x/g') > /dev/null || stop "vtgate2 $a differs from the recorded verdict"; fi; done
echo "vtgate2: $(grep -c . $L/VT.txt) objects with a vftable, $(grep -c 'GATE2 OK' $L/VT.txt) OK, $(grep -vc 'GATE2 OK' $L/VT.txt) as recorded in VT_ACCEPT.tsv"
echo "vtgate2: $(cat $L/vt_*.txt 2>/dev/null | grep -oE ' OK [0-9a-f]{8} .*HOME_NAME ' | cut -c5-12 | sort -u | grep -c .) deleting destructors in these tables whose own row has another name (reported, HOME_NAME lines of land_*/vt_*.txt)"
# onetu ADDR... : the objects of these rows, one per translation unit. An Option S thin row (OPTION_S.tsv: thin parent) compiles its parent's whole
# unit, so of a parent and its thin rows only one object enters a link (the parent's own when it is in the list, else the first thin row's;
# GOTCHAS 2026-11-24 Option S line: two objects of one unit show duplicate strong definitions that are not real)
onetu() { python3 - "$NR/OPTION_S.tsv" "$L" "$@" <<'PY'
import sys, os
p, L, rows = sys.argv[1], sys.argv[2], sys.argv[3:]
par = dict(l.split('\t')[:2] for l in open(p).read().splitlines()[1:] if l.strip()) if os.path.exists(p) else {}
seen = set(); out = []
for a in sorted(rows, key=lambda a: (a not in set(par.values()), rows.index(a))):
    k, on = a, {a}
    while k in par and par[k] not in on: k = par[k]; on.add(k)   # (account B, 2026-12-23) every step: funclet row -> thin row -> unit
    if k in seen: continue
    seen.add(k); out.append(f"{L}/lv/{a[:2]}/{a[2:4]}/{a}/{a}.obj")
print(' '.join(out))
PY
}
sy() { grep -oP 'LNK2005: (.*\(\K[^()\s]+(?=\) already defined)|"?\K[^\s"()]+(?="? already defined))' $1 | sort -u; }   # (N4_TOOLS1) C symbols (`_atexit`) have no parenthesised name
# (tools02f, S2_SUBDEF-4) gained NEW_LOG HEAD_LOG: the LNK2005 symbols of NEW_LOG that HEAD_LOG lacks, and, for a symbol both logs list, each
# definer object NEW_LOG names that HEAD_LOG does not (`symbol<TAB>+obj`): an extra copy of an existing clash is a gain too (the symbol-only
# comparison read "0 gained" when a kit added definers to a clash HEAD already had). Objects are compared by basename, an Option S thin
# row's object as its parent's (OPTION_S.tsv), so the one-object-per-unit link sets compare.
# (N1_TOOLS3, N1_TCP-3) $3 / $4: files listing each side's objects; a first definer that only moved (a pick-any copy its unit also had at HEAD)
# is not a gained definer (LINK_excused.txt `moved` lines)
gained() { python3 $KT/lnk_gained.py "$1" "$2" "$NR/OPTION_S.tsv" "$L/NEXTFIX_SYMBOLS.txt" ${3:+--new-objs=$3} ${4:+--head-objs=$4} 2>>$L/LINK_excused.txt; }   # step 6b writes NEXTFIX_SYMBOLS.txt
step 6b
# 6b. (tools02) strong-definition pre-check (kit/strongdef_check.py): each row object's defined symbols against the other landed rows' selves;
#     a hit where one side is strong (a plain section, or a COMDAT of selection 1) is an LNK2005 waiting for the link (S2_01: 0x00848DB0 v 0x0084B7C0). A clash an
#     owner's HEAD object already had is listed as HEAD's debt; any other stops here, before step 7.
#     (tools02d, S2_CST-2) Each new self of the kit (a SELF_SYMBOLS line HEAD lacks) is also read against its binders (the census callers
#     of the address, its reloc_bindings rows and the kit's objects; a landed one is compiled when its source or its headers name the
#     function): a landed caller that defines the new spelling strongly, or a different pick-any copy with no T3 debt line, stops here.
if [ -n "$rows$owners" ] || [ -s $NR/SELF_SYMBOLS.tsv ]; then CENSUS_CACHE=${CENSUS_CACHE:-$S/census/cache} python3 $KT/strongdef_check.py $NR $L $rows $owners || stop "strong-definition pre-check: a row object defines another landed row's self, or a landed object defines a new self of the kit, and one side is strong or the pick-any copies differ (an LNK2005 or a silent copy before the link)"; fi
if [ "${LAND_BUILDER:-0}" != 1 ]; then   # 7 to 7b: the links and the comparisons with HEAD's objects
step 7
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
ccpre $L/def/plan.tsv $L/def; while IFS=$'\t' read a src fl; do [ -f $L/def/$a.obj ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/def/$a.obj $fl > $L/def/$a.log 2>&1 || stop "definer $a does not compile"; done < $L/def/plan.tsv
dobjs=$(ls $L/def/*.obj 2>/dev/null | tr '\n' ' '); robjs=$(onetu $rows)
# Option S thin rows (OPTION_S.tsv: thin parent): the thin row's object is its parent's translation unit, so in the row link it stands in for
# the parent's definer object (one object per TU in link sets, OPTION_S_REVIEW / GOTCHAS 2026-11-24); the definers-alone link keeps the parent
dwith=$dobjs; if [ -s $NR/OPTION_S.tsv ]; then for p in $(awk -F'\t' 'NR>1{print $2}' $NR/OPTION_S.tsv); do dwith=$(echo $dwith | tr ' ' '\n' | grep -v "/$p.obj$" | tr '\n' ' '); done; echo "option S: the row link drops the parent objects $(awk -F'\t' 'NR>1{print $2}' $NR/OPTION_S.tsv | tr '\n' ' ')"; fi
python3 -I $LT/c32x/work/lnk.py $L/lnk_with $robjs $dwith > $L/LINK_with.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $L/lnk_head $dobjs > $L/LINK_head.txt 2>&1
# (r14) the symbol sets come from the full link logs: lnk.py prints only its first 20 LNK2005 lines, so with more than 20 the stdout lists
# differ by truncation alone; (r20) only the LNK2005 lines of the full logs are kept (the full logs pass 400 KB and fin.sh refuses them)
[ -f $L/lnk_with/link.log ] && [ -f $L/lnk_head/link.log ] || stop "link.log missing (lnk.py)"
echo $robjs $dwith > $L/objs_with.txt; echo $dobjs > $L/objs_head.txt
newd=$(gained $L/lnk_with/link.log $L/lnk_head/link.log $L/objs_with.txt $L/objs_head.txt | tee $L/LINK_new.txt | grep -c .)   # (tools02f) new symbols and definers gained
grep 'LNK2005' $L/lnk_with/link.log > $L/LINK_with_lnk2005.log || true; grep 'LNK2005' $L/lnk_head/link.log > $L/LINK_head_lnk2005.log || true
echo "link: $(echo $robjs | wc -w) row objects + $(echo $dobjs | wc -w) definers: $(head -1 $L/LINK_with.txt); definers alone: $(head -1 $L/LINK_head.txt); LNK2005 symbols $(sy $L/lnk_with/link.log | grep -c .) v $(sy $L/lnk_head/link.log | grep -c .), new $newd"
[ "$newd" = 0 ] || { cat $L/LINK_new.txt; stop "new LNK2005"; }
rm -rf $L/lnk_with $L/lnk_head $L/def/*.obj
else echo "link: no new row objects (in-place kit; the owner link 7b covers the changed rows)"; fi
step 7c
# 7c. (advisor t04+) RENAME.tsv (old_symbol new_symbol): each owner recompiled with cc.py from its new text equals its HEAD object (0b) under
#     the map, applied simultaneously to whole symbol names: same symbol table, section bytes and relocations (tools/objeq_rename.py;
#     RULINGS A4.3 / GOTCHAS R11). A respell that changes any byte or any relocation other than the mapped names stops here.
#     (naming kits n01+) RENAME.tsv column 3, when set, is the owner address a line applies to (objeq_rename requires every map line used).
if [ -s $NR/RENAME.tsv ] && [ -n "$owners" ]; then mkdir -p $L/own_new; plan $L/owners.txt > $L/own_new/plan.tsv
  { grep -vP "^($(cut -f1 $NR/LEAFEQ.tsv 2>/dev/null | grep -P '^[0-9a-f]{8}$' | sort -u | paste -sd'|' | grep . || echo NONE))\t" $L/own_new/plan.tsv || true; } > $L/own_new/pre.tsv; ccpre $L/own_new/pre.tsv $L/own_new
  while IFS=$'\t' read a src fl; do grep -qP "^$a\t" $NR/LEAFEQ.tsv 2>/dev/null && continue   # (n03+) a LEAFEQ.tsv owner is proven by 7d instead
    [ -f $L/own_new/$a.obj ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/own_new/$a.obj $fl > $L/own_new/$a.log 2>&1 || stop "new owner $a does not compile"
    # (tools02) the kit's `$L` lines (and `$T`, and `$name$123` of a goto label) are dropped and the compiler-local label map is regenerated from the two objects (same section and
    # value, storage class 3): numbers pinned when the kit was built go stale when an included header lands first (n10)
    awk -F'\t' -v a=$a '(NR==1 || $3=="" || $3""==a"") && $1 !~ /^\$([LT]|[A-Za-z_][A-Za-z0-9_]*\$[0-9]+$)/' $NR/RENAME.tsv > $L/own_new/RENAME_$a.tsv
    # (2026-12-22, NE2_STREAMER_1) the same for `$T` labels (EH tables): --tables
    python3 $KT/lmap.py --tables $L/own_head/$a.obj $L/own_new/$a.obj $L/own_new/RENAME_$a.tsv | awk -F'\t' -v a=$a '{print $1"\t"$2"\t"a"\tcompiler-local label (regenerated at landing)"}' > $L/own_new/LMAP_$a.tsv || stop "lmap $a"
    cat $L/own_new/LMAP_$a.tsv >> $L/own_new/RENAME_$a.tsv; nl=$(grep -c . $L/own_new/LMAP_$a.tsv); kl=$(awk -F'\t' -v a=$a '($3=="" || $3""==a"") && $1 ~ /^\$([LT]|[A-Za-z_][A-Za-z0-9_]*\$[0-9]+$)/' $NR/RENAME.tsv | grep -c .)
    [ "$nl$kl" = 00 ] || echo "  $a: \$L / \$T / goto label lines: kit $kl, regenerated $nl"
    python3 $OBJEQ $L/own_head/$a.obj $L/own_new/$a.obj $L/own_new/RENAME_$a.tsv > $L/OBJEQ_$a.txt 2>&1 || { cat $L/OBJEQ_$a.txt; stop "objeq_rename $a"; }
    echo "rename equality $a: $(tail -1 $L/OBJEQ_$a.txt)"; done < $L/own_new/plan.tsv; rm -rf $L/own_new; fi
step 7d
# 7d. (naming kits n02+) LEAFEQ.tsv (address head_leaf new_leaf [map_old map_new [reloc_offset_hex, __real@ constants only]]): for a port whose class model changes (so 7c's whole-object
#     equality does not apply), the graded function's own COMDAT recompiled from the new text equals HEAD's: size, characteristics, raw bytes and
#     relocations under the map (the leaf pair plus every callee pair of its LEAFEQ lines), tools/leafeq.py (leafeq_eh.py for EH funclet rows). The rest of the object is covered by 4-7b.
#     (P4B_TOOLS_AL, ruling R1c) leafeq.py gets the row address as --retail-addr: a difference in the section alignment bits alone is
#     accepted only when bytes, relocations and every other characteristic bit are equal, the retail address is a multiple of the new
#     alignment and not of HEAD's, and the row's step-4 grade equals HEAD's (reloc_audit.tsv); each accept prints a verdict line
#     (LEAFEQ_R1C.txt). (R1d, 2026-12-26) 16 -> 1 at a multiple of 16 is accepted for the rows of HEAD's rebuild/oracles/size_stretch.tsv, measured by
#     size_stretch.py, with the same grade condition. (R1e, owner 2026-12-28) 1 -> 16 is accepted for the rows of HEAD's rebuild/oracles/pad_align.tsv where Fable.exe has
#     0xCC filler before and behind the function, measured by size_stretch.py, with the same grade condition. Anything else stays a stop.
# (A and B, 2026-12-22) HOME_CHANGE.tsv (address, from, to, rule): every line has to fit the COMDAT selections measured in the row's HEAD and new object, and
# step 6b's strong-definition check has to be clean for the row. The file only states a change; for now the five reverb rows and nothing else
# (2026-12-23) first every row of the kit is measured and each selection change printed, stated or not (NE3_ITEM_LISTS_1 had ten that nothing reported)
: > $L/selection_in.tsv; for a in $owners; do o=$L/lv/${a:0:2}/${a:2:2}/$a/$a.obj; if [ -f $L/own_head/$a.obj ] && [ -f $o ]; then printf '%s\t%s\t%s\t%s\t%s\n' $a $L/own_head/$a.obj $o "$(pkhleaf $a)" "$(pkleaf $a)" >> $L/selection_in.tsv; fi; done
python3 $KT/home_change.py --report $NR $L/selection_in.tsv > $L/SELECTION.txt 2>&1 || { cat $L/SELECTION.txt; stop "selection report"; }; cat $L/SELECTION.txt
if [ -f $NR/HOME_CHANGE.tsv ]; then : > $L/home_change_in.tsv
  for a in $(awk -F'\t' 'NR>1{print $1}' $NR/HOME_CHANGE.tsv | tr -d '\r' | grep -xE '[0-9a-f]{8}'); do printf '%s\t%s\t%s\t%s\t%s\n' $a $L/own_head/$a.obj $L/lv/${a:0:2}/${a:2:2}/$a/$a.obj "$(pkhleaf $a)" "$(pkleaf $a)" >> $L/home_change_in.tsv; done
  python3 $KT/home_change.py $NR $L/home_change_in.tsv $L/STRONGDEF.txt > $L/HOME_CHANGE.txt 2>&1 || { cat $L/HOME_CHANGE.txt; stop "HOME_CHANGE.tsv"; }; cat $L/HOME_CHANGE.txt; fi
if [ -s $NR/LEAFEQ.tsv ] && [ -n "$owners" ]; then mkdir -p $L/own_leq; ln -sfn "$FABLE_EXE" $L/own_leq/exe; plan $L/owners.txt > $L/own_leq/plan.tsv
  { grep -P "^($(cut -f1 $NR/LEAFEQ.tsv | grep -P '^[0-9a-f]{8}$' | sort -u | paste -sd'|' | grep . || echo NONE))\t" $L/own_leq/plan.tsv || true; } > $L/own_leq/pre.tsv; ccpre $L/own_leq/pre.tsv $L/own_leq
  while IFS=$'\t' read a src fl; do grep -qP "^$a\t" $NR/LEAFEQ.tsv || continue
    [ -f $L/own_leq/$a.obj ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/own_leq/$a.obj $fl > $L/own_leq/$a.log 2>&1 || stop "new owner $a does not compile (7d)"
    awk -F'\t' -v a=$a 'BEGIN{print "old\tnew"} $1""==a"" && NF>4{print $4"\t"$5 (NF>5 && $6!="" ? "\t"$6 : "")}' $NR/LEAFEQ.tsv > $L/own_leq/map_$a.tsv
    hl=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/LEAFEQ.tsv | head -1); nl=$(awk -F'\t' -v a=$a '$1""==a""{print $3}' $NR/LEAFEQ.tsv | head -1)
    # (P3 tools patch 2026-12-18) lmap reads HEAD's leaf keys through the leaf pair and the callee pairs, so a respelt self keeps its `$L` map
    { cat $L/own_leq/map_$a.tsv; printf '%s\t%s\n' "$hl" "$nl"; } > $L/own_leq/lkey_$a.tsv
    python3 $KT/lmap.py $L/own_head/$a.obj $L/own_leq/$a.obj $L/own_leq/lkey_$a.tsv >> $L/own_leq/map_$a.tsv || stop "lmap $a (7d)"   # (tools02) `$L` labels the leaf may relocate against
    # (R-B2-1, 2026-12-20) a kit's DATA_ADDEND.tsv (old\tnew data spellings) lets leafeq accept a data relocation whose spelling and addend
    # change together when both resolve to the same retail byte (reloc_bindings at HEAD plus the kit's tree); the step-4 grade must stay.
    DA=""; if [ -f $NR/DATA_ADDEND.tsv ]; then { cat $L/reloc_bindings_head.tsv; tail -n +2 rebuild/oracles/reloc_bindings.tsv; } > $L/own_leq/bind_$a.tsv; DA="--data-addend $NR/DATA_ADDEND.tsv $L/own_leq/bind_$a.tsv"; fi
    # (B and A, 2026-12-22) an EH funclet row whose parent has its own LEAFEQ.tsv line, or is a thin row or the unit of OPTION_S.tsv, is compared with --eh
    # (the parent's section and the sections tied to it, where the funclet stands; exact alignment, no accepts; the parent's map lines count too); any other funclet row in LEAFEQ.tsv is a stop. One rule: funclet_row.py
    # own_leq/exe is a link to Fable.exe: its real path may hold spaces, and $LEQ is split at spaces (2026-12-23)
    git show "HEAD:rebuild/src/compiled/$src" > $L/own_leq/src_$a.txt 2>/dev/null || stop "leafeq $a: no source at HEAD ($src)"
    EH=$(python3 $KT/funclet_row.py $a $L/own_leq/src_$a.txt rebuild/src/compiled/$src $NR $L/self_symbols_head.tsv "$hl" 2>&1) || stop "leafeq $a: $EH"
    LEQ="--retail-addr $a $DA"; [ -z "$EH" ] || LEQ="$EH $DA"
    # LEAFEQ_SITE.tsv (address, section, offset, head_name, new_name): one relocation of a row's own funclet whose old name stands for two retail functions; only with --eh (kit/leafeq_site.py)
    if [ -n "$EH" ] && [ -f $NR/LEAFEQ_SITE.tsv ]; then git show HEAD:rebuild/oracles/reloc_bindings.tsv > $L/own_leq/bind_head.tsv || stop "reloc_bindings at HEAD"
      LEQ="$EH --site $a $L/own_leq/exe $L/own_leq/bind_head.tsv rebuild/oracles/reloc_bindings.tsv $DA"; fi
    # NUMBER_SYMBOL.tsv (address, offset, number, symbol): a retail address the row's code holds as a number becomes a named symbol (kit/number_symbol.py); no EH funclet row
    if [ -f $NR/NUMBER_SYMBOL.tsv ]; then NS=$(python3 $KT/number_symbol.py options $NR $a $L/own_leq/exe rebuild/oracles/reloc_bindings.tsv "$EH" 2>&1) || stop "leafeq $a: $NS"; [ -z "$NS" ] || [ ! -f $L/vt_$a.txt ] || NS="$NS --class-table $L/vt_$a.txt"; LEQ="$LEQ $NS"; fi   # step 6 wrote vt_<addr>.txt for the row's object
    # TEXT_SITE.tsv (address, offset, head_text, new_symbol): a text constant of HEAD where Fable.exe holds a named variable (kit/text_site.py; owner, 2026-12-25); no EH funclet row
    if [ -f $NR/TEXT_SITE.tsv ]; then git show HEAD:rebuild/candidates/manual/naming/status/NAMES.tsv > $L/own_leq/names_head.tsv || stop "NAMES.tsv at HEAD"
      TS=$(python3 $KT/text_site.py options $NR $a $L/own_leq/exe $L/reloc_bindings_head.tsv rebuild/oracles/reloc_bindings.tsv $L/own_leq/names_head.tsv ghidra_out "$EH" 2>&1) || stop "leafeq $a: $TS"; LEQ="$LEQ $TS"; fi
    python3 $KT/leafeq.py $LEQ $L/own_head/$a.obj $L/own_leq/$a.obj "$hl" "$nl" $L/own_leq/map_$a.tsv > $L/LEAFEQ_$a.txt 2>&1 || { cat $L/LEAFEQ_$a.txt; stop "leafeq $a"; }
    if grep -q '^LEAFEQ_NUMBER_SYMBOL [0-9a-f]\{8\} ' $L/LEAFEQ_$a.txt; then   # the one accept that may take a row from MATCH to RELOCATION_MATCH
      ng=$(cat $logs | grep -E "^$a +(MATCH|RELOCATION_MATCH) +PASS " | awk '{print $2}' | head -1)
      hg=$(headgrade "$a" "$src")
      python3 $KT/number_symbol.py grade "${hg:-none}" "${ng:-none}" $L/LEAFEQ_$a.txt || stop "leafeq $a: a number that becomes a symbol needs HEAD MATCH or RELOCATION_MATCH and now RELOCATION_MATCH (HEAD ${hg:-none}, now ${ng:-none})"
      echo "leaf equality $a: $(grep '^LEAFEQ_NUMBER_SYMBOL [0-9a-f]\{8\} ' $L/LEAFEQ_$a.txt | tr '\n' ' '); step-4 grade $ng, HEAD $hg" | tee -a $L/LEAFEQ_NUMBER_SYMBOL.txt; fi
    if grep -q '^LEAFEQ_TEXT_SITE ' $L/LEAFEQ_$a.txt; then
      ng=$(cat $logs | grep -E "^$a +(MATCH|RELOCATION_MATCH) +PASS " | awk '{print $2}' | head -1)
      hg=$(headgrade "$a" "$src")
      python3 $KT/text_site.py grade "${hg:-none}" "${ng:-none}" || stop "leafeq $a: a text that becomes a variable needs RELOCATION_MATCH at HEAD and now (HEAD ${hg:-none}, now ${ng:-none})"
      echo "leaf equality $a: $(grep '^LEAFEQ_TEXT_SITE ' $L/LEAFEQ_$a.txt | tr '\n' ' '); step-4 grade $ng = HEAD $hg" | tee -a $L/LEAFEQ_TEXT_SITE.txt; fi
    if grep -q '^LEAFEQ_DATA_ADDEND' $L/LEAFEQ_$a.txt; then
      ng=$(cat $logs | grep -E "^$a +(MATCH|RELOCATION_MATCH) +PASS " | awk '{print $2}' | head -1)
      hg=$(headgrade "$a" "$src")
      [ -n "$ng" ] && [ "$ng" = "$hg" ] || stop "leafeq $a: a data-addend accept needs the step-4 grade unchanged (HEAD ${hg:-none}, now ${ng:-none})"
      echo "leaf equality $a: $(grep '^LEAFEQ_DATA_ADDEND' $L/LEAFEQ_$a.txt | tr '\n' ' '); step-4 grade $ng = HEAD $hg (R-B2-1)" | tee -a $L/LEAFEQ_DATA_ADDEND.txt; fi
    # (P4B_TOOLS_AL, ruling R1c) an alignment-only accept also needs the row's step-4 grade unchanged against HEAD's (reloc_audit.tsv at HEAD)
    if grep -qE '^LEAFEQ_(R1C ALIGN_ACCEPT|R1D SIZE_STRETCH_ACCEPT|R1E PAD_ACCEPT)' $L/LEAFEQ_$a.txt; then
      ng=$(cat $logs | grep -E "^$a +(MATCH|RELOCATION_MATCH) +PASS " | awk '{print $2}' | head -1)
      hg=$(headgrade "$a" "$src")
      [ -n "$ng" ] && [ "$ng" = "$hg" ] || stop "leafeq $a: R1c / R1d / R1e alignment accept needs the step-4 grade unchanged (HEAD ${hg:-none}, now ${ng:-none})"
      echo "leaf equality $a: $(grep -E '^LEAFEQ_R1[CDE] ' $L/LEAFEQ_$a.txt); step-4 grade $ng = HEAD $hg (R1c / R1d / R1e, measured)" | tee -a $L/LEAFEQ_R1C.txt; fi
    echo "leaf equality $a: $(tail -1 $L/LEAFEQ_$a.txt)"; done < $L/own_leq/plan.tsv; rm -rf $L/own_leq; fi
if [ -f $NR/LEAFEQ_SITE.tsv ]; then python3 $KT/leafeq_site.py $NR $L > $L/LEAFEQ_SITE.txt 2>&1 || { cat $L/LEAFEQ_SITE.txt; stop "LEAFEQ_SITE.tsv"; }; cat $L/LEAFEQ_SITE.txt; fi   # every line used, the README names both functions
if [ -f $NR/TEXT_SITE.tsv ]; then python3 $KT/text_site.py used $NR $L > $L/TEXT_SITE.txt 2>&1 || { cat $L/TEXT_SITE.txt; stop "TEXT_SITE.tsv"; }; cat $L/TEXT_SITE.txt; fi   # every line used
if [ -f $NR/NUMBER_SYMBOL.tsv ]; then python3 $KT/number_symbol.py used $NR $L > $L/NUMBER_SYMBOL.txt 2>&1 || { cat $L/NUMBER_SYMBOL.txt; stop "NUMBER_SYMBOL.tsv"; }; cat $L/NUMBER_SYMBOL.txt; fi   # every line used
step 7b
# 7b. the owner ports against the landed definers of what their new objects define, v HEAD's owner objects with the same definers
if [ -n "$owners" ]; then mkdir -p $L/odef; plan $NR/OWNER_DEFINERS.txt > $L/odef/plan.tsv
  ccpre $L/odef/plan.tsv $L/odef; while IFS=$'\t' read a src fl; do [ -f $L/odef/$a.obj ] || python3 -I $LT/c32x/fx/cc.py rebuild/src/compiled/$src $L/odef/$a.obj $fl > $L/odef/$a.log 2>&1 || stop "owner definer $a does not compile"; done < $L/odef/plan.tsv
  odobjs=$(ls $L/odef/*.obj 2>/dev/null | tr '\n' ' '); nobjs=""; hobjs=""; for a in $owners; do hobjs="$hobjs $L/own_head/$a.obj"; done; nobjs=$(onetu $owners)
  python3 -I $LT/c32x/work/lnk.py $L/lnk_on $nobjs $odobjs > $L/LINK_owners_new.txt 2>&1; python3 -I $LT/c32x/work/lnk.py $L/lnk_oh $hobjs $odobjs > $L/LINK_owners_head.txt 2>&1
  [ -f $L/lnk_on/link.log ] && [ -f $L/lnk_oh/link.log ] || stop "owner link.log missing (lnk.py)"
  echo $nobjs $odobjs > $L/objs_on.txt; echo $hobjs $odobjs > $L/objs_oh.txt
  onew=$(gained $L/lnk_on/link.log $L/lnk_oh/link.log $L/objs_on.txt $L/objs_oh.txt | tee $L/LINK_owners_gained.txt | grep -c .)   # (r14) full logs, as step 7; (tools02f) definers gained too
  grep 'LNK2005' $L/lnk_on/link.log > $L/LINK_owners_new_lnk2005.log || true; grep 'LNK2005' $L/lnk_oh/link.log > $L/LINK_owners_head_lnk2005.log || true
  echo "owner link: $(echo $owners | wc -w) new owner objects + $(echo $odobjs | wc -w) definers: $(head -1 $L/LINK_owners_new.txt); HEAD owner objects: $(head -1 $L/LINK_owners_head.txt); LNK2005 symbols or definers gained $onew"
  [ "$onew" = 0 ] || { cat $L/LINK_owners_gained.txt; stop "owner ports gain LNK2005"; }
  rm -rf $L/lnk_on $L/lnk_oh $L/odef/*.obj $L/own_head/*.obj; fi
fi   # LAND_BUILDER
fi   # LAND_PRE
# 10. (tools02) size guard: land_followon copies OUT/*.log, OUT/*.txt and OUT/pk/*.tsv into the batch; fin.sh refuses a new file over 400 KB
sizeguard() { local lim=${KIT_LOG_LIMIT_KB:-400} big   # KIT_LOG_LIMIT_KB: the test lowers it to check the guard
  big=$(find $L -maxdepth 1 \( -name '*.log' -o -name '*.txt' \) -size +${lim}k; find $L/pk -maxdepth 1 -name '*.tsv' -size +${lim}k 2>/dev/null); [ -z "$big" ] || stop "run files over $lim KB (fin.sh refuses a new file over 400 KB): $big"; }
step 8
# 8. tracker
timeout 1800 python3 tools/decomp_pipeline/naming_status.py --out $L/trk1 --dump-rec $L/after.json >/dev/null 2>&1 || stop "tracker dump"
python3 - $L/base.json $L/after.json $NR/EXPECTED_MOVES.tsv <<'PY' > $L/tracker.txt || { cat $L/tracker.txt; stop tracker; }
import json, csv, sys
b, a = json.load(open(sys.argv[1])), json.load(open(sys.argv[2]))
st = lambda r: (r or {}).get('status', '-')
mv = {x: (st(b.get(x)), st(a.get(x))) for x in set(b) | set(a) if st(b.get(x)) != st(a.get(x))}
exp = {r['address'].lower(): (r['from'], r['to']) for r in csv.DictReader(open(sys.argv[3]), delimiter='\t')}
bad = [f'UNEXPECTED {x} {v}' for x, v in mv.items() if exp.get(x) != v] + [f'MISSING {x} {v}' for x, v in exp.items() if x not in mv and v[0] != v[1]]
# (2026-12-27) a line with two equal statuses states a landed row's first spelling (0 -> 1; an unwind row that gains its // Leaf: line). It must be true, and no other gain passes under it.
n = lambda r: (r or {}).get('n_spellings') or 0
bad += [f'NOT A FIRST SPELLING {x} {v}: status {st(b.get(x))} -> {st(a.get(x))}, spellings {n(b.get(x))} -> {n(a.get(x))}' for x, v in exp.items() if v[0] == v[1] and
        ((st(b.get(x)), st(a.get(x))) != v or (n(b.get(x)), n(a.get(x))) != (0, 1))]
print(f'moves {len(mv)} expected {len(exp)}'); print(*bad, sep='\n')
for x, v in sorted(mv.items()): print('MOVE', x, v[0], '->', v[1], (a.get(x) or {}).get('n_spellings'), (a.get(x) or {}).get('self_leaf'), sep='\t')
g = [x for x in a if x in b and (a[x].get('n_spellings') or 0) > (b[x].get('n_spellings') or 0) and x not in exp]
print('addresses that gain a spelling outside EXPECTED_MOVES:', len(g), *g)
sys.exit(1 if bad or g else 0)
PY
head -1 $L/tracker.txt; tail -1 $L/tracker.txt
if [ "${LAND_PRE:-0}" = 1 ]; then rm -rf $L/trk0 $L/trk1; step end; echo "KIT_${KIT^^}_PRECHECK_PASS"; exit 0; fi
if [ "${LAND_BUILDER:-0}" = 1 ]; then rm -rf $L/trk0 $L/trk1 $L/own_head; step 10; sizeguard; step end; echo "KIT_${KIT^^}_BUILDER_PASS $(tail -n +2 $NR/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40)"; exit 0; fi
# 8b. (advisor kits, from g45) T3_ADD.tsv: lines appended to rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv (an identical line already there is skipped)
if [ -s $NR/T3_ADD.tsv ]; then python3 - $NR/T3_ADD.tsv <<'PY' || stop t3_add
import sys
p = 'rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv'; t = open(p, encoding='utf-8', newline='').read(); have = set(t.split('\n'))
add = [l for l in open(sys.argv[1], encoding='utf-8').read().split('\n') if l.strip() and l not in have]
open(p, 'w', encoding='utf-8', newline='').write((t if t.endswith('\n') else t + '\n') + ''.join(l + '\n' for l in add)); print('T3_PORT_QUEUE lines added', len(add))
PY
fi
step 9
# 9. booking
python3 $C32/c32book.py book $NR $BATCH | tee $L/book.log || stop book
if [ -s $NR/BOOK_EXTRA.txt ]; then python3 - $NR/BOOK_EXTRA.txt <<'PY' || stop book_extra
import sys
p = 'rebuild/candidates/manual/UNMATCHED_NOW.tsv'; L = open(p, encoding='utf-8', newline='').read().split('\n'); rs = set(open(sys.argv[1]).read().split())
K = [l for l in L if l.split('\t')[0].lower() not in rs]; open(p, 'w', encoding='utf-8', newline='').write('\n'.join(K)); print('UNMATCHED_NOW orphans dropped', len(L) - len(K))
PY
fi
rm -rf $L/trk0 $L/trk1
step 10
sizeguard
step end
echo "steps (s): $(awk -F'\t' 'NR>2{printf "%s=%s ", prev, $4} {prev=$1}' $L/STEPS.tsv)total=$(($(date +%s) - T0))"
echo "KIT_${KIT^^}_GATES_PASS"
