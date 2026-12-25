# pretest.sh KIT [addr...]: kit_tests.py on the INPUTS of a kit before the build (after lanes/CB3/tools/pretest.sh); on wt_cb4_t as it stands (never in the build tree); output r/KIT.tests.out
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh; HTT=$S/wt_cb4_t; export W=$HTT FABLE_ROOT=$HTT FABLE_REPO=$HTT GEN4_WT=$HTT LT=$HTT/tools/decomp_pipeline/linux_lane/lane_tools; export N=$LT/naming_batch LC=$LT/link_first/coordinator; cd $W; K=$1; shift; R=$L/ktroot; D=$R/codex_review/kits/$K; rm -rf $D; mkdir -p $D/stage/rebuild;
for x in $S/*; do b=$(basename $x); [ $b = codex_review -o $b = kit_tests ] || ln -sfn $x $R/$b; done
K=$K D=$D L=$L python3 - <<'P'
import os,sys,shutil; L=os.environ['L']; I=L+'/in/'+os.environ['K']+'/'; D=os.environ['D']+'/'; sys.path.insert(0,os.environ['N']); import census_pairs as CP; ent=CP.catalog('.')
for x in os.listdir(I+'src'):
    if x[:8] in ent and x.endswith('.cpp'):
        p=D+'stage/rebuild/src/compiled/'+ent[x[:8]]['Source']; os.makedirs(os.path.dirname(p),exist_ok=True); shutil.copy(I+'src/'+x,p)
if os.path.isdir(I+'tests'): shutil.copytree(I+'tests',D+'stage/rebuild/tests',dirs_exist_ok=True)
if os.path.isdir(I+'hdr'): shutil.copytree(I+'hdr',D+'stage/rebuild/include/engine',dirs_exist_ok=True)
if os.path.exists(I+'CATALOG_EDITS.tsv'): shutil.copy(I+'CATALOG_EDITS.tsv',D)
shutil.copy(I+'rows.txt',D)
P
S=$R nice -n 11 python3 $LT/link_first/coordinator/kit_tests.py $K "$@" > $L/r/$K.tests.out 2>&1; echo "TESTSDONE $K" >> $L/r/$K.tests.out; rm -rf $D $R/kit_tests/$K.*
