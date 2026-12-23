#!/bin/bash
# step5.sh ENVFILE KDIR KITNAME : scratch pre-check of the owner rules of gate step 5 (land_check.sh stays the judge). Run it after the build and after the kit folder is final;
# ENVFILE sets W, LT, FABLE_KITS_OUT; the tree W holds the kit edits; objects are KDIR/out/_work/obj/<address>.{new,head}.obj. Takes no lock. It reports: differing copies gained
# or changed against HEAD, and gained or changed no-home pick-any copies that the leaf reaches. Not covered: new rows (they have no HEAD object), emitter: bookings (printed as CHECK),
# PK_DEBT.tsv lines whose emitter the builder did not compile (printed as gained).
source $1; K=$2; NR=$FABLE_KITS_OUT/$3; L=$K/step5; cd $W || exit 1; rm -rf $L; mkdir -p $L; export PK_LEAF_INDEX=$L/pk_leaf_index.tsv; T=$W/$LT; NH=$L/nohome.tsv
# the kit's tables, as gate steps 3 / 3a apply them (restored at exit)
TB="rebuild/oracles/reloc_bindings.tsv rebuild/oracles/self_symbols.tsv"; mkdir -p $L/keep; for f in $TB; do cp $f $L/keep/; done
trap 'for f in $TB; do cp $L/keep/$(basename $f) $W/$f; done' EXIT
if [ "$(grep -vc '^action' $NR/TABLE_CHANGES.tsv)" -gt 0 ]; then python3 $LT/naming_batch/apply_table.py $NR/TABLE_CHANGES.tsv > $L/apply.log 2>&1; grep -q 'misses 0' $L/apply.log || { echo "step5 pre-check: apply_table failed ($L/apply.log)"; exit 1; }; fi
python3 - $NR/SELF_SYMBOLS.tsv <<'PY'
import sys
p='rebuild/oracles/self_symbols.tsv'; L=open(p,encoding='utf-8').read().rstrip('\n').split('\n')
new={l.split('\t')[0]:l for l in open(sys.argv[1],encoding='utf-8').read().split('\n') if l.strip() and not l.startswith('address')}
have={l.split('\t')[0] for l in L}; L=[new.get(l.split('\t')[0],l) for l in L]+[l for a,l in new.items() if a not in have]
open(p,'w',encoding='utf-8').write('\n'.join(L)+'\n')
PY
debt() { local e=$(awk -F'\t' -v a=$1 -v s="$2" '$1""==a"" && $2==s{print $3}' $NR/PK_DEBT.tsv 2>/dev/null | head -1); [ -n "$e" ] || return 1; local q=$K/out/_work/obj/$e.hcopy.obj; [ -f $q ] || q=$K/out/_work/obj/$e.head.obj
  [ -f $q ] && python3 $T/coordinator/kit/comdat_cmp.py "$2" $3 $q > /dev/null 2>&1 && echo "$1 NEQ booked in PK_DEBT.tsv, identical to $e's copy: $2"; }
cp rebuild/oracles/nohome_copies.tsv $NH; [ -s $NR/NOHOME_BOOK.tsv ] && tail -n +2 $NR/NOHOME_BOOK.tsv >> $NH
rmap() { python3 -c "import sys,csv
m={r['symbol'].split(' -> ')[0]:r['symbol'].split(' -> ')[1] for r in csv.DictReader(open('$NR/TABLE_CHANGES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE) if r['action']=='replace'}
for l in sys.stdin:
    q=l.rstrip('\n').split('\t'); q[-1]=m.get(q[-1],q[-1]); print('\t'.join(q))"; }
NQ='$1=="NEQ" || $1=="NEQ_AMBIG"'; bad=0; n=0; lst=0
for a in $(tail -n +2 $NR/OWNERS.tsv | cut -f1 | sort -u); do n=$((n+1)); o=$K/out/_work/obj/$a.new.obj; h=$K/out/_work/obj/$a.head.obj; [ -f $o ] && [ -f $h ] || { echo "$a no object"; bad=$((bad+1)); continue; }
  leaf=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/SELF_SYMBOLS.tsv $NR/OWNERS.tsv | head -1)
  hl=$(awk -F'\t' -v a=$a '$1""==a""{print $2}' $NR/HEAD_LEAF.tsv 2>/dev/null | head -1); [ -n "$hl" ] || hl=$(awk -F'\t' -v a=$a '$2""==a""{print $1}' $NR/RENAMED.tsv 2>/dev/null | head -1 | sed -E 's/\?A0x[0-9a-f]{8}.*$/?A0x/'); [ -n "$hl" ] || hl=$leaf
  python3 -I -B $T/pk_all/pk_all.py $o $a "--leaf=$leaf" --tsv --nohome=$NH --reach-vtables > $L/n_$a.tsv 2>&1; python3 -I -B $T/pk_all/pk_all.py $h $a "--leaf=$hl" --tsv --nohome=$NH --reach-vtables > $L/h_$a.tsv 2>&1
  grep -q '^# leaf ' $L/n_$a.tsv && grep -q '^# leaf ' $L/h_$a.tsv || { echo "$a pk_all gave no leaf line"; bad=$((bad+1)); }
  awk -F'\t' "$NQ"'{print $3"\t"$NF}' $L/n_$a.tsv | sort -u > $L/a; awk -F'\t' "$NQ"'{print $3"\t"$NF}' $L/h_$a.tsv | rmap | sort -u > $L/b
  while read -r x; do debt $a "$(echo "$x" | cut -f2)" $o && continue; echo "$a NEQ gained: $x"; bad=$((bad+1)); done < <(comm -23 $L/a $L/b)
  mkdir -p $L/c1 $L/c2; while read -r s; do debt $a "$s" $o && continue; echo "$a NEQ debt changed: $s"; bad=$((bad+1)); done < <(comm -12 $L/a $L/b | cut -f2 | sort -u | python3 $T/coordinator/kit/debt_changed.py $NR $a $o $h $L/c1)
  F='($1=="NOADDR" || $1 ~ /^NOHOME_/) && $5=="pickany"{print $NF}'; awk -F'\t' "$F" $L/n_$a.tsv | sort -u > $L/a; awk -F'\t' "$F" $L/h_$a.tsv | rmap | sort -u > $L/b
  { comm -23 $L/a $L/b; comm -12 $L/a $L/b | python3 $T/coordinator/kit/debt_changed.py $NR $a $o $h $L/c2; } | while read -r s; do [ -n "$s" ] || continue
    awk -F'\t' -v s="$s" -v a=$a '$NF==s{r=($8=="y"||$9=="y"); v=($1=="NOHOME_EQ")?"booked EQ":($1=="NOADDR"&&!r)?"listed":($1=="NOHOME_BOOKED"&&!r)?"CHECK emitter booking":"STOP "$1; print a" no-home ("(r?"reached":"unreached")") "v": "s; exit}' $L/n_$a.tsv; done > $L/nh; grep -v ' listed: ' $L/nh; lst=$((lst+$(grep -c ' listed: ' $L/nh))); cat $L/nh >> $L/nohome_gained.txt; bad=$((bad+$(grep -cE ' (STOP|CHECK) ' $L/nh))); done
echo "step5 pre-check: $n owners, $bad stopping, $lst unreached no-home copies only listed ($L/nohome_gained.txt)"
