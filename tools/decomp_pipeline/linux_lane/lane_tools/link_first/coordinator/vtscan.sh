# vtscan.sh KIT OBJDIR : rows whose vtgate2 verdict differs from HEAD's and is not OK, without a VT_ACCEPT line
k=$1; o=$2; A=$(ls -d $S/wt_coord/rebuild/candidates/manual/pending/*/$k | tail -1)/VT_ACCEPT.tsv; V=$S/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/vtgate2.py; n=0; bad=0
for f in $(find $o -name '*.new.obj'); do a=$(basename $f .new.obj); [ "$(llvm-objdump -t $f 2>/dev/null | grep -cF '??_7')" -gt 0 ] || continue; n=$((n+1)); h=${f%.new.obj}.head.obj
 v=$(python3 -B $V $f 2>&1 | sed "s/$a\.new\.obj/O/"); [ "$(tail -1 <<<"$v")" = "GATE2 OK" ] && continue
 w=$([ -f $h ] && python3 -B $V $h 2>&1 | sed "s/$a\.head\.obj/O/"); [ "$v" = "$w" ] && r=same_as_HEAD || r=DIFFERS; grep -q "^$a" $A 2>/dev/null && r="$r recorded" || bad=$((bad+1)); echo "  $k $a $r | $(tr '\n' ';' <<<"$v" | cut -c1-170)"; done; echo "$k objects with a table: $n, not OK and unrecorded: $bad"
