#!/usr/bin/env bash
# evid487.sh <batch> <work-log-glob-prefix...>: copy a batch's gate logs from work/ into batches/<b>/evidence (pre*, vland, strict, rs log).
: ${S:?}; W=$S/w22/agentNF523; b=$1; shift; E=$W/batches/$b/evidence; mkdir -p $E
for p in "$@"; do for f in $W/work/$p; do [ -f "$f" ] && sed "s#$W/##g" "$f" > $E/$(basename $f); done; done
for k in h n; do for f in vland_${b}$k.log strict_${b}$k.log; do [ -f $W/work/$f ] && cp $W/work/$f $E/; done; done
for f in rs_$b.log og_$b.out ng_$b.out pk_$b.out lv_$b.out xr_$b.out xr2_$b.out tf1_$b.out tf2_$b.out fin_$b.out; do [ -f $W/work/$f ] && cp $W/work/$f $E/; done
echo evidence $(ls $E | wc -l)
