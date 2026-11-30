#!/usr/bin/env bash
# pk515.sh (NF515: pk513 + optional PKADDRS=<file> passed as --addrs) <wd> <list.tsv> <outdir>: NF515 item 2. pk_all --leaf=<the list's leaf (the row's // Leaf: line, else the rec dump's self_leaf)>
# on each row's HEAD object (<wd>/xx/yy/<a>/<a>.obj); per row: whether the `# leaf` line names that leaf, and the count of
# leaf-referenced NEQ copies (pk_all TSV col 1 NEQ*, col 8 leafref = y). Writes <outdir>/pk_<a>.tsv and prints one summary line per row.
A=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF517
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1 LANDVERIFY_WORK=$A/work/lv_pk; mkdir -p $3 $LANDVERIFY_WORK; cd /home/user/FableDecomp
tail -n +2 $2 | while IFS=$'\t' read -r a lsrc leaf rest; do
  o=$1/${a:0:2}/${a:2:2}/$a/$a.obj
  if [ ! -f $o ]; then printf '%s\tNO_OBJ\t-\t-\t-\t-\n' $a; continue; fi
  timeout 900 python3 -I -B $A/hp18tools/pk_all.py $o $a --leaf="$leaf" ${PKADDRS:+--addrs=$PKADDRS} --tsv > $3/pk_$a.tsv 2>&1
  hl=$(grep -m1 '^# leaf' $3/pk_$a.tsv | awk '{print $3}')
  case "$hl" in "$leaf"*) ok=y;; *) ok=n;; esac
  [ "$hl" = "$leaf" ] && ok=y
  n=$(grep -v '^#' $3/pk_$a.tsv | awk -F'\t' '$1 ~ /^NEQ/ && $8=="y"' | wc -l)
  neq=$(grep -v '^#' $3/pk_$a.tsv | awk -F'\t' '$1 ~ /^NEQ/' | wc -l)
  syms=$(grep -v '^#' $3/pk_$a.tsv | awk -F'\t' '$1 ~ /^NEQ/ && $8=="y" {printf "%s@%s ", $10, $3}')
  printf '%s\t%s\t%s\t%s\t%s\t%s\n' $a "$lsrc" "$ok:$hl" $neq $n "$syms"
done
