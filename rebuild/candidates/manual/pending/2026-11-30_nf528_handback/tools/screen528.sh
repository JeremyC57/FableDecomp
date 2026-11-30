#!/usr/bin/env bash
# screen528.sh <gendir> <outdir> <addr...>: VC7.1 compile screen of generated rows (cc.py), one at a time, timeout 900 each; per row the
# compile rc + first error, whether the // Leaf: symbol is DEFINED, and pk_all --leaf's `# leaf` line plus counts of gained copies
# (NEQ, leaf=y, reach=y). Writes <outdir>/<a>.obj, <outdir>/pk_<a>.txt and appends <outdir>/SCREEN.tsv. No bytes printed.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; cd /home/user/FableDecomp; M=$S/w22/agentNF528
G=$1; O=$2; shift 2; mkdir -p $O
for a in "$@"; do src=$G/$a.cpp; o=$O/$a.obj; leaf=$(grep -m1 -oP '^//\s*Leaf:\s*\K\S+' $src)
  r=$(timeout 900 python3 $M/tools/cc.py $src $o 2>&1); rc=$(echo "$r" | grep -m1 '^RC' | awk '{print $2}'); err=$(echo "$r" | grep -m1 -oP 'error C\d+: .{0,90}' | tr '\t' ' ')
  def=n; pkl=-; neq=0; ly=0; ry=0; ng=0
  if [ "$rc" = 0 ]; then llvm-nm $o 2>/dev/null | awk '$2 ~ /^[TDBR]$/ {print $3}' | grep -qxF "$leaf" && def=y
    timeout 900 python3 -I -B $M/hptools/pk_all.py $o $a "--leaf=$leaf" > $O/pk_$a.txt 2>&1
    pkl=$(grep -m1 '^# leaf' $O/pk_$a.txt | awk '{print $4}'); neq=$(grep -c '^NEQ' $O/pk_$a.txt); ly=$(grep -c 'leaf=y' $O/pk_$a.txt); ry=$(grep -c 'reach=y' $O/pk_$a.txt)
    ng=$(grep -cE '^(EQ|NEQ|NOADDR)' $O/pk_$a.txt); fi
  printf '%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n' $a "${rc:-?}" $def "$pkl" $ng $neq $ly $ry "${err:--}" >> $O/SCREEN.tsv
done
echo ALLDONE >> $O/SCREEN.tsv
