# chk.sh KIT: the checks before the build that need the full census, on the trial objects of vtpre.sh: newdef.py, premiss.py, testinc.py, clash (own copy), names (mk.py chk). Removes nothing: links are laid over.
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; cd $W; K=$1; I=$L/in/$K; C=$L/d1/chk/$K; mkdir -p $C/objs $C/nd $L/qk/$K/c; export ORPHAN_CACHE=$L/d1/orphan_cache
for r in $(cat $I/rows.txt); do ln -sfn $L/nv/vtp/$K/n/$r.obj $C/objs/$r.new.obj; ln -sfn $L/nv/vtp/$K/h/$r.obj $C/objs/$r.head.obj; ln -sfn $L/nv/vtp/$K/n/$r.obj $L/qk/$K/c/$r.n.obj; ln -sfn $L/nv/vtp/$K/h/$r.obj $L/qk/$K/c/$r.h.obj; done
awk -F'\t' 'NR>1&&$1==$4{print $1"="$3}' $I/HAND.tsv > $C/ren.txt; awk -F'\t' 'NR>1&&$1!=$4{print $1"\t"$2"\t"$3"\t"$4}' $I/HAND.tsv > $C/pairs.tsv
echo "== newdef"; python3 $L/tools/newdef_census.py --objs $C/objs --rows $I/rows.txt --src $I/src --out $C/nd2 --tree $W 2>&1 | cut -c1-330
echo "== premiss"; python3 $S/lanes/CB2/tools/premiss.py $I/rows.txt $C/ren.txt $C/pairs.tsv 2>&1 | head -40
python3 - $K $C <<'P'
import os,sys,glob,re,difflib
L=os.environ['L']; K,C=sys.argv[1:]; I=L+'/in/'+K+'/'; o=''
for k,q in(('src','src/compiled'),('tests','tests')):
    for f in glob.glob(I+k+'/*.cpp'):
        r=os.path.basename(f)[:8]; h=glob.glob(f'rebuild/{q}/{r[:2]}/{r[2:4]}/*_{r}*.cpp') or glob.glob(f'rebuild/{q}/**/*{r}*.cpp',recursive=True)
        for x in h: o+=f'--- a/{x}\n'
open(f'{C}/{K}.patch','w').write(o); open(f'{C}/{K}_all.txt','w').write(open(I+'rows.txt').read()); print('changed files',o.count('--- a'))
P
echo "== testinc"; L=$C python3 $S/lanes/CB2/tools/testinc.py $K
echo "== clash"; python3 $L/tools/clash.py $K 2>&1 | cut -c1-330
echo "== names"; python3 $S/r2/names/mk.py chk $C/objs/*.new.obj 2>&1 | cut -c1-260 | head -60
