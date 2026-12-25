# pretest.sh KIT [addr...]: kit_tests.py on the INPUTS of a kit (in/KIT/src, tests, hdr) before the build; stage folder below $L/ktroot; runs in wt_cb3_t (must stand at HEAD)
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/ht.sh; export LANDVERIFY_WORK=$L/lv_ht; mkdir -p $LANDVERIFY_WORK; cd $W; K=$1; shift; R=$L/ktroot; D=$R/codex_review/kits/$K; rm -rf $D; mkdir -p $D/stage/rebuild; for x in $S/*; do b=$(basename $x); [ $b = codex_review -o $b = kit_tests ] || ln -sfn $x $R/$b; done
K=$K D=$D python3 - <<'P'
import os,sys,shutil; L=os.environ['L']; I=L+'/in/'+os.environ['K']+'/'; D=os.environ['D']+'/'; sys.path.insert(0,os.environ['N']); import census_pairs as CP; ent=CP.catalog('.')
for k,f,q in(('src','Source','src/compiled/'),('tests','TestSource','tests/')):
    for x in os.listdir(I+k) if os.path.isdir(I+k) else []:
        p=D+'stage/rebuild/'+q+ent[x[:8]][f]; os.makedirs(os.path.dirname(p),exist_ok=True); shutil.copy(I+k+'/'+x,p)
if os.path.isdir(I+'hdr'): shutil.copytree(I+'hdr',D+'stage/rebuild/include/engine',dirs_exist_ok=True)
if os.environ.get('HX'): shutil.copytree(os.environ['HX'],D+'stage/rebuild/include/engine',dirs_exist_ok=True)   # headers of a kit that lands first
shutil.copy(I+'rows.txt',D)
P
S=$R nice -n 11 python3 $LT/link_first/coordinator/kit_tests.py $K "$@"
